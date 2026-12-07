# Smart Laundry Basket: Sistem Pemantau Kapasitas dan Durasi Tumpukan Cucian Berbasis Register STM32

Prototipe sistem tertanam (*embedded system*) berbasis mikrokontroler **STM32F103C8T6 (Blue Pill)** untuk memantau tingkat kepenuhan dan durasi penyimpanan pakaian kotor pada keranjang cucian secara waktu nyata (*real-time*). Proyek ini dikembangkan untuk memenuhi Tugas Besar mata kuliah **Mikroprosesor dan Antarmuka** dengan pendekatan pemrograman *peripheral* berbasis register.

---

## 📋 Latar Belakang & Tujuan

Pakaian kotor di lingkungan kos maupun rumah tangga sering kali menumpuk tanpa disadari hingga melebihi kapasitas keranjang atau tertinggal terlalu lama hingga menimbulkan bau dan jamur. **Smart Laundry Basket** hadir sebagai asisten pengingat fisik yang menggabungkan dua parameter utama:

1. **Simulasi Kapasitas/Beban (`0%–100%`)**: Mendeteksi tingkat kepenuhan keranjang menggunakan sinyal analog (*potentiometer*) melalui **ADC**.
2. **Durasi Penyimpanan**: Menghitung lama waktu tumpukan pakaian berada di dalam keranjang menggunakan **Timer** internal.

Sistem akan memberikan peringatan visual bertahap melalui **PWM** (LED indikator) serta peringatan audio (*buzzer*) apabila kapasitas melewati ambang batas (`≥ 80%`) atau durasi penyimpanan melebihi batas aman, lengkap dengan tampilan status melalui **Komunikasi Serial (I2C LCD 16x2)**.

---

## ⚙️ Fitur Utama & Kesesuaian Rubrik

| Fitur Sistem | Implementasi Teknis (STM32F103) | Fungsi pada Alat |
| :--- | :--- | :--- |
| **Pemantauan Kapasitas** | **ADC** (`ADC1` pada `PA0`, 12-bit `0–4095` -> `0%–100%`) | Membaca simulasi beban/kepenuhan keranjang dari *potentiometer*. |
| **Penghitung Durasi** | **Timer** (`TIM2`) berbasis register (+ *Demo Speed Mode*) | Menghitung lama pakaian menumpuk sejak keranjang mulai terisi. |
| **Kontrol Aksi Cepat** | **GPIO & EXTI (`EXTI0` `PB0`, `EXTI1` `PB1`)** + *Debouncing* | Menangani tombol **Reset/Kosongkan** (mengembalikan hitungan ke nol) dan tombol **Mute/Snooze** (mematikan bunyi *buzzer* sementara). |
| **Indikator Peringatan** | **PWM (`TIM3` pada `PA6` & `PA7`)** | Mengatur intensitas kecerahan LED peringatan secara bertahap serta mengontrol bunyi *buzzer*. |
| **Antarmuka Monitoring** | **Komunikasi Serial (`I2C1` `PB6`/`PB7` -> LCD 16x2 PCF8574)** | Menampilkan persentase kapasitas, durasi menumpuk, dan status kondisi (`AMAN`, `MULAI TERISI`, `FULL! CUCI`, `KELAMAAN!`, `FULL & LAMA!`). |

---

## 📌 Pemetaan Pin & Jalur Daya (`STM32F103C8T6` Blue Pill)

* **Pin Sinyal & Kontrol:**
  * `PB7` (`SDA`) & `PB6` (`SCL`): Modul LCD 16x2 I2C (`I2C1`)
  * `PA0`: Potensiometer 10 kΩ (`ADC1`, pembacaan kapasitas `0–100%`)
  * `PA6`: LED merah + resistor `220 Ω` (`PWM`)
  * `PA7`: *Buzzer*
  * `PB0`: *Push Button* Reset (`Interrupt` / `EXTI0`)
  * `PB1`: *Push Button* Mute (`Interrupt` / `EXTI1`)
* **Jalur Daya:**
  * `5V`: LCD 16x2 I2C
  * `3V3`: Potensiometer 10 kΩ
  * `GND`: Bersama ke LCD 16x2 I2C, *Buzzer*, LED, Potensiometer 10 kΩ, dan kedua *Push Button* (`Mute` & `Reset`)

---

## 🎯 Pemetaan Poin Penilaian & Implementasi Teknis

