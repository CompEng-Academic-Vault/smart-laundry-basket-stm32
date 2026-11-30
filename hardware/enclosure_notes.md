# Catatan Desain Fisik & Enclosure — Smart Laundry Basket

Dokumen ini menetapkan rancangan dimensi keranjang baju mini, tata letak panel kontrol pada tutup *project box*, serta penempatan komponen internal agar perakitan di **W12–W13** berjalan rapi, aman dari kabel longgar, dan mudah didemokan.

---

## 1. Referensi Visual & Panduan Perakitan

### A. Visualisasi Utuh Prototipe
![Visualisasi Prototipe Smart Laundry Basket](hardware/assets/​prototype_overview.jpg)

### B. Panduan Perakitan 6 Langkah (Ala Instruksi LEGO)
![Panduan Perakitan 6 Langkah](hardware/assets/​assembly_guide_6_steps.jpg)

### C. Diagram Blueprint & Skema Sambungan Internal
![Diagram Blueprint dan Wiring Internal](hardware/assets/​blueprint_wiring.jpg)

> **Catatan Acuan Pin:** Diagram *blueprint* di atas berfungsi sebagai panduan tata letak fisik dan alur kabel internal ke *breadboard*. Acuan pemetaan pin dan register resmi tetap mengikuti `docs/pinout_stm32f103.md` (`PA0` ADC1 Potensiometer, `PB0` EXTI0 Reset, `PB1` EXTI1 Mute, `PA6` TIM3_CH1 LED, `PA7` TIM3_CH2 Buzzer, serta `PB6` SCL & `PB7` SDA untuk I2C1 LCD).

---

## 2. Dimensi Wadah & Project Box Terpadu

* **Keranjang Baju Plastik Mini (Wadah Utama):**
  * Bentuk **persegi panjang** dengan sisi depan rata dan tegak, memiliki lubang kisi-kisi/anyaman yang kokoh, dan berbahan plastik PP tebal (hindari bentuk bulat atau bahan kain lipat).
  * Ukuran target: sekitar **25–30 cm (panjang) × 18–22 cm (lebar) × 15–20 cm (tinggi)** (tinggi dinding minimal `14–18 cm` agar *project box* terpasang proporsional).
* **Project Box Hitam Terpadu (Minimal X4 / X5):**
  * Ukuran target: minimal **Box X4 (`12.5 × 8.5 × 5 cm`)** atau **Box X5 (`±15 × 9.5 × 5 cm`)** lengkap dengan baut tutup.
  * **Bagian Dalam Boks:** Menampung **STM32F103C8T6 (*Blue Pill*)** dan *breadboard* 400 *tie-points* secara tertutup dan rapi.
  * **Tutup Boks (Panel Kontrol Depan):** Dilubangi sesuai ukuran komponen sehingga kepala layar, kenop, tombol, dan indikator muncul rapi di sisi luar, sementara kaki-kaki komponennya terhubung ke *breadboard* di sisi dalam tutup.
  * **Metode Pemasangan ke Keranjang:** Seluruh unit *project box* diikatkan kokoh ke kisi-kisi lubang dinding depan keranjang menggunakan **2–4 buah kabel ties hitam (`15–20 cm`)** ditambah potongan kecil **double tape busa (*foam tape*)** di bagian belakang boks sebagai bantalan anti-goyang.

---

## 3. Tata Letak Panel Kontrol Depan (Tutup Project Box)

Seluruh antarmuka pengguna dipasang pada permukaan tutup *project box* yang menghadap ke depan dan diberi label menggunakan **pulpen / spidol putih (*white paint marker*)**:

* **Baris Atas — Layar Serial `I2C1` (`LCD 16x2` + Modul `PCF8574`):**
  * Dipasang rata di bagian atas tutup boks (`PB6` = SCL, `PB7` = SDA, `5V`, `GND`) untuk menampilkan persentase kapasitas (`%`), durasi tumpukan, status sistem (`AMAN`, `MULAI TERISI`, `FULL! CUCI`, `KELAMAAN!`, `FULL & LAMA!`), dan indikator `[MUTE]`.
* **Baris Tengah Kiri — Simulasi Kapasitas (`Potensiometer 10 kΩ` + *Knob*):**
  * Dipasang dengan *knob* putar menghadap ke depan serta diberi penanda skala putih **`0 – 25 – 50 – 75 – 100`** (`PA0` / `ADC1_IN0`) agar mudah diputar terukur saat skenario demo.
* **Baris Tengah Kanan — Dua Tombol Fisik (`RESET` & `MUTE`):**
  * Diberi jarak cukup antar-tombol dan tulisan putih jelas (**`RESET`** di `PB0` / `EXTI0` dan **`MUTE`** di `PB1` / `EXTI1`) supaya tidak salah tekan saat presentasi.
* **Baris Bawah Kanan — Indikator Visual & Audio (`LED Merah` & `Active Buzzer`):**
  * **LED Merah (`PA6` / `TIM3_CH1`):** Dipasang menembus lubang panel sejajar pandangan agar gradasi kecerahan PWM terlihat jelas.
  * **Active Buzzer (`PA7` / `TIM3_CH2`):** Dipasang menghadap ke luar panel agar suara alarm peringatan terdengar nyaring dan tidak teredam di dalam boks.

---

## 4. Aturan Kerapian Kabel & Keamanan Rangkaian

* **Cegah *Jumper* Lepas Saat Dibawa:** Rekatkan *breadboard* ke dasar dalam *project box* menggunakan *double tape* busa dan rapikan kabel *jumper* Dupont agar tutup boks dapat ditutup serta dibaut tanpa menjepit kabel.
* **Jalur Daya & Ground Jelas:** Pastikan *common ground* (`GND`) antar-modul terhubung pada rel *breadboard*, suplai `VCC` modul I2C LCD terhubung ke jalur `5V`, dan tegangan referensi potensiometer (`PA0`) mengacu ke `3.3V` sesuai batas tegangan pin analog STM32F103.
* **Lubang Celah Kabel Daya / *Debugging*:** Buat satu lubang celah kecil di sisi samping *project box* untuk jalur keluar kabel **Micro-USB** (menuju laptop atau *power bank* saat demo) serta mempermudah akses *flashing* **ST-Link V2** selama pengujian di W12–W13.
