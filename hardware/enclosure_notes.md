# Catatan Desain Fisik & Enclosure — Smart Laundry Basket

Dokumen ini mendokumentasikan rancangan dimensi keranjang baju mini, tata letak panel kontrol pada tutup *project box*, serta penempatan komponen internal untuk **Smart Laundry Basket** berbasis **STM32F103C8T6 (Blue Pill)** agar perakitan rapi, aman dari kabel longgar, dan mudah didemokan.

---

## 1. Referensi Visual & Panduan Perakitan

### A. Visualisasi Utuh Prototipe
![Visualisasi Prototipe Smart Laundry Basket](hardware/assets/prototype_overview.jpg)

### B. Panduan Perakitan 6 Langkah (Ala Instruksi LEGO)
![Panduan Perakitan 6 Langkah](hardware/assets/assembly_guide_6_steps.jpg)

### C. Diagram Blueprint & Skema Sambungan Internal
![Diagram Blueprint dan Wiring Internal](hardware/assets/blueprint_wiring.jpg)

> **Catatan Acuan Pin:** Diagram *blueprint* di atas berfungsi sebagai panduan tata letak fisik dan alur kabel internal. Acuan pemetaan pin dan register resmi mengikuti `docs/pinout_stm32f103.md` (`PA0` ADC1 Potensiometer, `PB0` EXTI0 `MUTE`, `PB1` EXTI1 `WAKE`, `PA6` TIM3_CH1 LED, `PA7` TIM3_CH2 Buzzer, serta `PB6` SCL & `PB7` SDA untuk I2C1 LCD).

---

## 2. Dimensi Wadah & Project Box Terpadu

* **Keranjang Baju Plastik Mini (Wadah Utama):**
  * Bentuk **persegi panjang** dengan sisi depan rata dan tegak, memiliki lubang kisi-kisi/anyaman yang kokoh, dan berbahan plastik PP tebal.
  * Ukuran target: sekitar **25–30 cm (panjang) × 18–22 cm (lebar) × 15–20 cm (tinggi)** (tinggi dinding minimal `14–18 cm` agar *project box* terpasang proporsional).
* **Project Box Hitam Terpadu (`X6`):**
  * Menggunakan **Project Box hitam X6** lengkap dengan baut tutup.
  * **Bagian Dalam Boks:** Menampung **STM32F103C8T6 (*Blue Pill*)** dan rangkaian **PCB bolong (*perfboard*)** secara tertutup dan rapi.
  * **Tutup Boks (Panel Kontrol Depan):** Dilubangi sesuai ukuran komponen sehingga LCD, kenop, tombol, dan indikator muncul rapi di sisi luar, sementara kaki-kaki komponen terhubung ke *perfboard* di sisi dalam tutup.
  * **Metode Pemasangan ke Keranjang:** Seluruh unit *project box* diikatkan ke kisi-kisi dinding depan keranjang menggunakan **2–4 kabel ties hitam (`15–20 cm`)** ditambah *double tape* busa (*foam tape*) sebagai bantalan anti-goyang.

---

## 3. Tata Letak Panel Kontrol Depan (Tutup Project Box)

Seluruh antarmuka pengguna dipasang pada permukaan tutup *project box* yang menghadap ke depan dan diberi label menggunakan **pulpen / spidol putih (*white paint marker*)**:

* **Baris Atas — Layar Serial `I2C1` (`LCD 16x2` + Modul `PCF8574`, alamat `0x27`):**
  * Dipasang rata di bagian atas tutup boks (`PB6` = SCL, `PB7` = SDA, `5V`, `GND`) untuk menampilkan persentase kapasitas (`%`), estimasi berat (`kg`), dan 3 status sistem (`AMAN`, `HAMPIR PENUH`, `FULL! CUCI`).
* **Baris Tengah Kiri — Simulasi Kapasitas (`Potensiometer 100 kΩ` + *Knob*):**
  * Dipasang dengan *knob* putar menghadap ke depan (`PA0` / `ADC1_IN0`) dan penanda skala putih yang disesuaikan dengan titik uji pada panel (misalnya `0%`, `30%`, `50%`, `100%`).
* **Baris Tengah Kanan — Dua Tombol Fisik (`MUTE` & `WAKE`):**
  * Diberi jarak antar-tombol dan tulisan putih jelas (**`MUTE`** di `PB0` / `EXTI0_IRQn` dan **`WAKE`** di `PB1` / `EXTI1_IRQn`) agar tidak tertukar saat presentasi.
* **Baris Bawah Kanan — Indikator Visual & Audio (`LED Merah` & `Active Buzzer`):**
  * **LED Merah (`PA6` / `TIM3_CH1`):** Dipasang menembus lubang panel agar pola mati, menyala tetap, dan kedip `250 ms` terlihat jelas.
  * **Active Buzzer (`PA7` / `TIM3_CH2`):** Dipasang menghadap ke luar panel agar suara alarm peringatan terdengar jelas dan tidak teredam di dalam boks.

---

## 4. Aturan Kerapian Kabel & Keamanan Rangkaian

* **Cegah Sambungan Lepas Saat Dibawa:** Amankan *perfboard* di dasar dalam *project box* dan rapikan kabel agar tutup boks dapat ditutup serta dibaut tanpa menjepit kabel.
* **Jalur Daya & Ground Jelas:** Satukan *common ground* (`GND`) antar-modul, hubungkan suplai `VCC` LCD I2C ke jalur `5V`, dan jaga referensi potensiometer (`PA0`) pada `3.3V` sesuai batas pin analog STM32F103.
* **Akses Daya / *Debugging* & Uji *Cold Boot*:** Sediakan celah samping untuk kabel daya/USB dan akses **ST-Link V2**. Sebelum membaut boks secara permanen, pastikan uji cabut-pasang mandiri (*cold boot* tanpa ST-Link) lolos agar LCD tidak memunculkan huruf acak.
