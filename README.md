# Smart Laundry Basket: Sistem Pemantau Kapasitas dan Durasi Tumpukan Cucian Berbasis Register STM32

Prototipe sistem tertanam (*embedded system*) berbasis mikrokontroler **STM32F103C8T6 (Blue Pill)** untuk memantau tingkat kepenuhan dan durasi penyimpanan pakaian kotor pada keranjang cucian secara waktu nyata (*real-time*). Proyek ini dikembangkan untuk memenuhi Tugas Besar mata kuliah **Mikroprosesor dan Antarmuka** dengan pendekatan pemrograman *peripheral* berbasis register.

---

## 📋 Latar Belakang & Tujuan

Pakaian kotor di lingkungan kos maupun rumah tangga sering kali menumpuk tanpa disadari hingga melebihi kapasitas keranjang atau tertinggal terlalu lama hingga menimbulkan bau dan jamur. **Smart Laundry Basket** hadir sebagai asisten pengingat fisik yang menggabungkan dua parameter utama:
1. **Simulasi Kapasitas/Beban (`0%–100%`)**: Mendeteksi tingkat kepenuhan keranjang menggunakan sinyal analog (*potentiometer*) melalui **ADC**.
2. **Durasi Penyimpanan**: Menghitung lama waktu tumpukan pakaian berada di dalam keranjang menggunakan **Timer** internal.

Sistem akan memberikan peringatan visual bertahap melalui **PWM** (LED indikator) serta peringatan audio (*buzzer*) apabila kapasitas melewati ambang batas (`≥ 80%`) atau durasi penyimpanan melebihi batas aman, lengkap dengan tampilan status melalui **Komunikasi Serial (UART / I2C LCD)**.

---

## ⚙️ Fitur Utama & Kesesuaian Rubrik

| Fitur Sistem | Implementasi Teknis (STM32F103) | Fungsi pada Alat |
| :--- | :--- | :--- |
| **Pemantauan Kapasitas** | **ADC** (12-bit, skala `0–4095` $\rightarrow$ `0%–100%`) | Membaca simulasi beban/kepenuhan keranjang dari *potentiometer*. |
| **Penghitung Durasi** | **Timer** berbasis register (+ *Demo Speed Mode*) | Menghitung lama pakaian menumpuk sejak keranjang mulai terisi. |
| **Kontrol Aksi Cepat** | **GPIO & EXTI (External Interrupt)** + *Debouncing* | Menangani tombol **Reset/Kosongkan** (mengembalikan hitungan ke nol) dan tombol **Mute/Snooze** (mematikan bunyi *buzzer* sementara). |
| **Indikator Peringatan** | **PWM** & Digital Output | Mengatur intensitas kecerahan/pola kedip LED peringatan secara bertahap serta mengaktifkan *buzzer*. |
| **Antarmuka Monitoring** | **Komunikasi Serial (UART / I2C LCD 16x2)** | Menampilkan persentase kapasitas, durasi menumpuk, dan status kondisi (`AMAN`, `PENUH`, `KELAMAAN`). |

---

## 🛠️ Daftar Komponen Perangkat Keras (*Hardware*)

* **Mikrokontroler**: STM32F103C8T6 (*Blue Pill*)
* **Programmer/Debugger**: ST-Link V2
* **Input Analog**: 1x *Potentiometer* $10\text{ k}\Omega$ (simulasi kapasitas cucian)
* **Input Digital**: 2x *Push Button* (*Tactile Switch* untuk `RESET` dan `MUTE`)
* **Output Indikator**: 1x LED (indikator PWM) + Resistor $220\Omega/330\Omega$, 1x *Buzzer*
* **Display / Serial**: Modul LCD 16x2 I2C (PCF8574) dan/atau USB-to-TTL (UART Serial Monitor)
* **Pendukung & *Enclosure***: *Breadboard*, kabel *jumper*, dan keranjang cucian mini dengan panel kontrol depan

---

## 📁 Struktur Repositori

