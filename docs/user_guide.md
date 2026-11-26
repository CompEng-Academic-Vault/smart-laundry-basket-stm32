# Panduan Penggunaan, Alur Logika & Skema Demo — Smart Laundry Basket

Dokumen ini menjelaskan cara kerja sistem, aturan ambang batas (*threshold*), perilaku tombol kontrol, serta skenario pengujian untuk demonstrasi proyek **Smart Laundry Basket** berbasis register STM32F103C8T6.

---

## 1. Gambaran Antarmuka Pengguna (Panel Kontrol)

* **Potensiometer (`PA0` / ADC1):** Simulasi tingkat kepenuhan/kapasitas keranjang cucian (`0% – 100%`).
* **Tombol *Reset / Kosongkan* (`PB0` / EXTI0):** Mengatur ulang penghitung durasi tumpukan kembali ke `0` (dipakai saat pakaian dianggap sudah diangkat untuk dicuci).
* **Tombol *Mute / Snooze* (`PB1` / EXTI1):** Menonaktifkan atau mengaktifkan kembali suara *buzzer* peringatan secara *toggle* tanpa menghapus status peringatan di *Serial Monitor* maupun LED.
* **Indikator LED (`PA6` / PWM):** Menampilkan intensitas peringatan visual sesuai kondisi keranjang.
* **Indikator *Buzzer* (`PA7` / PWM):** Memberikan peringatan suara saat batas kapasitas atau batas waktu terlampaui.
* **Keluaran Serial (`USART1` / USB-to-TTL ke *Serial Monitor*):** Menampilkan nilai kapasitas (`%`), durasi tumpukan (`detik` / `hari` simulasi), status sistem, dan indikator `[MUTE]`.

---

## 2. Alur Logika & Ambang Batas (*State Machine*)

### A. Ambang Batas Kapasitas (Input ADC)
* **`< 5%` (Keranjang Kosong):** Sistem menganggap keranjang belum terisi; penghitung durasi otomatis berada di `0` dan status **`AMAN`**.
* **`5% – 49%` (Terisi Ringan / Aman):** Status **`AMAN`**. Penghitung durasi mulai berjalan. LED menyala redup proporsional terhadap persentase kapasitas, *buzzer* mati.
* **`50% – 79%` (Mulai Terisi / Waspada):** Status **`MULAI TERISI`**. LED menyala dengan intensitas sedang sebagai tanda kapasitas mendekati batas, *buzzer* tetap mati selama durasi belum melewati batas waktu.
* **`≥ 80%` (Batas Penuh Tercapai):** Status berubah menjadi **`FULL! CUCI`**. LED menyala terang penuh (`100%` *duty cycle*) dan *buzzer* berbunyi (kecuali dalam mode *Mute*).

### B. Aturan Timer Durasi Tumpukan & Mode Percepatan Demo
* **Pemicu Mulai Hitung:** Timer mulai menghitung segera setelah kapasitas terdeteksi `≥ 5%`.
* **Batas Waktu Normal vs. Mode Demo:**
  * Pada skenario penggunaan nyata, cucian kotor disarankan tidak mengendap lebih dari **3 hari (72 jam)**.
  * Konstanta `DURATION_MAX_DEMO_SEC = 30U` (`30 detik`) pada kode dipakai secara eksplisit sebagai **mode percepatan waktu (*demo threshold*)** saat presentasi di depan dosen agar transisi ke status **`KELAMAAN!`** dapat terlihat cepat dalam setengah menit tanpa harus menunggu 72 jam.
* **Reset Otomatis & Manual:** Durasi kembali ke `0` apabila tombol **Reset** ditekan, atau apabila potensiometer diputar kembali ke posisi kosong (`< 5%`).

### C. Tabel Prioritas Status Sistem

Apabila dua kondisi terjadi bersamaan, sistem menentukan status berdasarkan urutan prioritas tertinggi hingga terendah berikut:

