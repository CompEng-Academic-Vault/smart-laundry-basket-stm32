/*
  Smart Laundry Basket - STM32F103C8T6 (Blue Pill) - Simulasi Wokwi
  Semua peripheral dikonfigurasi LANGSUNG lewat register (CMSIS),
  tanpa analogRead / analogWrite / attachInterrupt / Wire / LiquidCrystal.

  Peta pin:
    PA0  : Potensiometer   (ADC1 kanal 0)
    PA6  : LED merah       (TIM3_CH1 PWM)
    PA7  : Buzzer          (TIM3_CH2 PWM)
    PB0  : Tombol MUTE     (EXTI0)
    PB1  : Tombol WAKE/TIMBANG (EXTI1)
    PB6  : SCL  \ I2C1 -> LCD 16x2 (PCF8574, alamat 0x27)
    PB7  : SDA  /
    PA9  : USART1 TX (log ke Serial Monitor)
    PA10 : USART1 RX
    PC13 : LED bawaan Blue Pill (detak jantung)

  Pembagian tugas:
    Alya  -> bagian ADC + EXTI/tombol
    Andra -> bagian TIM2 + TIM3 PWM
    Tito  -> bagian I2C/LCD + main loop
*/

#include <Arduino.h>
#include <stdio.h>

// ======================= PENGATURAN =======================
#define SLEEP_TIMEOUT_MS  15000UL  // tidak ada aktivitas selama ini -> tidur (demo: 15 detik)
#define DEBOUNCE_MS       50UL     // waktu tunggu getaran tombol
#define ADC_PERIOD_MS     50UL     // ADC dibaca tiap 50 ms (dari detak TIM2)
#define MID_PCT           50       // batas AMAN -> MULAI TERISI
#define WARN_ON_PCT       80       // masuk status FULL
#define WARN_OFF_PCT      75       // keluar status FULL (histeresis)
#define LCD_ADDR          0x27     // alamat I2C modul PCF8574
#define PWM_ARR           999      // PWM 1 kHz (timer 1 MHz / 1000)
#define BUZZER_DUTY       500      // 50% -> terdengar nada 1 kHz di Wokwi.
                                   // Untuk buzzer AKTIF asli ganti jadi 1000 (selalu HIGH)
#define I2C_TIMEOUT       60000UL  // batas tunggu loop I2C (agar tidak macet)

// ======================= VARIABEL BERSAMA (ISR <-> main) =======================
volatile uint32_t g_ms      = 0;   // hitung milidetik (naik tiap TIM2 update)
volatile uint32_t g_idleMs  = 0;   // lama tanpa aktivitas
volatile uint8_t  f_adc     = 0;   // flag: saatnya membaca ADC
volatile uint8_t  f_mute    = 0;   // flag: tombol PB0 ditekan
volatile uint8_t  f_wake    = 0;   // flag: tombol PB1 ditekan
volatile uint32_t g_last0   = 0;   // waktu tepi terakhir PB0 (debounce)
volatile uint32_t g_last1   = 0;   // waktu tepi terakhir PB1 (debounce)
volatile uint16_t g_i2cErr  = 0;   // jumlah error I2C (NACK / timeout)

// ======================= INTERRUPT SERVICE ROUTINE =======================
// ISR dibuat SINGKAT: hanya naikkan counter / isi flag. Kerja berat di loop().

// CATATAN: core stm32duino sudah mendefinisikan TIM2_IRQHandler / EXTI0_IRQHandler /
// EXTI1_IRQHandler, jadi nama itu tidak bisa dipakai ulang (error "multiple definition").
// ISR kita beri nama lain, lalu dipasang ke tabel vektor lewat vector_remap() di bawah.

// TIM2: detak 1 ms (event berkala)
static void tim2_isr(void) {
  if (TIM2->SR & TIM_SR_UIF) {
    TIM2->SR &= ~TIM_SR_UIF;                 // hapus flag update
    g_ms = g_ms + 1;
    g_idleMs = g_idleMs + 1;
    if ((g_ms % ADC_PERIOD_MS) == 0) f_adc = 1;
  }
}

