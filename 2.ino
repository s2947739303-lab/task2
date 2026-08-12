#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Display Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// IR Detector pin
const int irPin = 4;

int irState;

Servo myservo3;

void setup()
{
    Serial.begin(9600);

    pinMode(irPin, INPUT);

    myservo3.attach(3);

    // Initialize OLED
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println("OLED initialization failed");
        while (true);
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
}

void loop()
{
    // Read IR detector
    irState = digitalRead(irPin);

    // Many IR obstacle modules output LOW when object is detected
    if (irState == LOW)
    {
        Serial.println("Object Detected");

        myservo3.write(90);

        display.clearDisplay();
        display.setTextSize(2);
        display.setCursor(0, 20);
        display.println("Object");
        display.println("Detected");
        display.display();
    }
    else
    {
        Serial.println("No Object");

        myservo3.write(0);

        display.clearDisplay();
        display.setTextSize(2);
        display.setCursor(0, 20);
        display.println("No Object");
        display.display();
    }

    delay(200);
}