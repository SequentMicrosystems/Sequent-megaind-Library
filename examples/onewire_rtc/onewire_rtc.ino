/*
  1-Wire bus and RTC example for Sequent Microsystems Industrial Automation HAT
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

  Scans the 1-Wire bus, prints the ROM code and temperature of every sensor
  found and the card real time clock.
*/
#include <SM_MEGAIND.h>

SM_MEGAIND card(0);

void printTwoDigits(uint8_t val) {
  if (val < 10) {
    Serial.print('0');
  }
  Serial.print(val);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Industrial Automation card NOT detected!");
    return;
  }
  // Uncomment to set the clock: year, month, day, hour, minute, second
  // card.writeRTC(2026, 1, 15, 12, 30, 0);

  card.owbScan();
  delay(1000); // give the card time to search the bus
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  uint16_t year;
  uint8_t month, day, hour, minute, second;
  if (card.readRTC(&year, &month, &day, &hour, &minute, &second)) {
    Serial.print(year);
    Serial.print('-');
    printTwoDigits(month);
    Serial.print('-');
    printTwoDigits(day);
    Serial.print(' ');
    printTwoDigits(hour);
    Serial.print(':');
    printTwoDigits(minute);
    Serial.print(':');
    printTwoDigits(second);
    Serial.println();
  }

  int count = card.owbGetSensorCount();
  Serial.print("1-Wire sensors: ");
  Serial.println(count);
  for (uint8_t s = 1; s <= count; s++) {
    uint8_t rom[SM_MEGAIND_OWB_ROM_CODE_SIZE_B];
    Serial.print("  #");
    Serial.print(s);
    if (card.owbGetRomCode(s, rom)) {
      Serial.print(" ROM 0x");
      for (int8_t i = SM_MEGAIND_OWB_ROM_CODE_SIZE_B - 1; i >= 0; i--) {
        if (rom[i] < 0x10) {
          Serial.print('0');
        }
        Serial.print(rom[i], HEX);
      }
    }
    Serial.print("  ");
    Serial.print(card.owbGetTemperature(s));
    Serial.println(" C");
  }
  delay(5000);
}
