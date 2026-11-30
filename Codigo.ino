#include <Wire.h>

// Dirección I2C del MPU-6050
const int MPU_ADDR = 0x68;

// --- CONFIGURACIÓN DE PINES DEL DRIVER L298N ---
const int IN1 = 3;
const int IN2 = 4;
const int ENA = 5; // PWM Motor Izquierdo
const int IN3 = 8;
const int IN4 = 7;
const int ENB = 6; // PWM Motor Derecho

// --- LÍMITE MÁXIMO DE VELOCIDAD DE MOTORES (0 a 255) ---
 const int MAX_PWM = 150; 

// --- VARIABLES DEL SENSOR MPU-6050 ---
int16_t ax, ay, az;
int16_t gx, gy, gz;

// Offsets de calibración estática
float gy_offset = 0;
float pitch_offset = 0;

// Variables de ángulo y tiempo
float angulo_final = 0;
unsigned long tiempo_anterior = 0;

// --- VARIABLES DEL CONTROL PID  ---
float Kp = 28.8;  
float Ki = 288;   
float Kd = 0.72;   

float setpoint = 0.0;     // Ángulo objetivo (0.0° = Equilibrio)
float error_previo = 0;
float integral = 0;

void setup() {
  Wire.begin();
  Wire.setClock(400000); // Frecuencia I2C a 400kHz
  Serial.begin(115200);   // Monitor Serie a 115200 baudios

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Despertar el sensor MPU-6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  Serial.println("\n=== MINI ROBOT AUTO-BALANCIN (VELOCIDAD SUAVE) ===");
  Serial.println("Sostenga el robot VERTICAL y TOTALMENTE ESTATICO.");
  delay(2000);

  calibrarSensor();
  Serial.println("¡Calibracion OK!");

  tiempo_anterior = micros();
}

void loop() {
  // 1. LEER DATOS CRUDOS DEL SENSOR
  readMPU6050();

  // 2. CALCULAR DELTA DE TIEMPO (dt)
  unsigned long tiempo_actual = micros();
  float dt = (tiempo_actual - tiempo_anterior) / 1000000.0;
  tiempo_anterior = tiempo_actual;

  if (dt <= 0) dt = 0.001;

  // 3. PROCESAR LECTURAS
  float angulo_acelerometro = (atan2(ay, az) * 180.0 / PI) - pitch_offset;
  float velocidad_giroscopio = (gy - gy_offset) / 131.0;

  // 4. FILTRO COMPLEMENTARIO (98% Giroscopio + 2% Acelerómetro)
  angulo_final = 0.98 * (angulo_final + velocidad_giroscopio * dt) + 0.02 * angulo_acelerometro;

  // 5. CONTROL PID
  float error = setpoint - angulo_final;

  integral += error * dt;
  integral = constrain(integral, -100, 100); // Límite acotado para respuesta suave

  float derivada = (error - error_previo) / dt;
  error_previo = error;

  float velocidad_pid = (Kp * error) + (Ki * integral) + (Kd * derivada);

  // 6. MOVER MOTORES
  moverMotores(velocidad_pid);

  // 7. MONITOR SERIE
  Serial.print("Angulo: ");
  Serial.print(angulo_final, 2);
  Serial.print("° | PWM Limitado: ");
  Serial.println(velocidad_pid, 1);

  delay(5);
}

void readMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read();
  gx = Wire.read() << 8 | Wire.read();
  gy = Wire.read() << 8 | Wire.read();
  gz = Wire.read() << 8 | Wire.read();
}

void calibrarSensor() {
  long sumGY = 0;
  float sumPitch = 0;
  const int muestras = 200;

  for (int i = 0; i < muestras; i++) {
    readMPU6050();
    sumGY += gy;

    float ay_f = (float)ay;
    float az_f = (float)az;
    sumPitch += atan2(ay_f, az_f) * 180.0 / PI;

    delay(5);
  }

  gy_offset = sumGY / (float)muestras;
  pitch_offset = sumPitch / (float)muestras;
}

void moverMotores(float velocidad) {
  // Apagar motores si cae a más de 45°
  if (angulo_final > 45.0 || angulo_final < -45.0) {
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW); analogWrite(ENA, 0);
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW); analogWrite(ENB, 0);
    integral = 0;
    return;
  }

  int pwm = abs((int)velocidad);

  // Mapeo ajustado a un tope suave de MAX_PWM (150)
  if (pwm > 0) {
    pwm = map(pwm, 0, 255, 55, MAX_PWM);
  }
  pwm = constrain(pwm, 0, MAX_PWM);

  // Dirección según el signo del PID
  if (velocidad > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }

  // Enviar velocidad moderada a los motores
  analogWrite(ENA, pwm);
  analogWrite(ENB, pwm);
}