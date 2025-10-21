#include <Arduino.h>
#include <FastLED.h>
#include <M5_PbHub.h>
#include <MicroOscSlip.h>




#define BROCHE_ATOM_FIL_BLANC 32
#define BROCHE_ATOM_FIL_JAUNE 26
#define MON_BOUTON_ATOM 39
#define MON_PIXEL_ATOM 27
#define KEY_CHANNEL 0
#define KEY_CHANNEL2 1



// put function declarations here:
//CRGB keyPixel;
CRGB AtomPixel;
M5_PbHub myPbHub;
MicroOscSlip<128> monOsc(&Serial);



void setup() {
  // Initialiser FastLED pour contrôler le pixel RGB du M5Stack Key Unit
  //FastLED.addLeds< WS2812, BROCHE_ATOM_FIL_JAUNE , GRB >(&keyPixel, 1); 
  FastLED.addLeds< WS2812, MON_PIXEL_ATOM , GRB >(&AtomPixel, 1); 
  //pinMode( BROCHE_ATOM_FIL_BLANC , INPUT_PULLUP );
  pinMode( MON_BOUTON_ATOM , INPUT_PULLUP );
  Wire.begin();
  myPbHub.begin();
  myPbHub.setPixelCount( KEY_CHANNEL , 1);
}

void loop() {

  //int maLectureKey = digitalRead( BROCHE_ATOM_FIL_BLANC );
  int maLectureLight = myPbHub.analogRead( KEY_CHANNEL );
  int maLectureAngle = myPbHub.analogRead( KEY_CHANNEL2 );
  int maLectureBouton = digitalRead( MON_BOUTON_ATOM );

  monOsc.sendInt( "/light" , maLectureLight);
  monOsc.sendInt( "/angle" , maLectureAngle);
  

  if (maLectureBouton == 1) {
    AtomPixel = CRGB(0,0,0);
  } else {
    
    AtomPixel = CRGB(255,255,0);
  }

  if (maLectureAngle > 0) {
    myPbHub.setPixelColor( KEY_CHANNEL , 0 , 0,0,0 );
    //keyPixel = CRGB(0,0,0);
  } else {
    myPbHub.setPixelColor( KEY_CHANNEL , 0 , 0,0,255 );
    //keyPixel = CRGB(255,255,0);
  }

  


  delay(100);
  FastLED.show();


  Serial.begin(115200);
}
