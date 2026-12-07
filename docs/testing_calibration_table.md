# Lembar Acuan Pengujian Kalibrasi & Ambang Batas (Demo Sheet)

Panduan cepat pengujian pembacaan tegangan input **`PA0` (`ADC1`)** terhadap output status sistem **Smart Laundry Basket** saat demonstrasi alat.

---

## 1. Zona Operasional & Ambang Batas Sistem

* **Rentang Tegangan Input (`PA0`):** `0,00 V – 3,30 V` (setara `0,00 kg – 5,00 kg` beban cucian).
* **Zona Kosong (*Deadzone*):** `0,00 V – 0,03 V` (`ADC 0 – 40`) $\rightarrow$ Terbaca **`0%` (`0,00 kg`)**, status **`AMAN`**.
* **Zona Normal (*Pre-Warning*):** `0,033 V – 2,61 V` (`ADC 41 – 3235`) $\rightarrow$ Terbaca **`1% – 79%` (`0,05 – 3,95 kg`)**, status **`MULAI TERISI`**.
* **Ambang Peringatan Penuh (*Threshold*):** $\ge 2,64\text{ V}$ ($\text{ADC} \ge 3276$) $\rightarrow$ Terbaca **`80% – 100%` (`4,00 – 5,00 kg`)**, status **`FULL! CUCI`**.

---

## 2. Skenario Uji Titik Kalibrasi

| No. | Kondisi Simulasi Cucian | Tegangan Target (`PA0`) | Nilai ADC | Kapasitas | Berat (`kg`) | Estimasi Isi Keranjang | Status LCD | Respons Indikator (LED & Buzzer) |
| :-: | :--- | :---: | :---: | :---: | :---: | :--- | :--- | :--- |
| **1** | Keranjang kosong | `0,00 – 0,03 V` | `0 – 40` | `0%` | `0,00 kg` | `0 helai` | `AMAN` | LED mati (`0%`), Buzzer mati |
| **2** | Terisi ringan (1 hari) | `0,33 V` | `~410` | `10%` | `0,50 kg` | `2 – 3 helai` | `MULAI TERISI` | LED menyala redup, Buzzer mati |
| **3** | Terisi setengah | `1,65 V` | `~2048` | `50%` | `2,50 kg` | `11 – 12 helai` | `MULAI TERISI` | LED menyala sedang, Buzzer mati |
| **4** | Hampir penuh (batas bawah alarm) | `2,61 V` | `~3235` | `79%` | `3,95 kg` | `17 – 18 helai` | `MULAI TERISI` | LED menyala terang, Buzzer masih mati |
| **5** | **Tepat ambang penuh** | **`2,64 V`** | **`~3276`** | **`80%`** | **`4,00 kg`** | **`18 – 20 helai`** | **`FULL! CUCI`** | **LED berkedip cepat, Buzzer berbunyi** |
| **6** | Kapasitas maksimal | `3,30 V` | `4095` | `100%` | `5,00 kg` | `22 – 25 helai` | `FULL! CUCI` | LED berkedip cepat, Buzzer berbunyi |

---

## 3. Ringkasan Persamaan Referensi

* **Tegangan dari ADC:** $V_{\text{PA0}} = \frac{\text{ADC}_{\text{raw}}}{4095} \times 3,30\text{ V}$
* **Berat dari Tegangan:** $\text{Berat (kg)} = \frac{V_{\text{PA0}}}{3,30\text{ V}} \times 5,00\text{ kg}$
* **Konversi Integer Firmware:** $\text{Berat (gram)} = \frac{\text{ADC}_{\text{raw}} \times 5000}{4095}$ (untuk $\text{ADC}_{\text{raw}} > 40$)
