//déclaration des bibliothèques 
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

// DHT22 
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

//  Paramètres OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// LED 
#define LED_PIN 2

// Variables 
float temperature = 0;
float humidity = 0;
int seuil = 30;

void setup() {
  Serial.begin(115200);

  // Init  DHT
  dht.begin();

  // Init LED
  pinMode(LED_PIN, OUTPUT);

  // Init OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Erreur OLED");
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // Lecture capteur
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Affichage console
  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.print(" °C | Hum: ");
  Serial.print(humidity, 1);
  Serial.println(" %");

  // Affichage OLED 
  display.clearDisplay();

  display.setCursor(0, 0);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.print(" C");

  display.setCursor(0, 16);
  display.print("Hum : ");
  display.print(humidity, 1);
  display.print(" %");

  display.setCursor(0, 32);
  display.print("Seuil: ");
  display.print(seuil);
  display.print(" C");

  display.display();

  // LED alerte
  digitalWrite(LED_PIN, (temperature > seuil) ? HIGH : LOW);

  delay(2000); // pause 2s avant nouvelle mesure
}
