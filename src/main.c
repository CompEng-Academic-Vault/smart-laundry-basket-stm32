#include <Arduino.h>
#include <stdio.h>

#define SLEEP_TIMEOUT_MS  10000UL
#define DEBOUNCE_MS       50UL
#define ADC_PERIOD_MS     50UL
#define MID_PCT           50
#define WARN_ON_PCT       80
#define WARN_OFF_PCT      75
#define MULAI_BUZZ_MS     600UL
#define FULL_BLINK_MS     250UL
#define LCD_ADDR          0x27
#define PWM_ARR           999
#define BUZZER_DUTY       500
#define I2C_TIMEOUT       60000UL

volatile uint32_t g_ms      = 0;
volatile uint32_t g_idleMs  = 0;
volatile uint8_t  f_adc     = 0;
volatile uint8_t  f_mute    = 0;
volatile uint8_t  f_wake    = 0;
volatile uint32_t g_last0   = 0;
volatile uint32_t g_last1   = 0;
volatile uint16_t g_i2cErr  = 0;

static void tim2_isr(void) {
  if (TIM2->SR & TIM_SR_UIF) {
    TIM2->SR &= ~TIM_SR_UIF;
    g_ms = g_ms + 1;
    g_idleMs = g_idleMs + 1;
    if ((g_ms % ADC_PERIOD_MS) == 0) f_adc = 1;
  }
}

static inline void button_isr(volatile uint32_t *last, uint32_t pinMask, volatile uint8_t *flag) {
  uint32_t now = g_ms;
  if ((now - *last) >= DEBOUNCE_MS) {
    if (!(GPIOB->IDR & pinMask)) *flag = 1;
  }
  *last = now;
}

static void exti0_isr(void) {
  if (EXTI->PR & EXTI_PR_PR0) {
    EXTI->PR = EXTI_PR_PR0;
    button_isr(&g_last0, GPIO_IDR_IDR0, &f_mute);
  }
}

static void exti1_isr(void) {
  if (EXTI->PR & EXTI_PR_PR1) {
    EXTI->PR = EXTI_PR_PR1;
    button_isr(&g_last1, GPIO_IDR_IDR1, &f_wake);
  }
}

#define VTABLE_ENTRIES 76
__attribute__((aligned(512))) static uint32_t g_vtable[128];

static void vector_remap(void) {
  const uint32_t *src = (const uint32_t *)SCB->VTOR;
  __disable_irq();
  for (uint32_t i = 0; i < VTABLE_ENTRIES; i++) g_vtable[i] = src[i];
  g_vtable[16 + TIM2_IRQn]  = (uint32_t)&tim2_isr;
  g_vtable[16 + EXTI0_IRQn] = (uint32_t)&exti0_isr;
  g_vtable[16 + EXTI1_IRQn] = (uint32_t)&exti1_isr;
  __DMB();
  SCB->VTOR = (uint32_t)g_vtable;
  __DSB();
  __ISB();
  __enable_irq();
}

static void delay_ms(uint32_t ms) {
  uint32_t s = g_ms;
  while ((g_ms - s) < ms) { }
}

static void gpio_clock_init(void) {
  RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN |
                  RCC_APB2ENR_AFIOEN | RCC_APB2ENR_ADC1EN | RCC_APB2ENR_USART1EN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_I2C1EN;

  GPIOA->CRL &= ~((0xFUL << 0) | (0xFUL << 24) | (0xFUL << 28));
  GPIOA->CRL |=  ((0x0UL << 0) | (0xAUL << 24) | (0xAUL << 28));
  GPIOA->CRH &= ~((0xFUL << 4) | (0xFUL << 8));
  GPIOA->CRH |=  ((0xAUL << 4) | (0x4UL << 8));

  GPIOB->CRL &= ~((0xFUL << 0) | (0xFUL << 4) | (0xFUL << 24) | (0xFUL << 28));
  GPIOB->CRL |=  ((0x8UL << 0) | (0x8UL << 4) | (0xFUL << 24) | (0xFUL << 28));
  GPIOB->ODR |= (1UL << 0) | (1UL << 1);

  GPIOC->CRH &= ~(0xFUL << 20);
  GPIOC->CRH |=  (0x2UL << 20);
  GPIOC->ODR |= (1UL << 13);
}

