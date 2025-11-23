/* ESP32 MPU6050 Gyro/Accel Display + ST7735 1.8" display (128x160)
   Software SPI
   Wiring (software SPI):
     TFT VCC  -> 3.3V
     TFT GND  -> GND
     TFT SDA  -> GPIO 23   (MOSI for SW SPI)
     TFT SCK  -> GPIO 18   (SCLK for SW SPI)
     TFT CS   -> GPIO 5    (CS)
     TFT AO   -> GPIO 21   (DC / A0)
     TFT RST  -> GPIO 4    (RESET)
     TFT LED  -> 3.3V
     
     MPU6050:
     SDA      -> GPIO 33
     SCL      -> GPIO 32
     VCC      -> 3.3V
     GND      -> GND
*/

#include <Arduino.h>
#include <Wire.h>
#include <MPU6050_tockn.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// ----- TFT pins (Software SPI) -----
#define TFT_CS 5
#define TFT_DC 21
#define TFT_RST 4
#define TFT_MOSI 23 // SDA on your display module
#define TFT_SCLK 18 // SCK on your display module

// Use software SPI constructor: (CS, DC, MOSI, SCLK, RST)
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// ----- MPU6050 -----
MPU6050 mpu(Wire);

// Custom I2C pins
#define SDA_PIN 33
#define SCL_PIN 32

unsigned long lastUpdate = 0;

// ----- Matrix-style boot animation -----
void matrixBootAnimation()
{
    const int screenW = tft.width();
    const int screenH = tft.height();
    const int numColumns = 20;
    int columnY[numColumns];
    int columnSpeed[numColumns];

    // Initialize columns
    for (int i = 0; i < numColumns; i++)
    {
        columnY[i] = random(-screenH, 0);
        columnSpeed[i] = random(3, 8);
    }

    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(1);

    // Matrix rain effect - run for ~1.5 seconds
    unsigned long startTime = millis();
    while (millis() - startTime < 1500)
    {
        // Draw falling characters
        for (int i = 0; i < numColumns; i++)
        {
            int x = (i * screenW) / numColumns;

            // Draw bright green char at head
            tft.setTextColor(ST77XX_WHITE);
            tft.setCursor(x, columnY[i]);
            tft.write(random(33, 126));

            // Draw fading trail
            for (int trail = 1; trail < 5; trail++)
            {
                int ty = columnY[i] - (trail * 8);
                if (ty >= 0 && ty < screenH)
                {
                    uint16_t fadeColor = tft.color565(0, 255 - (trail * 50), 0);
                    tft.setTextColor(fadeColor);
                    tft.setCursor(x, ty);
                    tft.write(random(33, 126));
                }
            }

            // Move column down
            columnY[i] += columnSpeed[i];
            if (columnY[i] > screenH)
            {
                columnY[i] = random(-50, 0);
                columnSpeed[i] = random(3, 8);
            }
        }
        delay(40);
    }

    // Fade to black
    for (int fade = 0; fade < 3; fade++)
    {
        tft.fillScreen(ST77XX_BLACK);
        delay(100);
    }

    // Display GYRO MONITOR logo
    tft.fillScreen(ST77XX_BLACK);

    // Title: GYRO MONITOR
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);

    // Glitch effect - flash a few times
    for (int i = 0; i < 3; i++)
    {
        tft.setCursor(15, screenH / 2 - 30);
        tft.print("GYRO");
        delay(80);
        tft.fillRect(15, screenH / 2 - 30, 120, 16, ST77XX_BLACK);
        delay(40);
    }

    tft.setCursor(20, screenH / 2 - 30);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("GYRO");

    // Version with cyan accent
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(75, screenH / 2 - 10);
    tft.print("V1");

    // Subtitle
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(25, screenH / 2 + 5);
    tft.print("MPU6050 Monitor");

    // Boot sequence text
    delay(600);
    tft.setTextColor(ST77XX_GREEN);
    int bootY = screenH / 2 + 20;

    const char *bootMsgs[] = {
        "> Init ESP32...",
        "> I2C ready...",
        "> MPU6050 init...",
        "> Calibrating...",
        "> Monitor up."};

    for (int i = 0; i < 5; i++)
    {
        tft.setCursor(5, bootY);
        tft.print(bootMsgs[i]);
        bootY += 10;
        delay(150);
    }

    delay(400);
    tft.fillScreen(ST77XX_BLACK);
}