1. **Serial Komunikasi (20%):** `I2C1` ke modul ekspander `PCF8574` LCD 16x2 melalui pin `PB6` (`SCL`) dan `PB7` (`SDA`).
2. **Timer & Interrupts (40%):** `TIM2` (penghitung durasi tumpukan) & `TIM3` (pembangkit PWM) ditambah `EXTI0` (`PB0` Reset), `EXTI1` (`PB1` Mute), serta *timer interrupt* (`TIM2_IRQHandler`).
3. **Kode Berbasis Register (30%):** Konfigurasi langsung register CMSIS `STM32F103` (`RCC`, `GPIOA/B`, `AFIO`, `EXTI`, `ADC1`, `TIM2`, `TIM3`, `I2C1`) tanpa *library* tingkat tinggi.
4. **ADC & PWM (10% nilai tambah):** `ADC1` di `PA0` untuk pembacaan potensiometer skala `0–100%` dan `TIM3` PWM di `PA6` (LED indikator) serta `PA7` (*active buzzer*).
5. **Presentasi & Dokumentasi (10%):** Skematik rangkaian (`docs/wiring_diagram.png`), penjelasan kode register (`docs/register_map.md`), panduan penggunaan (`docs/user_guide.md`), dan demonstrasi alat.

---

## 🛠️ Daftar Komponen Perangkat Keras (*Hardware*)

* **Mikrokontroler**: STM32F103C8T6 (*Blue Pill*)
* **Programmer/Debugger**: ST-Link V2
* **Input Analog**: 1x *Potentiometer* `10 kΩ` (`B10K`, simulasi kapasitas cucian)
* **Input Digital**: 2x *Push Button* (*Tactile Switch* untuk `RESET` dan `MUTE`)
* **Output Indikator**: 1x LED Merah 5 mm (indikator PWM) + Resistor `220 Ω` `1/4 W`, 1x *Active Buzzer* 3V/3.3V
* **Display / Serial**: Modul LCD 16x2 + I2C Backpack (`PCF8574`)
* **Pendukung & *Enclosure***: *Breadboard*, PCB bolong (*perfboard* untuk perakitan final), kabel *jumper*, *project box* hitam (X4/X5), dan keranjang cucian mini dengan panel kontrol depan

---

## 📁 Struktur Repositori & Fungsi Tiap Folder/File

```text
smart-laundry-basket-stm32/
├── README.md                           # Dokumentasi utama proyek, fitur, rubrik, dan alur demo
├── src/                                # Kode sumber C berbasis register STM32F103C8T6
│   ├── main.c                          # Integrasi seluruh modul, inisialisasi sistem, & state machine prioritas
│   ├── adc_potentiometer.c             # Implementasi driver register RCC & ADC1 (PA0) untuk konversi kapasitas 0–100%
│   ├── adc_potentiometer.h             # Deklarasi fungsi & konstanta ambang batas pembacaan ADC potensiometer
│   ├── exti_buttons.c                  # Implementasi GPIO, AFIO, NVIC, ISR EXTI0 (PB0) & EXTI1 (PB1), serta debouncing
│   ├── exti_buttons.h                  # Deklarasi fungsi inisialisasi & flag status tombol Reset dan Mute
│   ├── timer_pwm.c                     # Implementasi register TIM2 (penghitung durasi) & TIM3 PWM (LED PA6 & Buzzer PA7)
│   ├── timer_pwm.h                     # Deklarasi fungsi pewaktuan, demo speed, & pengaturan duty cycle PWM
│   ├── serial_comm.c                   # Implementasi register I2C1 (PB6/PB7) & driver tampilan LCD 16x2 (PCF8574)
│   └── serial_comm.h                   # Deklarasi fungsi inisialisasi I2C/LCD serta pemformatan tampilan status
├── docs/                               # Dokumentasi teknis, evaluasi progres, & panduan penggunaan
│   ├── Template Checkpoint Ringkas.md  # Template laporan progres mingguan & evaluasi checkpoint antar-anggota tim
│   ├── pinout_stm32f103.md             # Peta alokasi pin STM32F103C8T6 beserta fungsi peripheral tiap jalur
│   ├── register_map.md                 # Rincian bit & konfigurasi register (RCC, GPIO, AFIO, EXTI, TIM, ADC, I2C)
│   ├── wiring_diagram.png              # Diagram skematik rangkaian pin-to-pin perangkat keras
│   └── user_guide.md                   # Panduan pengoperasian alat, skenario uji, & langkah troubleshooting
└── hardware/                           # Catatan perakitan fisik, desain panel, & aset visual enclosure
    ├── enclosure_notes.md              # Spesifikasi ukuran project box, tata letak panel depan, & pemasangan ke keranjang
    └── assets/                         # Kumpulan gambar referensi perakitan & rancangan fisik perangkat keras
        ├── assembly_guide_6_steps.jpg  # Panduan visual 6 langkah perakitan komponen ke panel & project box
        ├── blueprint_wiring.jpg        # Gambar referensi tata letak kabel & penempatan komponen di dalam boks
        └── prototype_overview.jpg      # Ilustrasi tampak keseluruhan integrasi project box pada keranjang mini
```

