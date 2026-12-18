# Lembar Acuan Pengujian Kalibrasi & Ambang Batas (Demo Sheet)

Panduan cepat pengujian pembacaan tegangan input **`PA0` (`ADC1`)** terhadap output status sistem **Smart Laundry Basket** saat demonstrasi alat.

---

## 1. Zona Operasional & Ambang Batas Sistem

* **Rentang Tegangan Input (`PA0`):** `0,00 V – 3,30 V` (setara `0,00 kg – 5,00 kg` beban cucian; `ADC1` 12-bit dengan rata-rata 8 sampel tiap `50 ms`).
* **Zona `AMAN` (`0% – 49%`):** `0,00 V – 1,62 V` (`ADC 0 – ~2006`) $\rightarrow$ Terbaca **`0,00 – 2,45 kg`**, status **`AMAN`** (LED mati, Buzzer mati).
* **Zona `HAMPIR PENUH` (`50% – 79%`):** `1,65 V – 2,61 V` (`ADC ~2048 – 3235`) $\rightarrow$ Terbaca **`2,50 – 3,95 kg`**, status **`HAMPIR PENUH`** (LED menyala tetap, Buzzer mati).
* **Ambang `FULL! CUCI` (`80% – 100%`):** $\ge 2,64\text{ V}$ ($\text{ADC} \ge 3276$) $\rightarrow$ Terbaca **`4,00 – 5,00 kg`**, status **`FULL! CUCI`** (LED berkedip `250 ms ON / 250 ms OFF`, Buzzer berbunyi sinkron dan dapat di-*mute* via `PB0`).
* **Hysteresis Keluar `FULL! CUCI`:** Turun di bawah **`75%`** ($\text{ADC} < 3071$, $< 2,48\text{ V}$) $\rightarrow$ Kembali ke **`HAMPIR PENUH`** dan status *mute* ter-reset.
* **Auto-Sleep (`__WFI()`):** Aktif setelah **`10 detik`** tanpa aktivitas (ditahan selama status `FULL! CUCI` belum di-*mute*); bangun kembali via tombol **`PB1` (`WAKE`)**.

---

## 2. Skenario Uji Titik Kalibrasi

| No. | Kondisi Simulasi Cucian | Tegangan Target (`PA0`) | Nilai ADC | Kapasitas | Berat (`kg`) | Estimasi Isi Keranjang | Status LCD | Respons Indikator (LED & Buzzer) |
| :-: | :--- | :---: | :---: | :---: | :---: | :--- | :--- | :--- |
| **1** | Keranjang kosong | `0,00 V` | `~0` | `0%` | `0,00 kg` | `0 helai` | `AMAN` | LED mati, Buzzer mati |
| **2** | Terisi ringan | `0,33 V` | `~410` | `10%` | `0,50 kg` | `2 – 3 helai` | `AMAN` | LED mati, Buzzer mati |
| **3** | **Ambang `HAMPIR PENUH`** | **`1,65 V`** | **`~2048`** | **`50%`** | **`2,50 kg`** | **`11 – 12 helai`** | **`HAMPIR PENUH`** | **LED menyala tetap, Buzzer mati** |
| **4** | Batas bawah hysteresis `FULL` | `2,48 V` | `~3071` | `75%` | `3,75 kg` | `16 – 17 helai` | `HAMPIR PENUH` (keluar jika dari `FULL`) | LED menyala tetap, Buzzer mati |
| **5** | Hampir penuh (batas bawah alarm) | `2,61 V` | `~3235` | `79%` | `3,95 kg` | `17 – 18 helai` | `HAMPIR PENUH` | LED menyala tetap, Buzzer mati |
| **6** | **Tepat ambang penuh** | **`2,64 V`** | **`~3276`** | **`80%`** | **`4,00 kg`** | **`18 – 20 helai`** | **`FULL! CUCI`** | **LED berkedip 250 ms, Buzzer sinkron (bisa di-*mute* via `PB0`)** |
| **7** | Kapasitas maksimal | `3,30 V` | `4095` | `100%` | `5,00 kg` | `22 – 25 helai` | `FULL! CUCI` | LED berkedip 250 ms, Buzzer sinkron (tetap berkedip walau di-*mute*) |

---

## 3. Ringkasan Persamaan Referensi

* **Tegangan dari ADC:** $V_{\text{PA0}} = \frac{\text{ADC}_{\text{avg}}}{4095} \times 3,30\text{ V}$
* **Berat dari Tegangan:** $\text{Berat (kg)} = \frac{V_{\text{PA0}}}{3,30\text{ V}} \times 5,00\text{ kg}$
* **Konversi Persentase & Berat Integer Firmware:**
  $$\text{pct} = \frac{\text{ADC}_{\text{avg}} \times 100}{4095}, \qquad \text{Berat (gram)} = \frac{\text{ADC}_{\text{avg}} \times 5000}{4095}$$
