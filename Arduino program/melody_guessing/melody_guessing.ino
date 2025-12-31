/*
 * MELODY GUESSING GAME - Arduino Controller (Memory Optimized)
 * 
 * Hardware Setup:
 *   Buzzer: Pin 10
 *   P1 Buttons: Pin 2, 3 → GND
 *   P2 Buttons: Pin 6, 7 → GND
 *   P1 LEDs: Pin 4 (green), 5 (red)
 *   P2 LEDs: Pin 8 (green), 9 (red)
 * 
 * Serial: 9600 baud
 */

// NO LCD library - saves ~500 bytes RAM

#define BUZZER_PIN 10
#define P1_BTN_OPT1 2
#define P1_BTN_OPT2 3
#define P2_BTN_OPT1 6
#define P2_BTN_OPT2 7
#define P1_LED_GREEN 4
#define P1_LED_RED 5
#define P2_LED_GREEN 8
#define P2_LED_RED 9

// Reduced melody size - 64 notes max (was 256)
#define MAX_NOTES 64

struct Note {
    unsigned int freq;
    unsigned int dur;
};

Note melody[MAX_NOTES];
byte noteCount = 0;
byte currentNoteIndex = 0;

unsigned long roundStartTime = 0;
unsigned long noteStartTime = 0;
unsigned long melodyDuration = 10000;
unsigned long roundTimeout = 15000;

bool isRoundActive = false;
bool isMelodyPlaying = false;
bool noteIsPlaying = false;

byte p1Answer = 0;
byte p2Answer = 0;
unsigned long p1AnswerTime = 0;
unsigned long p2AnswerTime = 0;

// Debouncing
#define DEBOUNCE_DELAY 50
byte lastP1Btn1 = HIGH, lastP1Btn2 = HIGH;
byte lastP2Btn1 = HIGH, lastP2Btn2 = HIGH;
unsigned long lastP1Btn1Time = 0, lastP1Btn2Time = 0;
unsigned long lastP2Btn1Time = 0, lastP2Btn2Time = 0;

// Serial buffer - smaller
char inputBuffer[64];
byte bufferPos = 0;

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
    
    clearAllLeds();
    
    // Startup test
    digitalWrite(P1_LED_GREEN, HIGH);
    digitalWrite(P2_LED_GREEN, HIGH);
    tone(BUZZER_PIN, 440, 500);
    delay(1000);
    digitalWrite(P1_LED_GREEN, LOW);
    digitalWrite(P2_LED_GREEN, LOW);
    
    Serial.println(F("[READY]"));
}

void loop() {
    readSerial();
    
    if (isRoundActive) {
        unsigned long elapsed = millis() - roundStartTime;
        
        if (isMelodyPlaying) playMelody();
        checkButtons();
        
        if (p1Answer != 0 && p2Answer != 0) {
            endRound();
            return;
        }
        
        if (elapsed >= roundTimeout) {
            endRound();
            return;
        }
    }
}

void readSerial() {
    while (Serial.available() > 0) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (bufferPos > 0) {
                inputBuffer[bufferPos] = '\0';
                processCommand();
                bufferPos = 0;
            }
        } else if (bufferPos < 63) {
            inputBuffer[bufferPos++] = c;
        }
    }
}

void processCommand() {
    Serial.print(F("[RX] "));
    Serial.println(inputBuffer);
    
    if (strncmp(inputBuffer, "MELODY:", 7) == 0) {
        parseMelody(inputBuffer + 7);
        Serial.print(F("[OK] Notes: "));
        Serial.println(noteCount);
    }
    else if (strncmp(inputBuffer, "DURATION:", 9) == 0) {
        melodyDuration = atol(inputBuffer + 9);
    }
    else if (strncmp(inputBuffer, "ROUND_TIME:", 11) == 0) {
        roundTimeout = atol(inputBuffer + 11);
    }
    else if (strcmp(inputBuffer, "START") == 0) {
        startRound();
    }
    else if (strncmp(inputBuffer, "RESULT:", 7) == 0) {
        showResult(inputBuffer + 7);
    }
}

void parseMelody(char* data) {
    noteCount = 0;
    char* p = data;
    
    while (*p && noteCount < MAX_NOTES) {
        int freq = atoi(p);
        while (*p && *p != ',') p++;
        if (*p == ',') p++;
        
        int dur = atoi(p);
        while (*p && *p != ';') p++;
        if (*p == ';') p++;
        
        if (dur > 0) {
            melody[noteCount].freq = freq;
            melody[noteCount].dur = dur;
            noteCount++;
        }
    }
}

