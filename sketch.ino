#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define FEED_BUTTON 2
#define PLAY_BUTTON 4
#define SLEEP_BUTTON 5

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

enum PetState {
  HAPPY,
  HUNGRY,
  SLEEPY,
  PLAYING,
  SICK,
  DEAD
};

enum PetMood {
  EXCITED,
  CONTENT,
  NEUTRAL,
  SAD,
  ANGRY
};

struct AIPet {
  String name;
  int hunger;
  int energy;
  int happiness;
  int health;
  int age;
  PetState state;
  PetMood mood;
  unsigned long lastUpdate;
  unsigned long birthTime;
  int intelligence;
  int playfulness;
};

AIPet myPet;
unsigned long lastButtonCheck = 0;
unsigned long animationTimer = 0;
int animationFrame = 0;

void setup() {
  Serial.begin(115200);

  pinMode(FEED_BUTTON, INPUT_PULLUP);
  pinMode(PLAY_BUTTON, INPUT_PULLUP);
  pinMode(SLEEP_BUTTON, INPUT_PULLUP);

  Serial.println("Initializing display...");
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  Serial.println("Display initialized successfully!");

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  initializePet();
  showBirthScreen();
  delay(3000);
}

void loop() {
  unsigned long currentTime = millis();

  checkButtons();
  updatePetAI(currentTime);
  updateDisplay();

  delay(100);
}

void initializePet() {
  myPet.name = "AI-chan";
  myPet.hunger = 80;
  myPet.energy = 100;
  myPet.happiness = 85;
  myPet.health = 100;
  myPet.age = 0;
  myPet.state = HAPPY;
  myPet.mood = CONTENT;
  myPet.lastUpdate = millis();
  myPet.birthTime = millis();
  myPet.intelligence = 50;
  myPet.playfulness = 70;

  Serial.println("AI Tamagotchi Born!");
  Serial.println("Name: " + myPet.name);
}

void showBirthScreen() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(25, 10);
  display.println("BIRTH!");

  display.setTextSize(1);
  display.setCursor(25, 35);
  display.println("Meet " + myPet.name);
  display.setCursor(15, 50);
  display.println("Your AI companion");

  display.display();
}

void checkButtons() {
  unsigned long currentTime = millis();
  if (currentTime - lastButtonCheck < 200) return;

  if (digitalRead(FEED_BUTTON) == LOW) {
    feedPet();
    lastButtonCheck = currentTime;
  }

  if (digitalRead(PLAY_BUTTON) == LOW) {
    playWithPet();
    lastButtonCheck = currentTime;
  }

  if (digitalRead(SLEEP_BUTTON) == LOW) {
    petSleep();
    lastButtonCheck = currentTime;
  }
}

void feedPet() {
  if (myPet.state == DEAD) return;

  myPet.hunger = min(100, myPet.hunger + 25);
  myPet.happiness = min(100, myPet.happiness + 10);

  if (myPet.hunger > 90) {
    myPet.health = max(0, myPet.health - 5);
    showMessage("Too full!");
  } else {
    myPet.health = min(100, myPet.health + 5);
    showMessage("Yummy!");
  }

  Serial.println("Fed " + myPet.name + " - Hunger: " + String(myPet.hunger));
}

void playWithPet() {
  if (myPet.state == DEAD) return;

  if (myPet.energy < 20) {
    showMessage("Too tired!");
    return;
  }

  myPet.state = PLAYING;
  myPet.happiness = min(100, myPet.happiness + 20);
  myPet.energy = max(0, myPet.energy - 15);
  myPet.intelligence = min(100, myPet.intelligence + 2);

  showMessage("Fun time!");
  Serial.println("Playing with " + myPet.name + " - Happiness: " + String(myPet.happiness));
}

void petSleep() {
  if (myPet.state == DEAD) return;

  myPet.state = SLEEPY;
  myPet.energy = min(100, myPet.energy + 30);
  myPet.health = min(100, myPet.health + 10);

  showMessage("Sweet dreams!");
  Serial.println(myPet.name + " is sleeping - Energy: " + String(myPet.energy));
}

void updatePetAI(unsigned long currentTime) {
  if (currentTime - myPet.lastUpdate < 5000) return;

  myPet.age = (currentTime - myPet.birthTime) / 60000;

  if (myPet.state != DEAD) {
    myPet.hunger = max(0, myPet.hunger - 2);
    myPet.energy = max(0, myPet.energy - 1);

    if (myPet.hunger < 20) {
      myPet.happiness = max(0, myPet.happiness - 3);
      myPet.health = max(0, myPet.health - 2);
    }

    if (myPet.energy < 10) {
      myPet.happiness = max(0, myPet.happiness - 2);
    }

    if (myPet.health < 30) {
      myPet.state = SICK;
      myPet.happiness = max(0, myPet.happiness - 1);
    }

    if (myPet.health <= 0) {
      myPet.state = DEAD;
      Serial.println(myPet.name + " has died... RIP");
    }

    updateMood();
    updateState();
  }

  myPet.lastUpdate = currentTime;
}

