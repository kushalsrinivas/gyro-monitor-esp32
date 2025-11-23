# MPU6050 Gyroscope & Accelerometer Monitor

Real-time visualization of MPU6050 6-axis motion sensor data with a beautiful TFT display interface. Perfect for robotics, motion sensing, and inertial measurement applications.

## 📋 Overview

This project reads data from an MPU6050 gyroscope/accelerometer sensor and displays it in real-time on a TFT screen or via serial plotter. The display shows:
- 3-axis accelerometer data (X, Y, Z) in g-force
- 3-axis gyroscope data (X, Y, Z) in degrees/second
- Visual bar graphs for each axis
- Matrix-style boot animation
- Clean, organized interface with live updates

## ✨ Features

### Data Visualization
- **Real-time Display**: Updates at 20Hz (50ms intervals)
- **Bar Graphs**: Visual representation of sensor values
- **Color-Coded Output**: Easy-to-read color scheme
- **Range Indicators**: Shows min/max ranges for each axis

### Sensor Capabilities
- **Accelerometer**: ±2g range (customizable)
  - Measures linear acceleration
  - Gravity sensing for orientation
  - Vibration/shock detection
- **Gyroscope**: ±250°/s range (customizable)
  - Measures angular velocity
  - Rotation rate detection
  - Motion tracking

### Display Options
- **With TFT Display** (`gyro_st7735.ino`): Visual interface with bar graphs
- **Serial Only** (`gyro.ino`): CSV output for Arduino Serial Plotter

## 🔧 Hardware Requirements

