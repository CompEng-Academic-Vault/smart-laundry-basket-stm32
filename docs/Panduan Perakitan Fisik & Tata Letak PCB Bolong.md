# Panduan Perakitan Fisik & Tata Letak PCB Bolong (`Project Box X5`)

Dokumen ini berisi panduan langkah demi langkah yang spesifik dan terukur untuk melubangi, memasang, mengunci komponen pada tutup panel depan **Project Box Hitam X5 (`145 × 95 × 50 mm`)**, serta menyusun tata letak **PCB bolong (`7 × 9 cm`)** di bagian dasar boks agar rapi, presisi, dan bebas benturan.

---

## Bagian 1: Peletakan & Ukuran Lubang pada Tutup Depan (`145 × 95 mm`)

Posisikan tutup boks secara mendatar (*landscape*: lebar `145 mm`, tinggi `95 mm`). Sisakan margin **`10–12 mm`** dari tepi luar agar tidak menabrak tiang sekrup di keempat sudut boks.

```text
+-------------------------------------------------------------------+  (145 mm)
|   +-----------------------------------------------------------+   |
|   |                  LCD 16x2 I2C (71 x 24 mm)                |   |  Bagian Atas
|   +-----------------------------------------------------------+   |
|                                                                   |
|       (  O  )                  [ O ]            [ O ]             |  Baris Tengah
|     Potensiometer          Tombol 1 (PB0)   Tombol 2 (PB1)        |  -Bawah
|    (Diameter ~7 mm)         MUTE / RESET    WAKE / TIMBANG        |
|                                                                   |
|                                 (*)              (O)              |  Baris Paling
|                              LED Merah      Active Buzzer         |  Bawah
|                            (Hole ~5 mm)    (Hole ~12 mm)          |
+-------------------------------------------------------------------+  (95 mm)
```

### Koordinat & Spesifikasi Lubang (Diukur dari Tepi Kiri & Tepi Atas Luar)

1. **LCD 16x2 I2C (Zona Atas):**
   * **Posisi:** Tengah horizontal (`X = 37 mm` dari kiri ke tepi layar aktif), dekat bagian atas (`Y = 12 mm` dari tepi atas).
   * **Ukuran lubang layar:** Persegi panjang **`71 mm × 24 mm`** (atau `72 × 25 mm`), ditambah 4 lubang sekrup kecil (`Ø 2,5–3 mm`) di sudut modul LCD jika menggunakan baut pengunci.
   * **Catatan orientasi:** Pastikan *pin header* modul I2C `PCF8574` menghadap ke sisi kiri atau bawah bagian dalam boks (tidak menghadap langsung ke dinding atas yang sempit).

2. **Potensiometer Rotary `100 kΩ` (Zona Kiri-Bawah):**
   * **Posisi titik pusat:** **`X = 35 mm`** dari tepi kiri, **`Y = 62 mm`** dari tepi atas.
   * **Ukuran lubang:** Diameter **`7 mm`** (sesuai ulir drat potensiometer B100K) + lubang kecil penahan (*anti-rotation pin*) `2 mm` di sampingnya.

3. **Tombol 1 — `PB0` `MUTE / RESET` (Zona Kanan-Bawah, Baris Atas-Kiri):**
   * **Posisi titik pusat:** **`X = 88 mm`** dari tepi kiri, **`Y = 56 mm`** dari tepi atas.
   * **Ukuran lubang:** Sesuai diameter *button cap* / bodi tombol panel yang digunakan (umumnya `Ø 6–7 mm` untuk *cap* atau `12 mm` jika menggunakan *panel-mount push button*).

4. **Tombol 2 — `PB1` `WAKE / TIMBANG` (Zona Kanan-Bawah, Baris Atas-Kanan):**
   * **Posisi titik pusat:** **`X = 118 mm`** dari tepi kiri (jarak `30 mm` di sebelah kanan Tombol 1), **`Y = 56 mm`** dari tepi atas.
   * **Ukuran lubang:** Sama dengan Tombol 1 (`Ø 6–7 mm` atau `12 mm`).