void updateMood() {
  if (myPet.happiness > 80) {
    myPet.mood = EXCITED;
  } else if (myPet.happiness > 60) {
    myPet.mood = CONTENT;
  } else if (myPet.happiness > 40) {
    myPet.mood = NEUTRAL;
  } else if (myPet.happiness > 20) {
    myPet.mood = SAD;
  } else {
    myPet.mood = ANGRY;
  }
}

void updateState() {
  if (myPet.state == DEAD) return;

  if (myPet.state == PLAYING) {
    myPet.state = HAPPY;
  }

  if (myPet.hunger < 30 && myPet.state != SICK) {
    myPet.state = HUNGRY;
  } else if (myPet.energy < 20 && myPet.state != SICK) {
    myPet.state = SLEEPY;
  } else if (myPet.health > 30 && myPet.hunger > 30 && myPet.energy > 30) {
    myPet.state = HAPPY;
  }
}

void updateDisplay() {
  display.clearDisplay();

  drawPet();
  drawStats();
  drawControls();

  display.display();
}

void drawPet() {
  int x = 64;
  int y = 25;

  if (myPet.state == DEAD) {
    display.setTextSize(1);
    display.setCursor(45, 20);
    display.println("R.I.P");
    display.setCursor(40, 30);
    display.println(myPet.name);
    return;
  }

  unsigned long currentTime = millis();
  if (currentTime - animationTimer > 500) {
    animationFrame = (animationFrame + 1) % 4;
    animationTimer = currentTime;
  }

  switch (myPet.state) {
    case HAPPY:
      drawHappyPet(x, y);
      break;
    case HUNGRY:
      drawHungryPet(x, y);
      break;
    case SLEEPY:
      drawSleepyPet(x, y);
      break;
    case PLAYING:
      drawPlayingPet(x, y);
      break;
    case SICK:
      drawSickPet(x, y);
      break;
  }

  display.setTextSize(1);
  display.setCursor(35, 40);
  display.println(myPet.name);
}

void drawHappyPet(int x, int y) {
  display.fillCircle(x, y-5, 8, SSD1306_WHITE);

  display.fillCircle(x-3, y-8, 1, SSD1306_BLACK);
  display.fillCircle(x+3, y-8, 1, SSD1306_BLACK);

  display.drawLine(x-3, y-3, x+3, y-3, SSD1306_BLACK);

  if (animationFrame < 2) {
    display.drawLine(x-2, y-2, x+2, y-2, SSD1306_BLACK);
  }
}

void drawHungryPet(int x, int y) {
  display.fillCircle(x, y-5, 8, SSD1306_WHITE);

  display.fillCircle(x-3, y-8, 1, SSD1306_BLACK);
  display.fillCircle(x+3, y-8, 1, SSD1306_BLACK);

  display.drawCircle(x, y-2, 2, SSD1306_BLACK);

  display.setTextSize(1);
  display.setCursor(x+12, y-8);
  display.println("?");
}

void drawSleepyPet(int x, int y) {
  display.fillCircle(x, y-5, 8, SSD1306_WHITE);

  display.drawLine(x-4, y-8, x-2, y-8, SSD1306_BLACK);
  display.drawLine(x+2, y-8, x+4, y-8, SSD1306_BLACK);

  display.drawLine(x-2, y-3, x+2, y-3, SSD1306_BLACK);

  if (animationFrame == 0) {
    display.setTextSize(1);
    display.setCursor(x+10, y-12);
    display.println("z");
  } else if (animationFrame == 1) {
    display.setTextSize(1);
    display.setCursor(x+12, y-15);
    display.println("Z");
  }
}

void drawPlayingPet(int x, int y) {
  int bounceY = y + (animationFrame < 2 ? -2 : 0);

  display.fillCircle(x, bounceY-5, 8, SSD1306_WHITE);

  display.fillCircle(x-3, bounceY-8, 1, SSD1306_BLACK);
  display.fillCircle(x+3, bounceY-8, 1, SSD1306_BLACK);

  display.fillCircle(x, bounceY-2, 2, SSD1306_BLACK);

  display.setTextSize(1);
  display.setCursor(x-15, bounceY-12);
  display.println("!");
}

void drawSickPet(int x, int y) {
  display.fillCircle(x, y-5, 8, SSD1306_WHITE);

  display.drawLine(x-4, y-8, x-2, y-7, SSD1306_BLACK);
  display.drawLine(x+2, y-7, x+4, y-8, SSD1306_BLACK);

  display.drawLine(x-2, y-1, x+2, y-1, SSD1306_BLACK);
  display.drawLine(x-1, y-2, x+1, y, SSD1306_BLACK);

  display.setTextSize(1);
  display.setCursor(x+10, y-8);
  display.println("...");
}

void drawStats() {
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Age:" + String(myPet.age) + "m");

  display.setCursor(0, 10);
  display.println("HP:" + String(myPet.health));

  display.setCursor(70, 0);
  display.println("Food:" + String(myPet.hunger));

  display.setCursor(70, 10);
  display.println("Nrg:" + String(myPet.energy));
}

void drawControls() {
  display.setTextSize(1);
  display.setCursor(0, 55);
  display.println("Feed Play Sleep");
}

void showMessage(String message) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 25);
  display.println(message);
  display.display();
  delay(1500);
}