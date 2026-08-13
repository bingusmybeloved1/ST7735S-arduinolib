// examples/HelloST7735S/HelloST7735S.ino
#include <ST7735S.h>

// Initialize display with default pins (CS=10, DC=9, RST=8, MOSI=11, SCK=13)
ST7735S tft(10, 9, 8, 11, 13);

void setup() {
    Serial.begin(115200);
    Serial.println("ST7735S Display Test");
    
    // Initialize display
    tft.begin();
    
    // Test all rotations
    for(uint8_t rotation = 0; rotation < 4; rotation++) {
        tft.setRotation(rotation);
        tft.fillScreen(ST7735S_BLACK);
        
        Serial.printf("Rotation %d: %dx%d\n", rotation, tft.width(), tft.height());
        
        // Draw title
        tft.setCursor(0, 5);
        tft.setTextColor(ST7735S_YELLOW);
        tft.setTextSize(2);
        tft.print("Rotation ");
        tft.print(rotation);
        
        // Draw rectangles
        tft.drawRect(5, 30, 50, 40, ST7735S_RED);
        tft.drawRect(10, 35, 40, 30, ST7735S_BLUE);
        
        // Draw lines
        tft.drawLine(70, 30, 110, 70, ST7735S_GREEN);
        tft.drawLine(70, 70, 110, 30, ST7735S_GREEN);
        
        // Draw filled rectangle
        tft.fillRect(5, 80, 30, 20, ST7735S_MAGENTA);
        
        // Text sizes
        tft.setCursor(5, 105);
        tft.setTextColor(ST7735S_WHITE);
        tft.setTextSize(1);
        tft.print("Size 1");
        
        tft.setCursor(5, 118);
        tft.setTextSize(2);
        tft.print("Size 2");
        
        tft.setCursor(5, 140);
        tft.setTextSize(3);
        tft.print("Size 3");
        
        delay(2000);
    }
    
    // Final test with wrap
    tft.setRotation(0);
    tft.fillScreen(ST7735S_BLACK);
    tft.setCursor(0, 0);
    tft.setTextColor(ST7735S_CYAN);
    tft.setTextSize(1);
    tft.println("This is a test of");
    tft.println("text wrapping!");
    tft.println("All ASCII chars:");
    
    // Print all printable ASCII characters
    tft.setTextColor(ST7735S_WHITE);
    for(char c = 32; c <= 126; c++) {
        tft.write(c);
        if(tft.getCursorX() > tft.width() - 10) {
            tft.println();
        }
    }
    
    delay(3000);
}

void loop() {
    // Cycle through colors
    tft.fillScreen(ST7735S_RED);
    delay(500);
    tft.fillScreen(ST7735S_GREEN);
    delay(500);
    tft.fillScreen(ST7735S_BLUE);
    delay(500);
    tft.fillScreen(ST7735S_YELLOW);
    delay(500);
    tft.fillScreen(ST7735S_MAGENTA);
    delay(500);
    tft.fillScreen(ST7735S_CYAN);
    delay(500);
    tft.fillScreen(ST7735S_WHITE);
    delay(500);
    tft.fillScreen(ST7735S_BLACK);
    delay(500);
}