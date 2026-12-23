#include "JoystickServo.h"
#include "OledMenu.h"
#include "ButtonController.h"


JoystickServo controller(A0, 9);



void setup() {
  Serial.begin(115200);
  controller.begin();
  
}

void loop() {
  controller.update();

}