```text
smart-laundry-basket-stm32/
├── README.md                   # Dokumentasi utama proyek
├── src/                        # Kode sumber C berbasis register STM32
│   ├── main.c                  # Integrasi sistem & state machine prioritas
│   ├── adc_potentiometer.c/.h  # Modul pembacaan kapasitas (ADC)
│   ├── exti_buttons.c/.h       # Modul tombol interrupt (EXTI) & debouncing
│   ├── timer_pwm.c/.h          # Modul pewaktuan (TIM) & indikator PWM
│   └── serial_comm.c/.h        # Modul komunikasi serial (UART / I2C)
├── docs/                       # Dokumentasi teknis & panduan
│   ├── pinout_stm32f103.md     # Peta konfigurasi pin STM32F103C8T6
│   ├── register_map.md         # Rincian konfigurasi register (RCC, GPIO, EXTI, TIM, ADC, Serial)
│   ├── wiring_diagram.png      # Skema rangkaian perangkat keras
│   └── user_guide.md           # Panduan penggunaan & skenario pengujian
└── hardware/                   # Catatan perakitan fisik & enclosure
    └── enclosure_notes.md      # Desain panel kontrol & wadah keranjang mini
```

---

## 👥 Pembagian Tugas Tim (Kelompok 1)

| Anggota | Sub-Sistem / Modul | Tanggung Jawab Utama | *Branch* Kerja |
| :--- | :--- | :--- | :--- |
| **Alya** | **Input & Interupsi** | Konfigurasi register ADC (*potentiometer* `0–100%`), GPIO & EXTI (*interrupt* tombol `RESET` & `MUTE`), serta *debouncing*. | `feat/adc-exti` |
| **Andra** | **Pewaktuan & Indikator** | Konfigurasi register Timer durasi tumpukan (normal & percepatan demo), kontrol PWM LED peringatan, dan *buzzer*. | `feat/timer-pwm` |
| **Tito** | **Serial, Integrasi & Fisik** | Konfigurasi komunikasi serial (UART/I2C LCD), penggabungan modul di `main.c`, perakitan keranjang fisik, dan dokumentasi. | `feat/serial-ui` |

---

## 🚀 Alur Kerja & Cara Pengujian Singkat

1. **Inisialisasi**: Nyalakan sistem; tampilan serial menunjukkan kapasitas `0%`, durasi `00`, dan status `AMAN` (LED redup/mati).
2. **Simulasi Pengisian**: Putar kenop *potentiometer* untuk menaikkan kapasitas (`> 0%`). *Timer* durasi tumpukan otomatis mulai berjalan.
3. **Pemicu Peringatan**:
   * **Batas Kapasitas**: Putar *potentiometer* hingga mencapai `≥ 80%`. Status berubah menjadi `PENUH`, kecerahan/kedip LED PWM meningkat, dan *buzzer* berbunyi.
   * **Batas Waktu**: Biarkan *timer* berjalan (menggunakan mode percepatan waktu saat demo) hingga melewati batas durasi aman. Status berubah menjadi `KELAMAAN` dan alarm aktif.
4. **Aksi Pengguna (*Interrupt*)**:
   * Tekan tombol **`MUTE`** untuk mematikan bunyi *buzzer* sementara tanpa menghapus status peringatan di layar/LED.
   * Tekan tombol **`RESET`** setelah simulasi pakaian dikeluarkan untuk mengembalikan durasi dan status sistem ke kondisi awal (`AMAN`).
  
## Catatan Presentasi & Demo
* **Mode Percepatan Waktu (`DURATION_MAX_DEMO_SEC = 30U`):** Nilai `30 detik` di kode adalah batas percepatan waktu khusus demo presentasi (bukan batas penggunaan harian nyata 72 jam / 3 hari) agar transisi status ke `KELAMAAN!` dapat terlihat langsung di depan dosen.

---

## 📅 Linimasa Pengerjaan (W11 – W14)

* **W11 (22 – 28 Nov 2026)**: Pengajuan judul, penguncian *pinout*, persiapan repositori GitHub, dan pengadaan komponen.
* **W12 (29 Nov – 5 Des 2026)**: Pengembangan dan pengujian tiap modul secara terpisah berbasis register pada *branch* masing-masing.
* **W13 (6 – 12 Des 2026)**: *Merge* kode ke *branch* `main`, integrasi *state machine* prioritas, dan perakitan perangkat keras pada keranjang mini.
* **W14 (13 – 19 Des 2026)**: Pengujian menyeluruh, finalisasi dokumentasi teknis (`register_map.md`, diagram rangkaian), dan presentasi akhir.
