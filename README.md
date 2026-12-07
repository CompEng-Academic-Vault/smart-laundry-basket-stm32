# Smart Laundry Basket: Sistem Pemantau Berat dan Kapasitas Cucian dengan Mode Auto-Sleep Berbasis Register STM32

Prototipe sistem tertanam (*embedded system*) berbasis mikrokontroler **STM32F103C8T6 (Blue Pill)** untuk memantau tingkat kepenuhan dan durasi penyimpanan pakaian kotor pada keranjang cucian secara waktu nyata (*real-time*). Proyek ini dikembangkan untuk memenuhi Tugas Besar mata kuliah **Mikroprosesor dan Antarmuka** dengan pendekatan pemrograman *peripheral* berbasis register.

---

## 📋 Latar Belakang & Tujuan

Pakaian kotor di lingkungan kos maupun rumah tangga sering kali menumpuk tanpa disadari hingga melebihi kapasitas keranjang atau tertinggal terlalu lama hingga menimbulkan bau dan jamur. **Smart Laundry Basket** hadir sebagai asisten pengingat fisik yang menggabungkan dua parameter utama:

1. **Simulasi Kapasitas/Beban (`0%–100%` / `0,00–5,00 kg`)**: Mendeteksi tingkat kepenuhan keranjang menggunakan sinyal analog (*potentiometer* yang dimodelkan setara *load cell* 5 kg) melalui **ADC**.
2. **Pewaktuan (*Timer*) & Manajemen Daya**: Mengatur pewaktuan sistem serta mode *auto-sleep/standby* menggunakan **Timer** internal (`TIM2`).

Sistem akan memberikan peringatan visual bertahap melalui **PWM** (LED indikator) serta peringatan audio (*buzzer*) apabila kapasitas melewati ambang batas (`≥ 80%` / `≥ 4,00 kg`), lengkap dengan tampilan status melalui **Komunikasi Serial (I2C LCD 16x2)**.

---

## ⚙️ Fitur Utama & Kesesuaian Rubrik

| Fitur Sistem | Implementasi Teknis (STM32F103) | Fungsi pada Alat |
| :--- | :--- | :--- |
| **Pemantauan Kapasitas** | **ADC** (`ADC1` pada `PA0`, 12-bit `0–4095` -> `0%–100%`) | Membaca simulasi beban/kepenuhan keranjang (`0,00–5,00 kg`) dari *potentiometer*. |
| **Pewaktuan & Auto-Sleep** | **Timer** (`TIM2`) berbasis register | Mengatur hitung mundur *auto-standby/sleep* agar hemat daya dan mencegah komponen panas. |
| **Kontrol Aksi Cepat** | **GPIO & EXTI (`EXTI0` `PB0`, `EXTI1` `PB1`)** + *Debouncing* | Menangani tombol multi-fungsi **Mute & Reset** (`PB0`) serta tombol **Wake / Timbang** (`PB1`) ala timbangan digital. |
| **Indikator Peringatan** | **PWM (`TIM3` pada `PA6` & `PA7`)** | Mengatur intensitas kecerahan LED peringatan secara bertahap serta mengontrol bunyi *buzzer*. |
| **Antarmuka Monitoring** | **Komunikasi Serial (`I2C1` `PB6`/`PB7` -> LCD 16x2 PCF8574)** | Menampilkan persentase kapasitas, estimasi berat/durasi, dan status kondisi (`AMAN`, `MULAI TERISI`, `FULL! CUCI`), serta kontrol *backlight* saat *sleep*. |

---

## 🚀 Rencana Pengembangan Lanjutan (*Next Level Up*)

Prototipe saat ini difokuskan pada pembuktian arsitektur kendali berbasis register, akurasi pemodelan kalibrasi sensor, dan efisiensi daya dengan biaya yang terukur. Apabila proyek ini dilanjutkan ke tahap produk fisik siap pakai di lingkungan kos maupun rumah tangga, pengembangan lanjutan (*next level up*) meliputi:

1. **Integrasi Sensor Berat Asli (*Load Cell* 5 kg) & Keranjang Cucian Fisik:**
   * Mengganti potensiometer simulasi dengan sensor berat *strain gauge load cell* berkapasitas `5 kg` (seperti tipe *parallel beam* TAL220B) beserta penguat sinyal analog (`0–3,3 V` ke `PA0`) dan dudukan mekanis di bawah keranjang pakaian sungguhan agar pengukuran massa berlangsung otomatis saat pakaian dimasukkan.
