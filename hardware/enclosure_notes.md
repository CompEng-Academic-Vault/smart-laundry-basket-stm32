# Catatan Desain Fisik & Enclosure — Smart Laundry Basket

Dokumen ini menetapkan rancangan dimensi keranjang mini, tata letak panel kontrol depan, serta penempatan boks elektronik tersembunyi agar perakitan di **W12–W13** berjalan rapi, aman dari kabel longgar, dan mudah didemokan.

---

## 1. Dimensi Wadah & Boks Elektronik

* **Keranjang Cucian Mini (Wadah Utama):**
  * Ukuran target: sekitar **22–28 cm (panjang) × 16–22 cm (lebar) × 12–16 cm (tinggi)** (keranjang plastik mini yang ringan dan kokoh untuk demo meja).
* **Boks Elektronik Tersembunyi (Kompartemen Bawah / Samping):**
  * Menampung **STM32F103C8T6 (*Blue Pill*)**, *breadboard* kecil, resistor/kabel *jumper*, dan modul serial/I2C/UART.
  * Ditempatkan menempel rapi di sisi luar bawah atau bagian belakang/bawah keranjang agar tidak mengganggu ruang "tumpukan cucian" sekaligus melindungi kabel saat alat dipindah.
  * Sediakan lubang kecil untuk jalur kabel ke panel kontrol depan serta akses kabel *power*/ST-Link.

---

## 2. Tata Letak Panel Kontrol Depan

Panel kontrol dipasang di sisi depan yang paling mudah terlihat dan dijangkau saat presentasi:

* **Baris Atas / Tepi Boks — Port Serial / *Header* UART (`PA9` TX, `GND`, `5V` atau `3V3` sesuai modul):**
  * Diletakkan di tepi boks elektronik yang mudah dijangkau agar kabel **USB-to-TTL** ke laptop dapat disambungkan atau dilepas dengan cepat tanpa membongkar panel saat demo *Serial Monitor*.
* **Baris Tengah — Simulasi Kapasitas (`Potensiometer`):**
  * Dipasang dengan *knob* menghadap ke depan agar mudah diputar perlahan (`0%` $\rightarrow$ `35%` $\rightarrow$ `65%` $\rightarrow$ `85%`) saat skenario demo.
* **Baris Bawah Kiri — Dua Tombol Fisik (`Reset` & `Mute`):**
  * Diberi jarak cukup antar-tombol dan label jelas (*RESET* di `PB0`, *MUTE* di `PB1`) supaya tidak salah pencet saat demo cepat.
* **Baris Bawah Kanan — Indikator Visual & Audio (`LED` & `Buzzer`):**
  * **LED (`PA6`):** Dipasang di lubang panel sejajar mata agar perubahan kecerahan/peringatan jelas terlihat.
  * **Buzzer (`PA7`):** Dipasang dengan lubang suara menghadap ke depan/samping luar boks agar bunyi alarm terdengar jelas namun tidak teredam di dalam boks tertutup.

---

## 3. Aturan Kerapian Kabel & Keamanan Rangkaian

* **Cegah *Jumper* Lepas Saat Dibawa:** Rekatkan *breadboard* dan boks elektronik menggunakan *double tape* busa/perekat kuat; pangkas atau rapikan kabel *jumper* yang terlalu panjang agar tidak tersangkut.
* **Jalur Daya & Ground Jelas:** Pastikan *common ground* (`GND`) antar-modul terhubung baik dan jalur input *potentiometer* (`PA0`) mengacu ke `3.3V` sesuai batas tegangan pin STM32F103.
* **Akses *Flashing* & *Serial*:** Biarkan port *programming* (`SWD`) dan jalur komunikasi serial (`I2C` atau `UART` ke laptop) mudah dijangkau saat *debugging* di W12–W13.

