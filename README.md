# Sequent-megaind-Library
Arduino library for Sequent Microsystems [Industrial Automation 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/industrial-automation-for-raspberry-pi)

The register map and behaviour are ported from the card's Raspberry Pi driver, [megaind-rpi](https://github.com/SequentMicrosystems/megaind-rpi).

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_MEGAIND* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-megaind-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-megaind-Library), rename the uncompressed folder to "SM_MEGAIND"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_MEGAIND inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_MEGAIND > and choose your example to run.

## Usage
There are three ways to control the Industrial Automation HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL and GND, as shown in the following table.
The HAT is powered from its own power input and supplies +5V on pins 2 and 4 (this is the power its watchdog switches off): do not connect another 5V supply to them.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Industrial Automation HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Industrial Automation HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **analog**: drive the 0-10V and 4-20mA outputs, read the 0-10V, +/-10V and 4-20mA inputs.
- **digital**: read the opto inputs, their counters and frequency, drive the open-drain outputs (on/off and PWM) and the LEDs.
- **onewire_rtc**: scan the 1-Wire bus, print the ROM code and temperature of every sensor, read the real time clock.
- **watchdog**: set and reload the card watchdog, read diagnostics and the RS485 settings.

## Functions prototypes
Channel numbers start at 1, as printed on the card. Bitmaps use bit 0 for channel 1.
Analog reads return `SM_MEGAIND_ANALOG_ERROR` (-1000.0) on error.

```C++
SM_MEGAIND(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// Opto-isolated inputs [1..4]
bool readOpto(uint8_t channel);
int readOpto();                    // bitmap, -1 on error
long readOptoCount(uint8_t channel);           // transitions count [0..65535], -1 on error
bool resetOptoCount(uint8_t channel);
bool writeOptoEdge(uint8_t channel, uint8_t edge); // SM_MEGAIND_EDGE_NONE / _RISING / _FALLING / _BOTH
int readOptoEdge(uint8_t channel);             // 0..3, -1 on error
long readOptoFrequency(uint8_t channel);       // Hz, -1 on error

// Open-drain outputs [1..4]
bool writeOD(uint8_t channel, bool val);
bool readOD(uint8_t channel);
int readOD();                      // bitmap, -1 on error
bool writeODPwm(uint8_t channel, float duty);  // percent [0..100]
float readODPwm(uint8_t channel);
bool writeODFrequency(uint8_t channel, uint16_t freq); // channels 1..3, Hz [10..64000]
long readODFrequency(uint8_t channel);         // Hz (channel 4 is fixed at 6400), -1 on error

// LEDs [1..4]
bool writeLed(uint8_t led, bool val);
bool writeLed(uint8_t val);        // bitmap [0..15]
bool readLed(uint8_t led);
int readLed();                     // bitmap, -1 on error

// Analog outputs [1..4]
bool write0_10VOut(uint8_t channel, float volt); // volts [-10..10]
float read0_10VOut(uint8_t channel);
bool write4_20mAOut(uint8_t channel, float mA);  // milliamps [0..20]
float read4_20mAOut(uint8_t channel);

// Analog inputs [1..4]
float read0_10VIn(uint8_t channel);  // volts, switches the channel to the 0-10V range
float readPm10VIn(uint8_t channel);  // volts, switches the channel to the +/-10V range (needs the jumper set)
float read4_20mAIn(uint8_t channel); // milliamps
bool writeVInRange(uint8_t channel, uint8_t range); // SM_MEGAIND_IN_RANGE_0_10V or SM_MEGAIND_IN_RANGE_PM_10V
int readVInRange(uint8_t channel);

// Calibration (2 points per channel; a wrong value miscalibrates the card)
bool calib0_10VIn(uint8_t channel, float volt);   // [0..10] V, points at least 5V apart
bool calib4_20mAIn(uint8_t channel, float mA);    // [4..20] mA, points at least 10mA apart
bool calib0_10VOut(uint8_t channel, float volt);  // [-10..10] V, points at least 5V apart
bool calib4_20mAOut(uint8_t channel, float mA);   // [4..20] mA, points at least 10mA apart
bool calibReset0_10VIn(uint8_t channel);          // back to factory calibration
bool calibReset4_20mAIn(uint8_t channel);
bool calibReset0_10VOut(uint8_t channel);
bool calibReset4_20mAOut(uint8_t channel);
int readCalibrationStatus();       // SM_MEGAIND_CAL_IN_PROGRESS / _DONE / _ERROR, -1 on error

// 1-Wire bus temperature sensors [1..16]
bool owbScan();                    // start a bus scan
int owbGetSensorCount();           // -1 on error
float owbGetTemperature(uint8_t sensor);              // degrees Celsius, -273 on error
bool owbGetRomCode(uint8_t sensor, uint8_t *romCode); // 8 bytes, romCode[0] = LSB

// Real time clock
bool writeRTC(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);
bool readRTC(uint16_t *year, uint8_t *month, uint8_t *day, uint8_t *hour, uint8_t *minute, uint8_t *second);

// Board info and diagnostics
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);
int readCpuTemperature();          // degrees Celsius
float readPowerVoltage();          // volts, power supply input
float readHostVoltage();           // volts, 5V supplied on the 40 pin connector
float readBatteryVoltage();        // volts, RTC backup battery
bool saveSettings();               // save the settings in flash (firmware 4.14 and up)

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);  // max 4147200 (48 days)
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled, 1 = Modbus RTU; parity 0 = none, 1 = even, 2 = odd
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
bool writeRS485DirCtrl(bool enable); // RS485 direction controlled by the host GPIO17 (pin 11)
int readRS485DirCtrl();              // 1 / 0, -1 on error
```
