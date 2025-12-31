# 🎵 Melody Guessing Game

A two-player music guessing game where players compete to identify songs from melody snippets.

---

## 📁 Project Structure

| Folder/File | Description |
|-------------|-------------|
| `C program/melody_guessing.c` | Main C program (admin console, game logic, serial) |
| `C program/melody_guessing.h` | Header file with structs and declarations |
| `C program/songs.txt` | Song database (43 songs, 6 categories) |
| `C program/melodies.txt` | Melody data (frequency, duration pairs) |
| `C program/highscores.txt` | Player scores (auto-generated) |
| `Arduino program/melody_guessing/` | Main Arduino game controller |
| `Arduino program/hardware_test/` | Hardware testing utility |
| `Arduino program/melody_tester/` | Melody testing utility |

---

## 🔧 Build & Run

### C Program (Windows)
```bash
cd "C program"
gcc -o melody_guessing.exe melody_guessing.c
.\melody_guessing.exe
```

### Arduino Game
1. Open `Arduino program/melody_guessing/melody_guessing.ino`
2. Set correct COM port
3. Upload to Arduino
4. Run the C program

---

## 🔌 Hardware Wiring (Arduino Uno/Nano)

```
BUZZER:     Pin 10

PLAYER 1:   Buttons → Pin 2, 3 → GND
            LEDs    → Pin 4 (green), 5 (red)

PLAYER 2:   Buttons → Pin 6, 7 → GND
            LEDs    → Pin 8 (green), 9 (red)

LCD I2C:    SDA → A4, SCL → A5 (optional)
```

---

## 🧪 Testing Utilities

### Hardware Tester (`hardware_test.ino`)
Tests all hardware connections before playing:
- **On startup**: Blinks all 4 LEDs + buzzer beeps 3x
- **Button test**: Press any button → corresponding LED lights + unique tone
- **Serial output**: Shows which button was pressed

**Usage:**
1. Upload `Arduino program/hardware_test/hardware_test.ino`
2. Open Serial Monitor (9600 baud)
3. Press buttons to verify wiring

### Melody Tester (`melody_tester.ino`)
Tests melodies via Serial input:
- Receives `MELODY:<data>` commands (same as game)
- Auto-plays melody after receiving
- Send `TEST` to play C scale

**Usage:**
1. Upload `Arduino program/melody_tester/melody_tester.ino`
2. Open Serial Monitor (9600 baud)
3. Paste melody data from `melodies.txt` or run C program

---

## 📡 Serial Protocol (9600 baud)

### PC → Arduino
| Command | Example | Description |
|---------|---------|-------------|
| `MELODY:<data>` | `MELODY:440,500;494,250;` | Melody notes |
| `DURATION:<ms>` | `DURATION:10000` | Playback duration |
| `START` | `START` | Begin round |
| `RESULT:P1=<>,P2=<>` | `RESULT:P1=OK,P2=BAD` | Show result |

### Arduino → PC
| Response | Example | Description |
|----------|---------|-------------|
| `P1=<>,T1=<>,P2=<>,T2=<>` | `P1=1,T1=3500,P2=2,T2=4200` | Answers + times |

---

## 🎮 Game Flow

1. Admin enters player names
2. Selects number of rounds (1-10)
3. Selects category
4. Selects difficulty (Easy 15s / Medium 10s / Hard 5s)
5. Game starts:
   - PC sends melody to Arduino
   - Arduino plays melody
   - Players press buttons (1=left, 2=right)
   - PC calculates points (faster + correct = more points)
6. After all rounds, winner announced & scores saved

---

## 📊 Song Categories

| Category | Songs | Examples |
|----------|-------|----------|
| **Film** | 7 | Imperial March, Star Wars, Harry Potter |
| **Game** | 11 | Super Mario, Tetris, Zelda, Pac-Man |
| **Classical** | 8 | Für Elise, Ode to Joy, Canon in D |
| **Pop** | 7 | Take On Me, Nokia Ringtone, Happy Birthday |
| **TV** | 1 | Game of Thrones |
| **★ Special** | 9 | Best/most recognizable melodies |

---

## 🎚️ Difficulty Levels

| Level | Melody Duration |
|-------|-----------------|
| Easy | 15 seconds |
| Medium | 10 seconds |
| Hard | 5 seconds |

---

## 📝 Notes

- LCD is optional - all LCD code is commented out by default
- Melodies load from `melodies.txt` on startup (no recompile needed)
- Default COM port: COM5 (set `ARDUINO_PORT` env var to override)
