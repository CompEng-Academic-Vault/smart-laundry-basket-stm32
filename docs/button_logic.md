# Mekanisme Kontrol Tombol & Manajemen Daya (Konsep Timbangan Digital)

Sistem **Smart Laundry Basket** menerapkan manajemen daya adaptif berbasis *External Interrupt* (`EXTI0` & `EXTI1`) dan *Auto-Sleep Timer* (`TIM2`) pada mikrokontroler **STM32F103C8T6 (Blue Pill)** berbasis register langsung (CMSIS), dengan *debounce* perangkat lunak **50 ms**.

---

## 1. Kondisi Awal Saat *Boot* & Mode `SLEEP` (`__WFI()`)

* **Saat *Power-Up* / *Reset*:** Sistem menjalankan inisialisasi (`setup()`), lalu langsung masuk ke siklus aktif (`loop()`) untuk membaca `ADC1` (`PA0`, rata-rata 8 sampel tiap `50 ms`) dan menampilkan status pada LCD 16x2 (`I2C1`, alamat `0x27`).
* **Saat Masuk Mode Tidur (`__WFI()`):** *Backlight* LCD padam, LED merah (`PA6`) mati, *buzzer* (`PA7`) mati, dan CPU menunggu *interrupt* (`TIM2_IRQn`, `EXTI0_IRQn`, atau `EXTI1_IRQn`).
* **Catatan Catu Daya:** Pada prototipe saat ini, suplai menggunakan jalur USB ST-Link / adaptor `5V` (dengan `3V3` untuk potensiometer dan `GND` bersama); penggunaan baterai `18650` masih masuk rencana pengembangan lanjutan.

---

## 2. Tombol `PB1` (`EXTI1_IRQn`): `WAKE`

* **Pemicu Bangun (*Wake-Up*):** Saat sistem berada dalam mode tidur (`__WFI()`), menekan tombol **`PB1`** sekali menaikkan *flag* `f_wake` melalui `EXTI1_IRQn` (dengan *debounce* 50 ms) untuk membangunkan sistem dan memaksa *refresh* tampilan.
* **Respons Mode Aktif:**
  * *Backlight* LCD 16x2 menyala kembali dan menampilkan kapasitas (`0–100%`), estimasi berat (`0,00–5,00 kg`), serta status (`AMAN`, `HAMPIR PENUH`, atau `FULL! CUCI`).
  * `ADC1` tetap aktif memantau `PA0` tiap `50 ms` dengan rata-rata 8 sampel.
  * Jika kapasitas $\ge 80\%$ (`4,00 kg`), LED merah (`PA6`) berkedip `250 ms ON / 250 ms OFF` dan *buzzer* (`PA7`) aktif sinkron (kecuali sudah di-*mute*).
* **Hitung Mundur *Auto-Sleep* (`TIM2`):** Waktu *idle* (`g_idleMs`) dihitung oleh `TIM2` (*tick* 1 ms) dengan *timeout* **10 detik** (`10.000 ms`) tanpa aktivitas—dan **ditahan** selama status `FULL! CUCI` belum di-*mute* atau kapasitas belum turun.

---

## 3. Tombol `PB0` (`EXTI0_IRQn`): `MUTE`

* **Aksi `MUTE` (Tekan Normal / *Debounce* 50 ms):**
  * Digunakan saat kondisi penuh (`FULL! CUCI`) untuk mengeset `muted = true` (`f_mute`).
  * Menghentikan suara *buzzer* (`PA7`) secara instan tanpa mematikan kedipan LED merah (`PA6`).
* **Reset Status *Mute* & Status Kapasitas:**
  * Status *mute* **di-reset otomatis** ketika kapasitas turun di bawah ambang *hysteresis* keluar `FULL! CUCI` (`< 75%`).
  * Transisi antar status (`AMAN` `0–49%`, `HAMPIR PENUH` `50–79%`, `FULL! CUCI` `80–100%`) berjalan otomatis berdasarkan pembacaan `ADC1` (`PA0`), bukan lewat *long press* `PB0`.

---

## Ringkasan Pemetaan Tombol & Interupsi

| Tombol | Pin GPIO | Jalur Interupsi | Mekanisme | Fungsi Aktual pada Firmware |
| :--- | :---: | :---: | :--- | :--- |
| **`PB0`** | `PB0` | `EXTI0_IRQn` | *Falling edge* + *debounce* 50 ms | **`MUTE`** — Membisukan *buzzer* saat `FULL! CUCI` (LED tetap berkedip); *mute* ter-reset saat `< 75%` |
| **`PB1`** | `PB1` | `EXTI1_IRQn` | *Falling edge* + *debounce* 50 ms | **`WAKE`** — Membangunkan sistem dari `__WFI()` & memaksa *refresh* LCD |
