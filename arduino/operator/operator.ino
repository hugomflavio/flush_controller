#include <Wire.h>                            

const int relay_pins[4] = {1, 2, 3, 4};
bool flushing[4] = {true, true, true, true};
String readArray[4] {"1","1","1","1"};
String replyArray[4] {"1","1","1","1"};
String replyString;
bool update = false;

void setup() 
{
  Wire.begin(1);
  Serial.begin(9600);
  delay(200);
  Serial.print("Default state: ");
  for (int i = 0; i < 4; i++) {
    Serial.print(readArray[i]);
  }
  Serial.println();

  Serial.println("Operator is ready to receive input");

  Wire.onReceive(update_relays);
  Wire.onRequest(update_controller);
}
void loop()
{
delay(100);
}

void update_relays()
{
  if (Wire.available()) {
    for (int i = 0; i < 4; i++) {
      delay(2);
      readArray[i] = "";
      char c = Wire.read();
      readArray[i] += c;
    }
    update = true;
  }

  if (update) {
    Serial.print("Received ");
    for (int i = 0; i < 4; i++) {
      readArray[i] = "";
    }

    for (int i = 0; i < 4; i++) {
      // print received value
      Serial.print(readArray[i]);
      // act accordingly
      if (readArray[i] == 1) {
        if (flushing[i]) {
          replyArray[i] = "0"; // error code, flush already on.
        } else {
          replyArray[i] = "1"; // good code, turn flush on.
          flushing[i] = true;
          digitalWrite(relay_pins[i], HIGH);
        }
      }
      if (readArray[i] == 0) {
        if (flushing[i]) {
          replyArray[i] = "1"; // good code, turn flush off.
          flushing[i] = false;
          digitalWrite(relay_pins[i], LOW);
        } else {
          replyArray[i] = "0"; // error code, flush already off.
        }
      }
      // reset received value
      readArray[i] = "";
    }
    // finish serial printing
    Serial.println();
    update = false;
  }
}

void update_controller()
{
  Serial.print("Replying ");
  for (int i = 0; i < 4; i++) {
    replyString =+ replyArray[i].c_str();
  }
  Serial.println(replyString);
  Wire.write(replyString.c_str());
  replyString = "";
} 
