#include "Adafruit_SSD1681.h"

#include "Adafruit_EPD.h"

#define EPD_RAM_BW 0x10
#define EPD_RAM_RED 0x13

#define BUSY_WAIT 500

// clang-format off

const uint8_t ssd1681_default_init_code[] {
  SSD1681_SW_RESET, 0, // soft reset
    0xFF, 20,          // busy wait
    SSD1681_DATA_MODE, 1, 0x03, // Ram data entry mode
    SSD1681_WRITE_BORDER, 1, 0x05, // border color
    SSD1681_TEMP_CONTROL, 1, 0x80, // Temp control
    SSD1681_SET_RAMXCOUNT, 1, 0,
    SSD1681_SET_RAMYCOUNT, 2, 0, 0,
    0xFE};

// clang-format on

/**************************************************************************/
/*!
    @brief constructor if using external SRAM chip and software SPI
    @param width the width of the display in pixels
    @param height the height of the display in pixels
    @param SID the SID pin to use
    @param SCLK the SCLK pin to use
    @param DC the data/command pin to use
    @param RST the reset pin to use
    @param CS the chip select pin to use
    @param SRCS the SRAM chip select pin to use
    @param MISO the MISO pin to use
    @param BUSY the busy pin to use
*/
/**************************************************************************/
Adafruit_SSD1681::Adafruit_SSD1681(int width, int height, int16_t SID,
                                   int16_t SCLK, int16_t DC, int16_t RST,
                                   int16_t CS, int16_t SRCS, int16_t MISO,
                                   int16_t BUSY)
    : Adafruit_EPD(width, height, SID, SCLK, DC, RST, CS, SRCS, MISO, BUSY) {
  if ((height % 8) != 0) {
    height += 8 - (height % 8);
  }

  buffer1_size = ((uint32_t)width * (uint32_t)height) / 8;
  buffer2_size = buffer1_size;

  if (SRCS >= 0) {
    use_sram = true;
    buffer1_addr = 0;
    buffer2_addr = buffer1_size;
    buffer1 = buffer2 = NULL;
  } else {
    buffer1 = (uint8_t*)malloc(buffer1_size);
    buffer2 = (uint8_t*)malloc(buffer2_size);
  }

  singleByteTxns = true;
}

// constructor for hardware SPI - we indicate DataCommand, ChipSelect, Reset

/**************************************************************************/
/*!
    @brief constructor if using on-chip RAM and hardware SPI
    @param width the width of the display in pixels
    @param height the height of the display in pixels
    @param DC the data/command pin to use
    @param RST the reset pin to use
    @param CS the chip select pin to use
    @param SRCS the SRAM chip select pin to use
    @param BUSY the busy pin to use
*/
/**************************************************************************/
Adafruit_SSD1681::Adafruit_SSD1681(int width, int height, int16_t DC,
                                   int16_t RST, int16_t CS, int16_t SRCS,
                                   int16_t BUSY, SPIClass* spi)
    : Adafruit_EPD(width, height, DC, RST, CS, SRCS, BUSY, spi) {
  if ((height % 8) != 0) {
    height += 8 - (height % 8);
  }

  buffer1_size = ((uint32_t)width * (uint32_t)height) / 8;
  buffer2_size = buffer1_size;

  if (SRCS >= 0) {
    use_sram = true;
    buffer1_addr = 0;
    buffer2_addr = buffer1_size;
    buffer1 = buffer2 = NULL;
  } else {
    buffer1 = (uint8_t*)malloc(buffer1_size);
    buffer2 = (uint8_t*)malloc(buffer2_size);
  }

  singleByteTxns = true;
}

/**************************************************************************/
/*!
    @brief wait for busy signal to end
*/
/**************************************************************************/
void Adafruit_SSD1681::busy_wait(void) {
  if (_busy_pin >= 0) {
    while (digitalRead(_busy_pin)) { // wait for busy low
      delay(10);
    }
  } else {
    delay(BUSY_WAIT);
  }
}

