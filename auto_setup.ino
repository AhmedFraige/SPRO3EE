/* Measure the no-target baseline at boot. */
int32_t measureBaseline() {
  int64_t sumTicks = 0;
  uint8_t validSamples = 0;

  // Retry failed captures so a single missing PA0 pulse does not spoil setup.
  for (uint8_t attempt = 0;
       attempt < SAMPLE_COUNT * 2 && validSamples < SAMPLE_COUNT;
       attempt++) {
    const int32_t sampleTicks = measurePulse();
    if (sampleTicks >= 0) {
      sumTicks += sampleTicks;
      validSamples++;
    }
    delay(SAMPLE_DELAY_MS);
  }

  return validSamples ? (int32_t)(sumTicks / validSamples) : 0;
}