2. **Sistem Catu Daya Mandiri Portabel (Baterai Li-Ion `18650` + Modul Power Bank Mini):**
   * Menambahkan sel baterai isi ulang Li-Ion `18650` (`3,7 V`, kapasitas `2.200–2.600 mAh`) yang dipadukan dengan *Casing Power Bank Mini 1x 18650 DIY* (modul *charger* Type-C + *step-up* `5 V`) agar alat dapat beroperasi penuh secara nirkabel (*standalone*) tanpa bergantung pada kabel daya laptop/adaptor.
3. **Saklar Pemutus Daya Utama (*Rocker Switch* ON/OFF):**
   * Menambahkan saklar fisik *latching* (*rocker switch* 2-pin SPST) pada jalur positif suplai baterai untuk memutus aliran listrik secara total (`0 mA`) saat alat disimpan dalam jangka waktu lama atau saat keranjang sedang dibersihkan.

---

## 📌 Pemetaan Pin & Jalur Daya (`STM32F103C8T6` Blue Pill)

* **Pin Sinyal & Kontrol:**
  * `PB7` (`SDA`) & `PB6` (`SCL`): Modul LCD 16x2 I2C (`I2C1`)
  * `PA0`: Potensiometer (`ADC1`, simulasi kapasitas `0–100%` / `0,00–5,00 kg`)
  * `PA6`: LED merah + resistor `220 Ω` (`PWM`)
  * `PA7`: *Buzzer*
  * `PB0`: *Push Button* Multi-fungsi `MUTE` & `RESET` (`Interrupt` / `EXTI0`)
  * `PB1`: *Push Button* `WAKE / TIMBANG` (`Interrupt` / `EXTI1`)
* **Jalur Daya:**
  * `5V`: LCD 16x2 I2C (suplai USB ST-Link / adaptor 5V)
  * `3V3`: Potensiometer
  * `GND`: Bersama ke LCD 16x2 I2C, *Buzzer*, LED, Potensiometer, dan kedua *Push Button* (`PB0` & `PB1`)

---

## 🎯 Pemetaan Poin Penilaian & Implementasi Teknis

1. **Serial Komunikasi (20%):** `I2C1` ke modul ekspander `PCF8574` LCD 16x2 melalui pin `PB6` (`SCL`) dan `PB7` (`SDA`).
2. **Timer & Interrupts (40%):** `TIM2` (*auto-sleep/standby timer*) & `TIM3` (pembangkit PWM) ditambah `EXTI0` (`PB0` Mute/Reset), `EXTI1` (`PB1` Wake/Timbang), serta *timer interrupt* (`TIM2_IRQHandler`).
3. **Kode Berbasis Register (30%):** Konfigurasi langsung register CMSIS `STM32F103` (`RCC`, `GPIOA/B`, `AFIO`, `EXTI`, `ADC1`, `TIM2`, `TIM3`, `I2C1`) tanpa *library* tingkat tinggi.
4. **ADC & PWM (10% nilai tambah):** `ADC1` di `PA0` untuk pembacaan potensiometer skala `0–100%` dan `TIM3` PWM di `PA6` (LED indikator) serta `PA7` (*active buzzer*).
5. **Presentasi & Dokumentasi (10%):** Skematik rangkaian (`docs/wiring_diagram.png`), penjelasan kode register (`docs/register_map.md`), pemodelan kalibrasi sensor (`docs/sensor_calibration.md`), panduan penggunaan (`docs/user_guide.md`), dan demonstrasi alat.

---

## 🛠️ Daftar Komponen Perangkat Keras (*Hardware*)

* **Mikrokontroler**: STM32F103C8T6 (*Blue Pill*)
* **Programmer/Debugger**: ST-Link V2
* **Input Analog**: 1x *Potentiometer* `100 kΩ` (simulasi keluaran tegangan analog `0–3,3V` dari *Load Cell* 5 kg)
* **Input Digital**: 2x *Push Button* (*Tactile Switch* untuk `PB0` Mute/Reset dan `PB1` Wake/Timbang)
* **Output Indikator**: 1x LED Merah 5 mm (indikator PWM) + Resistor `220 Ω` `1/4 W`, 1x *Active Buzzer* 3V/3.3V
* **Display / Serial**: Modul LCD 16x2 + I2C Backpack (`PCF8574`)
* **Pendukung & *Enclosure***: *Breadboard*, PCB bolong (*perfboard* untuk perakitan final), kabel *jumper*, kapasitor keramik `100 nF` (filter *noise* ADC), dan *project box* hitam (`X6`)