/**************************************************************************/
/*!
    @brief begin communication with and set up the display.
    @param reset if true the reset pin will be toggled.
*/
/**************************************************************************/
void Adafruit_SSD1681::begin(bool reset) {
  Adafruit_EPD::begin(reset);
  setBlackBuffer(0, true);  // black defaults to inverted
  setColorBuffer(1, false); // red defaults to un inverted
  powerDown();
}

/**************************************************************************/
/*!
    @brief signal the display to update
*/
/**************************************************************************/
void Adafruit_SSD1681::update() {
  uint8_t buf[1];

  // display update sequence
  buf[0] = _display_update_val; // varies for mono vs gray4 mode
  EPD_command(SSD1681_DISP_CTRL2, buf, 1);

  EPD_command(SSD1681_MASTER_ACTIVATE);
  busy_wait();

  // If no busy pin is connected, wait the maximum worse case time for the
  // update to finish before returning
  if (_busy_pin <= -1) {
    delay(default_refresh_delay);
  }
}

/**************************************************************************/
/*!
    @brief signal the display to update
*/
/**************************************************************************/
void Adafruit_SSD1681::updatePartial(void) {
  uint8_t buf[1];

  // display update sequence
  buf[0] = 0xFF;
  EPD_command(SSD1681_DISP_CTRL2, buf, 1);

  EPD_command(SSD1681_MASTER_ACTIVATE);
  busy_wait();

  // If no busy pin is connected, wait the maximum worse case time for the
  // update to finish before returning
  if (_busy_pin <= -1) {
    delay(default_refresh_delay);
  }
}

void Adafruit_SSD1681::displayPartial(uint16_t x1, uint16_t y1, uint16_t x2,
                                      uint16_t y2) {
  // check rotation, move window around if necessary
  switch (getRotation()) {
    case 0:
      EPD_swap(x1, y1);
      EPD_swap(x2, y2);
      y1 = WIDTH - y1;
      y2 = WIDTH - y2;
      break;
    case 1:
      break;
    case 2:
      EPD_swap(x1, y1);
      EPD_swap(x2, y2);
      x1 = HEIGHT - x1;
      x2 = HEIGHT - x2;
      break;
    case 3:
      y1 = WIDTH - y1;
      y2 = WIDTH - y2;
      x1 = HEIGHT - x1;
      x2 = HEIGHT - x2;
  }
  if (x1 > x2)
    EPD_swap(x1, x2);
  if (y1 > y2)
    EPD_swap(y1, y2);

  /*
  Serial.print("x: ");
  Serial.print(x1);
  Serial.print(" -> ");
  Serial.println(x2);
  Serial.print("y: ");
  Serial.print(y1);
  Serial.print(" -> ");
  Serial.println(y2);
  */

  // x1 and x2 must be on byte boundaries
  x1 -= x1 % 8;           // round down;
  x2 = (x2 + 7) & ~0b111; // round up

  Serial.println("---------------partial=============");
  // perform standard power up
  powerUp();

  // display....
  // setRAMWindow(0, 0, 16/8, 16);
  setRAMWindow(x1 / 8, y1, x2 / 8, y2);
  setRAMAddress(x1 / 8, y1);

  // write image
  writeRAMCommand(0);

  Serial.print("Transfering: ");

  dcHigh();
  for (uint16_t y = y1; y < y2; y++) {
    for (uint16_t x = x1; x < x2; x += 8) {
      uint16_t i = (x / 8) + y * 25;
      SPItransfer(black_buffer[i]);
      // SPItransfer(0xAA);
    }
  }
  csHigh();

#ifdef EPD_DEBUG
  Serial.println("  UpdatePartial");
#endif

  updatePartial();

#ifdef EPD_DEBUG
  Serial.println("  partial Powering Down");
#endif

  powerDown();
}

