# ESP32 ST7735 GIF Animation Player

Memutar animasi GIF beresolusi 160×128 secara mulus pada layar **LCD TFT 1.8" SPI (ST7735 v1.1)**
menggunakan **ESP32** — tanpa SD Card. Frame GIF dikonversi ke C-Array dan disimpan langsung
di Flash Memory (PROGMEM).

---

## Fitur & Solusi

Proyek ini mengatasi beberapa masalah umum pada modul LCD ST7735 versi murah (PCB merah):

| # | Masalah | Solusi |
|---|---------|--------|
| 1 | Arduino IDE crash saat kompilasi array besar (~278 KB) | Array dipisah ke `animasi.cpp`, dijembatani `extern` via `animasi.h` |
| 2 | Background bergarais / warna acak | SPI diturunkan ke **15 MHz** di `User_Setup.h` |
| 3 | Warna terbalik (merah → hijau) | `tft.invertDisplay(true)` untuk koreksi anomali hardware ST7735 v1.1 |
| 4 | Transparansi GIF menimpa background | Fungsi `GIFDraw` khusus yang menyaring layer transparan |

---

## Perangkat Keras

- ESP32 Development Board
- Modul LCD TFT 1.8" SPI — Resolusi 160×128, Driver ST7735 v1.1 (Red Tab / Black Tab)
- Breadboard & kabel jumper

---

## Wiring

| Pin LCD | Pin ESP32 | Keterangan |
|:--------|:----------|:-----------|
| VCC | 5V / VIN | Catu daya (aman via regulator modul) |
| GND | GND | Ground |
| SDA / MOSI | GPIO 23 | Jalur data utama |
| SCL / SCK | GPIO 18 | Jalur clock SPI |
| CS / CE | GPIO 5 | Chip Select |
| A0 / DC / RS | GPIO 2 | Data / Command |
| RESET / RES | GPIO 4 | Reset |
| LED / BLK | 3.3V | Backlight — **gunakan 3.3V**, bukan 5V |

---

## Dependencies

Install via **Arduino Library Manager**:

- [`TFT_eSPI`](https://github.com/Bodmer/TFT_eSPI) — oleh Bodmer
- [`AnimatedGIF`](https://github.com/bitbank2/AnimatedGIF) — oleh Larry Bank

> **Penting:** Edit `User_Setup.h` di dalam folder library `TFT_eSPI` untuk menyesuaikan
> driver ST7735 dan set `SPI_FREQUENCY 15000000`.

---

## Cara Penggunaan

1. Konversi GIF/video ke C-Array menggunakan [File to C Array](https://notisrac.github.io/FileToCArray/)
   — centang opsi **PROGMEM**
2. Salin hasil konversi ke `animasi.cpp` pada blok array yang tersedia
3. Sesuaikan `#define ANIMASI_SIZE` di `animasi.h` dengan ukuran array total
4. Buka `Utama.ino` di Arduino IDE
5. Compile & Upload ke ESP32

---

## Struktur Proyek
