# Peta Register STM32F103C8T6 — Smart Laundry Basket

Dokumen ini mencatat register *peripheral* utama yang dikonfigurasi pada proyek **Smart Laundry Basket** untuk memenuhi ketentuan pemrograman berbasis register.

## 1. Clock Enable (`RCC`)
* **`RCC->APB2ENR`**:
  * Bit `IOPAEN` (Bit 2) & `IOPBEN` (Bit 3): Mengaktifkan *clock* untuk `GPIOA` dan `GPIOB`.
  * Bit `AFIOEN` (Bit 0): Mengaktifkan *clock* *Alternate Function I/O* (wajib untuk pemetaan pin `EXTI` pada `PB0` dan `PB1`).
  * Bit `ADC1EN` (Bit 9): Mengaktifkan *clock* untuk `ADC1`.
  * Bit `USART1EN` (Bit 14): Mengaktifkan *clock* untuk `USART1` *(jika memakai komunikasi serial UART)*.
* **`RCC->APB1ENR`**:
  * Bit `TIM2EN` (Bit 0): Mengaktifkan *clock* `TIM2` sebagai *timer* penghitung durasi tumpukan cucian.
  * Bit `TIM3EN` (Bit 1): Mengaktifkan *clock* `TIM3` sebagai pembangkit sinyal PWM (`CH1` LED & `CH2` Buzzer).
  * Bit `I2C1EN` (Bit 21): Mengaktifkan *clock* `I2C1` *(jika memakai layar LCD 16x2 I2C)*.

## 2. Konfigurasi Pin (`GPIOA` & `GPIOB`)
* **`GPIOA->CRL`**:
  * `PA0` (`MODE0=00, CNF0=00`): Input Analog untuk `ADC1_IN0` (*potentiometer*).
  * `PA6` (`MODE6=10, CNF6=10`): Alternate Function Output Push-Pull (`2 MHz`) untuk `TIM3_CH1` (PWM LED).
  * `PA7` (`MODE7=10, CNF7=10`): Alternate Function Output Push-Pull (`2 MHz`) untuk `TIM3_CH2` (PWM *Buzzer*).
* **`GPIOB->CRL`**:
  * `PB0` (`MODE0=00, CNF0=10`) & `PB1` (`MODE1=00, CNF1=10`): Input dengan *Pull-up / Pull-down* (diatur lewat `GPIOB->ODR`) untuk tombol *Reset* dan *Mute*.
  * `PB6` (`SCL`) & `PB7` (`SDA`) (`MODE=11, CNF=11`): Alternate Function Open-Drain untuk `I2C1` LCD *(atau `GPIOA->CRH` pada `PA9`/`PA10` jika memakai `USART1`)*.

## 3. Input Analog (`ADC1`)
* **`ADC1->SQR3`**: Mengatur urutan konversi pertama (`SQ1`) ke channel `0` (`PA0`).
* **`ADC1->SMPR2`**: Mengatur *sampling time* channel `0` (`SMP0`) agar pembacaan *potentiometer* stabil.
* **`ADC1->CR2`**: Mengaktifkan `ADON` (menyalakan ADC), melakukan kalibrasi (`CAL`), dan memicu konversi (`SWSTART`).
* **`ADC1->SR` & `ADC1->DR`**: Mengecek flag selesai konversi (`EOC`) dan mengambil hasil 12-bit (`0–4095`).

## 4. Interupsi Eksternal (`AFIO` & `EXTI`)
* **`AFIO->EXTICR[0]`**: Menghubungkan `EXTI0` ke Port B (`PB0`) dan `EXTI1` ke Port B (`PB1`).
* **`EXTI->IMR`**: Membuka masker interupsi (*Interrupt Mask*) pada line `0` dan `1`.
* **`EXTI->FTSR` / `EXTI->RTSR`**: Memilih pemicu tepi turun (*falling edge*) atau tepi naik (*rising edge*) sesuai rangkaian tombol.
* **`EXTI->PR`**: *Pending Register* yang wajib di-clear (ditulis `1`) di dalam *Interrupt Service Routine* (`EXTI0_IRQHandler` & `EXTI1_IRQHandler`).
* **`NVIC_EnableIRQ()`**: Mengaktifkan jalur interupsi `EXTI0_IRQn` dan `EXTI1_IRQn` pada NVIC.

## 5. Timer Durasi & PWM (`TIM2` & `TIM3`)
* **`TIM2->PSC` & `TIM2->ARR`**: Mengatur *prescaler* dan nilai *auto-reload* untuk menghasilkan *tick* waktu berkala (misal setiap `1 detik` untuk simulasi demo).
* **`TIM2->DIER` & `TIM2->SR`**: Mengaktifkan *Update Interrupt* (`UIE`) dan membersihkan flag `UIF` saat hitungan waktu bertambah.
* **`TIM3->CCMR1` & `TIM3->CCER`**: Mengatur `CH1` dan `CH2` ke mode *PWM Mode 1* (`OC1M = 110`, `OC2M = 110`) dan mengaktifkan output channel (`CC1E`, `CC2E`).
* **`TIM3->CCR1` & `TIM3->CCR2`**: Mengatur *duty cycle* (rasio nyala) untuk kecerahan LED peringatan dan bunyi *buzzer*.

## 6. Komunikasi Serial (`USART1` atau `I2C1`)
* **Jika UART (`USART1`):** `USART1->BRR` (*baud rate* 9600), `USART1->CR1` (`UE`, `TE`, `RE`), `USART1->SR` (`TXE`), dan `USART1->DR` (kirim karakter).
* **Jika I2C (`I2C1`):** `I2C1->CR2`, `I2C1->CCR`, `I2C1->TRISE` (pengaturan clock 100 kHz), `I2C1->CR1` (`PE`, `START`, `STOP`, `ACK`), serta `I2C1->DR`.

