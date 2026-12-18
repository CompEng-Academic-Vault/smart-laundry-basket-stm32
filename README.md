# Smart Laundry Basket: Sistem Pemantau Berat dan Kapasitas Cucian dengan Mode Auto-Sleep Berbasis Register STM32

Prototipe sistem tertanam (*embedded system*) berbasis mikrokontroler **STM32F103C8T6 (Blue Pill)** untuk memantau tingkat kepenuhan dan durasi penyimpanan pakaian kotor pada keranjang cucian secara waktu nyata (*real-time*). Proyek ini dikembangkan untuk memenuhi Tugas Besar mata kuliah **Mikroprosesor dan Antarmuka** (CLO3) dengan pendekatan pemrograman *peripheral* berbasis register (CMSIS).

---

## 📋 Latar Belakang & Tujuan

Pakaian kotor di lingkungan kos maupun rumah tangga sering kali menumpuk tanpa disadari hingga melebihi kapasitas keranjang atau tertinggal terlalu lama hingga menimbulkan bau dan jamur. **Smart Laundry Basket** hadir sebagai asisten pengingat fisik yang menggabungkan dua parameter utama:

1. **Simulasi Kapasitas/Beban (`0%–100%` / `0,00–5,00 kg`)**: Mendeteksi tingkat kepenuhan keranjang menggunakan sinyal analog (*potentiometer* `100 kΩ` yang dimodelkan setara *load cell* 5 kg) melalui **ADC**.
2. **Pewaktuan (*Timer*) & Manajemen Daya**: Mengatur pewaktuan sistem serta mode *auto-sleep* (`__WFI()`) setelah **10 detik** tanpa aktivitas menggunakan **Timer** internal (`TIM2`).

Sistem memberikan peringatan visual bertahap melalui **PWM** (`TIM3` pada LED indikator) serta peringatan audio (*buzzer*) apabila kapasitas melewati ambang batas (`≥ 80%`), lengkap dengan tampilan status melalui **Komunikasi Serial (`I2C1` LCD 16x2 PCF8574, alamat `0x27`)**.

---

## ⚙️ Fitur Utama & Kesesuaian Rubrik

| Fitur Sistem | Implementasi Teknis (STM32F103) | Fungsi pada Alat |
| :--- | :--- | :--- |
| **Pemantauan Kapasitas** | **ADC** (`ADC1` pada `PA0`, 12-bit, *moving average* 8 sampel -> `0%–100%`) | Membaca simulasi beban/kepenuhan keranjang (`0,00–5,00 kg`) dari *potentiometer*. |
| **Pewaktuan & Auto-Sleep** | **Timer** (`TIM2`, *tick* 1 ms) berbasis register | Mengatur *timeout* *auto-sleep* **10 detik** (`__WFI()`, ditahan saat `FULL! CUCI` belum di-*mute*). |
| **Kontrol Aksi Cepat** | **GPIO & EXTI (`EXTI0` `PB0`, `EXTI1` `PB1`)** + *debounce* 50 ms | Menangani tombol **MUTE** (`PB0`, menghentikan *buzzer* tanpa mematikan LED) serta tombol **WAKE** (`PB1`, membangunkan dari *sleep*). |
| **Indikator Peringatan** | **PWM (`TIM3` pada `PA6` & `PA7`)** | Mengatur pola LED merah (mati / tetap / kedip 250 ms) serta *active buzzer* sinkron. |
| **Antarmuka Monitoring** | **Komunikasi Serial (`I2C1` `PB6`/`PB7` -> LCD 16x2 PCF8574 `0x27`)** | Menampilkan persentase kapasitas, estimasi berat, dan 3 status (`AMAN`, `HAMPIR PENUH`, `FULL! CUCI`), serta kontrol *backlight* saat *sleep*. |

---

## 🚀 Rencana Pengembangan Lanjutan (*Next Level Up*)

Prototipe saat ini difokuskan pada pembuktian arsitektur kendali berbasis register, akurasi pemodelan kalibrasi sensor, dan efisiensi daya dengan biaya yang terukur. Apabila proyek ini dilanjutkan ke tahap produk fisik siap pakai di lingkungan kos maupun rumah tangga, pengembangan lanjutan (*next level up*) meliputi:

1. **Integrasi Sensor Berat Asli (*Load Cell* 5 kg) & Keranjang Cucian Fisik:** Mengganti potensiometer simulasi dengan sensor *strain gauge load cell* `5 kg` beserta penguat sinyal analog (`0–3,3 V` ke `PA0`) dan dudukan mekanis di bawah keranjang cucian.
2. **Sistem Catu Daya Mandiri Portabel:** Menambahkan sel baterai Li-Ion `18650` (`3,7 V`) dengan modul *charger*/step-up `5 V` agar beroperasi penuh tanpa bergantung pada kabel ST-Link/adaptor.
3. **Saklar Pemutus Daya Utama (*Rocker Switch* ON/OFF) & *Cold-Boot Hardening*:** Menambahkan saklar fisik pada jalur positif suplai serta *startup delay* / *re-init* I2C1 untuk mencegah huruf acak pada LCD setelah dimatikan lama.

---

## 📌 Pemetaan Pin & Jalur Daya (`STM32F103C8T6` Blue Pill)