---

## 👥 Pembagian Tugas Tim (Kelompok 1)

| Anggota | Sub-Sistem / Modul | Tanggung Jawab Utama | Branch Kerja |
| :--- | :--- | :--- | :--- |
| **Alya** | Input & Interupsi | Konfigurasi register ADC (potentiometer 0–100%), GPIO & EXTI (interrupt tombol RESET & MUTE), serta debouncing. | `feat/adc-exti` |
| **Andra** | Pewaktuan & Indikator | Konfigurasi register Timer durasi tumpukan (normal & percepatan demo), kontrol PWM LED peringatan, dan buzzer. | `feat/timer-pwm` |
| **Tito** | Serial, Integrasi & Fisik | Konfigurasi komunikasi serial (I2C1 LCD 16x2), penggabungan modul di `main.c`, perakitan keranjang fisik, dan dokumentasi. | `feat/serial-ui` |

---

## 🚀 Alur Kerja & Cara Pengujian Singkat

* **Inisialisasi:** Nyalakan sistem; layar LCD 16x2 I2C menunjukkan kapasitas `0%`, durasi `00`, dan status `AMAN` (LED redup/mati).
* **Simulasi Pengisian:** Putar kenop potensiometer untuk menaikkan kapasitas (`> 0%`). Timer durasi tumpukan (`TIM2`) otomatis mulai berjalan.
* **Pemicu Peringatan:**
  * **Batas Kapasitas:** Putar potensiometer hingga mencapai `≥ 80%`. Status berubah menjadi `FULL! CUCI`, kecerahan LED PWM (`PA6`) meningkat, dan *buzzer* (`PA7`) berbunyi.
  * **Batas Waktu:** Biarkan *timer* berjalan (menggunakan mode percepatan waktu saat demo) hingga melewati batas durasi aman. Status berubah menjadi `KELAMAAN!` (atau `FULL & LAMA!`) dan alarm aktif.
* **Aksi Pengguna (Interrupt):**
  * Tekan tombol **MUTE** (`PB1` / `EXTI1`) untuk mematikan bunyi *buzzer* sementara tanpa menghapus status peringatan di layar/LED.
  * Tekan tombol **RESET** (`PB0` / `EXTI0`) setelah simulasi pakaian dikeluarkan untuk mengembalikan durasi dan status sistem ke kondisi awal (`AMAN`).

---

## 💡 Catatan Presentasi & Demo

* **Mode Percepatan Waktu (`DURATION_MAX_DEMO_SEC = 30U`):** Nilai 30 detik di kode adalah batas percepatan waktu khusus demo presentasi (bukan batas penggunaan harian nyata 72 jam / 3 hari) agar transisi status ke `KELAMAAN!` dapat terlihat langsung di depan dosen.
* **Perakitan Perangkat Keras:** Tahap uji coba awal dilakukan di *breadboard*, sedangkan prototipe final disolder rapi menggunakan minimal PCB bolong di dalam *project box*.

---

## 📅 Linimasa Pengerjaan (W11 – W14)

* **W11 (22 – 28 Nov 2026):** Pengajuan judul, penguncian pinout, persiapan repositori GitHub, dan pengadaan komponen.
* **W12 (29 Nov – 5 Des 2026):** Pengembangan dan pengujian tiap modul secara terpisah berbasis register pada *branch* masing-masing.
* **W13 (6 – 12 Des 2026):** *Merge* kode ke *branch* `main`, integrasi *state machine* prioritas, serta perakitan perangkat keras pada PCB bolong dan keranjang mini.
* **W14 (13 – 19 Des 2026):** Pengujian menyeluruh, finalisasi dokumentasi teknis (`register_map.md`, `wiring_diagram.png`), dan presentasi akhir.