// ----- Draw a bar graph -----
void drawBar(int x, int y, float value, float minVal, float maxVal, uint16_t color, const char* label)
{
    const int barWidth = 50;
    const int barHeight = 8;
    
    // Clamp value to range
    if (value < minVal) value = minVal;
    if (value > maxVal) value = maxVal;
    
    // Map value to bar width
    float normalized = (value - minVal) / (maxVal - minVal);
    int fillWidth = (int)(normalized * barWidth);
    
    // Draw bar outline
    tft.drawRect(x, y, barWidth, barHeight, ST77XX_WHITE);
    
    // Fill bar
    if (fillWidth > 0)
    {
        tft.fillRect(x + 1, y + 1, fillWidth - 1, barHeight - 2, color);
    }
    // Clear remaining portion
    if (fillWidth < barWidth)
    {
        tft.fillRect(x + fillWidth, y + 1, barWidth - fillWidth - 1, barHeight - 2, ST77XX_BLACK);
    }
    
    // Draw label
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(x + barWidth + 3, y);
    tft.print(label);
}

// ----- Display sensor data -----
void displaySensorData(float accelX, float accelY, float accelZ, 
                       float gyroX, float gyroY, float gyroZ)
{
    // Header
    tft.fillRect(0, 0, tft.width(), 12, ST77XX_BLACK);
    tft.setCursor(2, 2);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.print("MPU6050 LIVE DATA");
    
    // Accelerometer section
    int yPos = 18;
    tft.fillRect(0, yPos, tft.width(), 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.print("ACCELEROMETER (g)");
    
    yPos += 12;
    // Accel X
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("X:");
    tft.setTextColor(ST77XX_WHITE);
    char buf[10];
    snprintf(buf, sizeof(buf), "%+.2f", accelX);
    tft.print(buf);
    drawBar(60, yPos, accelX, -2.0, 2.0, ST77XX_RED, "");
    
    yPos += 11;
    // Accel Y
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Y:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%+.2f", accelY);
    tft.print(buf);
    drawBar(60, yPos, accelY, -2.0, 2.0, ST77XX_GREEN, "");
    
    yPos += 11;
    // Accel Z
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Z:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%+.2f", accelZ);
    tft.print(buf);
    drawBar(60, yPos, accelZ, -2.0, 2.0, ST77XX_BLUE, "");
    
    // Gyroscope section
    yPos += 15;
    tft.fillRect(0, yPos, tft.width(), 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.print("GYROSCOPE (deg/s)");
    
    yPos += 12;
    // Gyro X
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("X:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%+.1f", gyroX);
    tft.print(buf);
    drawBar(60, yPos, gyroX, -200.0, 200.0, ST77XX_RED, "");
    
    yPos += 11;
    // Gyro Y
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Y:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%+.1f", gyroY);
    tft.print(buf);
    drawBar(60, yPos, gyroY, -200.0, 200.0, ST77XX_GREEN, "");
    
    yPos += 11;
    // Gyro Z
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Z:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%+.1f", gyroZ);
    tft.print(buf);
    drawBar(60, yPos, gyroZ, -200.0, 200.0, ST77XX_BLUE, "");
}

void setup()
{
    Serial.begin(115200);
    delay(100);
    Serial.println("MPU6050 Monitor (ST7735, 128x160) starting");

    // TFT init for ST7735
    tft.initR(INITR_BLACKTAB); // Use INITR_BLACKTAB, INITR_REDTAB, or INITR_GREENTAB based on your display
    tft.setRotation(1);         // Landscape mode (160x128 after rotation)
    tft.setTextWrap(false);

    Serial.print("Screen dimensions: ");
    Serial.print(tft.width());
    Serial.print(" x ");
    Serial.println(tft.height());

    // Show Matrix boot animation
    matrixBootAnimation();

    // ----- I2C + MPU init -----
    Wire.begin(SDA_PIN, SCL_PIN);
    
    Serial.println("Initializing MPU6050...");
    mpu.begin();
    delay(1000);
    
    Serial.println("Calculating gyro offsets...");
    // Show calibration message on screen
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(10, 50);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.print("Calibrating...");
    tft.setCursor(10, 65);
    tft.setTextColor(ST77XX_WHITE);
    tft.print("Keep device still");
    
    mpu.calcGyroOffsets(true);
    
    Serial.println("MPU6050 ready!");
    
    delay(500);
    tft.fillScreen(ST77XX_BLACK);
}

void loop()
{
    mpu.update();

    if (millis() - lastUpdate > 50)
    { // Update at 20Hz
        lastUpdate = millis();

        // Get current readings
        float accelX = mpu.getAccX();
        float accelY = mpu.getAccY();
        float accelZ = mpu.getAccZ();
        float gyroX = mpu.getGyroX();
        float gyroY = mpu.getGyroY();
        float gyroZ = mpu.getGyroZ();

        // Display on screen
        displaySensorData(accelX, accelY, accelZ, gyroX, gyroY, gyroZ);

        // Also print to serial for debugging
        Serial.print(accelX);
        Serial.print(",");
        Serial.print(accelY);
        Serial.print(",");
        Serial.print(accelZ);
        Serial.print(",");
        Serial.print(gyroX);
        Serial.print(",");
        Serial.print(gyroY);
        Serial.print(",");
        Serial.println(gyroZ);
    }
}