/**************************************************************************/
/*!
    @brief start up the display
*/
/**************************************************************************/
void Adafruit_SSD1681::powerUp() {
  uint8_t buf[5];

  hardwareReset();
  delay(100);
  busy_wait();

  const uint8_t* init_code = ssd1681_default_init_code;

  if (_epd_init_code != NULL) {
    init_code = _epd_init_code;
  }
  EPD_commandList(init_code);

  setRAMWindow(0, 0, (HEIGHT / 8) - 1, WIDTH - 1);

  // Set LUT (if we have one)
  if (_epd_lut_code) {
    EPD_commandList(_epd_lut_code);
  }

  // Set display size and driver output control
  buf[0] = (WIDTH - 1);
  buf[1] = (WIDTH - 1) >> 8;
  buf[2] = 0x00;
  EPD_command(SSD1681_DRIVER_CONTROL, buf, 3);
}

/**************************************************************************/
/*!
    @brief wind down the display
*/
/**************************************************************************/
void Adafruit_SSD1681::powerDown() {
  uint8_t buf[1];
  // Only deep sleep if we can get out of it
  if (_reset_pin >= 0) {
    // deep sleep
    buf[0] = 0x01;
    EPD_command(SSD1681_DEEP_SLEEP, buf, 1);
    delay(100);
  } else {
    EPD_command(SSD1681_SW_RESET);
    busy_wait();
  }
}

/**************************************************************************/
/*!
    @brief Send the specific command to start writing to EPD display RAM
    @param index The index for which buffer to write (0 or 1 or tri-color
   displays) Ignored for monochrome displays.
    @returns The byte that is read from SPI at the same time as sending the
   command
*/
/**************************************************************************/
uint8_t Adafruit_SSD1681::writeRAMCommand(uint8_t index) {
  if (index == 0) {
    return EPD_command(SSD1681_WRITE_RAM1, false);
  }
  if (index == 1) {
    return EPD_command(SSD1681_WRITE_RAM2, false);
  }
  return 0;
}

/**************************************************************************/
/*!
    @brief Some displays require setting the RAM address pointer
    @param x X address counter value
    @param y Y address counter value
*/
/**************************************************************************/
void Adafruit_SSD1681::setRAMAddress(uint16_t x, uint16_t y) {
  uint8_t buf[2];

  // set RAM x address count
  buf[0] = x;
  EPD_command(SSD1681_SET_RAMXCOUNT, buf, 1);

  // set RAM y address count
  buf[0] = y;
  buf[1] = y >> 8;
  EPD_command(SSD1681_SET_RAMYCOUNT, buf, 2);
}

/**************************************************************************/
/*!
    @brief Some displays require setting the RAM address pointer
    @param x X address counter value
    @param y Y address counter value
*/
/**************************************************************************/
void Adafruit_SSD1681::setRAMWindow(uint16_t x1, uint16_t y1, uint16_t x2,
                                    uint16_t y2) {
  uint8_t buf[5];

  // Set ram X start/end postion
  buf[0] = x1;
  buf[1] = x2;
  EPD_command(SSD1681_SET_RAMXPOS, buf, 2);

  // Set ram Y start/end postion
  buf[0] = y1;
  buf[1] = y1 >> 8;
  buf[2] = y2;
  buf[3] = y2 >> 8;
  EPD_command(SSD1681_SET_RAMYPOS, buf, 4);
}