// Debounce: tepi yang datang < DEBOUNCE_MS dari tepi sebelumnya dianggap getaran.
// Aksi dihitung hanya bila pin sedang LOW (= ditekan).
static inline void button_isr(volatile uint32_t *last, uint32_t pinMask, volatile uint8_t *flag) {
  uint32_t now = g_ms;
  if ((now - *last) >= DEBOUNCE_MS) {
    if (!(GPIOB->IDR & pinMask)) *flag = 1;
  }
  *last = now;
}

static void exti0_isr(void) {                 // PB0 : MUTE
  if (EXTI->PR & EXTI_PR_PR0) {
    EXTI->PR = EXTI_PR_PR0;                   // tulis 1 = hapus pending
    button_isr(&g_last0, GPIO_IDR_IDR0, &f_mute);
  }
}

static void exti1_isr(void) {                 // PB1 : WAKE / TIMBANG
  if (EXTI->PR & EXTI_PR_PR1) {
    EXTI->PR = EXTI_PR_PR1;
    button_isr(&g_last1, GPIO_IDR_IDR1, &f_wake);
  }
}

// ======================= PEMASANGAN ISR: SALIN TABEL VEKTOR KE RAM =======================
// Tabel vektor = daftar alamat "fungsi yang dipanggil saat interrupt X terjadi".
// Kita salin tabel asli ke RAM, ganti 3 entri dengan ISR kita, lalu arahkan SCB->VTOR ke salinan.
// Entri ke-n tabel = 16 + nomor IRQ (16 entri pertama adalah exception inti Cortex-M3).
#define VTABLE_ENTRIES 76                                    // 16 + 60 IRQ (cukup untuk F103)
__attribute__((aligned(512))) static uint32_t g_vtable[128]; // VTOR harus rata ke 512 byte

static void vector_remap(void) {
  const uint32_t *src = (const uint32_t *)SCB->VTOR;         // tabel asli (di flash)
  __disable_irq();
  for (uint32_t i = 0; i < VTABLE_ENTRIES; i++) g_vtable[i] = src[i];
  g_vtable[16 + TIM2_IRQn]  = (uint32_t)&tim2_isr;
  g_vtable[16 + EXTI0_IRQn] = (uint32_t)&exti0_isr;
  g_vtable[16 + EXTI1_IRQn] = (uint32_t)&exti1_isr;
  __DMB();
  SCB->VTOR = (uint32_t)g_vtable;                            // pakai tabel di RAM
  __DSB();
  __ISB();
  __enable_irq();
}

// ======================= DELAY BERBASIS TIM2 =======================
static void delay_ms(uint32_t ms) {
  uint32_t s = g_ms;
  while ((g_ms - s) < ms) { }
}

// ======================= GPIO + CLOCK =======================
static void gpio_clock_init(void) {
  RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN |
                  RCC_APB2ENR_AFIOEN | RCC_APB2ENR_ADC1EN | RCC_APB2ENR_USART1EN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_I2C1EN;

  // Kode mode tiap pin = 4 bit (CNF[1:0] MODE[1:0])
  // 0x0 analog | 0x4 input floating | 0x8 input pull-up/down
  // 0xA AF push-pull 2MHz | 0xF AF open-drain 50MHz | 0x2 output push-pull 2MHz

  // GPIOA: PA0 analog, PA6/PA7 AF push-pull (PWM)
  GPIOA->CRL &= ~((0xFUL << 0) | (0xFUL << 24) | (0xFUL << 28));
  GPIOA->CRL |=  ((0x0UL << 0) | (0xAUL << 24) | (0xAUL << 28));
  // PA9 TX = AF push-pull, PA10 RX = input floating
  GPIOA->CRH &= ~((0xFUL << 4) | (0xFUL << 8));
  GPIOA->CRH |=  ((0xAUL << 4) | (0x4UL << 8));

  // GPIOB: PB0/PB1 input pull-up, PB6/PB7 AF open-drain (I2C)
  GPIOB->CRL &= ~((0xFUL << 0) | (0xFUL << 4) | (0xFUL << 24) | (0xFUL << 28));
  GPIOB->CRL |=  ((0x8UL << 0) | (0x8UL << 4) | (0xFUL << 24) | (0xFUL << 28));
  GPIOB->ODR |= (1UL << 0) | (1UL << 1);      // ODR=1 pada input = pull-up aktif

  // GPIOC: PC13 output (LED bawaan, aktif LOW)
  GPIOC->CRH &= ~(0xFUL << 20);
  GPIOC->CRH |=  (0x2UL << 20);
  GPIOC->ODR |= (1UL << 13);                  // mati
}

