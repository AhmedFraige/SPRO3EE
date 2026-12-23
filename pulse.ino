/*
 * Drive one active-low coil pulse and measure PA0's response width with
 * Timer2's paired input-capture channels. Returns -1 on a missing response.
 */
int32_t measurePulse() {
  // Clear stale capture flags before starting this coil pulse.
  Timer2.getCompare(TIMER_CH1);
  Timer2.getCompare(TIMER_CH2);

  digitalWrite(COIL_PULSE_PIN, LOW);
  delayMicroseconds(PULSE_WIDTH_US);
  digitalWrite(COIL_PULSE_PIN, HIGH);

  const uint32_t startedUs = micros();
  while (!Timer2.getInputCaptureFlag(TIMER_CH1)) {
    if ((uint32_t)(micros() - startedUs) >= CAPTURE_TIMEOUT_US) {
      return -1;
    }
  }
  Timer2.getCompare(TIMER_CH1); // Clear the rising-edge capture flag.

  while (!Timer2.getInputCaptureFlag(TIMER_CH2)) {
    if ((uint32_t)(micros() - startedUs) >= CAPTURE_TIMEOUT_US) {
      return -1;
    }
  }
  return (int32_t)Timer2.getCompare(TIMER_CH2);
}