* **Pin Sinyal & Kontrol:**
  * `PB7` (`SDA`) & `PB6` (`SCL`): Modul LCD 16x2 I2C (`I2C1`, alamat `0x27`)
  * `PA0`: Potensiometer `100 kΩ` (`ADC1_IN0`, simulasi `0–100%` / `0,00–5,00 kg`)
  * `PA6`: LED merah 5 mm + resistor `220 Ω` (`TIM3` PWM)
  * `PA7`: *Active Buzzer* (`TIM3` PWM)
  * `PB0`: *Push Button* `MUTE` (`EXTI0`, *debounce* 50 ms)
  * `PB1`: *Push Button* `WAKE` (`EXTI1`, *debounce* 50 ms)
  * `PC13`: LED *heartbeat* bawaan Blue Pill
* **Jalur Daya:**
  * `5V`: LCD 16x2 I2C (suplai USB ST-Link / adaptor 5V)
  * `3V3`: Potensiometer
  * `GND`: Bersama ke LCD 16x2 I2C, *Buzzer*, LED, Potensiometer, dan kedua *Push Button* (`PB0` & `PB1`)

---

## 🎯 Pemetaan Poin Penilaian & Implementasi Teknis

1. **Serial Komunikasi (20%):** `I2C1` ke modul ekspander `PCF8574` LCD 16x2 melalui pin `PB6` (`SCL`) dan `PB7` (`SDA`).
2. **Timer & Interrupts (40%):** `TIM2` (*tick* 1 ms & *auto-sleep* 10 detik) & `TIM3` (PWM) ditambah `EXTI0` (`PB0` Mute), `EXTI1` (`PB1` Wake), serta *timer interrupt* (`TIM2_IRQHandler`).
3. **Kode Berbasis Register (30%):** Konfigurasi langsung register CMSIS `STM32F103` (`RCC`, `GPIOA/B/C`, `AFIO`, `EXTI`, `ADC1`, `TIM2`, `TIM3`, `I2C1`).
4. **ADC & PWM (10% nilai tambah):** `ADC1` di `PA0` untuk pembacaan potensiometer skala `0–100%` dan `TIM3` PWM di `PA6` (LED indikator) serta `PA7` (*active buzzer*).
5. **Presentasi & Dokumentasi (10%):** Panduan perakitan, peta pin, register map, *user guide*, dan demonstrasi alat.

---

## 🛠️ Daftar Komponen Perangkat Keras (*Hardware*)

* **Mikrokontroler**: STM32F103C8T6 (*Blue Pill*)
* **Programmer/Debugger**: ST-Link V2
* **Input Analog**: 1x *Potentiometer* `100 kΩ`
* **Input Digital**: 2x *Push Button* (`PB0` Mute dan `PB1` Wake)
* **Output Indikator**: 1x LED Merah 5 mm + Resistor `220 Ω`, 1x *Active Buzzer*
* **Display / Serial**: Modul LCD 16x2 + I2C Backpack (`PCF8574`, `0x27`)
* **Pendukung & *Enclosure***: PCB bolong (*perfboard*), kabel *jumper*, kapasitor keramik `100 nF`, dan *project box* hitam (`X6`)

---

## 📁 Struktur Repositori & Fungsi Tiap Folder/File

```text
smart-laundry-basket-stm32/
├── README.md                                                 # Dokumentasi utama proyek, fitur, rubrik, roadmap, & struktur repo
├── src/                                                      # Berkas sumber / sketsa aktif di repo
│   ├── sketch.ino                                            # Kode/sketsa utama yang diperbarui di repositori
│   └── diagram.json                                          # Konfigurasi diagram rangkaian/simulasi
├── docs/                                                     # Dokumentasi teknis & panduan penggunaan
│   ├── Panduan Perakitan Fisik & Tata Letak PCB Bolong.md   # Panduan perakitan fisik & tata letak PCB bolong
│   ├── button_logic.md                                       # Mekanisme kontrol tombol & mode auto-sleep
│   ├── pinout_stm32f103.md                                   # Peta alokasi pin STM32F103C8T6
│   ├── range-potensio.md                                     # Acuan rentang potensiometer & titik uji
│   ├── register_map.md                                       # Rincian bit & konfigurasi register STM32F103
│   └── user_guide.md                                         # Panduan pengoperasian, uji, & troubleshooting
└── hardware/                                                 # Rancangan fisik, skematik, & bukti hasil uji enclosure
    ├── blueprint/                                            # Rancangan awal, skematik, & panduan rakitan
    │   ├── assembly_guide_6_steps.jpg                        # Panduan visual 6 langkah perakitan
    │   ├── prototype_overview.jpg                            # Tampak keseluruhan integrasi project box
    │   ├── skematik_easyeda.jpg                              # Skematik rangkaian di EasyEDA
    │   ├── skematik_wokwi.jpg                                # Skematik / simulasi rangkaian di Wokwi
    │   └── wiring.jpg                                        # Referensi tata letak kabel di dalam boks
    └── results/                                              # Dokumentasi hasil uji aktual pada panel LCD
        ├── lcd_aman.jpg                                      # Bukti tampilan LCD status AMAN
        ├── lcd_full_cuci.jpg                                 # Bukti tampilan LCD status FULL! CUCI
        └── lcd_hampir_penuh.jpg                              # Bukti tampilan LCD status HAMPIR PENUH
