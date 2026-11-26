#include "adc_potentiometer.h"
#include "exti_buttons.h"
#include "timer_pwm.h"
#include "serial_comm.h"

#define CAPACITY_WARM_THRESHOLD   50U   // Ambang batas mulai terisi: 50%
#define CAPACITY_FULL_THRESHOLD   80U   // Ambang batas penuh: 80%
#define DURATION_MAX_DEMO_SEC     30U   // Batas waktu tumpukan (contoh 30 detik untuk demo cepat)

typedef enum {
    STATUS_AMAN = 0,
    STATUS_MULAI_TERISI,
    STATUS_KELAMAAN,
    STATUS_PENUH,
    STATUS_PENUH_DAN_LAMA
} BasketStatus_t;

int main(void) {
    // 1. Inisialisasi seluruh peripheral berbasis register
    ADC_Pot_Init();
    EXTI_Buttons_Init();
    Timer_Duration_Init();
    PWM_Indicator_Init();
    Serial_UI_Init();

    while (1) {
        // 2. Cek apakah tombol Reset/Kosongkan ditekan (via EXTI Interrupt)
        if (Button_IsResetPressed()) {
            Timer_Duration_Reset();
            Button_ClearResetFlag();
        }

        // 3. Baca kapasitas (0-100%) dan durasi tumpukan
        uint8_t capacity = ADC_Pot_GetPercentage();
        uint32_t duration = Timer_GetElapsedSeconds();
        uint8_t is_muted = Button_IsMuteActive();

        // Jika keranjang dikosongkan (kapasitas < 5%), durasi otomatis nol
        if (capacity < 5U) {
            Timer_Duration_Reset();
            duration = 0U;
        }

        // 4. Evaluasi State Machine & Prioritas Status
        uint8_t is_full = (capacity >= CAPACITY_FULL_THRESHOLD);
        uint8_t is_overdue = (capacity >= 5U) && (duration >= DURATION_MAX_DEMO_SEC);

        BasketStatus_t status;
        const char *status_str;

        if (is_full && is_overdue) {
            status = STATUS_PENUH_DAN_LAMA;
            status_str = "FULL & LAMA!";
        } else if (is_full) {
            status = STATUS_PENUH;
            status_str = "FULL! CUCI";
        } else if (is_overdue) {
            status = STATUS_KELAMAAN;
            status_str = "KELAMAAN!";
        } else if (capacity >= CAPACITY_WARM_THRESHOLD) {
            status = STATUS_MULAI_TERISI;
            status_str = "MULAI TERISI";
        } else {
            status = STATUS_AMAN;
            status_str = "AMAN";
        }

        // 5. Atur Output PWM LED & Buzzer sesuai status
        if (status == STATUS_AMAN) {
            PWM_SetLedDuty(capacity / 4U); // LED redup (0% - ~12%) saat kapasitas < 50%
            PWM_SetBuzzer(0U);
        } else if (status == STATUS_MULAI_TERISI) {
            PWM_SetLedDuty(capacity / 2U); // LED intensitas sedang (25% - ~39%) saat 50% - 79%
            PWM_SetBuzzer(0U);
        } else {
            PWM_SetLedDuty(100U);                  // LED terang penuh saat ada peringatan
            PWM_SetBuzzer(is_muted ? 0U : 1U);     // Buzzer bunyi kecuali sedang di-Mute
        }

        // 6. Kirim data ke Serial (UART / I2C LCD)
        Serial_UI_Update(capacity, duration, status_str, is_muted);
    }
}
