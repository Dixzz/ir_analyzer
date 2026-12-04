/*
 * NEC IR Receiver & Logger for Arduino (IRremote v4+)
 * Use this to capture additional TV remote buttons and verify NEC frames.
 */

#include <Arduino.h>
#include <IRremote.hpp>

constexpr uint8_t IR_RECEIVE_PIN = 2;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
        ;
    }

    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
    Serial.println(F("NEC IR Receiver ready. Press buttons on your remote..."));
}

void loop() {
    if (IrReceiver.decode()) {
        if (IrReceiver.decodedIRData.protocol == NEC) {
            Serial.print(F("Protocol: NEC | Addr: 0x"));
            Serial.print(IrReceiver.decodedIRData.address, HEX);
            Serial.print(F(" | Cmd: 0x"));
            Serial.print(IrReceiver.decodedIRData.command, HEX);
            Serial.print(F(" | Raw: 0x"));
            Serial.print(IrReceiver.decodedIRData.decodedRawData, HEX);
            if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) {
                Serial.print(F(" [REPEAT]"));
            }
            Serial.println();
        } else {
            IrReceiver.printIRResultShort(&Serial);
        }

        IrReceiver.resume();
    }
}
