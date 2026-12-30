# Venturi LFR

A high speed competition line follower and maze solver using a custom 4 layer pcb. It uses an esp32, a curved 16 channel ir wing and a 34mm suction fan duct. Made this as i was very fascinated with lfrs and wanted to make a medium level bot for college level competitions. I will make a v2 real soon with even better components and design.

## What it does
- The mainboard: Acts as the chassis itself with a 34mm hole in the middle for the suction fan duct and bare ics (esp32-s3-wroom-1, dual at8236 motor drivers, cd74hc4067 16ch mux, icm-42688-p imu, and an ao3400a mosfet for switching the ir leds).
- The ir wing: Separate 2 layer pcb with 16 tcrt5000 sensors on the bottom and 8x 120 ohm resistors plus a 2x10 header on top, connected to the mainboard with a flat ribbon cable.
- Driving mechanism: Two pololu 30:1 hpcb 6v micro metal gearmotors with 12 cpr magnetic encoders and 34mm rubber wheels.
- Suction Fan(the main thing): Added for getting atrocious amounts of downforce. Emax eco 1404-6000kv brushless motor and dys 20a esc stowed away inside a 3d printed shroud.
- 3DP parts: 6 printable parts made in onshape which are: the suction shroud, ir wing boom, left and right motor mounts, battery tray, and esc mount.
- Power system: 3s 11.4v 350mah 70c lipo on xt30, 0.96 inch ssd1306 i2c oled, battery voltage divider circuit and 3 buttons (reset, boot and start/stop).

## Pictures

### 3D Renders
![](cad/renders/isometric-front.png)
![](cad/renders/isometric-rear.png)
![](cad/renders/side-view.png)
![](cad/renders/bottom-view.png)

### CAD
Public Onshape link: [Onshape](https://cad.onshape.com/documents/1fdc5a284983d8eb584cbcbe/w/a498cb517054fa9aad60d7d8/e/5e87c361d0549f8b9fa3e399?renderMode=0&uiState=6b34dec1542bd9e0937c3572). Step file is in [cad/venturi-full-assembly.step](cad/venturi-full-assembly.step) and the 6 stl files are in [cad/stl/](cad/stl/).

## Pinout (ESP32-S3-WROOM-1) (Added with the help of ai for cleaner formatting)

| Component | Board Pin | ESP32-S3 Pin | Notes |
| :--- | :--- | :--- | :--- |
| Start / Stop Button | `SW3` | `GPIO 42` | Active low (`SW1` = EN, `SW2` = GPIO0) |
| IR Mux Select (`CD74HC4067`) | `S0 / S1 / S2 / S3` | `GPIO 4 / 5 / 6 / 7` | 4 bit channel select |
| IR Mux Signal (`CD74HC4067`) | `SIG` | `GPIO 1` | `ADC1_CH0` analog read |
| IR LED MOSFET (`Q1`) | `IR_LED_EN` | `GPIO 15` | `AO3400A` low side switch |
| Left Motor (`U5` AT8236) | `IN1 / IN2` | `GPIO 16 / 17` | PWM speed and direction |
| Right Motor (`U8` AT8236) | `IN1 / IN2` | `GPIO 18 / 8` | PWM speed and direction |
| Left Encoder | `A / B` | `GPIO 38 / 39` | 12 CPR quadrature |
| Right Encoder | `A / B` | `GPIO 40 / 41` | 12 CPR quadrature |
| Suction ESC (`DYS 20A`) | `ESC_PWM` | `GPIO 9` | 50 Hz PWM (`1000-2000 us`) |
| IMU (`ICM-42688-P`) | `CS / MOSI / SCK / MISO / INT1` | `GPIO 10 / 11 / 12 / 13 / 14` | SPI 6 axis imu |
| 0.96 inch I2C OLED (`SSD1306`) | `SDA / SCL` | `GPIO 21 / 47` | I2C display |
| Battery Voltage Sense | `VBAT_SENSE` | `GPIO 2` | Voltage divider |

## Firmware

The Arduino code is in [firmware/firmware_venturi/firmware_venturi.ino](firmware/firmware_venturi/firmware_venturi.ino). Its quite basic and i will change it when i make the bot.