### Components
- **ESP32 Development Board** (ESP32-WROOM-32 or similar)
- **MPU6050** 6-axis Gyroscope + Accelerometer module
- **ST7735 Display** (1.8", 128x160) - for display version
- **Jumper wires**
- **Breadboard** (optional)
- **USB cable** for power and programming

### Wiring Diagrams

#### MPU6050 Sensor (Both Versions)
```
MPU6050 → ESP32
─────────────────
VCC    → 3.3V
GND    → GND
SDA    → GPIO 33
SCL    → GPIO 32
```

#### ST7735 Display (Display Version Only)
```
ST7735 Display → ESP32
─────────────────────────
VCC    → 3.3V
GND    → GND
SDA    → GPIO 23  (MOSI)
SCK    → GPIO 18  (SCLK)
CS     → GPIO 5
AO/DC  → GPIO 21
RST    → GPIO 4
LED    → 3.3V (backlight)
```

**⚠️ Important Notes**:
- Use **3.3V only**! ESP32 and MPU6050 are both 3.3V devices
- MPU6050 uses **different I2C pins** (GPIO 33/32) than standard ESP32 I2C
- If MPU6050 has built-in pull-up resistors, no external resistors needed
- Some MPU6050 modules support 5V input (with onboard regulator)

## 💻 Software Requirements

### Arduino IDE Setup

1. **Install ESP32 Board Support**
   - Open Arduino IDE → `File` → `Preferences`
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools` → `Board` → `Board Manager`
   - Search "ESP32" and install "esp32 by Espressif Systems"

2. **Install Required Libraries**
   
   Via `Sketch` → `Include Library` → `Manage Libraries`:
   - **MPU6050_tockn** (by tockn) - MPU6050 sensor library
   - **Adafruit GFX Library** (by Adafruit) - for display version
   - **Adafruit ST7735 and ST7789 Library** (by Adafruit) - for display version

### Board Configuration
- **Board**: ESP32 Dev Module
- **Upload Speed**: 921600
- **Flash Frequency**: 80MHz
- **Flash Size**: 4MB
- **Partition Scheme**: Default
- **Port**: Select your ESP32 COM port

## 📦 Installation

### Choose Your Version

#### 1. **With TFT Display** (`gyro_st7735.ino`)
   - Full visual interface with bar graphs
   - Matrix boot animation
   - Real-time sensor visualization
   - Best for standalone applications

#### 2. **Serial Only** (`gyro.ino`)
   - CSV output to serial monitor
   - Compatible with Arduino Serial Plotter
   - Minimal code, fast execution
   - Best for data logging and analysis

### Steps

1. **Wire Your Components**: Follow wiring diagrams above
2. **Open Appropriate Sketch**: 
   - Display version: `gyro_st7735.ino`
   - Serial version: `gyro.ino`
3. **Select Board and Port** in Arduino IDE
4. **Click Upload**
5. **Open Serial Monitor** at 115200 baud (both versions output to serial)

## 🎮 Usage

### Initial Calibration

**Important**: The sensor performs automatic calibration on startup.

1. **Power on** the ESP32
2. **Keep the sensor still** during "Calibrating..." message (about 5 seconds)
3. Do not move or vibrate the sensor during this time
4. Once calibration completes, you can move the sensor normally

### Display Version Interface

#### Boot Sequence
1. **Matrix Rain Animation**: Green falling characters
2. **GYRO MONITOR Logo**: Glitch effect title screen
3. **Calibration Screen**: "Keep device still" message
4. **Live Data Display**: Real-time sensor readings

#### Display Layout
```
┌──────────────────────────────┐
│  MPU6050 LIVE DATA          │
├──────────────────────────────┤
│  ACCELEROMETER (g)           │
│  X: +0.05  [████░░░░░]      │
│  Y: -0.12  [░░░███░░░]      │
│  Z: +0.98  [████████░]      │
│                              │
│  GYROSCOPE (deg/s)           │
│  X: +2.3   [█████░░░░]      │
│  Y: -1.5   [░░███░░░░]      │
│  Z: +0.1   [████░░░░░]      │
└──────────────────────────────┘
```

#### Understanding the Readings

**Accelerometer** (g-force):
- **X**: Left/Right tilt
- **Y**: Forward/Backward tilt
- **Z**: Up/Down (gravity shows ~1.0g when flat)
- Range: -2.0g to +2.0g

**Gyroscope** (degrees/second):
- **X**: Pitch rate (nose up/down)
- **Y**: Roll rate (wing up/down)
- **Z**: Yaw rate (nose left/right)
- Range: -200°/s to +200°/s

### Serial Version Interface

#### Serial Monitor Output
```
AccelX,AccelY,AccelZ,GyroX,GyroY,GyroZ
0.05,-0.12,0.98,2.3,-1.5,0.1
0.04,-0.11,0.99,2.1,-1.6,0.0
...
```

#### Arduino Serial Plotter
1. Open `Tools` → `Serial Plotter`
2. Set baud rate to **115200**
3. You'll see 6 live graphs:
   - 3 accelerometer axes (g)
   - 3 gyroscope axes (°/s)

Perfect for:
- Recording motion data
- Analyzing movement patterns
- Exporting to spreadsheet
- Real-time debugging

## 📊 Applications

### Robotics
- Balance detection for self-balancing robots
- Orientation sensing for drones
- Tilt detection for robotic arms
- Fall detection for mobile robots

### Motion Sensing
- Gesture recognition
- Activity monitoring (walking, running)
- Vibration analysis
- Impact detection

### Gaming
- Motion controllers
- VR headset tracking
- Accelerometer-based games
- Tilt-to-steer interfaces

### IoT
- Device orientation monitoring
- Earthquake/shock detection
- Package handling monitoring
- Smart home automation

## 🛠️ Troubleshooting

### MPU6050 Not Detected
**Symptoms**: "MPU6050 not found" or initialization errors

**Solutions**:
1. Check I2C wiring (SDA → GPIO 33, SCL → GPIO 32)
2. Verify power connections (3.3V and GND)
3. Try the diagnostic tool: `mpu6050_diagnostic.ino`
4. Check I2C address (default 0x68, sometimes 0x69 if AD0 is HIGH)
5. Add pull-up resistors (4.7kΩ) if not on module
6. Test with different cables/connections

### Erratic Readings
**Symptoms**: Values jumping wildly or stuck at zero

**Solutions**:
1. **Re-calibrate**: Keep sensor perfectly still during boot
2. **Check power supply**: Use stable 3.3V source
3. **Reduce vibration**: Mount sensor on stable surface
4. **Check temperature**: MPU6050 is temperature-sensitive
5. **Update firmware**: Use latest MPU6050_tockn library

### Display Issues
**Symptoms**: Blank screen or garbage display

**Solutions**:
1. Verify TFT wiring (especially CS, DC, RST)
2. Check display type (INITR_BLACKTAB vs GREENTAB vs REDTAB)
3. Adjust `tft.initR()` parameter in code
4. Ensure 3.3V power is stable
5. Try different rotation: `tft.setRotation(0-3)`

### Drift in Gyroscope
**Symptoms**: Gyro values slowly increase even when still

**Solutions**:
1. **This is normal**: Gyroscopes have inherent drift
2. **Re-calibrate** by restarting device
3. Use accelerometer for long-term orientation (complementary filter)
4. Implement fusion algorithms (Kalman filter, Madgwick)

### Serial Data Issues
**Symptoms**: No serial output or garbled text

**Solutions**:
1. Check baud rate: Must be **115200**
2. Select correct COM port
3. Try different USB cable
4. Press ESP32 reset button after upload

## ⚙️ Configuration & Customization

### Adjustable Parameters (in code)

```cpp
// I2C Pins (MPU6050)
#define SDA_PIN 33
#define SCL_PIN 32

// Update Rate
unsigned long lastUpdate = 0;
if (millis() - lastUpdate > 50) {  // 50ms = 20Hz
    // Update display/serial
}

// Sensor Ranges (in MPU6050 library)
// Accel: ±2g, ±4g, ±8g, ±16g
// Gyro: ±250°/s, ±500°/s, ±1000°/s, ±2000°/s
```

### Display Customization

Change colors:
```cpp
// In gyro_st7735.ino
#define ACCEL_COLOR ST77XX_RED
#define GYRO_COLOR ST77XX_BLUE
#define TEXT_COLOR ST77XX_WHITE
```

Adjust bar graph ranges:
```cpp
drawBar(x, y, value, -2.0, 2.0, color, "X");  // Accel range
drawBar(x, y, value, -200.0, 200.0, color, "X");  // Gyro range
```

### Advanced Sensor Configuration

For advanced users, modify MPU6050 settings:
```cpp
// After mpu.begin();
mpu.setAccelRange(MPU6050_RANGE_4_G);    // ±4g instead of ±2g
mpu.setGyroRange(MPU6050_RANGE_500_DEG);  // ±500°/s instead of ±250°/s
mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);  // Low-pass filter
```

## 📚 Understanding the MPU6050

### Accelerometer
- **Measures**: Linear acceleration in 3 axes
- **Unit**: g-force (1g = 9.81 m/s²)
- **Gravity**: Always present (~1g in Z axis when flat)
- **Applications**: Tilt sensing, vibration, impact detection

### Gyroscope
- **Measures**: Angular velocity (rotation rate)
- **Unit**: Degrees per second (°/s)
- **Zero When**: Device is not rotating
- **Applications**: Rotation tracking, stabilization

### Coordinate System
```
         Z (Up)
         ↑
         |
         |
         +-----→ X (Forward)
        /
       /
      ↙
    Y (Right)
