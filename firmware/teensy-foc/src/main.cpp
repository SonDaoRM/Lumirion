// Lumirion Platform Controller — DFRobot 4015 + AS5600
// Gear ratio: 1:1  |  11 pole pairs  |  Closed-loop velocity
//
// Serial (USB, ttyTeensy): commands in, NMEA frames + status out
// Serial1 (UART, ttyAMA4): NMEA frames out at 230400 (legacy, kept for compat)
//
// Commands (single char + newline):
//   x  — stop motor
//   r  — static scan mode: ramp 5↔15 RPM (platform), 10s each way
//   m  — SLAM mode: steady 20 RPM (platform)
//   s  — alias for SLAM (legacy compat)
//   +  — nudge +2 RPM platform (debug)
//   -  — nudge -2 RPM platform (debug)

#include <Arduino.h>
#include <SimpleFOC.h>

// ── Hardware ──────────────────────────────────────────────────────────────────
BLDCMotor        motor  = BLDCMotor(11);
BLDCDriver3PWM   driver = BLDCDriver3PWM(2, 3, 4, 5);
MagneticSensorI2C sensor = MagneticSensorI2C(AS5600_I2C);

// ── Constants ─────────────────────────────────────────────────────────────────
const float GEAR_RATIO   = 1.0f;
const float RPM_TO_RADS  = 0.10472f;

// Platform RPM targets
const float SLAM_RPM          = 20.0f;
const float STATIC_MIN_RPM    = 5.0f;
const float STATIC_MAX_RPM    = 15.0f;
const float STATIC_RAMP_SEC   = 10.0f;  // seconds for one ramp direction

// ── Motor state ───────────────────────────────────────────────────────────────
enum MotorMode { STOPPED, STATIC_SCAN, SLAM };
MotorMode mode           = STOPPED;
float     velocity_target = 0.0f;    // motor shaft rad/s

// Static scan ramp state
float ramp_platform_rpm  = STATIC_MIN_RPM;
int   ramp_direction     = 1;  // +1 ramping up, -1 ramping down

// ── Helpers ───────────────────────────────────────────────────────────────────
inline float platformToMotor(float platform_rpm) {
  return platform_rpm * GEAR_RATIO * RPM_TO_RADS;
}

void setMode(MotorMode m) {
  mode = m;
  switch (m) {
    case STOPPED:
      velocity_target = 0.0f;
      motor.disable();   // cut PWM immediately — don't wait for PID to wind down
      Serial.println(">>> STOPPED <<<");
      break;
    case STATIC_SCAN:
      motor.enable();    // re-energise before commanding velocity
      ramp_platform_rpm = STATIC_MIN_RPM;
      ramp_direction    = 1;
      velocity_target   = platformToMotor(STATIC_MIN_RPM);
      Serial.println(">>> STATIC SCAN: 5-15 RPM ramp <<<");
      break;
    case SLAM:
      motor.enable();    // re-energise before commanding velocity
      velocity_target = platformToMotor(SLAM_RPM);
      Serial.println(">>> SLAM: 20 RPM <<<");
      break;
  }
}

