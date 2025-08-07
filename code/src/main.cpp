#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <FlashStorage_STM32.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OUT PA8
#define ADCpin PA5
#define LED PC13
#define GIAM PA2
#define SLEEP PA3
#define TANG PB12
uint16_t temp = 0;
uint8_t isSleep = 0;
uint8_t save = 0;
uint8_t read = 1;
uint8_t tmp = 0;
uint8_t setTempMode = 0;
uint16_t setTempvalue = 0;
uint16_t cntTang = 0, cntGiam = 0;
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
void mosfet(uint8_t mode){
    if(mode == 0){
        //sleep
        digitalWrite(OUT, LOW);
        digitalWrite(LED, LOW);
    }
    else 
    {
        // heating
        digitalWrite(OUT, HIGH);
        digitalWrite(LED, HIGH);
    }
}
void setup() {
    // initialize with the I2C addr 0x3C (for the 128x64)
    // if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    //     Serial.println(F("SSD1306 allocation failed"));
    //     for(;;);
    // }
    // display.display();
    // delay(2000); // Pause for 2 seconds

    // // Clear the buffer
    // display.clearDisplay();
    
    // // Draw a single pixel in white
    // display.drawPixel(10, 10, SSD1306_WHITE);
    // display.setRotation(2);
    // // Show the display buffer on the screen
    // display.display(); 
    pinMode(OUT, OUTPUT);
    pinMode(LED, OUTPUT);
    pinMode(TANG, INPUT_PULLUP);
    pinMode(GIAM, INPUT_PULLUP);
    pinMode(SLEEP, INPUT_PULLUP);
    read = 1;
    EEPROM.get(0, temp);
    EEPROM.get(3, setTempvalue);
}

void loop() {
    // digitalWrite(LED, HIGH);
    // delay(500);
    //  digitalWrite(LED, LOW);
    // delay(500);

    while(true){
        if(setTempMode == 0){
            uint16_t adcValue = (float)analogRead(PA5)/1.1;
                if(digitalRead(SLEEP) == 0){
                    delay(30);
                    while(!digitalRead(SLEEP));
                    isSleep = !isSleep;
                }
                if(digitalRead(TANG) == 0&& digitalRead(GIAM) == 1){
                    if(cntTang < 5) delay(100);
                    cntTang++;
                    cntGiam = 0;
                    temp+=10;
                    save = 1;
                    if(temp >= 1400) temp = 1400;
                }
                if(digitalRead(GIAM) == 0 &&  digitalRead(TANG) == 1){
                    if(cntGiam < 5) delay(100);
                    cntGiam++;
                    cntTang = 0;
                    temp-=10;
                    save = 1;
                    if(temp <= 0) temp = 0;
                }
                if(digitalRead(TANG) == 0 && digitalRead(GIAM) == 0){
                    delay(500);
                    setTempMode = 1;
                }
                display.clearDisplay();
                display.setTextSize(2);
                display.setTextColor(SSD1306_WHITE);
                display.setCursor(5, 5);
                if(save == 1){
                    EEPROM.put(0, temp);
                    EEPROM.commit();
                    save = 0;
                }
                if(read == 1){
                    EEPROM.get(0, temp);
                    read = 0;
                }
                display.print("T= "); display.print(temp);
                display.setCursor(5, 25);
                display.print("R="); display.print(adcValue);
                if(isSleep == 1) {
                    display.setCursor(5, 45);
                    display.print("SLEEP");
                    if(adcValue < setTempvalue) mosfet(1);
                    else mosfet(0); 
                }
                else
                {
                    if(adcValue < temp) mosfet(1);
                    else mosfet(0);
                }
                display.display();

                
        }
        else
        {
            //set temp
            
            if(digitalRead(TANG) == 0){
                delay(300);
                setTempvalue += 10;
                if(setTempvalue >= 400) setTempvalue = 400;
            }else if (digitalRead(GIAM) == 0){
                delay(300);
                setTempvalue -= 10;
                if(setTempvalue <= 0) setTempvalue = 0;
            }
            display.clearDisplay();
            display.setTextSize(1);
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(0, 5);
            display.print("SET TEMP SLEEP");
            display.setTextSize(2);
            display.setCursor(30, 30);
            display.print(setTempvalue);
            display.display();
            if(digitalRead(SLEEP) == 0){
                while(digitalRead(SLEEP) == 0);
                EEPROM.put(3, setTempvalue);
                EEPROM.commit();
                setTempMode = 0;
            }
        }
        
    }
   
}