static void tim2_init(void) {
  TIM2->PSC  = 71;
  TIM2->ARR  = 999;
  TIM2->DIER = TIM_DIER_UIE;
  TIM2->EGR  = TIM_EGR_UG;
  TIM2->SR   = 0;
  TIM2->CR1  = TIM_CR1_CEN;
  NVIC_EnableIRQ(TIM2_IRQn);
}

static void tim3_pwm_init(void) {
  TIM3->PSC   = 71;
  TIM3->ARR   = PWM_ARR;
  TIM3->CCMR1 = (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1PE) |
                (TIM_CCMR1_OC2M_1 | TIM_CCMR1_OC2M_2 | TIM_CCMR1_OC2PE);
  TIM3->CCR1  = 0;
  TIM3->CCR2  = 0;
  TIM3->CCER  = TIM_CCER_CC1E | TIM_CCER_CC2E;
  TIM3->CR1   = TIM_CR1_ARPE;
  TIM3->EGR   = TIM_EGR_UG;
  TIM3->CR1  |= TIM_CR1_CEN;
}

static void exti_init(void) {
  AFIO->EXTICR[0] = (AFIO->EXTICR[0] & ~0x00FFUL) | 0x0011UL;
  EXTI->IMR  |= EXTI_IMR_MR0  | EXTI_IMR_MR1;
  EXTI->FTSR |= EXTI_FTSR_TR0 | EXTI_FTSR_TR1;
  EXTI->RTSR |= EXTI_RTSR_TR0 | EXTI_RTSR_TR1;
  EXTI->PR    = EXTI_PR_PR0 | EXTI_PR_PR1;
  NVIC_EnableIRQ(EXTI0_IRQn);
  NVIC_EnableIRQ(EXTI1_IRQn);
}

static void adc_init(void) {
  RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_ADCPRE) | RCC_CFGR_ADCPRE_DIV6;
  ADC1->SMPR2 = (ADC1->SMPR2 & ~ADC_SMPR2_SMP0) | (5UL << 0);
  ADC1->SQR1  = 0;
  ADC1->SQR3  = 0;
  ADC1->CR2   = ADC_CR2_ADON;
  delay_ms(2);
  uint32_t t;
  ADC1->CR2 |= ADC_CR2_RSTCAL;
  t = 100000; while ((ADC1->CR2 & ADC_CR2_RSTCAL) && --t) { }
  ADC1->CR2 |= ADC_CR2_CAL;
  t = 100000; while ((ADC1->CR2 & ADC_CR2_CAL) && --t) { }
  ADC1->CR2 |= ADC_CR2_EXTSEL | ADC_CR2_EXTTRIG;
}

static uint16_t adc_read(void) {
  ADC1->CR2 |= ADC_CR2_SWSTART;
  uint32_t t = 200000;
  while (!(ADC1->SR & ADC_SR_EOC) && --t) { }
  return (uint16_t)(ADC1->DR & 0x0FFF);
}

static void usart_init(void) {
  USART1->BRR = 625;
  USART1->CR1 = USART_CR1_UE | USART_CR1_TE;
}

static void usart_print(const char *s) {
  while (*s) {
    uint32_t t = 100000;
    while (!(USART1->SR & USART_SR_TXE) && --t) { }
    USART1->DR = (uint8_t)*s++;
  }
}

static void i2c_init(void) {
  I2C1->CR1   = I2C_CR1_SWRST;
  I2C1->CR1   = 0;
  I2C1->CR2   = 36;
  I2C1->CCR   = 180;
  I2C1->TRISE = 37;
  I2C1->CR1   = I2C_CR1_PE;
}

#define I2C_WAIT(cond) { t = I2C_TIMEOUT; while (!(cond) && --t) { } if (!t) goto fail; }