// ======================= TIM2: detak 1 ms =======================
static void tim2_init(void) {
  TIM2->PSC  = 71;                            // 72 MHz / 72 = 1 MHz
  TIM2->ARR  = 999;                           // 1 MHz / 1000 = 1 kHz -> 1 ms
  TIM2->DIER = TIM_DIER_UIE;                  // izinkan interrupt update
  TIM2->EGR  = TIM_EGR_UG;                    // muat PSC/ARR
  TIM2->SR   = 0;
  TIM2->CR1  = TIM_CR1_CEN;                   // mulai
  NVIC_EnableIRQ(TIM2_IRQn);
}

// ======================= TIM3: PWM LED (CH1) & buzzer (CH2) =======================
static void tim3_pwm_init(void) {
  TIM3->PSC   = 71;                           // 1 MHz
  TIM3->ARR   = PWM_ARR;                      // 1 kHz
  TIM3->CCMR1 = (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1PE) |   // CH1: PWM mode 1
                (TIM_CCMR1_OC2M_1 | TIM_CCMR1_OC2M_2 | TIM_CCMR1_OC2PE);    // CH2: PWM mode 1
  TIM3->CCR1  = 0;
  TIM3->CCR2  = 0;
  TIM3->CCER  = TIM_CCER_CC1E | TIM_CCER_CC2E;                              // aktifkan output
  TIM3->CR1   = TIM_CR1_ARPE;
  TIM3->EGR   = TIM_EGR_UG;
  TIM3->CR1  |= TIM_CR1_CEN;
}

// ======================= EXTI: tombol PB0 & PB1 =======================
static void exti_init(void) {
  AFIO->EXTICR[0] = (AFIO->EXTICR[0] & ~0x00FFUL) | 0x0011UL;  // EXTI0 & EXTI1 -> port B
  EXTI->IMR  |= EXTI_IMR_MR0  | EXTI_IMR_MR1;                  // buka mask
  EXTI->FTSR |= EXTI_FTSR_TR0 | EXTI_FTSR_TR1;                 // tepi turun (tekan)
  EXTI->RTSR |= EXTI_RTSR_TR0 | EXTI_RTSR_TR1;                 // tepi naik (lepas) -> untuk debounce
  EXTI->PR    = EXTI_PR_PR0 | EXTI_PR_PR1;                     // bersihkan pending
  NVIC_EnableIRQ(EXTI0_IRQn);
  NVIC_EnableIRQ(EXTI1_IRQn);
}

// ======================= ADC1 (PA0 = kanal 0) =======================
static void adc_init(void) {
  RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_ADCPRE) | RCC_CFGR_ADCPRE_DIV6;  // ADC clock 72/6 = 12 MHz (maks 14)
  ADC1->SMPR2 = (ADC1->SMPR2 & ~ADC_SMPR2_SMP0) | (5UL << 0);          // waktu sampling 55,5 siklus
  ADC1->SQR1  = 0;                                                     // 1 konversi
  ADC1->SQR3  = 0;                                                     // urutan ke-1 = kanal 0
  ADC1->CR2   = ADC_CR2_ADON;                                          // nyalakan ADC
  delay_ms(2);
  uint32_t t;
  ADC1->CR2 |= ADC_CR2_RSTCAL;                                         // reset kalibrasi
  t = 100000; while ((ADC1->CR2 & ADC_CR2_RSTCAL) && --t) { }
  ADC1->CR2 |= ADC_CR2_CAL;                                            // kalibrasi
  t = 100000; while ((ADC1->CR2 & ADC_CR2_CAL) && --t) { }
  ADC1->CR2 |= ADC_CR2_EXTSEL | ADC_CR2_EXTTRIG;                       // pemicu = SWSTART
}

