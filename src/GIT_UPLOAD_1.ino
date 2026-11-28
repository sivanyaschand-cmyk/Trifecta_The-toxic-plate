
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ================= OLED =================

#define OLED_SDA 4
#define OLED_SCL 5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ================= DHT22 =================

#define DHT_PIN 3
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

float temperature = 0;
float humidity = 0;

unsigned long lastDHTRead = 0;

// ================= LEDs =================

#define RED_LED 2
#define GREEN_LED 1

// ================= UART TO ARDUINO UNO =================

// ESP32 GPIO20 = RX (from UNO A1)
// ESP32 GPIO21 = TX (to UNO A0)

#define UNO_RX 20
#define UNO_TX 21

// ================= MODES =================

enum Mode {
  NORMAL_MODE,
  MOMMY_MODE,
  RUNAWAY_MODE
};

Mode currentMode = NORMAL_MODE;

// ================= TIMERS =================

unsigned long lastNormalAudio = 0;
unsigned long lastDisplayUpdate = 0;

const unsigned long NORMAL_INTERVAL = 30000;

// Mommy mode temperature tracking
float mommyReferenceTemp = 0;
bool mommyReferenceSet = false;

// Normal dialogue selection
int dialogueNumber = 1;

// ================= AUDIO EVENTS =================

void playAudio(const char *filename) {
  Serial.print("AUDIO:");
  Serial.println(filename);
}

// ================= LED CONTROL =================

void updateLEDs() {

  if (currentMode == RUNAWAY_MODE) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  }
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }
}

// ================= SEND COMMAND TO UNO =================

void sendToUNO(const char *command) {
  Serial1.println(command);
}

// ================= MODE SELECTION =================

void selectMode(Mode newMode) {

  currentMode = newMode;

  if (currentMode == RUNAWAY_MODE) {
    sendToUNO("RUNAWAY");
    Serial.println("MODE:RUNAWAY");
  }

  else if (currentMode == MOMMY_MODE) {
    sendToUNO("MOMMY");
    mommyReferenceSet = false;
    Serial.println("MODE:MOMMY");
  }

  else {
    sendToUNO("NORMAL");
    Serial.println("MODE:NORMAL");
  }

  updateLEDs();
  updateDisplay();
}

// ================= READ DHT22 =================

void readTemperature() {

  if (millis() - lastDHTRead < 2000) {
    return;
  }

  lastDHTRead = millis();

  float newTemp = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  if (!isnan(newTemp) && !isnan(newHumidity)) {
    temperature = newTemp;
    humidity = newHumidity;
  }
  else {
    Serial.println("DHT22 reading error");
  }
}

// ================= MOMMY MODE =================

void updateMommyMode() {

  if (temperature == 0) {
    return;
  }

  if (!mommyReferenceSet) {
    mommyReferenceTemp = temperature;
    mommyReferenceSet = true;
    return;
  }

  // Play reminder after every 5 degree drop
  if (temperature <= mommyReferenceTemp - 5.0) {

    playAudio("mommy_mode.mp3");

    mommyReferenceTemp = temperature;
  }
}

// ================= NORMAL MODE =================

void updateNormalMode() {

  if (millis() - lastNormalAudio >= NORMAL_INTERVAL) {

    lastNormalAudio = millis();

    if (dialogueNumber == 1) {
      playAudio("normal_dialogue_1.mp3");
      dialogueNumber = 2;
    }
    else {
      playAudio("normal_dialogue_2.mp3");
      dialogueNumber = 1;
    }
  }
}

// ================= READ UNO STATUS =================

void readUNO() {

  while (Serial1.available()) {

    String message = Serial1.readStringUntil('\n');
    message.trim();

    if (message.length() == 0) {
      continue;
    }

    Serial.print("UNO:");
    Serial.println(message);

    if (message == "RUNAWAY_START") {
      playAudio("runaway.mp3");
    }

    else if (message == "RUNAWAY_DONE") {
      Serial.println("Runaway sequence completed");
    }
  }
}

// ================= USB MODE COMMANDS =================

void readUserCommand() {

  if (!Serial.available()) {
    return;
  }

  String input = Serial.readStringUntil('\n');
  input.trim();
  input.toUpperCase();

  if (input == "N") {
    selectMode(NORMAL_MODE);
  }

  else if (input == "M") {
    selectMode(MOMMY_MODE);
  }

  else if (input == "R") {
    selectMode(RUNAWAY_MODE);
  }
}

// ================= OLED DISPLAY =================

void updateDisplay() {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("JUDGEMENTAL PLATTER");

  display.println("--------------------");

  display.setCursor(0, 20);

  if (currentMode == NORMAL_MODE) {
    display.println("MODE: NORMAL");
  }

  else if (currentMode == MOMMY_MODE) {
    display.println("MODE: MOMMY");
  }

  else {
    display.println("MODE: RUNAWAY");
  }

  display.setCursor(0, 36);

  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.print("Humidity: ");
  display.print(humidity, 0);
  display.println("%");

  display.display();
}

// ================= SETUP =================

void setup() {

  // USB serial
  Serial.begin(115200);
  Serial.setTimeout(50);

  // UART to UNO
  Serial1.begin(
    9600,
    SERIAL_8N1,
    UNO_RX,
    UNO_TX
  );

  // OLED
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    0x3C
  )) {
    Serial.println("OLED initialization failed");
  }

  // DHT22
  dht.begin();

  // LEDs
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  // Startup display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("WELCOME!");
  display.setCursor(5, 40);
  display.println("Judgemental Platter");
  display.display();

  // Startup audio event
  delay(1000);
  playAudio("welcome.mp3");

  // Start in Normal Mode
  sendToUNO("NORMAL");

  currentMode = NORMAL_MODE;

  updateLEDs();

  Serial.println("ESP32-C3 READY");
  Serial.println("Enter N = Normal");
  Serial.println("Enter M = Mommy");
  Serial.println("Enter R = Runaway");
}

// ================= MAIN LOOP =================

void loop() {

  readUserCommand();

  readUNO();

  readTemperature();

  if (currentMode == MOMMY_MODE) {
    updateMommyMode();
  }

  if (currentMode == NORMAL_MODE) {
    updateNormalMode();
  }

  if (millis() - lastDisplayUpdate >= 1000) {
    lastDisplayUpdate = millis();
    updateDisplay();
  }
}

