/*
 * Soil Moisture System - Time-Based Stability (Debounce)
 * Logic: Wait for 3 seconds of STABLE readings before switching.
 */

#define RELAY_PIN1    6
#define RELAY_PIN2    4
#define MOISTURE_PIN1 A0
#define MOISTURE_PIN2 A1

// --- SETTINGS ---
// The single target number. Above = Dry, Below = Wet.
#define TARGET_LEVEL 550

// How long (in ms) the value must be stable before acting
#define STABILITY_TIME 3000 
#define LOOP_DELAY 200      // How often we check (0.5 seconds)

// Calculate how many loop cycles equal 3 seconds
// 3000ms / 500ms = 6 consecutive checks needed
const int REQUIRED_VALID_READS = STABILITY_TIME / LOOP_DELAY; 

#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// Variables to track stability (Counters)
int dryCount1 = 0;
int wetCount1 = 0;
int dryCount2 = 0;
int wetCount2 = 0;

bool pump1On = false;
bool pump2On = false;

// Function to read sensor (keeps the average smoothing)
int readMoisture(int pin) {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delay(5);
  }
  return sum / 10;
}

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN1, OUTPUT);
  pinMode(RELAY_PIN2, OUTPUT);
  
  // Start with pumps OFF
  digitalWrite(RELAY_PIN1, RELAY_OFF);
  digitalWrite(RELAY_PIN2, RELAY_OFF);
  
  Serial.println("System Started: Waiting for stable readings...");
}

void loop() {
  int val1 = readMoisture(MOISTURE_PIN1);
  int val2 = readMoisture(MOISTURE_PIN2);

  // ================= PUMP 1 LOGIC =================
  if (val1 > TARGET_LEVEL) {
    // It looks DRY. Increase Dry Count, Reset Wet Count.
    dryCount1++;
    wetCount1 = 0;
  } else {
    // It looks WET. Increase Wet Count, Reset Dry Count.
    wetCount1++;
    dryCount1 = 0;
  }

  // ACTION: Only change pump if we have enough stable reads
  if (dryCount1 >= REQUIRED_VALID_READS && !pump1On) {
    pump1On = true;
    digitalWrite(RELAY_PIN1, RELAY_ON);
    Serial.println("Pump 1: ON (Confirmed Dry)");
  }
  else if (wetCount1 >= REQUIRED_VALID_READS && pump1On) {
    pump1On = false;
    digitalWrite(RELAY_PIN1, RELAY_OFF);
    Serial.println("Pump 1: OFF (Confirmed Wet)");
  }

  // ================= PUMP 2 LOGIC =================
  if (val2 > TARGET_LEVEL) {
    dryCount2++;
    wetCount2 = 0;
  } else {
    wetCount2++;
    dryCount2 = 0;
  }

  if (dryCount2 >= REQUIRED_VALID_READS && !pump2On) {
    pump2On = true;
    digitalWrite(RELAY_PIN2, RELAY_ON);
    Serial.println("Pump 2: ON (Confirmed Dry)");
  }
  else if (wetCount2 >= REQUIRED_VALID_READS && pump2On) {
    pump2On = false;
    digitalWrite(RELAY_PIN2, RELAY_OFF);
    Serial.println("Pump 2: OFF (Confirmed Wet)");
  }

  // ================= DEBUG =================
  Serial.print("P1 Val: "); Serial.print(val1);
  Serial.print(" [DryCnt: "); Serial.print(dryCount1);
  Serial.print("] | P2 Val: "); Serial.print(val2);
  Serial.print(" [DryCnt: "); Serial.print(dryCount2);
  Serial.println("]");

  delay(LOOP_DELAY); // Wait 0.5 seconds before next check