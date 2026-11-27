# Flight-controller
A custom flight controller made in Kicad, controlled by the STM32

## Features
- A STM32 microcontroller
- LED JST connector and controller
- USB-C connector
- Inbuilt ESC
- Controls up to 4 brushless motors
- Onboard IMU accelerometer and gyroscope

<img width="1173" height="819" alt="Screenshot 2026-11-27 232740" src="https://github.com/user-attachments/assets/32ea4be5-30d1-42a9-aaec-bc0124135ff2" />


## PCB
The PCB was made in Kicad! It is a 4 layer board, with the back layer exclusive to the GND plane, and the middle-bottom layer mostly to the 3V3 power net.

Note: this does use via-in-pad, meaning the cost of manufacturing is far higher, an exchange that needs to be made to keep the small size of the pcb

The PCB is 45mmx59mm, slightly larger than the average tiny whoop AIO.

## Fabrication

JLCPCB is the cheapest option for this, and you will likley need assembly for the small 0402 SMD capacitors and resistors.

<img width="1802" height="951" alt="image" src="https://github.com/user-attachments/assets/edaf7fa6-2800-4826-b05e-bcc8ed06d911" />

## BOM

check the BOM.csv in the fabrication folder!


<img width="1129" height="813" alt="Screenshot 2026-11-27 232709" src="https://github.com/user-attachments/assets/21666f0d-0337-4a11-a6b9-8ce695754b3a" />
<img width="1123" height="829" alt="Screenshot 2026-11-27 232641" src="https://github.com/user-attachments/assets/593ac099-602f-4f97-b935-9dbbb4e9e65c" />
<img width="1120" height="850" alt="Screenshot 2026-11-27 232613" src="https://github.com/user-attachments/assets/140a535b-54d4-4fdf-a032-4d267fd2e67b" />