static bool i2c_write_buf(const uint8_t *d, uint8_t n) {
  uint32_t t;
  uint8_t i;

  I2C_WAIT(!(I2C1->SR2 & I2C_SR2_BUSY));
  I2C1->CR1 |= I2C_CR1_START;
  I2C_WAIT(I2C1->SR1 & I2C_SR1_SB);

  I2C1->DR = (uint8_t)(LCD_ADDR << 1);
  t = I2C_TIMEOUT;
  while (!(I2C1->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF)) && --t) { }
  if (!t || (I2C1->SR1 & I2C_SR1_AF)) goto fail;
  (void)I2C1->SR1; (void)I2C1->SR2;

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

#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08
static uint8_t g_bl = LCD_BL;

static void lcd_nibble_raw(uint8_t nib) {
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
  lcd_nibble_raw(0x20); delay_ms(1);
  lcd_cmd(0x28);
  lcd_cmd(0x0C);
  lcd_cmd(0x01); delay_ms(3);
  lcd_cmd(0x06);
}

static void lcd_backlight(bool on) {
  g_bl = on ? LCD_BL : 0;
  uint8_t b = g_bl;
  i2c_write_buf(&b, 1);
}

static void lcd_line(uint8_t row, const char *s) {
  lcd_cmd((uint8_t)(0x80 | (row ? 0x40 : 0x00)));
  bool end = false;
  for (uint8_t i = 0; i < 16; i++) {
    if (!end && s[i] == '\0') end = true;
    lcd_data(end ? ' ' : (uint8_t)s[i]);
  }
}

enum { ST_AMAN = 0, ST_MULAI = 1, ST_FULL = 2 };
static const char *STATUS_TXT[] = { "AMAN", "HAMPIR PENUH", "FULL! CUCI" };

static uint16_t samples[8];
static uint8_t  sIdx = 0;
static uint8_t  state = ST_AMAN;
static bool     sleeping = false;
static uint8_t  pct = 0;
static uint16_t kg100 = 0;
static uint16_t avgAdc = 0;
static uint8_t  idleRefPct = 0;
static bool     needDraw = true;
static uint32_t lastLog = 0;
static uint8_t  buzzMode = 0;
static uint32_t buzzStart = 0;
static uint32_t buzzUntil = 0;

static void draw_main(void) {
  char l0[24];
  snprintf(l0, sizeof(l0), "Isi:%3u%% %u.%02ukg", (unsigned)pct, (unsigned)(kg100 / 100), (unsigned)(kg100 % 100));
  lcd_line(0, l0);
  lcd_line(1, STATUS_TXT[state]);
}

static void update_led(void) {
  uint16_t duty = 0;
  if (state == ST_MULAI) {
    int p = (int)pct - MID_PCT;
    if (p < 0) p = 0;
    if (p > 29) p = 29;
    duty = (uint16_t)((20 + (p * 40) / 29) * 10);
  } else if (state == ST_FULL) {
    duty = (((g_ms / FULL_BLINK_MS) & 1UL) == 0) ? (PWM_ARR + 1) : 0;
  }
  TIM3->CCR1 = duty;
}

static void update_buzzer(void) {
  if (buzzMode == 0 || (buzzMode == 1 && (int32_t)(buzzUntil - g_ms) <= 0)) {
    buzzMode = 0;
    TIM3->CCR2 = 0;
    return;
  }

  uint32_t elapsed = g_ms - buzzStart;
  bool on = false;

  if (buzzMode == 1) {
    uint32_t phase = elapsed % 150UL;
    on = (phase < 70UL);
  } else if (buzzMode == 2) {
    uint32_t phase = elapsed % 700UL;
    on = (phase < 120UL) || (phase >= 200UL && phase < 320UL);
  }

  TIM3->CCR2 = on ? BUZZER_DUTY : 0;
}

static void enter_sleep(void) {
  sleeping = true;
  buzzMode = 0;
  buzzUntil = 0;
  TIM3->CCR1 = 0;
  TIM3->CCR2 = 0;
  GPIOC->ODR |= (1UL << 13);
  lcd_cmd(0x08);
  lcd_backlight(false);
  usart_print("[SLEEP]\r\n");
}

