/*
 * MELODY TESTER v2 - Tests melodies sent from C program
 * 
 * This works exactly like the game:
 * 1. Upload to Arduino
 * 2. Run the C program
 * 3. Melodies sent via Serial will play
 * 
 * Or manually paste melody data in Serial Monitor
 * 
 * Buzzer: Pin 10
 */

#define BUZZER_PIN 10
#define MAX_NOTES 64

struct Note {
    unsigned int freq;
    unsigned int dur;
};

Note melody[MAX_NOTES];
byte noteCount = 0;
char inputBuffer[256];
byte bufferPos = 0;

void setup() {
    Serial.begin(9600);
    pinMode(BUZZER_PIN, OUTPUT);
    
    Serial.println(F("===== MELODY TESTER v2 ====="));
    Serial.println(F("Send: MELODY:<freq,dur;freq,dur;...>"));
    Serial.println(F("Or: PLAY to play loaded melody"));
    Serial.println(F("Or: TEST to play test beeps"));
    Serial.println();
    
    // Test beep
    tone(BUZZER_PIN, 440, 200);
    delay(300);
    Serial.println(F("Ready!"));
}

void loop() {
    while (Serial.available() > 0) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (bufferPos > 0) {
                inputBuffer[bufferPos] = '\0';
                processCommand();
                bufferPos = 0;
            }
        } else if (bufferPos < 255) {
            inputBuffer[bufferPos++] = c;
        }
    }
}

void processCommand() {
    Serial.print(F("[CMD] "));
    Serial.println(inputBuffer);
    
    if (strncmp(inputBuffer, "MELODY:", 7) == 0) {
        parseMelody(inputBuffer + 7);
        Serial.print(F("[OK] Loaded "));
        Serial.print(noteCount);
        Serial.println(F(" notes"));
        
        // Auto-play after loading
        Serial.println(F("[PLAYING]"));
        playMelody();
        
    } else if (strcmp(inputBuffer, "PLAY") == 0) {
        if (noteCount > 0) {
            Serial.println(F("[PLAYING]"));
            playMelody();
        } else {
            Serial.println(F("[ERROR] No melody loaded"));
        }
        
    } else if (strcmp(inputBuffer, "TEST") == 0) {
        Serial.println(F("[TEST] Playing scale..."));
        playScale();
        
    } else if (strncmp(inputBuffer, "DURATION:", 9) == 0 ||
               strncmp(inputBuffer, "ROUND_TIME:", 11) == 0 ||
               strncmp(inputBuffer, "START", 5) == 0) {
        Serial.println(F("[IGNORED] Game command"));
        
    } else {
        Serial.println(F("[?] Unknown command"));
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

void playMelody() {
    for (int i = 0; i < noteCount; i++) {
        int freq = melody[i].freq;
        int dur = melody[i].dur;
        
        if (freq > 0) {
            tone(BUZZER_PIN, freq, dur * 9 / 10);
        }
        delay(dur);
        noTone(BUZZER_PIN);
    }
    Serial.println(F("[DONE]"));
}

void playScale() {
    int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};
    for (int i = 0; i < 8; i++) {
        tone(BUZZER_PIN, notes[i], 200);
        delay(250);
    }
    noTone(BUZZER_PIN);
    Serial.println(F("[DONE]"));
}