---

## 📁 Struktur Repositori & Fungsi Tiap Folder/File

```text
smart-laundry-basket-stm32/
├── README.md                           # Dokumentasi utama proyek, fitur, rubrik, roadmap, & struktur repo
├── src/                                # Kode sumber C berbasis register STM32F103C8T6
│   ├── main.c                          # Integrasi seluruh modul, inisialisasi sistem, & state machine prioritas
│   ├── adc_potentiometer.c             # Implementasi driver register RCC & ADC1 (PA0) untuk konversi kapasitas 0–100%
│   ├── adc_potentiometer.h             # Deklarasi fungsi & konstanta ambang batas pembacaan ADC potensiometer
│   ├── exti_buttons.c                  # Implementasi GPIO, AFIO, NVIC, ISR EXTI0 (PB0) & EXTI1 (PB1), serta debouncing
│   ├── exti_buttons.h                  # Deklarasi fungsi inisialisasi & flag status tombol Mute/Reset dan Wake
│   ├── timer_pwm.c                     # Implementasi register TIM2 (auto-sleep/durasi) & TIM3 PWM (LED PA6 & Buzzer PA7)
│   ├── timer_pwm.h                     # Deklarasi fungsi pewaktuan, demo speed, & pengaturan duty cycle PWM
│   ├── serial_comm.c                   # Implementasi register I2C1 (PB6/PB7) & driver tampilan LCD 16x2 (PCF8574)
│   └── serial_comm.h                   # Deklarasi fungsi inisialisasi I2C/LCD serta pemformatan tampilan status
├── docs/                               # Dokumentasi teknis, evaluasi progres, & panduan penggunaan
│   ├── Template Checkpoint Ringkas.md  # Template laporan progres mingguan & evaluasi checkpoint antar-anggota tim
│   ├── pinout_stm32f103.md             # Peta alokasi pin STM32F103C8T6 beserta fungsi peripheral tiap jalur
│   ├── register_map.md                 # Rincian bit & konfigurasi register (RCC, GPIO, AFIO, EXTI, TIM, ADC, I2C)
│   ├── sensor_calibration.md           # Pemodelan matematis konversi ADC -> Volt -> Berat (kg) & jumlah pakaian
│   ├── testing_calibration_table.md    # Lembar acuan titik uji tegangan & ambang batas saat demonstrasi
│   ├── button_logic.md                 # Mekanisme kontrol tombol (konsep timbangan digital) & mode auto-sleep
│   ├── wiring_diagram.png              # Diagram skematik rangkaian pin-to-pin perangkat keras
│   └── user_guide.md                   # Panduan pengoperasian alat, skenario uji, & langkah troubleshooting
└── hardware/                           # Catatan perakitan fisik, desain panel, & aset visual enclosure
    ├── enclosure_notes.md              # Spesifikasi ukuran project box, tata letak panel depan, & penempatan komponen
    └── assets/                         # Kumpulan gambar referensi perakitan & rancangan fisik perangkat keras
        ├── assembly_guide_6_steps.jpg  # Panduan visual 6 langkah perakitan komponen ke panel & project box
        ├── blueprint_wiring.jpg        # Gambar referensi tata letak kabel & penempatan komponen di dalam boks
        └── prototype_overview.jpg      # Ilustrasi tampak keseluruhan integrasi project box pada enclosure
```

---

## 👥 Pembagian Tugas Tim (Kelompok 1)

| Anggota | Sub-Sistem / Modul | Tanggung Jawab Utama | Branch Kerja |
| :--- | :--- | :--- | :--- |
| **Alya** | Input & Interupsi | Konfigurasi register ADC (potentiometer 0–100% / 0–5 kg), GPIO & EXTI (interrupt tombol Mute/Reset & Wake), serta debouncing. | `feat/adc-exti` |
| **Andra** | Pewaktuan & Indikator | Konfigurasi register Timer (`TIM2` auto-sleep/durasi), kontrol PWM LED peringatan (`PA6`), dan buzzer (`PA7`). | `feat/timer-pwm` |
| **Tito** | Serial, Integrasi & Fisik | Konfigurasi komunikasi serial (I2C1 LCD 16x2 + kontrol *backlight*), penggabungan modul di `main.c`, perakitan pada PCB bolong/*project box*, dan dokumentasi. | `feat/serial-ui` |
