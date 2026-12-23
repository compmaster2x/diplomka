#include "JoystickServo.h"
#include "Oled.h"

JoystickServo controller(A0, 9);
OledMenu oledMenu;




void setup() {
    Serial.begin(115200);

    controller.begin();

    if (!oledMenu.begin()) {
        Serial.println("OLED initialization failed!");
    }
}

void loop() {
  controller.update();

}


