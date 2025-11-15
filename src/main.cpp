#include "CompassSensor.h"
#include "OledDisplay.h"

CompassSensor compass(8, 9);     // SDA/SCL for QMC
OledDisplay display(5, 6);       // SDA/SCL for OLED

void setup() {
    Serial.begin(115200);
    compass.begin();
    display.begin();
}

void loop() {
    if (compass.read()) {
        display.showHeading(
            compass.getHeadingDeg(),
            compass.getHeadingRad(),
            compass.getCardinalDirection()
        );

        Serial.printf("Heading: %.1f deg  (%.2f rad)  Dir: %s\n",
            compass.getHeadingDeg(),
            compass.getHeadingRad(),
            compass.getCardinalDirection());
    }
    delay(250);
}
