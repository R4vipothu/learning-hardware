// ===== Pin & array setup =====
const int LEDPINS[5] = {2, 3, 4, 5, 6};              // one LED per "lane" the player can occupy
bool obstaclePin[5] = {false, false, false, false, false}; // tracks which lanes currently have an obstacle
const int ARRAY_SIZE = 5;                             // number of lanes/LEDs (used everywhere instead of magic number 5)

const int AXPin = A0;                                 // joystick X-axis analog input pin
unsigned long prevMoveTime = 0;                       // timestamp of the last time we checked joystick movement
const int moveInterval = 75;                          // how often (ms) we allow the player to move one lane


int playerPin;                                        // index (0-4) of the lane the player is currently in

int maxObstacles;                                     // how many obstacles should be on the board at once (increases with score)
unsigned long timeBeforeExplosion;                    // how long (ms) obstacles wait before "exploding"/resolving
unsigned long prevExpTime;                            // timestamp of the last explosion/resolution event
int maxTime;                                          // upper bound (ms) for random explosion delay (shrinks as game speeds up)
int minTime;                                          // lower bound (ms) for random explosion delay

//LED Blink
bool obstacleLedState;                                // current on/off state used to blink obstacle LEDs
unsigned long prevBlinkTime;                          // timestamp of the last blink toggle
int blinkInterval;                                    // how often (ms) obstacle LEDs toggle on/off

int score;                                            // number of rounds survived

void setup() {
  // put your setup code here, to run once:

  // Set all 5 LED pins as outputs
  pinMode(LEDPINS[0], OUTPUT);
  pinMode(LEDPINS[1], OUTPUT);
  pinMode(LEDPINS[2], OUTPUT);
  pinMode(LEDPINS[3], OUTPUT);
  pinMode(LEDPINS[4], OUTPUT);

  playerPin = 0;              // player starts in lane 0
  timeBeforeExplosion = -1;   // (unsigned long, so this wraps to a huge number) forces the "not enough obstacles yet" branch to run first time through loop()
  maxObstacles = 1;           // start with just 1 obstacle on the board
  prevExpTime = 0;
  maxTime = 4000;             // obstacles initially wait up to 4 seconds before resolving
  minTime = 1000;             // ...and at least 1 second

  obstacleLedState = false;
  prevBlinkTime = 0;
  blinkInterval = 75;         // obstacle LEDs blink every 75ms

  score = 0;

  randomSeed(analogRead(A4)); //ig this reads random noise 
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currTime = millis();

  // Turn off all LEDs at the start of each loop pass; they'll be
  // selectively turned back on below based on current game state
  for (int i = 0; i < ARRAY_SIZE; i++) {
    digitalWrite(LEDPINS[i], LOW);
  }

  // ===== Handle player movement (throttled by moveInterval) =====
  if (currTime - prevMoveTime >= moveInterval) {
    int x = analogRead(AXPin);
    if (x < 490 && playerPin < 4) {      // joystick pushed one way -> move right (up to last lane)
      playerPin+=1;
    }
    else if (x > 530 && playerPin > 0) { // joystick pushed other way -> move left (down to lane 0)
      playerPin-=1;
    }

    prevMoveTime = currTime;
  }
  
  // ===== Check whether the board currently has the required number of obstacles =====
  bool hasEnoughObs = false;
  int checkedObst = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    if (obstaclePin[i] == true) {
      checkedObst++;
    }
  }
  if (checkedObst == maxObstacles) {
    hasEnoughObs = true;
  }

  // If not enough obstacles exist yet, keep randomly placing them
  // (avoiding the player's current lane and lanes that already have one)
  // until the target count is reached, then roll a new explosion delay.
  while (!hasEnoughObs) {
    if (checkedObst == maxObstacles) {
      hasEnoughObs = true;
      timeBeforeExplosion = random(minTime, maxTime); // pick how long until this batch of obstacles resolves
      break;
    }
    int ranPos = random(ARRAY_SIZE);
    if (ranPos != playerPin && !obstaclePin[ranPos]){
      obstaclePin[ranPos] = true;
      checkedObst++;
    }
  }

  // ===== Time's up: resolve the current obstacles =====
  if(currTime - prevExpTime >= timeBeforeExplosion){
    if (obstaclePin[playerPin]) {
      // Player's lane had an obstacle when time ran out -> game over
      Serial.println("GAME OVER!");
      while (true) { //lose sequence
        for (int i = 0; i < ARRAY_SIZE; i++) {
          digitalWrite(LEDPINS[i], LOW);
        }
        // Chase all 5 LEDs on/off in sequence, forever (until reset)
        for (int i = 0; i < ARRAY_SIZE; i++) {
          digitalWrite(LEDPINS[i], HIGH);
          delay(200);
          digitalWrite(LEDPINS[i], LOW);
        }
      }
    }
    
    // Player survived this round: speed up the game (down to a 1000ms floor)
    if (maxTime > 1000) {
      maxTime -= 1000; //lower time between explosions
    }
    // Clear all obstacles so a fresh set gets placed next loop
    for (int i = 0; i < ARRAY_SIZE; i++) {
      obstaclePin[i] = false;
    }
    prevExpTime = currTime;
    score++;
    if (score%6==0) {maxObstacles++;} // every 6 points, add another simultaneous obstacle
  }

  // ===== Blink timer for obstacle LEDs (non-blocking toggle) =====
  if(currTime - prevBlinkTime >= blinkInterval){
    prevBlinkTime = currTime;
    obstacleLedState = !obstacleLedState; // flip blink state on/off
  }

  // ===== Draw current frame =====
  digitalWrite(LEDPINS[playerPin], HIGH); // player LED is always solid on
  if (obstacleLedState) {
    // Only light up obstacle LEDs during the "on" half of the blink cycle
    for (int i = 0; i < ARRAY_SIZE; i++) {
      if (obstaclePin[i]) {
        digitalWrite(LEDPINS[i], HIGH);
      }
    }
  }
}