5. **LED Merah `5 mm` (Zona Kanan-Bawah, Baris Bawah-Kiri — sejajar di bawah Tombol 1):**
   * **Posisi titik pusat:** **`X = 88 mm`** dari tepi kiri, **`Y = 78 mm`** dari tepi atas.
   * **Ukuran lubang:** Diameter **`5 mm`** (pas dengan kepala kubah LED `5 mm`).

6. **Active Buzzer (Zona Kanan-Bawah, Baris Bawah-Kanan — sejajar di bawah Tombol 2):**
   * **Posisi titik pusat:** **`X = 118 mm`** dari tepi kiri, **`Y = 78 mm`** dari tepi atas.
   * **Ukuran lubang:** Diameter **`12 mm`** (sesuai bodi silinder *buzzer*) atau cukup bor lubang suara `3–4 mm` di titik tengah lalu tempel lubang suara *buzzer* menghadap langsung lubang tersebut dari bagian dalam.

7. **Lubang Kabel USB pada Dinding Samping Kanan Boks:**
   * Buat coakan/lubang pada **dinding samping kanan bagian dasar boks** (sejajar posisi port Micro-USB *Blue Pill*) dengan ukuran sekitar **`12 × 8 mm`** agar konektor kabel Micro-USB dapat masuk dengan mulus.

---

## Bagian 2: Teknik Penguncian Mekanis Komponen pada Tutup Boks

Agar komponen tidak ambles saat ditekan, tidak ikut berputar, dan kokoh selama pengujian maupun demonstrasi, terapkan metode penguncian berikut pada bagian dalam tutup boks:

1. **Potensiometer Rotary (`100 kΩ`) — Mur Bawaan:**
   * Masukkan batang ulir potensiometer dari **bagian dalam tutup boks** menembus lubang `Ø 7 mm`.
   * Pasang ring tipis dan **kencangkan mur pipih bawaannya dari luar** menggunakan tang atau kunci pas kecil hingga kokoh.
   * Pasang *knob* potensiometer dari luar. *(Tips: Masukkan tonjolan anti-putar di samping ulir ke coakan kecil `2 mm` atau tekuk rata tonjolan tersebut dengan tang agar bodi potensio tidak ikut berputar).*

2. **LCD 16x2 I2C — Baut Kecil `M2.5/M3` + Spacer, ATAU *Double Tape* Busa + Lem Tembak:**
   * **Opsi A (Baut & Mur Kecil `M2.5`/`M3` — Paling Rapi):** Bor 4 lubang kecil sejajar 4 lubang sudut PCB hijau LCD. Masukkan baut dari luar, beri **ring/ganjalan mur (*spacer* `~3–4 mm`)** antara tutup boks dan PCB LCD agar bezel layar rata dan tidak terjepit miring, lalu kunci dengan mur di bagian belakang.
   * **Opsi B (Tanpa Baut):** Tempelkan *double tape* busa (*foam tape*) di sekeliling bingkai depan LCD (di luar area kaca layar), tekan dari bagian dalam tutup boks hingga posisinya lurus, lalu **kunci keempat sudut tepi PCB hijau LCD dari dalam menggunakan lem tembak (*hot glue*)** secukupnya (hindari mengenai pin I2C `PCF8574`).

3. **Dua Buah *Push Button* (`PB0` & `PB1`) — Disesuaikan Jenis Tombol:**
   * **Jika memakai *Panel-Mount Push Button* (bodi bulat berulir):** Kencangkan langsung menggunakan mur pengunci bawaannya.
   * **Jika memakai *Tactile Switch* Kaki 4 Biasa (`6×6 mm` / `12×12 mm`):** Potong secuil kecil PCB bolong sisa (`±2 × 3 cm`), solder kedua *tactile switch* pada jarak `30 mm` sesuai lubang tutup boks, lalu tempel dan ganjal potongan PCB tersebut dari bagian dalam menggunakan *spacer*/karet tebal + **lem tembak (*hot glue*)** di tepi PCB-nya agar kepala tombol menyembul keluar dan tidak jeblos saat ditekan.

