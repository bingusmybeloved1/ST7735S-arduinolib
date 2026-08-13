// src/ST7735S.h
#ifndef ST7735S_H
#define ST7735S_H

#include <Arduino.h>
#include <SPI.h>

// Color definitions (RGB565)
#define ST7735S_BLACK   0x0000
#define ST7735S_WHITE   0xFFFF
#define ST7735S_RED     0xF800
#define ST7735S_GREEN   0x07E0
#define ST7735S_BLUE    0x001F
#define ST7735S_CYAN    0x07FF
#define ST7735S_MAGENTA 0xF81F
#define ST7735S_YELLOW  0xFFE0

// ST7735S Commands
#define ST7735S_NOP     0x00
#define ST7735S_SWRESET 0x01
#define ST7735S_RDDID   0x04
#define ST7735S_RDDST   0x09
#define ST7735S_SLPIN   0x10
#define ST7735S_SLPOUT  0x11
#define ST7735S_PTLON   0x12
#define ST7735S_NORON   0x13
#define ST7735S_INVOFF  0x20
#define ST7735S_INVON   0x21
#define ST7735S_DISPOFF 0x28
#define ST7735S_DISPON  0x29
#define ST7735S_CASET   0x2A
#define ST7735S_RASET   0x2B
#define ST7735S_RAMWR   0x2C
#define ST7735S_RAMRD   0x2E
#define ST7735S_PTLAR   0x30
#define ST7735S_COLMOD  0x3A
#define ST7735S_MADCTL  0x36

// MADCTL bits
#define ST7735S_MADCTL_MY  0x80
#define ST7735S_MADCTL_MX  0x40
#define ST7735S_MADCTL_MV  0x20
#define ST7735S_MADCTL_ML  0x10
#define ST7735S_MADCTL_RGB 0x00
#define ST7735S_MADCTL_BGR 0x08

class ST7735S {
public:
    ST7735S(int8_t cs, int8_t dc, int8_t rst, int8_t mosi = -1, int8_t sck = -1);
    
    void begin(uint32_t spiFreq = 8000000);
    void reset();
    
    void setRotation(uint8_t rotation);
    uint16_t width();
    uint16_t height();
    
    void drawPixel(int16_t x, int16_t y, uint16_t color);
    void fillScreen(uint16_t color);
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    
    void setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
    
    void setCursor(int16_t x, int16_t y);
    int16_t getCursorX();
    int16_t getCursorY();
    void setTextColor(uint16_t color);
    void setTextColor(uint16_t color, uint16_t background);
    void setTextSize(uint8_t size);
    void setTextWrap(bool wrap);
    
    void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t background, uint8_t size);
    size_t write(uint8_t c);
    void print(const char* str);
    void println(const char* str);
    void println();
    
    static uint16_t color565(uint8_t r, uint8_t g, uint8_t b);
    
private:
    void writeCommand(uint8_t cmd);
    void writeData(uint8_t data);
    void writeData16(uint16_t data);
    void writeCommandData(uint8_t cmd, const uint8_t* data, size_t len);
    void spiBegin();
    void spiEnd();
    
    int8_t _cs, _dc, _rst, _mosi, _sck;
    uint32_t _spiFreq;
    uint8_t _rotation;
    uint16_t _width, _height;
    int16_t _cursorX, _cursorY;
    uint16_t _textColor, _textBackground;
    uint8_t _textSize;
    bool _textWrap;
    SPIClass* _spi;
};

#endif