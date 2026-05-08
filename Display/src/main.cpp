#include <Adafruit_Protomatter.h>
#include "effects.h"
#include "effect_presets.h"

uint8_t rgbPins[]  = {7, 8, 9, 10, 11, 12};
uint8_t addrPins[] = {17, 18, 19, 20, 21};
uint8_t clockPin   = 14;
uint8_t latchPin   = 15;
uint8_t oePin      = 16;

Adafruit_Protomatter matrix(
  64, 4, 1, rgbPins, 4, addrPins, clockPin, latchPin, oePin, false);

double pi = 3.14159265359;
int circle_x = 0;
int res_x = 64;
int res_y = 32;
double x_low = -2;
double x_high = 2;
double y_low = -1;
double y_high = 1;
double brightness = 0.2;
// NEOFX::linear_gradient effect{NEOFX::rainbow, 1.0, 1.0, pi/4};
// NEOFX::radial effect{NEOFX::rainbow, 1.0, 1.0};
auto effect = NEOFX::effect_presets::white_chase;
double t = 0;
double dt = 0.1;
void setup(void) {
  Serial.begin(9600);

  // Initialize matrix...
  ProtomatterStatus status = matrix.begin();
  Serial.print("Protomatter begin() status: ");
  Serial.println((int)status);
  if(status != PROTOMATTER_OK) {
    for(;;);
  }

  matrix.drawPixel(0, 0, matrix.color565(255, 255, 255));
  matrix.drawPixel(63, 0, matrix.color565(255, 0, 0));
  matrix.drawPixel(63, 31, matrix.color565(0, 255, 0));
  matrix.drawPixel(0, 31, matrix.color565(0, 0, 255));

  matrix.show();
}

void loop(void) {
  for (int i = 0; i < res_x; i++){
    double a = 0;
    double b = res_x - 1;
    double c = x_low;
    double d = x_high;
    double x_in = i;
    double x = c + (x_in-a)*(d-c)/(b-a);
    for (int j = 0; j < res_y; j++){
      double a = 0;
      double b = res_y - 1;
      double c = y_low;
      double d = y_high;
      double y_in = j;
      double y = c + (y_in-a)*(d-c)/(b-a);

      NEOFX::RGB color = effect(x, y, t)*brightness;
      matrix.drawPixel(i, j, matrix.color565(color.R*255, color.G*255, color.B*255));
    }  
  }
  matrix.show();


  t += 0.1;
  delay(33);

}