void startRound() {
    p1Answer = 0;
    p2Answer = 0;
    p1AnswerTime = 0;
    p2AnswerTime = 0;
    currentNoteIndex = 0;
    noteIsPlaying = false;
    
    clearAllLeds();
    noTone(BUZZER_PIN);
    
    roundStartTime = millis();
    noteStartTime = millis();
    isRoundActive = true;
    isMelodyPlaying = true;
    
    Serial.println(F("[ROUND START]"));
}

void endRound() {
    isRoundActive = false;
    isMelodyPlaying = false;
    noTone(BUZZER_PIN);
    
    // Send response
    Serial.print(F("P1="));
    Serial.print(p1Answer);
    Serial.print(F(",T1="));
    Serial.print(p1AnswerTime);
    Serial.print(F(",P2="));
    Serial.print(p2Answer);
    Serial.print(F(",T2="));
    Serial.println(p2AnswerTime);
}

void playMelody() {
    unsigned long elapsed = millis() - roundStartTime;
    
    if (elapsed >= melodyDuration) {
        isMelodyPlaying = false;
        noTone(BUZZER_PIN);
        return;
    }
    
    if (currentNoteIndex < noteCount) {
        unsigned long noteElapsed = millis() - noteStartTime;
        
        if (!noteIsPlaying) {
            int freq = melody[currentNoteIndex].freq;
            int dur = melody[currentNoteIndex].dur;
            if (freq > 0) {
                tone(BUZZER_PIN, freq, dur * 9 / 10);
            }
            noteIsPlaying = true;
            noteStartTime = millis();
        }
        
        if (noteElapsed >= melody[currentNoteIndex].dur) {
            currentNoteIndex++;
            noteIsPlaying = false;
            noTone(BUZZER_PIN);
        }
    } else {
        currentNoteIndex = 0;
        noteIsPlaying = false;
    }
}

void checkButtons() {
    unsigned long now = millis();
    unsigned long responseTime = now - roundStartTime;
    
    byte b1 = digitalRead(P1_BTN_OPT1);
    byte b2 = digitalRead(P1_BTN_OPT2);
    byte b3 = digitalRead(P2_BTN_OPT1);
    byte b4 = digitalRead(P2_BTN_OPT2);
    
    // P1 buttons - no LED on press, only on result
    if (p1Answer == 0) {
        if (b1 != lastP1Btn1) lastP1Btn1Time = now;
        if ((now - lastP1Btn1Time) > DEBOUNCE_DELAY && b1 == LOW) {
            p1Answer = 1;
            p1AnswerTime = responseTime;
        }
        lastP1Btn1 = b1;
        
        if (b2 != lastP1Btn2) lastP1Btn2Time = now;
        if ((now - lastP1Btn2Time) > DEBOUNCE_DELAY && b2 == LOW) {
            p1Answer = 2;
            p1AnswerTime = responseTime;
        }
        lastP1Btn2 = b2;
    }
    
    // P2 buttons - no LED on press, only on result
    if (p2Answer == 0) {
        if (b3 != lastP2Btn1) lastP2Btn1Time = now;
        if ((now - lastP2Btn1Time) > DEBOUNCE_DELAY && b3 == LOW) {
            p2Answer = 1;
            p2AnswerTime = responseTime;
        }
        lastP2Btn1 = b3;
        
        if (b4 != lastP2Btn2) lastP2Btn2Time = now;
        if ((now - lastP2Btn2Time) > DEBOUNCE_DELAY && b4 == LOW) {
            p2Answer = 2;
            p2AnswerTime = responseTime;
        }
        lastP2Btn2 = b4;
    }
}

void showResult(char* result) {
    bool p1ok = strstr(result, "P1=OK") != NULL;
    bool p2ok = strstr(result, "P2=OK") != NULL;
    
    digitalWrite(P1_LED_GREEN, p1ok ? HIGH : LOW);
    digitalWrite(P1_LED_RED, p1ok ? LOW : HIGH);
    digitalWrite(P2_LED_GREEN, p2ok ? HIGH : LOW);
    digitalWrite(P2_LED_RED, p2ok ? LOW : HIGH);
    
    delay(3000);
    clearAllLeds();
}

void clearAllLeds() {
    digitalWrite(P1_LED_GREEN, LOW);
    digitalWrite(P1_LED_RED, LOW);
    digitalWrite(P2_LED_GREEN, LOW);
    digitalWrite(P2_LED_RED, LOW);
}
