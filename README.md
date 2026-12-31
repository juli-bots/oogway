<img src="imagenes/banner.svg" width="100%" alt="OOGWAY - seguidor de línea · ATmega328P · 68 g">

<p align="center">
  <img src="https://img.shields.io/badge/ATmega328P-00979D?style=flat-square&logo=arduino&logoColor=white" alt="ATmega328P">
  <img src="https://img.shields.io/badge/EasyEDA_Pro-1765F5?style=flat-square" alt="EasyEDA Pro">
  <img src="https://img.shields.io/badge/2_capas-128x40_mm-004d26?style=flat-square" alt="2 capas, 128x40 mm">
  <img src="https://img.shields.io/badge/peso-68_g-007a33?style=flat-square" alt="68 g">
  <img src="https://img.shields.io/badge/estado-probado-00b34a?style=flat-square" alt="Probado">
</p>

<p align="center">
  <img src="imagenes/robot.jpg" width="430" alt="Robot OOGWAY">
  &nbsp;
  <img src="imagenes/oogway-pista.gif" width="230" alt="OOGWAY en la pista de pruebas">
</p>

<p align="center"><a href="https://vt.tiktok.com/YSJ2MW255F/">Ver el video completo en TikTok</a></p>

OOGWAY es mi seguidor de línea sin turbina, del POLARIS TEAM. El nombre viene del maestro tortuga de Kung Fu Panda. Este repositorio es la **placa base**, que hace de chasis: los motores N20 van en los extremos de la PCB con soportes impresos en 3D, y de ahí salen dos varillas de carbono de 15 cm y 2 mm de diámetro hasta la regleta de sensores. La regleta de 16 sensores es otro proyecto y tiene su propio repositorio: [regleta-16-sensores](https://github.com/juli-bots/regleta-16-sensores).

| | |
|---|---|
| Microcontrolador | ATmega328P-AU a 16 MHz |
| Motores | 2× Pololu N20, relación 10:1 (~3000 rpm) |
| Controlador de motores | 2× Infineon IFX9201SG |
| Batería | Tattu LiPo 2S 300 mAh 75C |
| Sensores | Regleta de 16 sensores multiplexada, conectada por FFC |
| Chasis | La misma PCB, soportes impresos en 3D para los N20 y 2 varillas de carbono de 15 cm × 2 mm |
| Peso | 68 g sin batería |
| Placa | 128.4 × 40 mm, 2 capas |
| Programación | Por UART con un conversor USB-serial |

<img src="imagenes/titulo-componentes.svg" width="100%" alt="Componentes">

| Bloque | Componente |
|---|---|
| Microcontrolador | ATmega328P-AU con resonador cerámico de 16 MHz |
| Motores | 2× IFX9201SG, puente H de 6 A, uno por motor (DIR + PWM) |
| Regleta | Conector FPC de 8 pines a 0.5 mm: S0–S3 del multiplexor, señal analógica, LEDs, 5 V y GND |
| Interfaz | Pulsador de usuario, pulsador de reset y LEDs en D13, TX, RX y 5 V |
| Arranque | Header de 4 pines para el módulo de inicio (START en D8) |
| Programación | Header ISP 2×3 y header UART de 5 pines para un conversor USB-serial |
| Regulador | AMS1117-5V |

Resistencias en 0603, capacitores cerámicos en 0603 y 0805, y electrolíticos CapXon pasantes para el banco de la batería.

<img src="imagenes/titulo-alimentacion.svg" width="100%" alt="Alimentación">

La batería es una LiPo 2S (7.4 V nominales, 8.4 V cargada) y entra por el conector VIN1. De ahí va directo a los dos IFX9201, que mueven los motores con el voltaje de la batería. Un AMS1117-5V saca el riel de 5 V para el microcontrolador, la regleta y la lógica de los drivers. El riel tiene su LED indicador y capacitores de 220 µF y 100 nF junto a los drivers.

| Riel | Sale de | Alimenta a |
|---|---|---|
| VIN (batería) | VIN1 | IFX9201 ×2 |
| 5 V | AMS1117-5V | ATmega328P, regleta de sensores y VSO de los drivers |

<img src="imagenes/titulo-pines.svg" width="100%" alt="Mapa de pines">

<details>
<summary>Ver asignación de pines del ATmega328P</summary>
<br>

| Función | Pines |
|---|---|
| Motor A (IFX9201) | DIR D3 · PWM D5 |
| Motor B (IFX9201) | DIR D4 · PWM D6 |
| Selectores del multiplexor | S0 A0 · S1 A1 · S2 A2 · S3 A3 |
| Señal de la regleta | A4 (ADC) |
| LEDs de la regleta | D9 |
| Módulo de arranque | START D8 · D12 |
| Pulsador de usuario | D11 |
| LEDs | D13 |
| UART | TX D1 · RX D0 |
| ISP | MOSI D11 · MISO D12 · SCK D13 · RESET |

Los nombres de pin son los de Arduino, que es como está escrito el firmware. La serigrafía de la placa también los indica junto a cada driver y conector.

</details>

<img src="imagenes/titulo-firmware.svg" width="100%" alt="Firmware">

El código está en [`firmware/OOGWAY_1.0`](firmware/OOGWAY_1.0/OOGWAY_1.0.ino) y se carga desde el IDE de Arduino como si fuera un Arduino Nano (ATmega328P a 16 MHz), con un conversor USB-serial conectado al header UART (RESET, TX, RX, 5V, GND). El monitor serie a 115200 baudios muestra la lectura de los 16 sensores, la posición de la línea y el PWM de cada motor, y sirve para calibrar el umbral.

1. El robot espera hasta que el módulo de arranque pone START en alto.
2. Recorre los 16 canales del multiplexor y lee cada sensor por A4. Los que detectan la línea suman su posición, de -8 a 8.
3. Con el promedio sale el error y un control PD calcula la corrección.
4. La velocidad baja sola en las curvas: entre más lejos del centro está la línea, más frena.
5. Si pierde la línea, gira hacia el último lado donde la vio.

| Parámetro | Valor | Qué hace |
|---|---|---|
| `kp` | 8.5 | Qué tan rápido corrige el error |
| `kd` | 4.8 | Freno dinámico ante cambios bruscos |
| `kv` | 0.5 | Cuánto frena en las curvas (0 a 1) |
| `velocidad_motores` | 90 | Velocidad crucero (0 a 255) |
| `prom` | 450 | Umbral para decidir si un sensor ve la línea |

En el código quedan anotadas otras combinaciones que funcionaron estables. [`Prueba_Registros`](firmware/Prueba_Registros/Prueba_Registros.ino) es una prueba a nivel de registros que lee el pulsador y prende el LED de D13.

<img src="imagenes/titulo-galeria.svg" width="100%" alt="Galería">

| En la báscula | Encendido |
|:---:|:---:|
| ![OOGWAY en la báscula, 68 g](imagenes/robot-bascula.jpg) | ![OOGWAY encendido](imagenes/robot-encendido.jpg) |

<p align="center">
  <img src="imagenes/base-en-mano.jpg" width="220" alt="Placa base de OOGWAY">
</p>

<details>
<summary>Ruteo de la placa</summary>
<br>

![Ruteo de la placa base](imagenes/pcb-ruteo.png)

</details>

<details>
<summary>Esquemático</summary>
<br>

![Esquemático](imagenes/esquematico.png)

En PDF: [`hardware/esquematico/SCH_OOGWAY.pdf`](hardware/esquematico/SCH_OOGWAY.pdf)

</details>

<img src="imagenes/titulo-archivos.svg" width="100%" alt="Archivos y fabricación">

```
oogway/
├── hardware/
│   ├── OOGWAY_ROBOT.eprj        proyecto de EasyEDA Pro
│   ├── esquematico/
│   │   └── SCH_OOGWAY.pdf
│   └── fabricacion/
│       ├── Gerber_OOGWAY.zip
│       ├── BOM_OOGWAY.xlsx
│       └── BOM_OOGWAY.csv
├── firmware/
│   ├── OOGWAY_1.0/              código del seguidor
│   └── Prueba_Registros/
├── modelos-3d/
│   ├── Bracket_Oogway.stl       soporte del motor N20 (se imprimen 2)
│   └── PCB_simulation.stl       modelo 3D de la placa
└── imagenes/
```

Para fabricarla basta con subir `Gerber_OOGWAY.zip` a JLCPCB; detecta el tamaño y las capas automáticamente. La BOM tiene número de parte y código LCSC de cada componente. La columna *Nota* marca lo que se corrigió respecto al proyecto y lo que conviene revisar en LCSC antes de pedir. El diseño se abre y se edita con `OOGWAY_ROBOT.eprj` en EasyEDA Pro.

<img src="imagenes/titulo-notas.svg" width="100%" alt="Notas del diseño">

- En el firmware el LED está definido en D2, pero en la placa los LEDs de usuario están en D13. Para usarlos hay que cambiar `PIN_LED` a 13.
- El `Serial.print` dentro del lazo de control sirve para calibrar, pero agrega retardo en cada ciclo. Para competir conviene comentarlo.
- Con la 2S casi descargada (~6.4 V) el AMS1117 queda cerca de su caída mínima. A esa carga el riel de 5 V puede bajar y cambiar las lecturas de la regleta.

---

<p align="center">
  <sub>Julian Prado · POLARIS TEAM</sub>
</p>
