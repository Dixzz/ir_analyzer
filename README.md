# NEC IR Remote Controller (Arduino)

Arduino sketch and decoder notes for the **NEC infrared (IR) protocol** captured from a TV / IR remote control (`Joy-it SBC-IRC01` / `Left` sample capture).

## Captured Signal Frame
![Frame - PulseView](logic_analyzer_ir_remote.png)

## Captured Protocol Details (from Logic Analyzer)

* **Protocol:** NEC (`ir_nec`, 38 kHz carrier, pulse-distance encoding, LSB-first bit transmission)
* **Frame Structure:**
  * **Leader / AGC Pulse:** ~9 ms mark + ~4.5 ms space
  * **Address (`A`):** `0x00`
  * **Inverse Address (`Address#`):** `0xF0` *(note: raw capture shows `0xF0` rather than `~0x00 = 0xFF`, so send the exact captured bytes or raw timings if your target TV expects this exact frame)*
  * **Command (`CMD`):** `0x07`
  * **Inverse Command (`Command#`):** `0xF8` (`~0x07 = 0xF8`)
  * **Repeat Frame:** ~9 ms mark + ~2.25 ms space + ~562.5 µs stop pulse while held

## Repository Structure

```text
folder/
├── README.md
├── .gitignore
├── src/
│   ├── ir_nec_sender/
│   │   └── ir_nec_sender.ino
│   └── ir_nec_receiver/
│       └── ir_nec_receiver.ino
└── docs/
    └── capture-notes.md
```

## Wiring

### IR Transmitter (LED on Pin 3)
* **Arduino Pin 3** -> **220 Ω resistor** -> **IR LED Anode (+)**
* **IR LED Cathode (-)** -> **GND**
* *(For longer range or TV distance, drive a 940 nm IR LED through an NPN transistor like 2N2222 / MOSFET with an appropriate current-limiting resistor and external/5V supply.)*

### IR Receiver Module (on Pin 2)
* **VS1838B / TSOP38238 OUT** -> **Arduino Pin 2**
* **VCC** -> **5V** (or 3.3V per module datasheet)
* **GND** -> **GND**

## Usage

1. Open `src/ir_nec_receiver/ir_nec_receiver.ino` in the Arduino IDE and install **IRremote** (by Armin Joachimsmeyer) via Library Manager.
2. Point your TV remote at the IR receiver and open the **Serial Monitor** (115200 baud) to inspect decoded addresses, commands, and raw timings for each button.
3. Open `src/ir_nec_sender/ir_nec_sender.ino` to transmit the captured NEC command (`Address = 0x00`, `Address# = 0xF0`, `Command = 0x07`, `Command# = 0xF8`) or map additional buttons from your remote.
