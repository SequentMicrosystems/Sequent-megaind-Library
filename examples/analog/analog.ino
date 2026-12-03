/*
  Analog inputs and outputs example for Sequent Microsystems Industrial Automation HAT
    -->https://github.com/SequentMicrosystems/Sequent-megaind-Library
    Requirements: Any arduino card with I2C, Industrial Automation HAT from Sequent Microsystems

    Method 1:
      Connect I2C bus and GND from Arduino card to the Industrial Automation HAT, pin map below.
      The HAT is powered from its own power input and supplies +5V on pins 2 and 4:
      do not connect another 5V supply to them.
     SIGNAL  CONNECTOR    SIGNAL
      ---------------------------
           -- 1|O O| 2--  +5V
   I2C SDA -- 3|O O| 4--  +5V
   I2C SCL -- 5|O O| 6--  GND
           -- 7|O O| 8--
       GND -- 9|O O|10--
           --11|O O|12--
           --13|O O|14--  GND
           --15|O O|16--
           --17|O O|18--
           --19|O O|20--  GND
           --21|O O|22--
           --23|O O|24--
       GND --25|O O|26--
           --27|O O|28--
           --29|O O|30--  GND
           --31|O O|32--
           --33|O O|34--  GND
           --35|O O|36--
           --37|O O|38--
       GND --39|O O|40--

    Method 2:
    Use Sequent Microsystems Uno, Nano, Teensy, Feather, ESP32 Raspberry Pi Replacement Kit with your preferred arduino processor
    -->https://sequentmicrosystems.com/products/raspberry-pi-replacement-card

    Method 3:
     Use the Sequent Microsystems ESP32-Pi Raspberry Pi replacement connected directly to the Industrial Automation card.
     Set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1
     -->https://sequentmicrosystems.com/products/esp32-pi-low-cost-replacement-for-raspberry-pi

  This example ramps 0-10V output 1 and 4-20mA output 1, then prints all analog inputs.
  Connect 0-10V output 1 to 0-10V input 1 to see the value read back.
*/
#include <SM_MEGAIND.h>

SM_MEGAIND card(0); // stack level 0 (all DIP switches off)

float volts = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (card.begin()) {
    uint8_t major = 0, minor = 0;
    Serial.print("Industrial Automation card detected");
    if (card.readFirmwareVersion(&major, &minor)) {
      Serial.print(", firmware ");
      Serial.print(major);
      Serial.print(".");
      Serial.print(minor);
    }
    Serial.println();
  } else {
    Serial.println("Industrial Automation card NOT detected!");
  }
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  // outputs: 0..10V and 4..20mA following the same ramp
  card.write0_10VOut(1, volts);
  card.write4_20mAOut(1, 4 + volts * 1.6);
  volts += 1;
  if (volts > 10) {
    volts = 0;
  }
  delay(100); // let the outputs settle

  for (uint8_t ch = 1; ch <= SM_MEGAIND_U_IN_CH_NO; ch++) {
    Serial.print("0-10V in ");
    Serial.print(ch);
    Serial.print(": ");
    Serial.print(card.read0_10VIn(ch), 3);
    Serial.print(" V   4-20mA in ");
    Serial.print(ch);
    Serial.print(": ");
    Serial.print(card.read4_20mAIn(ch), 3);
    Serial.println(" mA");
  }
  // +/-10V reading is valid only with the channel jumper set for +/-10V;
  // reading it switches the channel to the +/-10V range
  Serial.print("+/-10V in 4: ");
  Serial.print(card.readPm10VIn(4), 3);
  Serial.println(" V");
  Serial.print("0-10V out 1 set to ");
  Serial.print(card.read0_10VOut(1), 3);
  Serial.print(" V, 4-20mA out 1 set to ");
  Serial.print(card.read4_20mAOut(1), 3);
  Serial.println(" mA");
  Serial.println();
  delay(2000);
}
