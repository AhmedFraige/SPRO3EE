/*
 * Serial-only PI metal detector for the ST NUCLEO-F302R8.
 *
 * The pulse/capture configuration is derived from the original Nucleo sketch:
 *   PB8 -> active-low coil-driver input
 *   PA0 <- conditioned response pulse from the analogue front end
 *
 * Do not connect PA0 to the raw coil waveform. PA0 must receive a conditioned
 * 0-3.3 V logic pulse, and the front end must share GND with the Nucleo.
 */

const uint8_t COIL_PULSE_PIN = PB8;
const uint8_t RESPONSE_PIN = PA0;

const uint8_t SAMPLE_COUNT = 20;
const uint8_t SAMPLE_DELAY_MS = 8;
const uint16_t PULSE_WIDTH_US = 120;
const uint32_t CAPTURE_TIMEOUT_US = 2000;
const uint32_t REPORT_INTERVAL_MS = 1000;

// The original eight-level display used thresholds up to 16 Timer2 ticks
// above the baseline. Keep that scale, mapped to a 0-100% serial reading.
const int32_t FULL_SCALE_TICKS = 16;

int32_t baselineTicks = 0;
int32_t averagedTicks = -1;
unsigned long lastReportMs = 0;

int32_t measurePulse();
int32_t measureBaseline();
int detectionPercent(int32_t responseTicks);
void printReport();

void setup() {
  pinMode(COIL_PULSE_PIN, OUTPUT);
  digitalWrite(COIL_PULSE_PIN, HIGH); // Coil driver idle state.
  pinMode(RESPONSE_PIN, INPUT);

  Serial.begin(115200);
  delay(250);
  Serial.println();
  Serial.println("PI metal detector - NUCLEO-F302R8 serial mode");
  Serial.println("Keep the coil away from metal while calibrating.");

  // Timer2 input capture follows the working Nucleo reference firmware.
  // CH1 captures PA0's rising edge; slave-reset starts the timer there; CH2
  // captures the falling edge, so its captured value is the pulse width.
  Timer2.pause();
  Timer2.setPrescaleFactor(2);
  Timer2.setInputCaptureMode(TIMER_CH1, TIMER_IC_INPUT_DEFAULT);
  Timer2.setInputCaptureMode(TIMER_CH2, TIMER_IC_INPUT_SWITCH);
  Timer2.setPolarity(TIMER_CH2, 1);
  Timer2.setSlaveFlags(TIMER_SMCR_TS_TI1FP1 | TIMER_SMCR_SMS_RESET);
  Timer2.refresh();
  Timer2.getCompare(TIMER_CH1);
  Timer2.getCompare(TIMER_CH2);
  Timer2.resume();

  Serial.println("Calibrating baseline...");
  baselineTicks = measureBaseline();
  if (baselineTicks <= 0) {
    Serial.println("Baseline failed: no valid PA0 response pulse.");
  } else {
    Serial.print("Baseline: ");
    Serial.print(baselineTicks);
    Serial.println(" Timer2 ticks");
  }
}

void loop() {
  int64_t sumTicks = 0;
  uint8_t validSamples = 0;

  for (uint8_t sample = 0; sample < SAMPLE_COUNT; sample++) {
    const int32_t sampleTicks = measurePulse();
    if (sampleTicks >= 0) {
      sumTicks += sampleTicks;
      validSamples++;
    }
    delay(SAMPLE_DELAY_MS);
  }

  averagedTicks = validSamples ? (int32_t)(sumTicks / validSamples) : -1;

  if ((uint32_t)(millis() - lastReportMs) >= REPORT_INTERVAL_MS) {
    lastReportMs = millis();
    printReport();
  }
}
