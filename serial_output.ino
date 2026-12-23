int detectionPercent(int32_t responseTicks) {
  if (baselineTicks <= 0 || responseTicks < 0) {
    return 0;
  }

  const int32_t deltaTicks = responseTicks - baselineTicks;
  if (deltaTicks <= 0) {
    return 0;
  }

  const int percent = (int)((deltaTicks * 100L) / FULL_SCALE_TICKS);
  return percent > 100 ? 100 : percent;
}

void printReport() {
  if (baselineTicks <= 0 || averagedTicks < 0) {
    Serial.println("Detection: unavailable (no valid PA0 response pulse)");
    return;
  }

  const int32_t deltaTicks = averagedTicks - baselineTicks;
  Serial.print("Detection: ");
  Serial.print(detectionPercent(averagedTicks));
  Serial.print("% | response: ");
  Serial.print(averagedTicks);
  Serial.print(" ticks | baseline: ");
  Serial.print(baselineTicks);
  Serial.print(" ticks | delta: ");
  Serial.print(deltaTicks);
  Serial.println(" ticks");
}