static uint16_t adc_read(void) {
  ADC1->CR2 |= ADC_CR2_SWSTART;                                        // mulai konversi
  uint32_t t = 200000;
  while (!(ADC1->SR & ADC_SR_EOC) && --t) { }                          // tunggu selesai
  return (uint16_t)(ADC1->DR & 0x0FFF);                                // baca DR otomatis hapus EOC
}

// ======================= USART1: log ke Serial Monitor =======================
static void usart_init(void) {
  USART1->BRR = 625;                                                   // 72 MHz / 115200
  USART1->CR1 = USART_CR1_UE | USART_CR1_TE;
}

static void usart_print(const char *s) {
  while (*s) {
    uint32_t t = 100000;
    while (!(USART1->SR & USART_SR_TXE) && --t) { }
    USART1->DR = (uint8_t)*s++;
  }
}

// ======================= I2C1 (master) =======================
static void i2c_init(void) {
  I2C1->CR1   = 0;
  I2C1->CR2   = 36;            // frekuensi APB1 = 36 MHz
  I2C1->CCR   = 180;           // 100 kHz : 36 MHz / (2 x 100 kHz)
  I2C1->TRISE = 37;            // 1000 ns / 27,8 ns + 1
  I2C1->CR1   = I2C_CR1_PE;    // aktifkan
}

#define I2C_WAIT(cond) { t = I2C_TIMEOUT; while (!(cond) && --t) { } if (!t) goto fail; }

// Kirim n byte ke LCD dalam SATU transaksi. true = sukses.
static bool i2c_write_buf(const uint8_t *d, uint8_t n) {
  uint32_t t;
  uint8_t i;

  I2C_WAIT(!(I2C1->SR2 & I2C_SR2_BUSY));
  I2C1->CR1 |= I2C_CR1_START;
  I2C_WAIT(I2C1->SR1 & I2C_SR1_SB);

  I2C1->DR = (uint8_t)(LCD_ADDR << 1);                   // alamat + bit tulis
  t = I2C_TIMEOUT;
  while (!(I2C1->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF)) && --t) { }
  if (!t || (I2C1->SR1 & I2C_SR1_AF)) goto fail;         // tidak dijawab (NACK) / timeout
  (void)I2C1->SR1; (void)I2C1->SR2;                      // baca SR1 lalu SR2 = hapus ADDR

  for (i = 0; i < n; i++) {
    I2C_WAIT(I2C1->SR1 & I2C_SR1_TXE);
    I2C1->DR = d[i];
  }
  I2C_WAIT(I2C1->SR1 & I2C_SR1_BTF);
  I2C1->CR1 |= I2C_CR1_STOP;
  return true;

fail:
  I2C1->SR1 &= ~I2C_SR1_AF;
  I2C1->CR1 |= I2C_CR1_STOP;
  g_i2cErr = g_i2cErr + 1;
  return false;
}

// ======================= LCD 16x2 lewat PCF8574 (mode 4-bit) =======================
// Bit PCF8574: P0=RS P1=RW P2=E P3=Backlight P4..P7=D4..D7
#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08
static uint8_t g_bl = LCD_BL;

static void lcd_nibble_raw(uint8_t nib) {                // dipakai saat inisialisasi
  uint8_t v = (uint8_t)((nib & 0xF0) | g_bl);
  uint8_t b[2] = { (uint8_t)(v | LCD_EN), v };
  i2c_write_buf(b, 2);
}

static void lcd_send(uint8_t val, uint8_t rs) {
  uint8_t hi = (uint8_t)((val & 0xF0) | g_bl | rs);
  uint8_t lo = (uint8_t)(((val << 4) & 0xF0) | g_bl | rs);
  uint8_t b[4] = { (uint8_t)(hi | LCD_EN), hi, (uint8_t)(lo | LCD_EN), lo };
  i2c_write_buf(b, 4);
}

