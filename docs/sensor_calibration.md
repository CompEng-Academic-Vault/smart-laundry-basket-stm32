# Pemodelan & Kalibrasi Sensor Berat (Simulasi Potensiometer ke Load Cell 5 kg)

Dokumen ini menjelaskan dasar matematis dan teknis pemetaan pembacaan analog potensiometer (`100 kΩ`) pada pin **`PA0` (`ADC1_IN0`)** agar merepresentasikan perilaku **Load Cell Analog 5 kg** beserta rangkaian penguat sinyal (*instrumentation amplifier*) pada prototipe **Smart Laundry Basket**.

---

## 1. Dasar Pemodelan Perangkat Keras (*Hardware Equivalence*)

Pada implementasi produk nyata, pembacaan massa cucian menggunakan sensor berat (*strain gauge load cell* tipe *parallel beam* kapasitas **5 kg**, seperti seri **TAL220B 5kg**) yang sinyal keluarannya dikuatkan oleh *instrumentation amplifier* sebelum masuk ke mikrokontroler STM32F103C8T6:

* **Kapasitas Maksimal (*Rated Load*):** `5,00 kg` (`5.000 gram`)
* **Tegangan Eksitasi ($V_{\text{exc}}$):** `3,30 V` (disamakan dengan referensi tegangan `VDDA` STM32)
* **Sensitivitas Sensor (*Rated Output*):** `1,0 ± 0,15 mV/V`
* **Keluaran Mentah Sensor pada Beban Penuh (`5,00 kg`):**
  $$V_{\text{out\_raw}} = 3,30\text{ V} \times 1,0\text{ mV/V} = 3,30\text{ mV}$$
* **Pengkondisian Sinyal (*Gain* Penguat = $1000\times$):**
  Sinyal diferensial `0,00 – 3,30 mV` dikuatkan sebesar $1000\times$ sehingga menghasilkan rentang tegangan analog **`0,00 V – 3,30 V`** (`0,66 V/kg`).
* **Simulasi pada Prototipe:**
  Potensiometer rotary `100 kΩ` bertindak sebagai pembagi tegangan pada rel `3,3 V` dan `GND` untuk menyimulasikan tegangan keluaran rangkaian penguat tersebut secara langsung ke pin `PA0` (`ADC1`).

---

## 2. Rumus Konversi Matematis

### A. Nilai Mentah ADC (`12-bit`) ke Tegangan Pin `PA0` (`Volt`)
Dengan resolusi ADC 12-bit (`0 – 4095`) dan tegangan referensi $V_{\text{ref}} = 3,30\text{ V}$:

$$V_{\text{PA0}} = \frac{\text{ADC}_{\text{raw}}}{4095} \times 3,30\text{ V}$$

### B. Tegangan Pin `PA0` (`Volt`) ke Massa Cucian (`kg`)
Dengan sensitivitas sistem terkalibrasi $0,66\text{ V/kg}$ (atau $1,515\text{ kg/Volt}$):

$$\text{Berat (kg)} = \frac{V_{\text{PA0}}}{3,30\text{ V}} \times 5,00\text{ kg}$$

### C. Zona Toleransi Kosong (*Zero Deadzone*)
Untuk meredam *offset* awal sensor (*zero balance*) maupun toleransi mekanis putaran awal potensiometer, pembacaan dengan $\text{ADC}_{\text{raw}} \le 40$ ($V_{\text{PA0}} \le 0,032\text{ V}$) dikunci sebagai **`0,00 kg` (`0%` / `AMAN`)**.

### D. Estimasi Jumlah Pakaian Mahasiswa
Menggunakan rata-rata massa pakaian harian mahasiswa sebesar **`220 gram` (`0,22 kg`) per helai** (campuran kaus, kemeja/blus, celana/rok harian, dan pakaian tidur):

$$\text{Estimasi Helai Pakaian} \approx \frac{\text{Berat (kg)}}{0,22\text{ kg/helai}}$$

---

## 3. Tabel Pemetaan Kalibrasi Lengkap

| Tegangan di Pin `PA0` (`Volt`) | Nilai Mentah ADC (12-bit) | Persentase Kapasitas | Berat Cucian (`kg`) | Estimasi Helai Pakaian (~220 g/helai) | Status Sistem |
| :---: | :---: | :---: | :---: | :---: | :--- |
| **`0,00 V – 0,03 V`** | `0 – 40` | **`0%`** | **`0,00 kg`** | `0 helai` *(keranjang kosong)* | **`AMAN`** |
| **`0,033 V`** | `~41` | **`1%`** | **`0,05 kg`** | `~1 item ringan` | **`MULAI TERISI`** |
| **`0,33 V`** | `~410` | **`10%`** | **`0,50 kg`** | `2 – 3 helai` | **`MULAI TERISI`** |
| **`0,66 V`** | `~819` | **`20%`** | **`1,00 kg`** | `4 – 5 helai` | **`MULAI TERISI`** |
| **`1,32 V`** | `~1638` | **`40%`** | **`2,00 kg`** | `9 – 10 helai` | **`MULAI TERISI`** |
| **`1,65 V`** | `~2048` | **`50%`** | **`2,50 kg`** | `11 – 12 helai` | **`MULAI TERISI`** |
| **`2,31 V`** | `~2867` | **`70%`** | **`3,50 kg`** | `15 – 16 helai` | **`MULAI TERISI`** |
| **`2,61 V`** | `~3235` | **`79%`** | **`3,95 kg`** | `17 – 18 helai` | **`MULAI TERISI`** |
| **`2,64 V`** | `~3276` | **`80%`** | **`4,00 kg`** | `18 – 20 helai` *(ambang penuh)* | **`FULL! CUCI`** |
| **`2,97 V`** | `~3686` | **`90%`** | **`4,50 kg`** | `20 – 22 helai` | **`FULL! CUCI`** |
| **`3,30 V`** | `4095` | **`100%`** | **`5,00 kg`** | `22 – 25 helai` *(kapasitas maksimal)* | **`FULL! CUCI`** |

---

## 4. Implementasi Aritmetika Integer pada Firmware C

Agar pemrosesan pada register `STM32F103C8T6` tetap cepat tanpa membebani CPU dengan operasi *floating-point*, konversi dihitung dalam satuan **`gram`** (`0 – 5000 g`):

```c
// Konversi ADC 12-bit (0-4095) ke berat dalam gram (0-5000 g) dengan deadzone <= 40
uint16_t berat_gram = (raw_adc <= 40U)
                      ? 0U
                      : (uint16_t)(((uint32_t)raw_adc * 5000UL) / 4095UL);

// Konversi berat (gram) ke persentase kapasitas (0-100%)
uint8_t kapasitas = (uint8_t)((berat_gram * 100UL) / 5000UL);
```