4. **LED Merah `5 mm` — *Press-Fit* + Lem Tembak:**
   * Dorong kepala LED dari **bagian dalam tutup boks** menembus lubang `Ø 5 mm` hingga bibir pangkal bawah LED (`~5,8 mm`) mentok menahan dinding tutup boks.
   * Teteskan sedikit **lem tembak (*hot glue*)** pada pangkal kaki LED di bagian dalam agar tidak terdorong masuk saat tersentuh.

5. **Active Buzzer — Tempel dari Dalam Menghadap Lubang Suara:**
   * Tempelkan permukaan atas *buzzer* (sisi berlubang suara) menghadap lurus ke lubang suara tutup boks dari bagian dalam, lalu rekatkan sekeliling pinggir bodi hitam *buzzer* dengan **lem tembak (*hot glue*)**. Pastikan lem tidak masuk menyumbat lubang suara di tengah *buzzer*.

---

## Bagian 3: Tata Letak PCB Bolong (`7 × 9 cm`) di Dasar Box X5

Kunci utama agar **punggung modul I2C LCD di tutup atas tidak bertabrakan dengan *Blue Pill* di dasar boks** adalah menggeser PCB bolong (`90 × 70 mm`) ke area **bawah-kanan dasar boks**, menyisakan ruang kosong di bagian atas dasar boks.

```text
+-----------------------------------------------------------------------+
|  [RUANG KOSONG ATAS DASAR BOKS -> TEMPAT PUNGGUNG LCD SAAT DITUTUP]   |
|                                                                       |
|  +---------------------------------------------------------------+    |
|  | PCB BOLONG (90 mm x 70 mm) — Diletakkan di Bagian Bawah Boks   |    |
|  |                                                               |    |
|  |  [BARIS ATAS PCB: REL DAYA & KELUAR KE LCD ATAS]              |    |
|  |   • Rel GND (Hitam)   • Rel 5V (Merah)   • Rel 3V3 (Oranye)   |    |
|  |   • Breakout LCD: [5V] [GND] [PB6/SCL] [PB7/SDA]              |    |
|  |                                                               |    |
|  |  [TENGAH-KANAN PCB: SOCKET FEMALE HEADER BLUE PILL]           |    |
|  |   +-----------------------------------------------+           |    |
|  |   |  STM32F103C8T6 (Horizontal, USB ke Kanan)     | [USB] ====|==> Lubang Samping
|  |   |  • Sisi Atas : PB6, PB7, 3V3, GND             |           |    | Kanan Boks
|  |   |  • Sisi Bawah: PA0, PA6, PA7, PB0, PB1, GND   |           |    |
|  |   +-----------------------------------------------+           |    |
|  |                                                               |    |
|  |  [KIRI-BAWAH PCB]              [TENGAH & KANAN-BAWAH PCB]     |    |
|  |   Breakout Potensio:            Breakout Panel Kanan-Bawah:   |    |
|  |   • 3V3 -> Kaki Kanan Pot       • PB0 -> Tombol 1 (Mute/Rst)  |    |
|  |   • PA0 -> Kaki Tengah Pot      • PB1 -> Tombol 2 (Wake)      |    |
|  |   • GND -> Kaki Kiri Pot        • PA6 -> [R 220Ω] -> LED (+)  |    |
|  |                                 • PA7 -> Active Buzzer (+)    |    |
|  |                                 • Bus GND -> Tombol,LED,Buz   |    |
|  +---------------------------------------------------------------+    |
+-----------------------------------------------------------------------+
```

### Urutan Penempatan Komponen pada PCB Bolong

