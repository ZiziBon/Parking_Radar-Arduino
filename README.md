# Parking Radar-Arduino
Parking Radar made on C++ and Arduino IDE; it was inspired by BMW latest lidar system which helps customers to save their asset from damages

Device:
Here are crucial components for device

Arduino Board (Brain): Reads sensor data, processes distance calculations in real time, and controls all output feedback.

HC-SR04 Ultrasonic Sensor (The Radar): Sends out high-frequency sound pulses (`Trig`) and measures the time it takes for the echo to bounce back (`Echo`) to calculate object distance.

10-LED Bar Graph (Distance Level Indicator): Displays proximity visually. The closer an object gets, the more LEDs light up in a straight line (from 1 LED at $50\text{ cm}$ up to 10 LEDs at $5\text{ cm}$).

RGB LED (Overall Hazard Level): Acts as a color-coded status warning. It shifts smoothly from Green (far/safe), to Yellow (caution), to Red (critical/stop).

Piezo Buzzer (Audio Alert): Provides sound feedback that dynamically changes pitch—emitting a low-pitch tone when an object is far and ramping up to a high-pitched alarm as you close in.

Resistors ($220\Omega$): Protect the individual LEDs from drawing too much current and burning out.

<img width="1920" height="2560" alt="photo_2026-08-15_16-37-15" src="https://github.com/user-attachments/assets/a0f55465-d457-46f5-ba2b-91a70c8286f8" />
