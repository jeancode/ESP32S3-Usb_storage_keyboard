#if ARDUINO_USB_MODE != 0
#error "USB must be in Device mode (not OTG)"
#endif

#include <Arduino.h>
#include <USB.h>
#include <USBMSC.h>
#include <USBHIDKeyboard.h>
#include <LittleFS.h>

USBMSC msc;
USBHIDKeyboard Keyboard;

// --- BOTÓN ---
const int buttonPin = 0;
volatile bool buttonPressed = false;
volatile unsigned long lastInterruptTime = 0;
const unsigned long debounceDelay = 250;
volatile int counter = 0;

// --- Parámetros del disco persistente ---
static const uint32_t SECTOR_SIZE = 512;
static const uint32_t SECTOR_COUNT = 128;      // 64 KB de disco USB
static const uint32_t DISK_SIZE = SECTOR_SIZE * SECTOR_COUNT;

File diskFile;

// --- Callbacks MSC (Disk USB) ---
int32_t msc_read(uint32_t lba, uint32_t offset, void *buffer, uint32_t bufsize) {
  diskFile.seek(lba * SECTOR_SIZE + offset);
  diskFile.read((uint8_t*)buffer, bufsize);
  return bufsize;
}

int32_t msc_write(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t bufsize) {
  diskFile.seek(lba * SECTOR_SIZE + offset);
  diskFile.write(buffer, bufsize);
  diskFile.flush();   // Guarda en flash real
  return bufsize;
}

bool msc_startstop(uint8_t power, bool start, bool eject) {
  Serial.printf("MSC EVENT: power=%d start=%d eject=%d\n", power, start, eject);
  return true;
}

// --- INTERRUPCIÓN DEL BOTÓN ---
void IRAM_ATTR handleButtonPress() {
  unsigned long now = millis();
  if (now - lastInterruptTime > debounceDelay) {
    buttonPressed = true;
    counter++;
    lastInterruptTime = now;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), handleButtonPress, FALLING);

  // -------------------------
  //  Inicializar LittleFS
  // -------------------------
  Serial.println("Inicializando LittleFS...");
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS falló");
    return;
  }

  // Crear disco .bin si no existe
  if (!LittleFS.exists("/disk.bin")) {
    Serial.println("Creando disco USB persistente...");
    diskFile = LittleFS.open("/disk.bin", "w");
    for (uint32_t i = 0; i < DISK_SIZE; i++)
      diskFile.write((uint8_t)0x00);
    diskFile.close();
  }

  diskFile = LittleFS.open("/disk.bin", "r+");
  if (!diskFile) {
    Serial.println("No se pudo abrir /disk.bin");
    return;
  }

  // -------------------------
  //  HID KEYBOARD
  // -------------------------
  Keyboard.begin();

  // -------------------------
  //  MASS STORAGE (MSC)
  // -------------------------
  msc.vendorID("ESP32");
  msc.productID("MSC PERSISTENTE");
  msc.productRevision("1.0");

  msc.onRead(msc_read);
  msc.onWrite(msc_write);
  msc.onStartStop(msc_startstop);

  msc.mediaPresent(true);
  msc.begin(SECTOR_COUNT, SECTOR_SIZE);

  USB.begin();

  Serial.println("USB HID + MSC listo. Conéctalo a la PC.");
}

void loop() {
  if (buttonPressed) {
    delay(800);

    // Abrir Win + R
    Keyboard.press(KEY_LEFT_GUI);
    Keyboard.press('r');
    delay(120);
    Keyboard.releaseAll();
    delay(500);

    // Abrir CMD
    Keyboard.println("cmd");
    delay(600);

    // Abrir Notepad
    Keyboard.println("notepad");
    delay(600);

    // Escribir mensaje
    Keyboard.print("Hola, soy ESP32-S3! HID + Disco USB Persistente | Pulsado: ");
    Keyboard.println(counter);

    buttonPressed = false;
  }
}

