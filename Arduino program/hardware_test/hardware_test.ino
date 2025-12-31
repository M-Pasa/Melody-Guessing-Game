/*
 * HARDWARE TEST - Melody Guessing Game
 * Tests all pins used in the game
 */

const int BUZZER_PIN = 10;

const int P1_BTN_OPT1 = 2;
const int P1_BTN_OPT2 = 3;
const int P2_BTN_OPT1 = 6;
const int P2_BTN_OPT2 = 7;

const int P1_LED_GREEN = 4;
const int P1_LED_RED = 5;
const int P2_LED_GREEN = 8;
const int P2_LED_RED = 9;

void setup() {
    Serial.begin(9600);
    
    pinMode(BUZZER_PIN, OUTPUT);
    
    pinMode(P1_BTN_OPT1, INPUT_PULLUP);
    pinMode(P1_BTN_OPT2, INPUT_PULLUP);
    pinMode(P2_BTN_OPT1, INPUT_PULLUP);
    pinMode(P2_BTN_OPT2, INPUT_PULLUP);
    
    pinMode(P1_LED_GREEN, OUTPUT);
    pinMode(P1_LED_RED, OUTPUT);
    pinMode(P2_LED_GREEN, OUTPUT);
    pinMode(P2_LED_RED, OUTPUT);
    
    Serial.println("=== HARDWARE TEST ===");
    
    // Blink ALL LEDs together + buzzer
    for (int i = 0; i < 3; i++) {
        digitalWrite(P1_LED_GREEN, HIGH);
        digitalWrite(P1_LED_RED, HIGH);
        digitalWrite(P2_LED_GREEN, HIGH);
        digitalWrite(P2_LED_RED, HIGH);
        tone(BUZZER_PIN, 1000, 200);
        delay(300);
        
        digitalWrite(P1_LED_GREEN, LOW);
        digitalWrite(P1_LED_RED, LOW);
        digitalWrite(P2_LED_GREEN, LOW);
        digitalWrite(P2_LED_RED, LOW);
        delay(300);
    }
    
    Serial.println("Ready! Press buttons to test.");
}

void loop() {
    // P1 Button 1 -> P1 Green LED + low tone
    if (digitalRead(P1_BTN_OPT1) == LOW) {
        digitalWrite(P1_LED_GREEN, HIGH);
        tone(BUZZER_PIN, 262, 150);  // C4
        Serial.println("P1 Btn1 - Green");
        delay(200);
        digitalWrite(P1_LED_GREEN, LOW);
    }
    
    // P1 Button 2 -> P1 Red LED + higher tone
    if (digitalRead(P1_BTN_OPT2) == LOW) {
        digitalWrite(P1_LED_RED, HIGH);
        tone(BUZZER_PIN, 330, 150);  // E4
        Serial.println("P1 Btn2 - Red");
        delay(200);
        digitalWrite(P1_LED_RED, LOW);
    }
    
    // P2 Button 1 -> P2 Green LED + even higher tone
    if (digitalRead(P2_BTN_OPT1) == LOW) {
        digitalWrite(P2_LED_GREEN, HIGH);
        tone(BUZZER_PIN, 392, 150);  // G4
        Serial.println("P2 Btn1 - Green");
        delay(200);
        digitalWrite(P2_LED_GREEN, LOW);
    }
    
    // P2 Button 2 -> P2 Red LED + highest tone
    if (digitalRead(P2_BTN_OPT2) == LOW) {
        digitalWrite(P2_LED_RED, HIGH);
        tone(BUZZER_PIN, 523, 150);  // C5
        Serial.println("P2 Btn2 - Red");
        delay(200);
        digitalWrite(P2_LED_RED, LOW);
    }
    
    delay(50);
}
