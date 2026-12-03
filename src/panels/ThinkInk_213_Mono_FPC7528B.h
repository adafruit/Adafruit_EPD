#ifndef _THINKINK_213_MONO_FPC7528B_H
#define _THINKINK_213_MONO_FPC7528B_H

// This file is #included by Adafruit_ThinkInk.h, which supplies the EPD
// header and ink mode enum. It includes its base class header itself so the
// sorted include list in Adafruit_ThinkInk.h does not need a special order.
#include "ThinkInk_213_Mono_BN.h"

// 2.13" 250x122 SSD1680 panel with "FPC-7528B" printed on the ribbon
// (#6383 bare display, #4197 breakout, #4195 FeatherWing). This ribbon needs
// the 1-byte (8 pixel) RAM-X offset, which ThinkInk_213_Mono_BN keeps.
// ThinkInk_213_Mono_GDEY0213B74 uses offset 0 and on this ribbon loses the top
// row and shows noise along the bottom edge.
typedef ThinkInk_213_Mono_BN ThinkInk_213_Mono_FPC7528B;

#endif // _THINKINK_213_MONO_FPC7528B_H
