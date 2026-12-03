/*
  Watchdog, diagnostics and RS485 settings example for Sequent Microsystems Industrial Automation HAT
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

  The card has a watchdog timer. If it is not reloaded within the period, the card
  cuts the power it supplies to the host for the "off period", then restores it.
  This example sets the watchdog period, reloads it regularly and prints the
  card diagnostics and RS485 settings.
*/
#include <SM_MEGAIND.h>

SM_MEGAIND card(0);

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Industrial Automation card NOT detected!");
    return;
  }
  Serial.print("CPU temperature: ");
  Serial.print(card.readCpuTemperature());
  Serial.print(" C, power supply: ");
  Serial.print(card.readPowerVoltage());
  Serial.print(" V, 5V rail: ");
  Serial.print(card.readHostVoltage());
  Serial.print(" V, RTC battery: ");
  Serial.print(card.readBatteryVoltage());
  Serial.println(" V");

  uint8_t mode, stopBits, parity, address;
  uint32_t baud;
  if (card.readRS485Config(&mode, &baud, &stopBits, &parity, &address)) {
    Serial.print("RS485 mode ");
    Serial.print(mode);
    Serial.print(", ");
    Serial.print(baud);
    Serial.print(" baud, stop bits ");
    Serial.print(stopBits);
    Serial.print(", parity ");
    Serial.print(parity);
    Serial.print(", Modbus address ");
    Serial.println(address);
  }

  card.wdtSetPeriod(30);   // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, off period: ");
  Serial.print(card.wdtGetOffPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());
}

void loop() {
  if (card.isAlive()) {
    card.wdtReload();
  }
  delay(10000);
}