/**************************************************************************/
/*!
    @brief Load the fast waveform. Pixels going white to black get VSH1 and
    pixels going black to white get VSL for the same number of frames;
    unchanged pixels get nothing. Gate, source and VCOM voltages are set
    here because the OTP full refresh overwrites them; with the OTP VCOM,
    undriven pixels fade toward gray. VCOM 0x30 was tuned on the 1.54" D67.
    Clock and analog are left on, so each update only needs display mode 2.
    @returns true
*/
/**************************************************************************/
bool Adafruit_SSD1681::fastModeEnter(void) {
  _fast_stride = (HEIGHT + 7) / 8;
  _fast_rows = WIDTH;

  uint8_t lut[SSD1681_LUT_SIZE];
  memset(lut, 0, sizeof(lut));
  lut[12 * 1] = 0x80;     // LUT1 black->white, group 0 phase A: VSL
  lut[12 * 2] = 0x40;     // LUT2 white->black, group 0 phase A: VSH1
  lut[60] = _fast_frames; // TP[0A]; SR and RP of 0 mean "once"
  for (int i = 144; i < 150; i++) {
    lut[i] = (_fast_rate << 4) | (_fast_rate & 0x0F); // FR for all groups
  }
  EPD_command(SSD1681_WRITE_LUT, lut, sizeof(lut));

  uint8_t buf[10];
  buf[0] = 0x07; // EOPT: no discharge scan frames between updates
  EPD_command(SSD1681_END_OPTION, buf, 1);
  buf[0] = 0x17; // VGH 20 V
  EPD_command(SSD1681_GATE_VOLTAGE, buf, 1);
  buf[0] = 0x41; // VSH1 15 V
  buf[1] = 0xA8; // VSH2 5 V
  buf[2] = 0x32; // VSL -15 V
  EPD_command(SSD1681_SOURCE_VOLTAGE, buf, 3);
  buf[0] = 0x30; // VCOM -1.2 V
  EPD_command(SSD1681_WRITE_VCOM, buf, 1);
  // Display option: mode 2 for every waveform setting, RAM ping-pong off
  memset(buf, 0, sizeof(buf));
  buf[1] = buf[2] = buf[3] = buf[4] = 0xFF;
  buf[5] = 0x0F;
  EPD_command(SSD1681_DISP_OPTION, buf, 10);
  buf[0] = 0x80; // border follows VCOM
  EPD_command(SSD1681_WRITE_BORDER, buf, 1);

  // Clock and analog on, and stay on
  fastWindow(0, _fast_stride - 1, 0, _fast_rows - 1);
  buf[0] = 0xC0;
  EPD_command(SSD1681_DISP_CTRL2, buf, 1);
  EPD_command(SSD1681_MASTER_ACTIVATE);
  busy_wait();
  return true;
}

/**************************************************************************/
/*!
    @brief Reset the controller and do an OTP full refresh to white
*/
/**************************************************************************/
void Adafruit_SSD1681::fastFullClean(void) {
  _fast_stride = (HEIGHT + 7) / 8;
  _fast_rows = WIDTH;

  powerUp();
  fastFill(0, 0xFF);
  fastFill(1, 0xFF);
  uint8_t buf[1] = {0xF7}; // load temperature and OTP waveform, mode 1
  EPD_command(SSD1681_DISP_CTRL2, buf, 1);
  EPD_command(SSD1681_MASTER_ACTIVATE);
  delay(1);
  busy_wait();
}

/**************************************************************************/
/*!
    @brief Set the RAM window and counters for a fast update
    @param xb0 first RAM column in bytes
    @param xb1 last RAM column in bytes (inclusive)
    @param y0 first RAM row
    @param y1 last RAM row (inclusive)
*/
/**************************************************************************/
void Adafruit_SSD1681::fastWindow(uint16_t xb0, uint16_t xb1, uint16_t y0,
                                  uint16_t y1) {
  uint8_t buf[4];
  buf[0] = xb0;
  buf[1] = xb1;
  EPD_command(SSD1681_SET_RAMXPOS, buf, 2);
  buf[0] = y0;
  buf[1] = y0 >> 8;
  buf[2] = y1;
  buf[3] = y1 >> 8;
  EPD_command(SSD1681_SET_RAMYPOS, buf, 4);
  buf[0] = xb0;
  EPD_command(SSD1681_SET_RAMXCOUNT, buf, 1);
  buf[0] = y0;
  buf[1] = y0 >> 8;
  EPD_command(SSD1681_SET_RAMYCOUNT, buf, 2);
}

/**************************************************************************/
/*!
    @brief Start a fast update. The NOP ends the RAM write, then display
    mode 2 runs with clock and analog already on.
*/
/**************************************************************************/
void Adafruit_SSD1681::fastUpdate(void) {
  EPD_command(SSD1681_NOP);
  uint8_t buf[1] = {0x0C};
  EPD_command(SSD1681_DISP_CTRL2, buf, 1);
  EPD_command(SSD1681_MASTER_ACTIVATE);
}