```

## 📈 Data Fusion (Advanced)

For better orientation estimation, combine accelerometer and gyroscope:

### Complementary Filter
```cpp
float angle = 0.98 * (angle + gyro * dt) + 0.02 * accel;
```

### Kalman Filter
Optimal sensor fusion with noise reduction (see advanced examples)

### Madgwick/Mahony Algorithms
Quaternion-based orientation estimation for 3D tracking

## 🔬 Technical Specifications

### MPU6050 Sensor
- **Chip**: InvenSense MPU-6050
- **Interface**: I2C (400kHz max)
- **Supply Voltage**: 3.3V (some modules support 5V via regulator)
- **Operating Temp**: -40°C to +85°C
- **Sensitivity**:
  - Accel: 16384 LSB/g (±2g range)
  - Gyro: 131 LSB/°/s (±250°/s range)

### Performance
- **Update Rate**: 20Hz (50ms interval)
- **Latency**: <3ms from sensor read to display
- **Memory**: ~5KB RAM, ~30KB Flash
- **Power**: ~30mA (ESP32 + MPU6050 + Display)

## 🧪 Testing & Validation

### Test Procedures

1. **Static Test**: Place sensor flat on table
   - Accel Z should read ~1.0g
   - Accel X and Y should read ~0.0g
   - All gyro axes should read ~0.0°/s

2. **Tilt Test**: Tilt sensor 90°
   - Appropriate axis should show ~1.0g
   - Other axes close to 0

3. **Rotation Test**: Rotate sensor steadily
   - Corresponding gyro axis shows rotation rate
   - Faster rotation = higher value

4. **Drop Test** (careful!): Drop from low height
   - All accel axes momentarily show ~0g (free fall)

## 📝 Example Projects

### Self-Balancing Robot
```cpp
float tiltAngle = atan2(accelX, accelZ) * 180 / PI;
float motorSpeed = PID_controller(tiltAngle, gyroY);
```

### Step Counter
```cpp
float magnitude = sqrt(accelX*accelX + accelY*accelY + accelZ*accelZ);
if (magnitude > threshold && timeSinceLastStep > 200ms) {
    steps++;
}
```

### Gesture Recognition
```cpp
if (accelX > 1.5 && gyroZ > 100) {
    // Detected right swipe gesture
}
```

## 📖 Resources

### Documentation
- [MPU6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/)
- [MPU6050_tockn Library](https://github.com/tockn/MPU6050_tockn)
- [Adafruit GFX Guide](https://learn.adafruit.com/adafruit-gfx-graphics-library)

### Learning Resources
- Kalman Filter tutorials
- Complementary filter implementation
- Quaternion mathematics for 3D orientation
- I2C communication protocol

## 🚀 Future Enhancements

Potential additions:
- [ ] SD card data logging
- [ ] Bluetooth/WiFi data streaming
- [ ] Orientation visualization (3D cube)
- [ ] Temperature monitoring (MPU6050 has built-in thermometer)
- [ ] Multiple display modes (graphs, numeric, 3D)
- [ ] Kalman filter implementation
- [ ] Auto-calibration on demand
- [ ] Threshold alerts/alarms

## 📄 License

This project is provided for educational and personal use. Use responsibly.

## 🙏 Credits

Built using:
- ESP32 Arduino Core by Espressif
- MPU6050_tockn library by tockn
- Adafruit GFX and ST7735 libraries
- Inspired by various motion sensing projects

---

**Happy Motion Sensing!** 📐🔄📊

