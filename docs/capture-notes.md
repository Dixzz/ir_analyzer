# Capture Notes

* **Decoder:** `IR NEC (ir_nec)` in PulseView / sigrok
* **Sample Frame:** `A: 0x00`, `Address#: 0xF0`, `CMD: 0x07`, `Command#: 0xF8` (labeled `Joy-it SBC-IRC01: Left` in the capture view)
* **Repeat behavior:** Followed by periodic NEC repeat pulses (~110 ms frame period) while the button remains pressed.

Tip: If a specific TV ignores `Address = 0x00` / `Address# = 0xF0`, capture the exact button sequence directly from that TV's remote using `ir_nec_receiver.ino` and log the `address`, `command`, and `rawData` values.
