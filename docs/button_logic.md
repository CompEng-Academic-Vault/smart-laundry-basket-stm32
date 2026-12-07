# Mekanisme Kontrol Tombol & Manajemen Daya (Konsep Timbangan Digital)

Sistem **Smart Laundry Basket** menerapkan manajemen daya adaptif berbasis *External Interrupt* (`EXTI`) dan *Auto-Sleep Timer* (`TIM2`), meniru cara kerja timbangan badan digital agar hemat baterai dan mencegah komponen cepat panas (*overheating*).

---

## 1. Kondisi Awal (*Default*): Mode `SLEEP / STANDBY`

* **Status Perangkat Keras:** *Backlight* LCD padam (`Display OFF`), LED indikator mati, *buzzer* mati, `ADC1` nonaktif sementara, dan mikrokontroler STM32F103C8T6 masuk ke mode hemat daya (`__WFI()`).
* **Tujuan:** Alat tidak menyala terus-menerus saat keranjang sedang tidak digunakan, sehingga konsumsi daya baterai `18650` sangat hemat dan komponen tetap dingin.

---

## 2. Tombol 2 — `PB1` (`EXTI1` Interrupt): Tombol `WAKE / TIMBANG`

Berfungsi layaknya pemicu aktif saat timbangan digital diberi beban/tekanan:

* **Pemicu Bangun (*Wake-Up*):** Saat pengguna baru memasukkan pakaian ke keranjang atau ingin mengecek kapasitas/berat cucian, pengguna menekan **Tombol 2 (`PB1`)** sekali.
* **Respons Mode `ACTIVE`:** *Interrupt* `EXTI1` langsung membangunkan STM32 dari mode *sleep* ke mode **`ACTIVE`**:
  * Layar LCD 16x2 menyala kembali.
  * `ADC1` membaca tegangan analog dari potensiometer (`PA0`) lalu menampilkan persentase kapasitas (`0–100%`) dan estimasi berat (`0,00–5,00 kg`).
  * Jika kapasitas mencapai ambang batas penuh ($\ge 80\%$ atau $\ge 4,00\text{ kg}$), LED indikator dan *buzzer* peringatan aktif.
* **Hitung Mundur *Auto-Sleep* (`TIM2`):** Bersamaan dengan aktifnya sistem, **Timer 2 (`TIM2`)** mulai menghitung mundur selama **10–15 detik**. Jika tidak ada interaksi tombol lebih lanjut hingga waktu habis, `TIM2` otomatis mengembalikan sistem ke mode **`SLEEP / STANDBY`**.

---

## 3. Tombol 1 — `PB0` (`EXTI0` Interrupt): Tombol Gabungan `MUTE` & `RESET`

Berfungsi sebagai tombol multi-aksi berbasis durasi penekanan (*short press* vs *long press*), mirip tombol kendali pada *remote* mobil:

* **Tekan Singkat (*Short Press* `< 2 detik`) $\rightarrow$ `MUTE`:**
  * Aktif saat sistem sedang dalam kondisi peringatan penuh (`FULL! CUCI`).
  * Mematikan bunyi *buzzer* sementara tanpa memadamkan indikator visual LED, sekaligus mereset hitung mundur *auto-sleep* agar informasi pada layar LCD tetap terbaca.
* **Tekan Tahan (*Long Press* $\ge 2 detik$) atau Saat Kosong (`0%`) $\rightarrow$ `RESET`:**
  * Digunakan setelah keranjang cucian dikosongkan.
  * Mengembalikan status sistem ke kondisi awal (`AMAN`), menghapus status *mute*, dan menampilkan konfirmasi *reset* pada layar LCD sebelum sistem kembali masuk ke mode `SLEEP / STANDBY`.

---

## Ringkasan Pemetaan Tombol & Interupsi

| Tombol | Pin GPIO | Jalur Interupsi | Jenis Aksi | Fungsi Utama |
| :--- | :---: | :---: | :--- | :--- |
| **Tombol 1** | `PB0` | `EXTI0` | *Short Press* (`< 2 dtk`) | **`MUTE`** — Membisukan alarm *buzzer* sementara |
| **Tombol 1** | `PB0` | `EXTI0` | *Long Press* ($\ge 2\text{ dtk}$) / `0%` | **`RESET`** — Mengembalikan status sistem ke `AMAN` |
| **Tombol 2** | `PB1` | `EXTI1` | *Single Press* | **`WAKE / TIMBANG`** — Membangunkan sistem dari `SLEEP` & memulai timer `TIM2` |
