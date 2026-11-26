uint8_t ADC_Pot_GetPercentage(void) {
    uint16_t raw = ADC_Pot_ReadRaw(); // Rentang 0 - 4095
    uint32_t pct = ((uint32_t)raw * 100U) / 4095U;
    if (pct > 100U) pct = 100U;
    return (uint8_t)pct;
}

