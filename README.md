# Electronic Voting Machine (EVM)

An Arduino-based Electronic Voting Machine system with LCD display and EEPROM storage for persistent vote counting.

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Hardware Requirements](#hardware-requirements)
- [Pin Configuration](#pin-configuration)
- [Circuit Diagram](#circuit-diagram)
- [Installation](#installation)
- [Usage](#usage)
- [System States](#system-states)
- [Button Functions](#button-functions)
- [How It Works](#how-it-works)
- [Code Documentation](#code-documentation)
- [Troubleshooting](#troubleshooting)
- [Future Enhancements](#future-enhancements)
- [License](#license)

## 🎯 Overview

This project implements a simple yet functional Electronic Voting Machine using Arduino. The system supports three candidates (A, B, and C) and provides features for vote casting, result viewing, and complete vote management with persistent storage using EEPROM.

## ✨ Features

- **Three Candidate Support**: Vote for candidates A, B, or C
- **Persistent Storage**: Uses EEPROM to retain vote counts even after power loss
- **LCD Display**: 16x2 LCD for real-time feedback and results
- **Voting States**: Open and closed voting states
- **Result Calculation**: Automatic winner determination with vote margin
- **Tie Detection**: Identifies and displays tie situations
- **Vote Counting**: Real-time total vote count
- **Memory Clear**: Reset all votes and system state
- **Tamper Protection**: Prevents voting after polls are closed

## 🔧 Hardware Requirements

| Component | Quantity | Description |
|-----------|----------|-------------|
| Arduino Board | 1 | Arduino Uno or compatible |
| LCD Display | 1 | 16x2 LCD with HD44780 controller |
| Push Buttons | 7 | For candidate voting and control |
| Resistors | 7 | 10kΩ pull-up resistors |
| Breadboard | 1 | For prototyping |
| Jumper Wires | ~20 | For connections |
| Power Supply | 1 | 9V battery or USB power |

## 📌 Pin Configuration

### LCD Connections
| LCD Pin | Arduino Pin | Function |
|---------|-------------|----------|
| RS | 13 | Register Select |
| Enable | 12 | Enable |
| D4 | 11 | Data Pin 4 |
| D5 | 10 | Data Pin 5 |
| D6 | 9 | Data Pin 6 |
| D7 | 8 | Data Pin 7 |

### Button Connections
| Button | Arduino Pin | Function |
|--------|-------------|----------|
| Candidate A | 4 | Vote for Party A |
| Candidate B | 3 | Vote for Party B |
| Candidate C | 2 | Vote for Party C |
| Result | 5 | Display results |
| Close Voting | 6 | Close polls |
| Total Votes | 7 | Show total vote count |
| Clear Memory | A0 | Reset all votes |

**Note**: All buttons use internal pull-up resistors. Connect one side of each button to the designated pin and the other side to GND.

## 🔌 Circuit Diagram

```
Arduino          LCD (16x2)
  5V    -------- VCC
  GND   -------- GND
  Pin 13 ------- RS
  Pin 12 ------- E
  Pin 11 ------- D4
  Pin 10 ------- D5
  Pin 9  ------- D6
  Pin 8  ------- D7

Arduino          Buttons
  Pin 4  ------- Vote A Button ------- GND
  Pin 3  ------- Vote B Button ------- GND
  Pin 2  ------- Vote C Button ------- GND
  Pin 5  ------- Result Button ------- GND
  Pin 6  ------- Close Button  ------- GND
  Pin 7  ------- Total Button  ------- GND
  Pin A0 ------- Clear Button  ------- GND
```

## 💾 Installation

1. **Install Arduino IDE**: Download from [arduino.cc](https://www.arduino.cc/en/software)

2. **Install Required Libraries**:
   - Open Arduino IDE
   - Go to `Sketch` → `Include Library` → `Manage Libraries`
   - Search and install:
     - `LiquidCrystal` (usually pre-installed)
     - `EEPROM` (usually pre-installed)

3. **Upload Code**:
   - Connect your Arduino board via USB
   - Open `EVMmain.ino` in Arduino IDE
   - Select your board: `Tools` → `Board` → `Arduino Uno`
   - Select the correct port: `Tools` → `Port`
   - Click the Upload button (→)

4. **Wire the Circuit**: Connect components as per the pin configuration above

## 🚀 Usage

### Initial Setup
1. Power on the Arduino
2. The LCD displays: "Press button to vote..."
3. System is now ready for voting

### Casting Votes
1. Press button A, B, or C to cast a vote
2. LCD shows "vote received..." confirmation
3. Vote is stored in EEPROM
4. System returns to ready state

### Checking Total Votes (During Voting)
1. Press the "Total" button
2. LCD displays total number of votes cast
3. System returns to voting mode

### Closing the Polls
1. Press the "Close" button
2. LCD shows "Voting Closed..."
3. Displays total votes
4. No more votes can be cast

### Viewing Results
1. After closing polls, press "Result" button
2. LCD shows individual vote counts: `A:X B:Y C:Z`
3. System displays winner with vote margin
4. Handles tie situations appropriately

### Clearing Memory
1. Press the "Clear" button (A0)
2. All votes reset to zero
3. System state returns to open voting
4. LCD confirms: "Memory Cleared"

## 🔄 System States

### State 0: Voting Open
- Votes can be cast
- Total votes can be checked
- Voting can be closed

### State 1: Voting Closed
- No new votes accepted
- Results can be viewed
- Only clear operation available

## 🎮 Button Functions

| Button | During Voting | After Closing |
|--------|---------------|---------------|
| A | Vote for A | Disabled |
| B | Vote for B | Disabled |
| C | Vote for C | Disabled |
| Total | Show total votes | N/A |
| Close | Close voting | Already closed |
| Result | Disabled | Show results |
| Clear | Reset system | Reset system |

## ⚙️ How It Works

### Vote Storage
- Votes stored in EEPROM addresses:
  - Address 0: System state (0=open, 1=closed)
  - Address 1: Candidate A votes
  - Address 2: Candidate B votes
  - Address 3: Candidate C votes

### Result Calculation Algorithm
1. Display individual vote counts
2. Check for three-way tie
3. Check for two-way ties
4. Determine winner using comparison logic
5. Calculate and display vote margin

### Winner Determination Logic
The system uses nested conditional statements to:
1. Compare all three candidates
2. Identify the highest vote count
3. Calculate the margin of victory
4. Handle all possible tie scenarios

## 📚 Code Documentation

### Main Functions

#### `setup()`
Initializes the system by:
- Reading saved state from EEPROM
- Configuring pin modes
- Setting up LCD
- Displaying initial status

#### `loop()`
Main program loop that:
- Monitors button presses
- Handles vote casting
- Manages state transitions
- Controls display updates

#### `rpt()`
Resets LCD to voting prompt display

#### `votedifference()`
Calculates and displays the winning margin between candidates

### Key Variables

| Variable | Type | Purpose |
|----------|------|---------|
| `can_1` | int | Vote count for candidate A |
| `can_2` | int | Vote count for candidate B |
| `can_3` | int | Vote count for candidate C |
| `stat` | int | System state (0=open, 1=closed) |
| `total_votes` | int | Sum of all votes |

## 🔍 Troubleshooting

### LCD Not Displaying
- Check wiring connections
- Adjust contrast potentiometer
- Verify 5V and GND connections

### Buttons Not Responding
- Check GND connections
- Verify pull-up resistor configuration
- Test button continuity

### Votes Not Saving
- EEPROM may be corrupted
- Try clearing memory
- Check EEPROM library installation

### Incorrect Results
- Use clear button to reset
- Verify vote counting logic
- Check EEPROM read/write operations

## 🚧 Future Enhancements

- [ ] Add voter authentication with RFID
- [ ] Implement encrypted vote storage
- [ ] Add SD card logging for audit trail
- [ ] Support for more candidates
- [ ] Network connectivity for remote monitoring
- [ ] Battery backup indicator
- [ ] Timestamp for each vote
- [ ] Admin password protection
- [ ] Vote percentage calculation
- [ ] Graphical result display

## 📄 License

This project is open source and available for educational purposes.

## 👥 Contributing

Contributions are welcome! Please feel free to submit issues or pull requests.

## ⚠️ Disclaimer

This is an educational project. For actual election use, certified and secure voting systems must be employed following legal regulations and security standards.

---

**Project Status**: Active Development  
**Last Updated**: December 2025  
**Arduino IDE Version**: 1.8.x or higher recommended
