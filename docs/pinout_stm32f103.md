# Pinout STM32F103C8T6 — Smart Laundry Basket

Dokumen ini mengunci pemetaan pin agar tidak terjadi konflik antar-modul (`adc-exti`, `timer-pwm`, `serial-ui`) saat pengembangan paralel (W12) maupun integrasi (W13).

## Pemetaan Pin Utama

| Pin STM32 | Fungsi / Peripheral | Keterangan Modul | PIC |
| :--- | :--- | :--- | :--- |
| `PA0` | `ADC1_IN0` | Potensiometer simulasi kapasitas (`0–100%`, referensi `3.3V`) | Input & Interrupt |
| `PB0` | `EXTI0` (Input Pull-up / Pull-down) | Tombol *Reset / Kosongkan* (dengan *debouncing*) | Input & Interrupt |
| `PB1` | `EXTI1` (Input Pull-up / Pull-down) | Tombol *Mute / Snooze* (dengan *debouncing*) | Input & Interrupt |
| `PA6` | `TIM3_CH1` (PWM) | Indikator LED peringatan (kecerahan/kedip bertahap) | Timer & Indikator |
| `PA7` | `TIM3_CH2` (PWM / Output) | Indikator *Buzzer* peringatan | Timer & Indikator |
| `PB6` | `I2C1_SCL` | Clock I2C untuk LCD 16x2 *(alternatif: gunakan `PA9` TX jika UART1)* | Serial & Perakitan |
| `PB7` | `I2C1_SDA` | Data I2C untuk LCD 16x2 *(alternatif: gunakan `PA10` RX jika UART1)* | Serial & Perakitan |

## Catatan Keamanan & Wiring

* **Level Tegangan:** Pastikan input ADC `PA0` tidak melebihi `3.3V` (gunakan jalur `3V3` untuk *potentiometer*).
* **Common Ground:** Semua modul (`STM32`, potensiometer, tombol, LED, *buzzer*, dan LCD/UART) wajib berbagi `GND` yang sama.
* **Pin Terjaga:** Hindari mengubah fungsi `PA13` (`SWDIO`) dan `PA14` (`SWCLK`) agar *flashing* via ST-Link tetap lancar.
* ​Kalau ternyata kalian memilih pakai UART ke laptop (bukan I2C LCD), cukup ubah baris PB6/PB7 menjadi PA9 (TX1) dan PA10 (RX1), lalu pastikan PA9/PA10 tidak dipakai untuk fungsi lain.
* **Saat merakit tombol (PB0, PB1):** Cocokkan konfigurasi register EXTI (rising edge atau falling edge) dengan cara pasang tombol di breadboard (apakah menyambung ke GND saat ditekan atau ke 3.3V).
* Hapus/nonaktifkan baris PB6 (I2C1_SCL) dan PB7 (I2C1_SDA) sebagai pin LCD utama, lalu kunci PA9 (USART1_TX) dan PA10 (USART1_RX opsional) untuk komunikasi serial ke laptop/USB-to-TTL.
* ​Pastikan PB6 dan PB7 ditandai sebagai unused / available (tidak dipakai I2C).
