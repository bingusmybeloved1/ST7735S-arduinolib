// src/ST7735S.cpp
#include "ST7735S.h"
#include "font5x7.h"

ST7735S::ST7735S(int8_t cs, int8_t dc, int8_t rst, int8_t mosi, int8_t sck) {
    _cs = cs;
    _dc = dc;
    _rst = rst;
    _mosi = mosi;
    _sck = sck;
    _spiFreq = 8000000;
    _rotation = 0;
    _width = 128;
    _height = 160;
    _cursorX = 0;
    _cursorY = 0;
    _textColor = ST7735S_WHITE;
    _textBackground = ST7735S_BLACK;
    _textSize = 1;
    _textWrap = true;
    _spi = NULL;
}

void ST7735S::begin(uint32_t spiFreq) {
    _spiFreq = spiFreq;
    
    pinMode(_cs, OUTPUT);
    pinMode(_dc, OUTPUT);
    pinMode(_rst, OUTPUT);
    
    digitalWrite(_cs, HIGH);
    digitalWrite(_dc, HIGH);
    digitalWrite(_rst, HIGH);
    
    _spi = new SPIClass(HSPI);
    _spi->begin(_sck, -1, _mosi, _cs);
    _spi->setFrequency(_spiFreq);
    _spi->setBitOrder(MSBFIRST);
    _spi->setDataMode(SPI_MODE0);
    
    reset();
    
    // Initialization sequence
    writeCommand(ST7735S_SWRESET);
    delay(150);
    
    writeCommand(ST7735S_SLPOUT);
    delay(120);
    
    writeCommand(ST7735S_COLMOD);
    writeData(0x05); // 16-bit color
    
    writeCommand(ST7735S_MADCTL);
    writeData(0x00); // Normal orientation
    
    writeCommand(ST7735S_INVON);
    
    writeCommand(ST7735S_NORON);
    delay(10);
    
    writeCommand(ST7735S_DISPON);
    delay(100);
    
    setRotation(0);
}

void ST7735S::reset() {
    digitalWrite(_rst, HIGH);
    delay(10);
    digitalWrite(_rst, LOW);
    delay(10);
    digitalWrite(_rst, HIGH);
    delay(120);
}

void ST7735S::setRotation(uint8_t rotation) {
    _rotation = rotation;
    
    switch(rotation) {
        case 0:
            _width = 128;
            _height = 160;
            writeCommand(ST7735S_MADCTL);
            writeData(ST7735S_MADCTL_MX | ST7735S_MADCTL_MY);
            break;
        case 1:
            _width = 160;
            _height = 128;
            writeCommand(ST7735S_MADCTL);
            writeData(ST7735S_MADCTL_MY | ST7735S_MADCTL_MV);
            break;
        case 2:
            _width = 128;
            _height = 160;
            writeCommand(ST7735S_MADCTL);
            writeData(0x00);
            break;
        case 3:
            _width = 160;
            _height = 128;
            writeCommand(ST7735S_MADCTL);
            writeData(ST7735S_MADCTL_MX | ST7735S_MADCTL_MV);
            break;
        default:
            _rotation = 0;
            _width = 128;
            _height = 160;
            writeCommand(ST7735S_MADCTL);
            writeData(ST7735S_MADCTL_MX | ST7735S_MADCTL_MY);
            break;
    }
}

uint16_t ST7735S::width() {
    return _width;
}

uint16_t ST7735S::height() {
    return _height;
}

void ST7735S::drawPixel(int16_t x, int16_t y, uint16_t color) {
    if(x < 0 || x >= _width || y < 0 || y >= _height) return;
    
    setAddrWindow(x, y, x, y);
    spiBegin();
    digitalWrite(_dc, HIGH);
    _spi->write16(color);
    spiEnd();
}

void ST7735S::fillScreen(uint16_t color) {
    fillRect(0, 0, _width, _height, color);
}

void ST7735S::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    if(y < 0 || y >= _height) return;
    if(x < 0) {
        w += x;
        x = 0;
    }
    if(x + w > _width) {
        w = _width - x;
    }
    if(w <= 0) return;
    
    setAddrWindow(x, y, x + w - 1, y);
    
    spiBegin();
    digitalWrite(_dc, HIGH);
    for(int16_t i = 0; i < w; i++) {
        _spi->write16(color);
    }
    spiEnd();
}

void ST7735S::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    if(x < 0 || x >= _width) return;
    if(y < 0) {
        h += y;
        y = 0;
    }
    if(y + h > _height) {
        h = _height - y;
    }
    if(h <= 0) return;
    
    setAddrWindow(x, y, x, y + h - 1);
    
    spiBegin();
    digitalWrite(_dc, HIGH);
    for(int16_t i = 0; i < h; i++) {
        _spi->write16(color);
    }
    spiEnd();
}