static void wake_up(void) {
  sleeping = false;
  g_idleMs = 0;
  lcd_backlight(true);
  lcd_cmd(0x0C);
  needDraw = true;
  usart_print("[WAKE]\r\n");
}

void setup() {
  vector_remap();
  gpio_clock_init();
  tim2_init();
  tim3_pwm_init();
  exti_init();
  usart_init();
  i2c_init();
  adc_init();
  lcd_init();

  uint16_t first = adc_read();
  for (uint8_t i = 0; i < 8; i++) samples[i] = first;
  idleRefPct = (uint8_t)((first * 100UL + 2047UL) / 4095UL);
  usart_print("Smart Laundry Basket siap\r\n");
}

void loop() {
  if (f_wake) {
    f_wake = 0;
    g_idleMs = 0;
    if (sleeping) wake_up();
    else          { needDraw = true; usart_print("[TIMBANG]\r\n"); }
  }

  if (f_mute) {
    f_mute = 0;
    if (!sleeping) {
      g_idleMs = 0;
      if (buzzMode != 0) {
        buzzMode = 0;
        buzzUntil = 0;
        TIM3->CCR2 = 0;
        usart_print("[MUTE]\r\n");
      }
    }
  }

  if (f_adc) {
    f_adc = 0;
    samples[sIdx] = adc_read();
    sIdx = (sIdx + 1) & 7;
    uint32_t sum = 0;
    for (uint8_t i = 0; i < 8; i++) sum += samples[i];
    avgAdc = (uint16_t)(sum >> 3);

    uint8_t  newPct = (uint8_t)((avgAdc * 100UL + 2047UL) / 4095UL);
    uint16_t newKg  = (uint16_t)((avgAdc * 500UL + 2047UL) / 4095UL);

    int diff = (int)newPct - (int)idleRefPct;
    if (diff < 0) diff = -diff;
    if (diff >= 2) {
      idleRefPct = newPct;
      g_idleMs = 0;
      if (sleeping) wake_up();
    }

    if (!sleeping) {
      uint8_t newState;
      if (state == ST_FULL) {
        if (newPct < WARN_OFF_PCT) newState = (newPct >= MID_PCT) ? ST_MULAI : ST_AMAN;
        else                       newState = ST_FULL;
      } else {
        if (newPct >= WARN_ON_PCT)  newState = ST_FULL;
        else if (newPct >= MID_PCT) newState = ST_MULAI;
        else                        newState = ST_AMAN;
      }

      if (newState != state) {
        g_idleMs = 0;
        idleRefPct = newPct;
        buzzStart = g_ms;
        if (newState == ST_MULAI) {
          buzzMode  = 1;
          buzzUntil = g_ms + MULAI_BUZZ_MS;
        } else if (newState == ST_FULL) {
          buzzMode  = 2;
          buzzUntil = 0;
        } else {
          buzzMode  = 0;
          buzzUntil = 0;
        }
      }

      if (newPct != pct || newState != state || newKg != kg100) needDraw = true;
      pct = newPct; kg100 = newKg; state = newState;
    }
  }

  if (sleeping) {
    __WFI();
    return;
  }

  update_led();
  update_buzzer();

  if ((g_ms / 500UL) & 1UL) GPIOC->ODR &= ~(1UL << 13);
  else                      GPIOC->ODR |=  (1UL << 13);

  if (needDraw) { needDraw = false; draw_main(); }

  if ((g_ms - lastLog) >= 1000UL) {
    lastLog = g_ms;
    char buf[80];
    snprintf(buf, sizeof(buf), "ADC=%u  %u%%  %u.%02ukg  %s  idle=%lus  I2C_err=%u\r\n",
             (unsigned)avgAdc, (unsigned)pct, (unsigned)(kg100 / 100), (unsigned)(kg100 % 100),
             STATUS_TXT[state], (unsigned long)(g_idleMs / 1000UL), (unsigned)g_i2cErr);
    usart_print(buf);
  }

  if (buzzMode != 0) g_idleMs = 0;
  if (g_idleMs >= SLEEP_TIMEOUT_MS) enter_sleep();
}
