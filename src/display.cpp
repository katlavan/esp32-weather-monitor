#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "display.h"

static Adafruit_SSD1306 d(128, 64, &Wire, -1);
static int screen = 0;

static String shorten(const String& s, uint8_t n){ return s.length()<=n? s : s.substring(0,n-1)+"…"; }
static void drawText(int x,int y,uint8_t sz,const String& s){ d.setTextSize(sz); d.setTextColor(SSD1306_WHITE); d.setCursor(x,y); d.print(s); }

static void drawSun(int cx,int cy){ d.fillCircle(cx,cy,10,SSD1306_WHITE); for(int a=0;a<360;a+=45){ int x1=cx+cos(a*DEG_TO_RAD)*14, y1=cy+sin(a*DEG_TO_RAD)*14; int x2=cx+cos(a*DEG_TO_RAD)*18, y2=cy+sin(a*DEG_TO_RAD)*18; d.drawLine(x1,y1,x2,y2,SSD1306_WHITE);} }
static void drawCloud(int cx,int cy){ d.fillCircle(cx-6,cy,12,SSD1306_WHITE); d.fillCircle(cx+6,cy,12,SSD1306_WHITE); d.fillCircle(cx,cy-6,10,SSD1306_WHITE); }
static void drawRain(int cx,int cy){ drawCloud(cx,cy); for(int i=-6;i<=6;i+=6) d.drawLine(cx+i,cy+12,cx+i-2,cy+18,SSD1306_WHITE); }
static void drawSnow(int cx,int cy){ d.drawLine(cx,cy-8,cx,cy+8,SSD1306_WHITE); d.drawLine(cx-8,cy,cx+8,cy,SSD1306_WHITE); d.drawLine(cx-6,cy-6,cx+6,cy+6,SSD1306_WHITE); d.drawLine(cx-6,cy+6,cx+6,cy-6,SSD1306_WHITE); }
static void drawArrow(int cx,int cy,float deg){ float a=deg*DEG_TO_RAD; int x2=cx+cos(a)*15, y2=cy+sin(a)*15; d.drawLine(cx,cy,x2,y2,SSD1306_WHITE); int x3=x2-cos(a+0.5)*5, y3=y2-sin(a+0.5)*5; int x4=x2-cos(a-0.5)*5, y4=y2-sin(a-0.5)*5; d.drawLine(x2,y2,x3,y3,SSD1306_WHITE); d.drawLine(x2,y2,x4,y4,SSD1306_WHITE); }

void display_begin() {
    Wire.begin(SDA_PIN, SCL_PIN);
    d.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
    d.setRotation(2);
    d.clearDisplay(); d.display();
}

void display_set_screen(int idx){ screen = (idx%3+3)%3; }
void display_next(){ display_set_screen(screen+1); }

static void drawScreen1(){
    d.clearDisplay();
    drawText(0,0,2,String(WEATHER.temp,1)+"C");
    drawText(0,52,1,shorten(WEATHER.condition,20));
    int cx=100, cy=32;
    if(WEATHER.condition.indexOf("Rain")>=0) drawRain(cx,cy);
    else if(WEATHER.condition.indexOf("Cloud")>=0) drawCloud(cx,cy);
    else if(WEATHER.condition.indexOf("Snow")>=0) drawSnow(cx,cy);
    else drawSun(cx,cy);
    d.display();
}

static void drawScreen2(){
    d.clearDisplay();
    // drop + %
    int kx=16, ky=16; d.fillCircle(kx,ky,8,SSD1306_WHITE); d.fillTriangle(kx-6,ky-2,kx+6,ky-2,kx,ky-14,SSD1306_WHITE);
    drawText(36,8,2,String(WEATHER.humidity)+"%");
    // barometer without text
    int bx=24, by=48; d.drawCircle(bx,by,12,SSD1306_WHITE); d.drawLine(bx,by,bx+8,by-5,SSD1306_WHITE);
    drawText(50,42,2,String(WEATHER.pressure));
    d.display();
}

static void drawScreen3(){
    d.clearDisplay();
    drawText(0,0,2,String(WEATHER.windSpeed*3.6,1)+"km/h");
    drawArrow(64,40,WEATHER.windDeg);
    d.display();
}

void display_render(){
    if      (screen==0) drawScreen1();
    else if (screen==1) drawScreen2();
    else                drawScreen3();
}
