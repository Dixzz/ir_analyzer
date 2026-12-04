/*
 * NEC IR Transmitter for Arduino (IRremote v4+)
 * Transmits the captured NEC frame: Address 0x00, InvAddress 0xF0, Command 0x07, InvCommand 0xF8
 */

#include <Arduino.h>
#include <IRremote.hpp>

constexpr uint8_t IR_SEND_PIN = 3;

// Captured values from logic analyzer
constexpr uint8_t TARGET_ADDRESS = 0x00;
constexpr uint8_t TARGET_COMMAND = 0x07;

// In standard NEC, inverse command is ~command (0x07 -> 0xF8).
// Your capture also shows Address# = 0xF0 alongside Address = 0x00.
constexpr uint8_t CAPTURED_INV_ADDRESS = 0xF0;

void sendCapturedNecFrame(uint8_t address, uint8_t invAddress, uint8_t command, int_fast8_t repeats = 0) {
    // Build 32-bit NEC word (LSB first): [address | invAddress | command | invCommand]
    uint8_t invCommand = static_cast<uint8_t>(~command);
    uint32_t rawData = static_cast<uint32_t>(address)
                     | (static_cast<uint32_t>(invAddress) << 8)
                     | (static_cast<uint32_t>(command) << 16)
                     | (static_cast<uint32_t>(invCommand) << 24);

    IrSender.sendNECRaw(rawData, repeats);
}

void setup() {
    Serial.begin(115200);
    while (!Serial) {
        ; // Wait for serial port on native USB boards
    }

    IrSender.begin(IR_SEND_PIN);
    Serial.println(F("NEC IR Sender ready. Sending command every 3 seconds..."));
}

void loop() {
    Serial.print(F("Sending NEC -> Addr: 0x"));
    Serial.print(TARGET_ADDRESS, HEX);
    Serial.print(F(" (Inv: 0x"));
    Serial.print(CAPTURED_INV_ADDRESS, HEX);
    Serial.print(F("), Cmd: 0x"));
    Serial.println(TARGET_COMMAND, HEX);

    sendCapturedNecFrame(TARGET_ADDRESS, CAPTURED_INV_ADDRESS, TARGET_COMMAND, 0);
    delay(3000);
}
