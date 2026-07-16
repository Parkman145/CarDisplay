#include <Adafruit_Protomatter.h>
#include <Adafruit_LIS3DH.h>

uint8_t rgbPins[]  = {7, 8, 9, 10, 11, 12};
uint8_t addrPins[] = {17, 18, 19, 20, 21};
uint8_t clockPin   = 14;
uint8_t latchPin   = 15;
uint8_t oePin      = 16;

#define LIS3DH_CLK 13
#define LIS3DH_MISO 12
#define LIS3DH_MOSI 11
#define LIS3DH_CS 10

Adafruit_LIS3DH lis = Adafruit_LIS3DH();


Adafruit_Protomatter matrix(
  64, 4, 1, rgbPins, 4, addrPins, clockPin, latchPin, oePin, false);

int res_x = 64;
int res_y = 32;
double brightness = 0.2;
void setup(void) {
  Serial.begin(115200);
 

  // Accelerometer setup
  if (! lis.begin(0x19)) {   // change this to 0x19 for alternative i2c address
    Serial.println("Couldnt start accelerometer");
    while (1) yield();
  }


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
  lis.read();

  sensors_event_t event;
  lis.getEvent(&event);

  Serial.print("\t\tX: "); Serial.print(event.acceleration.x);
  Serial.print(" \tY: "); Serial.print(event.acceleration.y);
  Serial.print(" \tZ: "); Serial.print(event.acceleration.z);
  Serial.println(" m/s^2 ");

  Serial.println();


  matrix.setCursor(0, 0);
  matrix.fillRect(0, 0, 64, 32, 0);
  matrix.print(event.acceleration.z);
  matrix.show();
  delay(33);

}