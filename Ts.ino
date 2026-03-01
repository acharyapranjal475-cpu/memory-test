#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels (From example code)
#define SCREEN_HEIGHT 32  // OLED display height, in pixels

#define OLED_RESET -1        // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C  ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);  // From example code (AdaFruit)

//define buttons and ports
#define yellowp 2
#define yButton 3
#define greenp 4
#define gButton 5
#define redp 7
#define rButton 8
#define bluep 9
#define bButton 10
#define buzzer 11

int score = 0;
int level = 2;
int time = 300;  //time in milliseconds
const int num = 100;
int seqList[num];  //initialize array that is used to control sequence of leds

void mapping(int n) {  //maps each value of integer n to a certain led output
	if (n == 1) {        //allows for led to be on and off for a set amount of time
		digitalWrite(yellowp, 1);
		tone(buzzer, 2000);
		delay(time);
		digitalWrite(yellowp, 0);
		noTone(buzzer);
		delay(150);
	} else if (n == 2) {
		digitalWrite(greenp, 1);
		tone(buzzer, 2500);
		delay(time);
		digitalWrite(greenp, 0);
		noTone(buzzer);
		delay(150);
	} else if (n == 3) {
		digitalWrite(redp, 1);
		tone(buzzer, 3000);
		delay(time);
		digitalWrite(redp, 0);
		noTone(buzzer);
		delay(150);
	} else if (n == 4) {
		digitalWrite(bluep, 1);
		tone(buzzer, 3500);
		delay(time);
		digitalWrite(bluep, 0);
		noTone(buzzer);
		delay(150);
	}
}

int waitPress() {
	while (true) {
		if (digitalRead(yButton) == 0) {
			while (digitalRead(yButton) == 0) {}
			return 1;
		}
		if (digitalRead(gButton) == 0) {
			while (digitalRead(gButton) == 0) {}
			return 2;
		}
		if (digitalRead(rButton) == 0) {
			while (digitalRead(rButton) == 0) {}
			return 3;
		}
		if (digitalRead(bButton) == 0) {
			while (digitalRead(bButton) == 0) {}
			return 4;
		}
	}
}

void wrongSound() {  //buzzer makes a certain sound when wrong button is pressed
	tone(buzzer, 250);
	delay(400);
	noTone(buzzer);
}

void correctSound() {  //buzzer makes a certain sound when right sequence is played
	tone(buzzer, 900);
	delay(150);
	noTone(buzzer);
}

int reduce_time(int level) {  //as level increases, time decreases
	int newTime = 300 - (level * 10);
	if (newTime < 120) {  //time can't be too low - we can't make the game too hard
		newTime = 120;
	}
	return newTime;
}

void playSequence() {
	delay(500);
	for (int i = 0; i < level; i++) {  // iterates through the sequence list using the value of the level
		mapping(seqList[i]);             //maps each value of the sequence list (from index 0 to index of level) to a certain led output
	}
}

void setup() {
	//initializing all pins
	pinMode(yellowp, OUTPUT);
	pinMode(yButton, INPUT_PULLUP);
	pinMode(greenp, OUTPUT);
	pinMode(gButton, INPUT_PULLUP);
	pinMode(redp, OUTPUT);
	pinMode(rButton, INPUT_PULLUP);
	pinMode(bluep, OUTPUT);
	pinMode(bButton, INPUT_PULLUP);
	pinMode(buzzer, OUTPUT);

	//importing random
	randomSeed(analogRead(A0));

	// initialize OLED display
	if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
		while (true)
			;  // stop if OLED fails
	}
	display.clearDisplay();
	display.display();

	for (int i = 0; i < num; i++) {
		seqList[i] = random(1, 5);
	}
}

void loop() {
	time = reduce_time(level);
  
	// display score and level on OLED
	display.clearDisplay();  // From example code (AdaFruit)
	display.setTextSize(2);  // FIX: setTextSize must be an int
	display.setTextColor(SSD1306_WHITE);

	display.setCursor(6, 12);
	display.print("Score: ");
	display.println(score);
	display.display();

	playSequence(); //continues sequence

	for (int i = 0; i < level; i++) { //more mapping
		int pressed = waitPress();
		mapping(pressed);

		if (pressed != seqList[i]) {  //game over conditions - if what is pressed doesn't match the array
			wrongSound();

			display.clearDisplay();
			display.setTextSize(1.5); 
			display.setTextColor(SSD1306_WHITE);
			display.setCursor(0, 6);
			display.print("GAME OVER! \n Score: ");
			display.print(score);
			display.display();
			delay(2000);

			score = 0; //reset score and level
			level = 2;

    if(score < 7) { //score below 7 means that player performed below average: calculated with us taking a 10 participant sample
      display.clearDisplay();
			display.setCursor(10, 14);
			display.print("Below Average! ");
			display.display();
			delay(1000);
      
		}
		if(score == 7) {
      display.clearDisplay();
			display.setCursor(10, 14);
			display.print(" Average! ");
			display.display();
      delay(1000);

		}
		if(score > 7) {
      display.clearDisplay();
			display.setCursor(10, 24);
			display.print("Above average! ");
			display.display();
			delay(1000);
		}
		if(score >= 9) {
      display.clearDisplay();
			display.setCursor(10, 24);
			display.print("Exceptional! ");
			display.display();
			delay(1000);
		}
    for (int j = 0; j < num; j++) { //generates another random sequence
      seqList[j] = random(1, 5);
    }
    delay(500);

    return;
		}

	}
	// if player got it right
	score += 1;
	correctSound();
	level += 1;
	delay(300);
}
