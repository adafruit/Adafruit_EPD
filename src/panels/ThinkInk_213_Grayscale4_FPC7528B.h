#ifndef _THINKINK_213_GRAYSCALE4_FPC7528B_H
#define _THINKINK_213_GRAYSCALE4_FPC7528B_H

// This file is #included by Adafruit_ThinkInk.h, which supplies the EPD
// header and ink mode enum. It includes its base class header itself so the
// sorted include list in Adafruit_ThinkInk.h does not need a special order.
#include "ThinkInk_213_Grayscale4_MFGN.h"

// 2.13" 250x122 SSD1680 panel with "FPC-7528B" printed on the ribbon
// (#6383 bare display, #4197 breakout, #4195 FeatherWing). Same panel and LUT
// as ThinkInk_213_Grayscale4_MFGN, with colstart fixed at 8 pixels so the
// image is not shifted by one row and the bottom edge has no noise.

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