1. **Baris 1–3 dari tepi atas PCB bolong (Rel Daya):**
   * **Baris 1:** Rel `GND` Utama.
   * **Baris 2:** Rel `5V` (dari pin `5V` *Blue Pill* $\rightarrow$ diteruskan ke `VCC` LCD 16x2 I2C).
   * **Baris 3:** Rel `3V3` (dari pin `3.3V` *Blue Pill* $\rightarrow$ diteruskan ke kaki kanan potensiometer).
2. **Tengah-kanan PCB bolong (`Socket` *Blue Pill*):**
   * Solder **2 baris *female header* `1×20` pin** secara mendatar (tancapkan ke pin *Blue Pill* terlebih dahulu sebelum disolder agar jarak antar-baris 100% presisi).
   * Posisikan ujung port Micro-USB *Blue Pill* mendekati tepi kanan PCB bolong sehingga sejajar dengan lubang dinding kanan boks.
3. **Kiri-bawah PCB bolong (Zona Potensiometer):**
   * Siapkan 3 lubang *breakout* berjejer untuk kabel menuju potensiometer: **`3V3`** (kaki kanan), **`PA0`** (kaki tengah / *wiper*), dan **`GND`** (kaki kiri).
4. **Tengah-bawah hingga kanan-bawah PCB bolong (Zona Tombol, LED, & Buzzer):**
   * Solder **Resistor `220 Ω`** mendatar di PCB bolong: satu kaki terhubung ke lubang *breakout* **`PA6`**, kaki lainnya menuju kabel positif (`+` anoda) **LED Merah**.
   * Siapkan titik keluar **`PA7`** menuju pin positif (`+`) **Active Buzzer**.
   * Siapkan titik keluar **`PB0`** (`EXTI0` Tombol 1) dan **`PB1`** (`EXTI1` Tombol 2).
   * Buat **Rel `GND` Bawah** pada baris paling bawah PCB bolong untuk menampung jalur *ground* dari Tombol 1, Tombol 2, LED Merah (`-` katoda), dan Active Buzzer (`-`).

---

## Bagian 4: *Checklist* Urutan Perakitan Supaya Bebas Bongkar-Pasang

- [ ] **Langkah 1 — Siapkan Panel Tutup Boks:** Bor dan lubangi tutup Project Box X5 sesuai koordinat Bagian 1, lalu pasang dan kunci kelima komponen panel (LCD, potensiometer, 2 tombol, LED, dan buzzer) sesuai teknik Bagian 2.
- [ ] **Langkah 2 — Rakit Soket & Jalur Dasar PCB Bolong:** Solder *female header* `1×20` pin, rel daya (`GND`, `5V`, `3V3`), dan resistor `220 Ω` pada PCB bolong **tanpa menancapkan *Blue Pill*** terlebih dahulu.
- [ ] **Langkah 3 — Siapkan & Solder Kabel Penghubung:** Potong kabel *jumper* sepanjang **`±10–12 cm`** (cukup fleksibel untuk membuka tutup boks `90°` tanpa terjepit saat ditutup), kupas ujungnya, lapisi timah tipis (*tinning*), lalu solder ke lubang *breakout* PCB bolong dan kaki komponen di tutup boks.
- [ ] **Langkah 4 — Uji Kontinuitas (*Anti-Korslet*):** Periksa dengan *multimeter* (atau inspeksi visual saksama) bahwa jalur `5V` tidak bersentuhan dengan `GND` dan jalur `3V3` tidak bersentuhan dengan `GND`.
- [ ] **Langkah 5 — Pemasangan Akhir & Uji Nyala:** Tancapkan *STM32F103C8T6 Blue Pill* ke *female header* (perhatikan orientasi pin), masukkan kabel Micro-USB dari lubang dinding kanan boks, lakukan pengujian fungsi, lalu tutup boks perlahan sambil merapikan bundelan kabel ke ruang kosong bagian tengah-atas.