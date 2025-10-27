#include <Wire.h>

#define SI7021_ADDR 0x40
#define TEMP_MEASURE_NOHOLD 0xE3


void setup() {
    Serial1.begin(115200);
    delay(1000);
    
    Serial1.println("=================================");
    Serial1.println("ICARUS-OBC: I2C Temp Sensor Init");
    Serial1.println("Board: Arduino Nano 33 BLE");
    Serial1.println("Sensor: SI7021 @ 0x40");
    Serial1.println("=================================");
    
    Wire.begin();
    Wire.setClock(100000);
    Serial1.println("I2C initialized at 100kHz");
    Serial1.println();
}

void loop() {
    Wire.beginTransmission(SI7021_ADDR);
    Wire.write(TEMP_MEASURE_NOHOLD);
    Wire.endTransmission();
    
    delay(100);
    
    Wire.requestFrom(SI7021_ADDR, 2);
    
    if (Wire.available() >= 2) {
        uint16_t raw = (Wire.read() << 8) | Wire.read();
        float temp = ((175.72 * raw) / 65536.0) - 46.85;
        
        Serial1.print("Temperature: ");
        Serial1.print(temp, 2);
        Serial1.println(" C");
    } else {
        Serial1.println("ERROR: Sensor not responding!");
    }
    
    delay(2000);
}

