#include <Servo.h>
#include <LiquidCrystal.h>

Servo thumb;
Servo index;
Servo middle;

int lcd_key     = 0;
int adc_key_in  = 0;
#define btnRIGHT  2
#define btnUP     5
#define btnDOWN   4
#define btnLEFT   3
#define btnSELECT 6
#define btnNONE   7

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);


int i=0;
int x=0;// Analog Container
int screenpast=0;
int screennow=0;
int cmenu=1;
int times=1;
int etimes=0;
bool handwrist=LOW; // LOW =Hand; HIGH = Wrist
bool opsys=LOW;


int option; //running counter for the options

// 0 - Okay / Start
// x - back / stop
// <> ^V navigation only?

void setup()
{
  // IO Setup
  for(i=4; i<10; i++){
    pinMode(i,OUTPUT);
  }
  //Serial Port Setup
  Serial.begin(9600);
  //LCD Setup
  lcd.begin(16,2);
  //Servo Setup
  thumb.attach(3);
  index.attach(10);
  middle.attach(11);  
  // Opening Screen
  lcd.print("PROJECT APRO");
  lcd.setCursor(0,1);
  lcd.print("Version 6");
  screennow=0;
  delay(2000);
  // Set to Run on Therapy Mode (LOW) or Service Mode (HIGH)
  if(digitalRead(2)==HIGH) {opsys=LOW; }
  else {opsys=HIGH;}
  // Clear Screen 0
  lcd.home();
  lcd.clear();
  //Screen 1
  lcd.print("Choose Option");
  lcd.setCursor(0,1);
  lcd.print(">Hand ");
}

void scrnrei()
{
  // Clear Screen 0
  lcd.home();
  lcd.clear();
  //Screen 1
  lcd.print("Choose Option");
  lcd.setCursor(0,1);
  lcd.print(">Hand ");
}

int buttonint(){
	adc_key_in = analogRead(0);      // read the value from the sensor
// For V1.0 comment the other threshold and use the one below:
	if (adc_key_in < 50)   return btnRIGHT;
	if (adc_key_in < 150)  return btnUP;
	if (adc_key_in < 265)  return btnDOWN;
	if (adc_key_in < 460)  return btnLEFT;
	if (adc_key_in < 690)  return btnSELECT;

	return btnNONE;  // when all others fail, return this...
}

void loop()
{
  scrnrei();
  // fetches LCD Button Status Value
  x=buttonint();
  lcd.print(x);
  delay(1000);
}