static void lcd_cmd(uint8_t c)  { lcd_send(c, 0); }
static void lcd_data(uint8_t d) { lcd_send(d, LCD_RS); }

static void lcd_init(void) {
  delay_ms(50);
  lcd_nibble_raw(0x30); delay_ms(5);
  lcd_nibble_raw(0x30); delay_ms(1);
  lcd_nibble_raw(0x30); delay_ms(1);
  lcd_nibble_raw(0x20); delay_ms(1);                     // masuk mode 4-bit
  lcd_cmd(0x28);                                         // 4-bit, 2 baris, font 5x8
  lcd_cmd(0x0C);                                         // display ON, kursor OFF
  lcd_cmd(0x01); delay_ms(3);                            // bersihkan layar
  lcd_cmd(0x06);                                         // kursor bergerak ke kanan
}

static void lcd_backlight(bool on) {
  g_bl = on ? LCD_BL : 0;
  uint8_t b = g_bl;
  i2c_write_buf(&b, 1);
}

static void lcd_line(uint8_t row, const char *s) {       // tulis 16 karakter (sisa diisi spasi)
  lcd_cmd((uint8_t)(0x80 | (row ? 0x40 : 0x00)));
  bool end = false;
  for (uint8_t i = 0; i < 16; i++) {
    if (!end && s[i] == '\0') end = true;
    lcd_data(end ? ' ' : (uint8_t)s[i]);
  }
}

// ======================= LOGIKA UTAMA =======================
enum { ST_AMAN = 0, ST_MULAI = 1, ST_FULL = 2 };
static const char *STATUS_TXT[] = { "AMAN", "MULAI TERISI", "FULL! CUCI" };

static uint16_t samples[8];
static uint8_t  sIdx = 0;
static uint8_t  state = ST_AMAN;
static bool     muted = false;
static bool     sleeping = false;
static uint8_t  pct = 0;
static uint16_t kg100 = 0;        // berat x100 (425 = 4,25 kg)
static uint16_t avgAdc = 0;
static uint8_t  idleRefPct = 0;
static bool     needDraw = true;
static uint32_t lastLog = 0;

static void draw_main(void) {
  char l0[24], l1[24];
  snprintf(l0, sizeof(l0), "Isi:%3u%% %u.%02ukg", (unsigned)pct, (unsigned)(kg100 / 100), (unsigned)(kg100 % 100));
  if (state == ST_FULL && muted) snprintf(l1, sizeof(l1), "FULL! CUCI  MUTE");
  else                           snprintf(l1, sizeof(l1), "%s", STATUS_TXT[state]);
  lcd_line(0, l0);
  lcd_line(1, l1);
}

static void update_led(void) {
  uint16_t duty = 0;
  if (state == ST_MULAI) {
    int p = (int)pct - MID_PCT;                          // 0..29
    if (p < 0) p = 0;
    duty = (uint16_t)((5 + (p * 45) / 29) * 10);         // 5% .. 50% (redup bertahap)
  } else if (state == ST_FULL) {
    duty = PWM_ARR + 1;                                  // 100% (terang penuh)
  }
  TIM3->CCR1 = duty;
}

static void enter_sleep(void) {
  sleeping = true;
  lcd_line(0, "Mode TIDUR");
  lcd_line(1, "tekan PB1 bangun");
  delay_ms(300);
  lcd_backlight(false);
  TIM3->CCR1 = 0;
  TIM3->CCR2 = 0;
  usart_print("[SLEEP]\r\n");
}

static void wake_up(void) {
  sleeping = false;
  g_idleMs = 0;
  lcd_backlight(true);
  needDraw = true;
  update_led();
  usart_print("[WAKE]\r\n");
}

void setup() {
  vector_remap();            // pasang ISR kita ke tabel vektor (harus paling awal)
  gpio_clock_init();
  tim2_init();               // detak 1 ms harus jalan dulu (dipakai delay_ms)
  tim3_pwm_init();
  exti_init();
  usart_init();
  i2c_init();
  adc_init();
  lcd_init();

  uint16_t first = adc_read();                           // isi awal rata-rata
  for (uint8_t i = 0; i < 8; i++) samples[i] = first;
  usart_print("Smart Laundry Basket siap\r\n");
}

