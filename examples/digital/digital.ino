/*
  Digital I/O example for Sequent Microsystems Industrial Automation HAT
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

  Reads the opto-isolated inputs, their counters and frequency, drives the
  open-drain outputs (on/off and PWM) and the LEDs.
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
  // count the rising edges on opto input 1
  card.writeOptoEdge(1, SM_MEGAIND_EDGE_RISING);
  card.resetOptoCount(1);

  // open-drain output 1: 25% PWM at 1kHz; output 2: fully on
  card.writeODFrequency(1, 1000);
  card.writeODPwm(1, 25);
  card.writeOD(2, true);
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  Serial.print("Opto inputs: ");
  Serial.print(card.readOpto(), BIN);
  Serial.print("  input 1 count: ");
  Serial.print(card.readOptoCount(1));
  Serial.print("  input 1 frequency: ");
  Serial.print(card.readOptoFrequency(1));
  Serial.println(" Hz");

  Serial.print("OD outputs: ");
  Serial.print(card.readOD(), BIN);
  Serial.print("  OD1 PWM: ");
  Serial.print(card.readODPwm(1));
  Serial.print("% at ");
  Serial.print(card.readODFrequency(1));
  Serial.println(" Hz");

  // show the opto input states on the LEDs
  int opto = card.readOpto();
  if (opto >= 0) {
    card.writeLed((uint8_t)(opto & 0x0f));
  }
  delay(1000);
}