// ── NMEA frame ────────────────────────────────────────────────────────────────
void sendNMEA(unsigned long ts_ms, float platform_unwrapped, float platform_rpm) {
  char payload[64];
  int n = snprintf(payload, sizeof(payload), "%lu,%.2f,%.2f",
                   ts_ms, platform_unwrapped, platform_rpm);
  uint8_t cs = 0;
  for (int i = 0; i < n; i++) cs ^= (uint8_t)payload[i];

  char frame[80];
  int len = snprintf(frame, sizeof(frame), "$%s*%02X\n", payload, cs);

  Serial.write(frame, len);   // USB — encoder_bridge reads this
  Serial1.write(frame, len);  // UART — legacy compat
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);   // USB CDC — baud irrelevant for USB but kept for compat
  Serial1.begin(230400);  // UART to Pi5 (legacy)
  while (!Serial && millis() < 3000);

  Serial.println("=== Lumirion Platform Controller ===");
  Serial.println("Motor: DFRobot 4015 | Gear: 1:1 | Mode: velocity");
  Serial.println("Commands: x=stop  r=static(5-15rpm)  m=slam(20rpm)");
  Serial.println();

  Wire.begin();
  Wire.setClock(400000);
  Wire.setTimeout(1000);
  sensor.init();

  float test_angle = sensor.getSensorAngle();
  if (test_angle == 0.0f) {
    Serial.println("WARNING: Encoder may not be responding!");
  } else {
    Serial.print("Encoder OK - angle: ");
    Serial.println(test_angle, 4);
  }

  motor.linkSensor(&sensor);

  driver.voltage_power_supply = 12.0f;
  driver.pwm_frequency        = 25000;
  driver.init();
  motor.linkDriver(&driver);

  motor.phase_resistance     = 7.2f;
  motor.phase_inductance     = 0.0026f;
  motor.voltage_limit        = 8.0f;
  motor.velocity_limit       = 20.0f;
  motor.voltage_sensor_align = 4.0f;
  motor.controller           = MotionControlType::velocity;

  motor.PID_velocity.P           = 0.3f;
  motor.PID_velocity.I           = 3.0f;
  motor.PID_velocity.D           = 0.0f;
  motor.PID_velocity.output_ramp = 500.0f;
  motor.PID_velocity.limit       = 8.0f;
  motor.LPF_velocity.Tf          = 0.05f;

  motor.init();

  Serial.println("FOC calibration (motor will twitch)...");
  motor.initFOC();

  Serial.print("Zero angle: ");   Serial.println(motor.zero_electric_angle, 4);
  Serial.print("Direction: ");    Serial.println(motor.sensor_direction == Direction::CW ? "CW" : "CCW");
  Serial.println();

  // Start STOPPED — motor.enable() called per-mode when HMI sends first command
  setMode(STOPPED);
  Serial.println("Ready. Waiting for HMI command.");
  Serial.println();
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void loop() {
  motor.loopFOC();
  motor.move(velocity_target);

  // ── Command parser ───────────────────────────────────────────────────────
  while (Serial.available()) {
    char c = (char)Serial.read();
    switch (c) {
      case 'x': setMode(STOPPED);     break;
      case 'r': setMode(STATIC_SCAN); break;
      case 'm': setMode(SLAM);        break;
      case 's': setMode(SLAM);        break;  // legacy alias
      case '+':
        if (mode != STOPPED) {
          float rpm = velocity_target / (RPM_TO_RADS * GEAR_RATIO) + 2.0f;
          velocity_target = platformToMotor(rpm);
          Serial.print("Nudge +2 RPM → "); Serial.println(rpm, 0);
        }
        break;
      case '-':
        if (mode != STOPPED) {
          float rpm = max(0.0f, velocity_target / (RPM_TO_RADS * GEAR_RATIO) - 2.0f);
          velocity_target = platformToMotor(rpm);
          Serial.print("Nudge -2 RPM → "); Serial.println(rpm, 0);
        }
        break;
      default: break;
    }
  }

  // ── Static scan ramp (runs every 100ms) ─────────────────────────────────
  static unsigned long last_ramp = 0;
  if (mode == STATIC_SCAN && millis() - last_ramp >= 100) {
    // RPM change per 100ms step: full range (10 RPM) over RAMP_SEC seconds
    const float step = (STATIC_MAX_RPM - STATIC_MIN_RPM) / (STATIC_RAMP_SEC * 10.0f);
    ramp_platform_rpm += ramp_direction * step;

    if (ramp_platform_rpm >= STATIC_MAX_RPM) {
      ramp_platform_rpm = STATIC_MAX_RPM;
      ramp_direction    = -1;
    } else if (ramp_platform_rpm <= STATIC_MIN_RPM) {
      ramp_platform_rpm = STATIC_MIN_RPM;
      ramp_direction    = 1;
    }

    velocity_target = platformToMotor(ramp_platform_rpm);
    last_ramp = millis();
  }

  // ── Status print at 2 Hz ─────────────────────────────────────────────────
  static unsigned long last_status = 0;
  if (millis() - last_status >= 500) {
    float motor_rpm    = motor.shaft_velocity / RPM_TO_RADS;
    float platform_rpm = motor_rpm / GEAR_RATIO;
    float tgt_rpm      = velocity_target / (RPM_TO_RADS * GEAR_RATIO);
    const char* mode_str = mode == STOPPED ? "STOP" : mode == STATIC_SCAN ? "STATIC" : "SLAM";

    Serial.print("# ");
    Serial.print(mode_str);
    Serial.print(" | Platform: ");
    Serial.print(platform_rpm, 1);
    Serial.print("/");
    Serial.print(tgt_rpm, 1);
    Serial.print(" RPM | Vq: ");
    Serial.print(motor.voltage.q, 2);
    Serial.println("V");

    last_status = millis();
  }

  // ── NMEA encoder frames at 200 Hz ────────────────────────────────────────
  static unsigned long last_nmea    = 0;
  static float         last_mtr_deg = 0.0f;
  static long          revolutions  = 0;

  if (millis() - last_nmea >= 5) {
    float motor_deg = fmod(sensor.getAngle() * RAD_TO_DEG, 360.0f);
    if (motor_deg < 0) motor_deg += 360.0f;

    float delta = motor_deg - last_mtr_deg;
    if (delta >  180.0f) revolutions--;
    if (delta < -180.0f) revolutions++;
    last_mtr_deg = motor_deg;

    float motor_unwrapped    = motor_deg + 360.0f * revolutions;
    float platform_unwrapped = motor_unwrapped / GEAR_RATIO;
    float platform_rpm       = (motor.shaft_velocity / RPM_TO_RADS) / GEAR_RATIO;

    sendNMEA(millis(), platform_unwrapped, platform_rpm);
    last_nmea += 5;
  }
}