void loop() {
  // ---- Tombol WAKE / TIMBANG (PB1) ----
  if (f_wake) {
    f_wake = 0;
    g_idleMs = 0;
    if (sleeping) wake_up();
    else          { needDraw = true; usart_print("[TIMBANG]\r\n"); }
  }

  // ---- Tombol MUTE (PB0) ----
  if (f_mute) {
    f_mute = 0;
    if (!sleeping) {
      g_idleMs = 0;
      if (state == ST_FULL && !muted) { muted = true; needDraw = true; usart_print("[MUTE]\r\n"); }
    }
  }

  // ---- Saat tidur: CPU berhenti sampai ada interrupt ----
  if (sleeping) {
    __WFI();
    return;
  }

  // ---- Baca ADC tiap 50 ms (dipicu TIM2) ----
  if (f_adc) {
    f_adc = 0;
    samples[sIdx] = adc_read();
    sIdx = (sIdx + 1) & 7;
    uint32_t sum = 0;
    for (uint8_t i = 0; i < 8; i++) sum += samples[i];
    avgAdc = (uint16_t)(sum >> 3);                       // rata-rata 8 sampel (redam noise)

    uint8_t newPct = (uint8_t)((avgAdc * 100UL + 2047UL) / 4095UL);
    uint16_t newKg = (uint16_t)((avgAdc * 500UL + 2047UL) / 4095UL);

    // ada perubahan berarti (>= 2%) -> dianggap ada aktivitas
    int diff = (int)newPct - (int)idleRefPct;
    if (diff < 0) diff = -diff;
    if (diff >= 2) { idleRefPct = newPct; g_idleMs = 0; }

    // status dengan histeresis (cegah berkedip di sekitar 80%)
    uint8_t newState;
    if (state == ST_FULL) {
      if (newPct < WARN_OFF_PCT) newState = (newPct >= MID_PCT) ? ST_MULAI : ST_AMAN;
      else                       newState = ST_FULL;
    } else {
      if (newPct >= WARN_ON_PCT)      newState = ST_FULL;
      else if (newPct >= MID_PCT)     newState = ST_MULAI;
      else                            newState = ST_AMAN;
    }

    if (newState != ST_FULL) muted = false;              // mute hanya berlaku selama FULL

    if (newPct != pct || newState != state || newKg != kg100) needDraw = true;
    pct = newPct; kg100 = newKg; state = newState;
    update_led();
  }

  // ---- Buzzer: putus-putus 250 ms ON / 250 ms OFF saat FULL & belum di-mute ----
  bool beep = (state == ST_FULL) && !muted && (((g_ms / 250UL) & 1UL) == 0);
  TIM3->CCR2 = beep ? BUZZER_DUTY : 0;

  // ---- LED bawaan PC13 berkedip tiap 500 ms (tanda program hidup) ----
  if ((g_ms / 500UL) & 1UL) GPIOC->ODR &= ~(1UL << 13);
  else                      GPIOC->ODR |=  (1UL << 13);

  // ---- Perbarui LCD hanya jika ada perubahan ----
  if (needDraw) { needDraw = false; draw_main(); }

  // ---- Log UART tiap 1 detik ----
  if ((g_ms - lastLog) >= 1000UL) {
    lastLog = g_ms;
    char buf[80];
    snprintf(buf, sizeof(buf), "ADC=%u  %u%%  %u.%02ukg  %s%s  I2C_err=%u\r\n",
             (unsigned)avgAdc, (unsigned)pct, (unsigned)(kg100 / 100), (unsigned)(kg100 % 100),
             STATUS_TXT[state], muted ? " (mute)" : "", (unsigned)g_i2cErr);
    usart_print(buf);
  }

  // ---- Auto-sleep: lama tanpa aktivitas, dan tidak sedang alarm aktif ----
  bool alarmActive = (state == ST_FULL) && !muted;
  if (g_idleMs >= SLEEP_TIMEOUT_MS && !alarmActive) enter_sleep();
}
