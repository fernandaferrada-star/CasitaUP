# 🎈 Mini Robot Auto-Balancín "CasitaUP"

![Curso](https://img.shields.io/badge/CURSO-MECATRÓNICA%204250-blue?style=for-the-badge)
![Platform](https://img.shields.io/badge/PLATFORM-ARDUINO%20UNO-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![CAD](https://img.shields.io/badge/CAD-MODELADO%203D%20%2F%20CORTE%20LÁSER-orange?style=for-the-badge)
![Language](https://img.shields.io/badge/LANGUAGE-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)

---

## 👥 Integrantes del Equipo

* **Amaro Guajardo**
* **Fernanda Ferrada**
* **Joaquín Fritz**
* **Ximena Flores**

**Institución:** Universidad de Chile (FCFM)  
**Asignatura:** ME4250 Mecatrónica 2026-2 (Laboratorio LEMUR - DIMEC)

---

## 🖼️ Registro Visual del Prototipo

<p align="center">
  <img src="Audiovisual/prototipo.jpg" alt="Vista general de CasitaUP" width="450">
  <br>
  <em>Figura 1: Vista general de CasitaUP, robot auto-balancín con chasis de MDF cortado con láser inspirado en la película "Up".</em>
</p>

*(Nota: Sube una foto de tu robot a la carpeta `Audiovisual` con el nombre `prototipo.jpg` para que se vea aquí automáticamente).*

---

## 📑 Índice

1. [Descripción del Proyecto](#-descripción-del-proyecto)
2. [Estructura del Repositorio](#-estructura-del-repositorio)
3. [Referencias y Citas](#-referencias-y-citas)

---

## 📖 Descripción del Proyecto

**CasitaUP** es un prototipo mecatrónico basado en la dinámica de un **péndulo invertido sobre dos ruedas**, cuya estructura exterior rinde homenaje a la icónica casa de la película *"Up"*. El desafío principal consiste en contrarrestar la inestabilidad natural del sistema mediante una arquitectura de control automático que mantenga el chasis erguido de forma autónoma.

Para resolver el balanceo en tiempo real, el robot integra una unidad inercial **MPU-6050** que obtiene mediciones de aceleración y velocidad angular. Esta señal alimenta a un controlador **PID** programado en **Arduino UNO** (ajustado experimentalmente bajo el criterio de Ziegler-Nichols con $K_p = 28,8$, $K_i = 288$ y $K_d = 0,72$), encargado de modular el sentido y la velocidad de dos motores DC mediante un driver **L298N**. Todo el hardware se distribuye en dos pisos dentro de un chasis de MDF cortado con láser —optimizando el centro de gravedad con las baterías en la base— e incorpora protecciones por software que topan el ciclo de trabajo PWM en `150` y apagan la tracción si la inclinación supera los `45°`
---

## 📁 Estructura del Repositorio

Este repositorio contiene toda la documentación y archivos del proyecto, organizados de acuerdo con los requerimientos del curso:

| Directorio | Descripción |
| :--- | :--- |
| 📐 [CAD](./CAD) | **Modelos y Planos:** Modelos 3D utilizados para el diseño mecánico y distribución de componentes en dos niveles, junto con los planos 2D/vectores utilizados para el corte láser en MDF. |
| 💻 [Código](./Código) | **Firmware y Lógica:** Código del proyecto (`.ino`) con la implementación del filtro complementario, controlador PID y rutinas de protección por ángulo límite. |
| 🔌 [Diagramas](./Diagramas) | **Esquemas y Control:** Diagrama esquemático electrónico de las conexiones físicas y parámetros de sintonización Ziegler-Nichols del sistema de control implementado. |
| 🎥 [Audiovisual](./Audiovisual) | **Evidencia Experimental:** Registros multimedia (videos, fotografías del prototipo final y póster del proyecto) que documentan los avances y resultados experimentales. |

---

## 📚 Referencia

1. **Ziegler, J. G., & Nichols, N. B.** (1942). *Optimum settings for automatic controllers*. Transactions of the ASME, 64, 759-768.
