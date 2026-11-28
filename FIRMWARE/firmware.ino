#include <Arduino.h>
#include <SPI.h>

constexpr uint32_t PIN_RADIO_SCK    = PC10;
constexpr uint32_t PIN_RADIO_MISO   = PC11;
constexpr uint32_t PIN_RADIO_MOSI   = PC12;
constexpr uint32_t PIN_RADIO_NSS    = PA15;
constexpr uint32_t PIN_RADIO_BUSY   = PD2;
constexpr uint32_t PIN_RADIO_DIO1   = PA8;
constexpr uint32_t PIN_RADIO_NRESET = PC13;

constexpr uint8_t  CMD_GET_STATUS      = 0xC0;
constexpr uint8_t  CMD_READ_REGISTER   = 0x19;
constexpr uint8_t  CMD_SET_STANDBY     = 0x80;
constexpr uint8_t  CMD_SET_PACKET_TYPE = 0x8A;
constexpr uint8_t  STDBY_RC            = 0x00;
constexpr uint8_t  PACKET_TYPE_LORA    = 0x01;
constexpr uint16_t REG_LR_FIRMWARE_VER = 0x089A;

SPIClass RadioSPI(PIN_RADIO_MOSI, PIN_RADIO_MISO, PIN_RADIO_SCK);
SPISettings RadioSPISettings(4000000, MSBFIRST, SPI_MODE0);

bool waitBusyLow(uint32_t timeoutMs = 100) {
  uint32_t start = millis();
  while (digitalRead(PIN_RADIO_BUSY) == HIGH) {
    if ((millis() - start) >= timeoutMs) {
      return false;
    }
    yield();
  }
  return true;
}

void resetRadio() {
  digitalWrite(PIN_RADIO_NRESET, LOW);
  delay(10);
  digitalWrite(PIN_RADIO_NRESET, HIGH);
  delay(20);
  waitBusyLow(200);
}

uint8_t readRadioStatus() {
  if (!waitBusyLow()) {
    return 0xFF;
  }
  RadioSPI.beginTransaction(RadioSPISettings);
  digitalWrite(PIN_RADIO_NSS, LOW);
  uint8_t status = RadioSPI.transfer(CMD_GET_STATUS);
  RadioSPI.transfer(0x00);
  digitalWrite(PIN_RADIO_NSS, HIGH);
  RadioSPI.endTransaction();
  return status;
}

uint16_t readFirmwareVersion() {
  if (!waitBusyLow()) {
    return 0xFFFF;
  }
  RadioSPI.beginTransaction(RadioSPISettings);
  digitalWrite(PIN_RADIO_NSS, LOW);
  RadioSPI.transfer(CMD_READ_REGISTER);
  RadioSPI.transfer((uint8_t)((REG_LR_FIRMWARE_VER >> 8) & 0xFF));
  RadioSPI.transfer((uint8_t)(REG_LR_FIRMWARE_VER & 0xFF));
  RadioSPI.transfer(0x00);
  uint8_t msb = RadioSPI.transfer(0x00);
  uint8_t lsb = RadioSPI.transfer(0x00);
  digitalWrite(PIN_RADIO_NSS, HIGH);
  RadioSPI.endTransaction();
  return ((uint16_t)msb << 8) | lsb;
}

void setStandbyRC() {
  if (!waitBusyLow()) {
    return;
  }
  RadioSPI.beginTransaction(RadioSPISettings);
  digitalWrite(PIN_RADIO_NSS, LOW);
  RadioSPI.transfer(CMD_SET_STANDBY);
  RadioSPI.transfer(STDBY_RC);
  digitalWrite(PIN_RADIO_NSS, HIGH);
  RadioSPI.endTransaction();
  waitBusyLow();
}

void setLoRaPacketType() {
  if (!waitBusyLow()) {
    return;
  }
  RadioSPI.beginTransaction(RadioSPISettings);
  digitalWrite(PIN_RADIO_NSS, LOW);
  RadioSPI.transfer(CMD_SET_PACKET_TYPE);
  RadioSPI.transfer(PACKET_TYPE_LORA);
  digitalWrite(PIN_RADIO_NSS, HIGH);
  RadioSPI.endTransaction();
  waitBusyLow();
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(PIN_RADIO_NSS, OUTPUT);
  pinMode(PIN_RADIO_NRESET, OUTPUT);
  pinMode(PIN_RADIO_BUSY, INPUT);
  pinMode(PIN_RADIO_DIO1, INPUT);

  digitalWrite(PIN_RADIO_NSS, HIGH);
  digitalWrite(PIN_RADIO_NRESET, HIGH);

  RadioSPI.begin();

  resetRadio();
  setStandbyRC();
  setLoRaPacketType();

  uint8_t status = readRadioStatus();
  uint16_t fwVer = readFirmwareVersion();

  Serial.print("SX1280 Status: 0x");
  Serial.println(status, HEX);
  Serial.print("SX1280 FW Reg (0x089A): 0x");
  Serial.println(fwVer, HEX);
}

void loop() {
  static uint32_t lastPollMs = 0;
  uint32_t now = millis();

  if ((now - lastPollMs) >= 2000) {
    lastPollMs = now;
    uint8_t status = readRadioStatus();
    int dio1State = digitalRead(PIN_RADIO_DIO1);
    int busyState = digitalRead(PIN_RADIO_BUSY);

    Serial.print("t=");
    Serial.print(now / 1000);
    Serial.print("s | Status=0x");
    Serial.print(status, HEX);
    Serial.print(" | DIO1=");
    Serial.print(dio1State);
    Serial.print(" | BUSY=");
    Serial.println(busyState);
  }
}