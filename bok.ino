#include <SPI.h>
#include <TFT_eSPI.h>
#include <AnimatedGIF.h>

// Memanggil perantara array
#include "animasi.h" 

TFT_eSPI tft = TFT_eSPI();
AnimatedGIF gif;

// --- FUNGSI DRAW UNTUK MENANGANI TRANSPARANSI & WARNA BACKGROUND ---
void GIFDraw(GIFDRAW *pDraw) {
  uint8_t *s;
  uint16_t *usPalette, usTemp[320];
  int x, y, iWidth;

  iWidth = pDraw->iWidth;
  if (iWidth > TFT_WIDTH) iWidth = TFT_WIDTH;

  usPalette = pDraw->pPalette;
  y = pDraw->iY + pDraw->y; 
  s = pDraw->pPixels;

  if (pDraw->ucHasTransparency) {
    uint8_t c, ucTransparent = pDraw->ucTransparent;
    int iCount = 0;
    
    for (x = 0; x < iWidth; x++) {
      c = *s++;
      if (c == ucTransparent) {
        if (iCount > 0) {
          tft.pushImage(pDraw->iX + x - iCount, y, iCount, 1, usTemp);
          iCount = 0;
        }
      } else {
        usTemp[iCount++] = usPalette[c];
      }
    }
    if (iCount > 0) {
      tft.pushImage(pDraw->iX + iWidth - iCount, y, iCount, 1, usTemp);
    }
  } else {
    for (x = 0; x < iWidth; x++) {
      usTemp[x] = usPalette[*s++];
    }
    tft.pushImage(pDraw->iX, y, iWidth, 1, usTemp);
  }
}

void setup() {
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(1); // Orientasi Landscape (160x128) sesuai file GIF-mu
  tft.fillScreen(TFT_WHITE); // Latar belakang putih bersih

  gif.begin(LITTLE_ENDIAN_PIXELS);
}

void loop() {
  // FIXED: Menggunakan ANIMASI_SIZE secara langsung untuk menghindari error pembacaan ukuran array
  if (gif.open((uint8_t *)animasi_gif, ANIMASI_SIZE, GIFDraw)) {
    Serial.println("Sukses memutar animasi!");
    while (gif.playFrame(true, NULL)) {
      // Delay frame diatur otomatis oleh library
    }
    gif.close();
  } else {
    Serial.println("Gagal membaca struktur data GIF!");
    delay(2000);
  }
}