| Prioritas | Kondisi Kapasitas | Kondisi Durasi | Status Sistem | Output LED (PWM) | Output *Buzzer* |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1 (Tertinggi)** | `≥ 80%` | `≥ 30 detik` *(batas demo)* | **`FULL & LAMA!`** | Terang penuh (`100%`) | Berbunyi *(mati jika Mute)* |
| **2** | `≥ 80%` | `< 30 detik` | **`FULL! CUCI`** | Terang penuh (`100%`) | Berbunyi *(mati jika Mute)* |
| **3** | `5% – 79%` | `≥ 30 detik` *(batas demo)* | **`KELAMAAN!`** | Terang penuh (`100%`) | Berbunyi *(mati jika Mute)* |
| **4 (Normal)** | `50% – 79%` | `< 30 detik` | **`MULAI TERISI`** | Sedang (`~25% – 39%`) | Mati |
| **5 (Terendah)** | `< 50%` | `< 30 detik` / `0` | **`AMAN`** | Redup (`0% – ~12%`) | Mati |

---

## 3. Perilaku Tombol Kontrol (*Interrupt* EXTI)

* **Tombol *Reset / Kosongkan* (`PB0`):**
  * Menyetel ulang nilai durasi tumpukan ke `0 detik` secara instan melalui *interrupt* eksternal.
  * Status *Mute* ikut dikembalikan ke kondisi normal (aktif bunyi) untuk siklus pengisian berikutnya.
* **Tombol *Mute / Snooze* (`PB1`):**
  * Bekerja sebagai sakelar *toggle* (`MUTE ON` $\leftrightarrow$ `MUTE OFF`) dengan jeda *debouncing* `< 200 ms`.
  * **Hanya mematikan suara *buzzer***; status peringatan di *Serial Monitor* (`FULL! CUCI` / `KELAMAAN!`) dan nyala terang LED **tetap bertahan** sebagai pengingat visual hingga keranjang dikosongkan atau di-reset.

---

## 4. Skenario Uji Coba & Alur Demo Presentasi

Gunakan urutan 6 langkah berikut saat mendemokan alat di depan dosen agar seluruh fitur (*Serial, Timer, Interrupt, Register, ADC, PWM*) terlihat jelas dalam waktu ±2 menit:

| Langkah | Aksi Demo | Hasil yang Diharapkan pada Alat | Fitur yang Diuji |
| :---: | :--- | :--- | :--- |
| **1** | Nyalakan sistem dengan potensiometer di posisi `0%` | *Serial Monitor* menampilkan `Kap: 0% | T: 0s | AMAN`, LED mati, *buzzer* mati | Inisialisasi Register & Komunikasi Serial |
| **2** | Putar potensiometer perlahan ke `35%`, lalu ke `65%` | Persentase naik *real-time*, timer mulai menghitung (`1s, 2s, ...`), kecerahan LED meningkat bertahap | ADC (`PA0`), Timer (`TIM2`), PWM (`TIM3`) |
| **3** | Putar potensiometer hingga melewati `80%` (misal `85%`) | Status berubah menjadi `FULL! CUCI`, LED menyala penuh, dan *buzzer* berbunyi | Ambang batas kapasitas & Aktuasi PWM |
| **4** | Tekan tombol **Mute** (`PB1`) saat alarm berbunyi | *Buzzer* langsung diam, indikator `[MUTE]` muncul di *Serial Monitor*, status `FULL! CUCI` dan LED tetap menyala | *External Interrupt* (`EXTI1`) & *Debouncing* |
| **5** | Turunkan potensiometer ke `40%` (kondisi *Mute* dimatikan) lalu tunggu timer mencapai `30 detik` | Status berubah menjadi `KELAMAAN!` dan alarm kembali aktif meski kapasitas di bawah `80%` | Timer Durasi & Logika Prioritas Status |
| **6** | Tekan tombol **Reset** (`PB0`) dan turunkan potensiometer ke `0%` | Durasi kembali ke `0s`, alarm berhenti, status kembali ke `AMAN` | *External Interrupt* (`EXTI0`) & Reset Sistem |
