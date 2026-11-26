# Template Checkpoint & Troubleshooting — Smart Laundry Basket

Dokumen ini berisi template siap salin (*copy-paste*) untuk menjaga konsistensi konteks selama pengerjaan Tugas Besar **Smart Laundry Basket** (W11–W14) tanpa kehilangan detail teknis awal.

---

## 1. Template Checkpoint Ringkas (Tiap Ganti Fase / Minggu)

Gunakan template ini di *room chat* utama setiap kali masuk minggu baru (`W12`, `W13`, `W14`) atau saat mulai membahas sub-sistem baru:

```text
[CHECKPOINT TUBES MICRO — W__ | TANGGAL]
- Judul: Smart Laundry Basket: Sistem Pemantau Kapasitas dan Durasi Tumpukan Cucian Berbasis Register STM32 (Deadline: 19 Des 2026)
- Status Repo & ACC: [ACC dosen: Ya/Menunggu | Barang: Sudah beli/Belum | Serial dipilih: I2C LCD / UART]
- Pembagian PIC: [Nama A: ADC+EXTI | Nama B: Timer+PWM | Nama C: Serial+Enclosure/Integrasi]
- Pin Terkunci: PA0 (ADC1), PB0 (EXTI0 Reset), PB1 (EXTI1 Mute), PA6 (TIM3_CH1 LED), PA7 (TIM3_CH2 Buzzer), [PB6/PB7 I2C1 atau PA9/PA10 USART1]
- Progress & Kendala Saat Ini: [Tulis 1–2 kalimat kondisi terkini]
- Fokus Diskusi Hari Ini: [Tulis target spesifik yang mau dibahas]

[Tempelkan potongan kode/dokumen yang sedang dikerjakan di sini]
```

---

## 2. Template Prompt Buka *Chat* Baru (Khusus *Troubleshooting* *Error* / Register)

Buka *room chat* baru hanya saat menghadapi satu masalah teknis spesifik (misalnya *error build* atau register tidak merespons) agar analisis lebih fokus dan tidak menumpuk *log error* panjang di *chat* utama:

```text
Aku sedang mengerjakan proyek STM32F103C8T6 (Blue Pill) berbasis register untuk "Smart Laundry Basket".
Fokus masalah saat ini: [sebutkan singkat, misal: ADC1 di PA0 selalu terbaca 0 / EXTI1 terpanggil ganda / error kompilasi].

Konteks pin & peripheral terkait:
- MCU: STM32F103C8T6 (bahasa C, register-level)
- Pin relevan: [misal PA0 = ADC1_IN0, PB0/PB1 = EXTI0/1, PA6/PA7 = TIM3_CH1/2, PB6/PB7 = I2C1 atau PA9/PA10 = USART1]
- IDE / Toolchain: [misal STM32CubeIDE / Keil / arm-none-eabi-gcc + ST-Link]

Potongan kode / konfigurasi register saat ini:
```c
// Paste bagian kode yang bermasalah saja
```

Pesan error atau perilaku aktual vs. yang diharapkan:
- Ekspektasi: [apa yang seharusnya terjadi]
- Aktual: [apa yang terjadi / pesan error lengkap]

Bantu diagnosis penyebab paling mungkin dan beri perbaikan kode berbasis register yang ringkas.
```