void ST7735S::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    int16_t steep = abs(y1 - y0) > abs(x1 - x0);
    if(steep) {
        int16_t temp = x0;
        x0 = y0;
        y0 = temp;
        temp = x1;
        x1 = y1;
        y1 = temp;
    }
    
    if(x0 > x1) {
        int16_t temp = x0;
        x0 = x1;
        x1 = temp;
        temp = y0;
        y0 = y1;
        y1 = temp;
    }
    
    int16_t dx = x1 - x0;
    int16_t dy = abs(y1 - y0);
    int16_t err = dx / 2;
    int16_t ystep;
    
    if(y0 < y1) {
        ystep = 1;
    } else {
        ystep = -1;
    }
    
    for(int16_t x = x0; x <= x1; x++) {
        if(steep) {
            drawPixel(y0, x, color);
        } else {
            drawPixel(x, y0, color);
        }
        err -= dy;
        if(err < 0) {
            y0 += ystep;
            err += dx;
        }
    }
}

void ST7735S::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    drawFastHLine(x, y, w, color);
    drawFastHLine(x, y + h - 1, w, color);
    drawFastVLine(x, y, h, color);
    drawFastVLine(x + w - 1, y, h, color);
}

void ST7735S::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    if(x < 0) {
        w += x;
        x = 0;
    }
    if(y < 0) {
        h += y;
        y = 0;
    }
    if(x + w > _width) {
        w = _width - x;
    }
    if(y + h > _height) {
        h = _height - y;
    }
    if(w <= 0 || h <= 0) return;
    
    setAddrWindow(x, y, x + w - 1, y + h - 1);
    
    spiBegin();
    digitalWrite(_dc, HIGH);
    uint32_t pixels = (uint32_t)w * (uint32_t)h;
    for(uint32_t i = 0; i < pixels; i++) {
        _spi->write16(color);
    }
    spiEnd();
}

void ST7735S::setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    writeCommand(ST7735S_CASET);
    writeData16(x0);
    writeData16(x1);
    
    writeCommand(ST7735S_RASET);
    writeData16(y0);
    writeData16(y1);
    
    writeCommand(ST7735S_RAMWR);
}

void ST7735S::setCursor(int16_t x, int16_t y) {
    _cursorX = x;
    _cursorY = y;
}

int16_t ST7735S::getCursorX() {
    return _cursorX;
}

int16_t ST7735S::getCursorY() {
    return _cursorY;
}

void ST7735S::setTextColor(uint16_t color) {
    _textColor = color;
}

void ST7735S::setTextColor(uint16_t color, uint16_t background) {
    _textColor = color;
    _textBackground = background;
}

void ST7735S::setTextSize(uint8_t size) {
    if(size > 0) {
        _textSize = size;
    }
}

void ST7735S::setTextWrap(bool wrap) {
    _textWrap = wrap;
}

void ST7735S::drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t background, uint8_t size) {
    if(c < 32 || c > 126) {
        c = 127; // Use space for unsupported characters
    }
    
    uint8_t charIndex = c - 32;
    
    for(uint8_t i = 0; i < 5; i++) {
        uint8_t line = font5x7[charIndex][i];
        
        for(uint8_t j = 0; j < 8; j++) {
            if(line & (1 << j)) {
                if(size == 1) {
                    drawPixel(x + i, y + j, color);
                } else {
                    fillRect(x + i * size, y + j * size, size, size, color);
                }
            } else if(background != color) {
                if(size == 1) {
                    drawPixel(x + i, y + j, background);
                } else {
                    fillRect(x + i * size, y + j * size, size, size, background);
                }
            }
        }
    }
}

size_t ST7735S::write(uint8_t c) {
    if(c == '\n') {
        _cursorY += 8 * _textSize;
        _cursorX = 0;
    } else if(c == '\r') {
        _cursorX = 0;
    } else if(c >= 32 && c <= 126) {
        int16_t charWidth = 6 * _textSize;
        int16_t charHeight = 8 * _textSize;
        
        if(_cursorX + charWidth > _width) {
            if(_textWrap) {
                _cursorX = 0;
                _cursorY += charHeight;
            } else {
                return 1;
            }
        }
        
        if(_cursorY + charHeight > _height) {
            _cursorY = 0;
        }
        
        drawChar(_cursorX, _cursorY, c, _textColor, _textBackground, _textSize);
        _cursorX += charWidth;
    }
    
    return 1;
}

void ST7735S::print(const char* str) {
    while(*str) {
        write(*str++);
    }
}

void ST7735S::println(const char* str) {
    print(str);
    write('\n');
}

void ST7735S::println() {
    write('\n');
}

uint16_t ST7735S::color565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

void ST7735S::writeCommand(uint8_t cmd) {
    spiBegin();
    digitalWrite(_dc, LOW);
    _spi->transfer(cmd);
    digitalWrite(_dc, HIGH);
    spiEnd();
}

void ST7735S::writeData(uint8_t data) {
    spiBegin();
    digitalWrite(_dc, HIGH);
    _spi->transfer(data);
    spiEnd();
}

void ST7735S::writeData16(uint16_t data) {
    spiBegin();
    digitalWrite(_dc, HIGH);
    _spi->write16(data);
    spiEnd();
}

void ST7735S::writeCommandData(uint8_t cmd, const uint8_t* data, size_t len) {
    writeCommand(cmd);
    for(size_t i = 0; i < len; i++) {
        writeData(data[i]);
    }
}

void ST7735S::spiBegin() {
    _spi->beginTransaction(SPISettings(_spiFreq, MSBFIRST, SPI_MODE0));
    digitalWrite(_cs, LOW);
}

void ST7735S::spiEnd() {
    digitalWrite(_cs, HIGH);
    _spi->endTransaction();
}