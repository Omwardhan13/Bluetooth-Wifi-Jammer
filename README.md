# Bluetooth and Wi-Fi Network Jammer (2.4 GHz Band)

This project presents the design and implementation of a Bluetooth and Wi-Fi Network Jammer operating in the 2.4 GHz ISM frequency band. It utilizes an ESP32 development board and an nRF24L01+ PA+LNA transceiver module to generate radio-frequency interference, disrupting normal wireless communication.


> ⚠️ **DISCLAIMER**
> 
> The intentional disruption or jamming of authorized radio communications, including Wi-Fi and Bluetooth, is strictly prohibited by telecommunications laws in most jurisdictions. 
>
> This project and its documentation are intended **solely for theoretical, educational and academic research**. Operating any device to intentionally block, jam, or interfere with wireless signals is illegal and can lead to severe criminal penalties, fines, and equipment confiscation. Do not deploy this system outside of a legally authorized and controlled testing environment.
>
> This project was developed as an educational study of RF interference and wireless network behavior for a college project. Please ensure you comply with all local laws and regulations regarding signal jamming and RF interference before operating such devices.

## Working
* Disables the ESP32's native Wi-Fi and Bluetooth controllers to dedicate system resources to the external module.
* Channel Hopping Mechanism: Continuously changes the operating RF channel within the 2.4 GHz spectrum (incrementing and decrementing) for continuous disruption across multiple channels.
* Range of ability to jam Bluetooth speakers vary from 3-5 meters (Depends on nearby wireless activity, hardware quality, and power supply stability).
* Wi-Fi Disruption: Capable of disrupting 2.4 GHz Wi-Fi signals and temporarily stopping/degrading Wi-Fi connections .

## Hardware Used

| Component | Quantity | Purpose |
| :--- | :--- | :--- |
| **ESP32 Development Board** | 1 | Main controller for processing and control. |
| **nRF24L01+ Transceiver Module** | 1 | 2.4 GHz RF communication module. |
| **100 µF Capacitor** | 1 | Power supply stabilization for RF modules. |
| **Breadboard / PCB** | 1 (Optional) | Circuit assembly. |
| **Jumper Wires** | As required | Electrical connections. |
| **Micro USB Cable** | 1 | Power supply and programming. |

## Pin Connections (ESP32 to nRF24L01+)

Communication is established using the VSPI protocol.

| ESP32 Pin | nRF24L01+ Pin | Function |
| :--- | :--- | :--- |
| **3.3 V** | VCC | Power Supply. |
| **GND** | GND | Ground. |
| **GPIO 18** | SCK | SPI Clock. |
| **GPIO 19** | MISO | Master In Slave Out. |
| **GPIO 23** | MOSI | Master Out Slave In. |
| **GPIO 21** | CSN (CS) | Chip Select. |
| **GPIO 22** | CE | Chip Enable. |

**Note:** A 100 µF electrolytic capacitor is connected across the power supply pins (VCC and GND) of the nRF24L01+ module to minimize voltage fluctuations to the nRF module.

## Connection Diagram

![Connection Diagram](/connection_diagram.png)

## Software Requirements
* **Arduino IDE:** Used for program development and firmware upload.
* **ESP32 Board Package:** Provides ESP32 support in the Arduino IDE.
* **RF24 Library:** Controls the nRF24L01+ transceiver.

## Program Flow

The firmware follows the execution sequence shown below.

```text
Start when Powered
  │
  ▼
Disable Onboard Wireless Interfaces
  │
  ▼
Initialize VSPI Bus
  │
  ▼
Initialize nRF24L01+ Module
  │
  ▼
Configure Radio Parameters
  │
  ▼
Execute Main Channel Hopping Loop