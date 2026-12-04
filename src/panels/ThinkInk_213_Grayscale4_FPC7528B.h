#ifndef _THINKINK_213_GRAYSCALE4_FPC7528B_H
#define _THINKINK_213_GRAYSCALE4_FPC7528B_H

// Base class header included here so Adafruit_ThinkInk.h can stay sorted.
#include "ThinkInk_213_Grayscale4_MFGN.h"

// 2.13" 250x122 4-gray, SSD1680(Z), ribbon FPC-7528B, colstart 8
class ThinkInk_213_Grayscale4_FPC7528B : public ThinkInk_213_Grayscale4_MFGN {
 public:
  ThinkInk_213_Grayscale4_FPC7528B(int16_t SID, int16_t SCLK, int16_t DC,
                                   int16_t RST, int16_t CS, int16_t SRCS,
                                   int16_t MISO, int16_t BUSY = -1)
      : ThinkInk_213_Grayscale4_MFGN(SID, SCLK, DC, RST, CS, SRCS, MISO, BUSY,
                                     8) {};

  ThinkInk_213_Grayscale4_FPC7528B(int16_t DC, int16_t RST, int16_t CS,
                                   int16_t SRCS, int16_t BUSY = -1,
                                   SPIClass* spi = &SPI)
      : ThinkInk_213_Grayscale4_MFGN(DC, RST, CS, SRCS, BUSY, spi, 8) {};
};

#endif // _THINKINK_213_GRAYSCALE4_FPC7528B_H
