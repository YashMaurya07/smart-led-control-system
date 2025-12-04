/*
 * Electronic Voting Machine (EVM) - Arduino Project
 * 
 * Description:
 * This program implements a simple Electronic Voting Machine that supports
 * three candidates (A, B, and C). It uses EEPROM for persistent storage,
 * ensuring vote counts are retained even after power loss.
 * 
 * Features:
 * - Vote casting for 3 candidates
 * - Persistent vote storage in EEPROM
 * - Voting state management (open/closed)
 * - Result calculation with winner determination
 * - Tie detection and reporting
 * - Total vote counting
 * - Complete memory reset functionality
 * 
 * Hardware Requirements:
 * - Arduino Uno or compatible board
 * - 16x2 LCD Display
 * - 7 Push buttons
 * - Connecting wires and breadboard
 * 
 * Author: [Your Name]
 * Date: December 2025
 * Version: 1.0
 */

#include<LiquidCrystal.h>
#include <EEPROM.h>

// Initialize LCD with pin configuration (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(13,12,11,10,9,8);

// Button pin definitions
int result=5;           // Button to display voting results
int closed=6;           // Button to close voting session
int total=7;            // Button to display total votes cast
int clearbutton=A0;     // Button to clear all votes and reset system
int a=4;                // Button to vote for candidate A
int b=3;                // Button to vote for candidate B
int c=2;                // Button to vote for candidate C

// Vote counting variables
int can_1;              // Vote count for candidate A
int can_2;              // Vote count for candidate B
int can_3;              // Vote count for candidate C
int total_votes;        // Total number of votes cast
int stat;               // System state: 0 = voting open, 1 = voting closed

/**
 * setup() - System Initialization
 * 
 * This function runs once when the Arduino is powered on or reset.
 * It initializes the voting system by:
 * 1. Reading the system state and vote counts from EEPROM
 * 2. Configuring all button pins as inputs with pull-up resistors
 * 3. Initializing the LCD display
 * 4. Displaying the appropriate status message based on voting state
 * 
 * EEPROM Memory Map:
 * Address 0: System state (0 = voting open, 1 = voting closed)
 * Address 1: Candidate A vote count
 * Address 2: Candidate B vote count
 * Address 3: Candidate C vote count
 */
void setup()
{
  // Read system state from EEPROM (persistent storage)
  stat=EEPROM.read(0);

  // Read stored vote counts from EEPROM for each candidate
  can_1=EEPROM.read(1);  // Candidate A votes
  can_2=EEPROM.read(2);  // Candidate B votes
  can_3=EEPROM.read(3);  // Candidate C votes
  
  // Configure all button pins as INPUT
  pinMode(a,INPUT); 
  pinMode(b,INPUT);
  pinMode(c,INPUT);
  pinMode(total,INPUT);
  pinMode(closed,INPUT);
  pinMode(result,INPUT);
  pinMode(clearbutton,INPUT);
  
  // Enable internal pull-up resistors
  // When button is not pressed, pin reads HIGH
  // When button is pressed (connected to GND), pin reads LOW
  digitalWrite(a,HIGH); 
  digitalWrite(b,HIGH);
  digitalWrite(c,HIGH);
  digitalWrite(total,HIGH);
  digitalWrite(closed,HIGH);
  digitalWrite(result,HIGH);
  digitalWrite(clearbutton,HIGH);
  
  // Initialize LCD with 16 columns and 2 rows
  lcd.begin(16,2);
  
  // Display appropriate message based on system state
  if(stat==0)  // Voting is open
  {
    lcd.print("Press button");
    lcd.setCursor(0,1);
    lcd.print("to vote...");
    delay(1000);
  }
  if(stat==1)  // Voting is closed
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Voting Closed");
    lcd.setCursor(0,1);
    total_votes=can_1+can_2+can_3;
    lcd.print("Total Votes:");
    lcd.print(total_votes);
  }
}

/**
 * rpt() - Reset Prompt
 * 
 * Clears the LCD and displays the default voting prompt.
 * This function is called after various operations to return
 * the display to its ready state.
 */
void rpt()
{
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Press button");
  lcd.setCursor(0,1);
  lcd.print("to vote...");
}

/**
 * votedifference() - Calculate and Display Vote Margin
 * 
 * This function determines the winner among the three candidates
 * and calculates the margin of victory (difference in votes between
 * the winner and the runner-up).
 * 
 * Algorithm:
 * 1. Compare can_1 with can_2
 * 2. For each comparison, check against can_3
 * 3. Determine the winner
 * 4. Calculate the vote difference between winner and closest competitor
 * 5. Display the result on LCD
 * 
 * Handles all possible scenarios:
 * - A wins (comparing against B or C)
 * - B wins (comparing against A or C)
 * - C wins (comparing against A or B)
 */
void votedifference()
{
  if(can_1>can_2)
  {
    if(can_2>can_3)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("A wins by");
      lcd.setCursor(0,1);
      lcd.print(can_1-can_2);
      lcd.print(" votes");
    }
    else
    {
      if(can_1>can_3)
      {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("A wins by");
      lcd.setCursor(0,1);
      lcd.print(can_1-can_3);
      lcd.print(" votes");
      }
      if(can_1<can_3)
      {
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("C wins by");
        lcd.setCursor(0,1);
        lcd.print(can_3-can_1);
        lcd.print(" votes");
      }
    }
    }
   
    else
    {
      if(can_1>can_3)
      {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("B wins by");
      lcd.setCursor(0,1);
      lcd.print(can_2-can_1);
      lcd.print(" votes");
      }
     
      else
      {
      if(can_2>can_3)
      {
      lcd.clear();
      lcd.setCursor(0,0);
/**
 * loop() - Main Program Loop
 * 
 * This function runs continuously after setup() completes.
 * It monitors all button presses and executes the corresponding actions:
 * 
 * During Voting (stat==0):
 * - Button A/B/C: Cast vote for respective candidate
 * - Total button: Display total votes cast so far
 * - Close button: Close voting and prevent further votes
 * 
 * After Voting Closed (stat==1):
 * - Result button: Display vote counts and winner
 * 
 * Anytime:
 * - Clear button: Reset all votes and reopen voting
 * 
 * All votes are immediately saved to EEPROM for persistence.
 */
void loop()
{
  if(digitalRead(a)==LOW && stat==0) 
  {
    can_1=can_1+1;                    // Increment vote count for candidate A
    EEPROM.write(1,can_1);            // Save to EEPROM for persistence
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("vote received..."); 
    delay(3000);                      // Display confirmation for 3 seconds
    rpt();                            // Return to voting prompt
  }
  
  // VOTING FOR CANDIDATE B
  // Check if button B is pressed AND voting is open
  if(digitalRead(b)==LOW && stat==0)
      }
    }
    }
}

void loop()
{
  //can_1 which means A
  if(digitalRead(a)==LOW && stat==0) 
  {
    can_1=can_1+1;
    EEPROM.write(1,can_1);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("vote received...");
    delay(3000);
    rpt(); 
  if(digitalRead(b)==LOW && stat==0) 
  {
    can_2=can_2+1;                    // Increment vote count for candidate B
    EEPROM.write(2,can_2);            // Save to EEPROM for persistence
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("vote received...");
    delay(3000);                      // Display confirmation for 3 seconds
    rpt();                            // Return to voting prompt
  }

  // VOTING FOR CANDIDATE C
  if(digitalRead(c)==LOW && stat==0) 
  {
    can_3=can_3+1;                    // Increment vote count for candidate C
    EEPROM.write(3,can_3);            // Save to EEPROM for persistence
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("vote received...");
    delay(3000);                      // Display confirmation for 3 seconds
    rpt();                            // Return to voting prompt
  }
  
  // DISPLAY TOTAL VOTES
  // Show cumulative vote count while voting is still open
  if(digitalRead(total)==LOW && stat==0)
  {
    total_votes=can_1+can_2+can_3;    // Calculate total votes cast
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Total votes:");
    lcd.setCursor(0,1);
    lcd.print(total_votes);           // Display the total
    delay(2000);                      // Show for 2 seconds
    rpt();                            // Return to voting prompt
  }

  // CLOSE VOTING
  if(digitalRead(closed)==LOW) 
  {
    stat=1;                           // Set state to closed (1)
    EEPROM.write(0,stat);             // Save state to EEPROM
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Voting Closed...");
    lcd.setCursor(0,1);
    total_votes=can_1+can_2+can_3;    // Calculate final total
    lcd.print("Total Votes:");
    lcd.print(total_votes);
    while(digitalRead(result)==HIGH); // Wait for result button press
  }
 
  // DISPLAY RESULTS
  // Show vote counts and determine winner (only after voting is closed)
  if(digitalRead(result)==LOW && stat==1)
  {
    // Display vote counts for all candidates
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("A:");
    lcd.print(can_1);                 // Show candidate A votes
    lcd.setCursor(7,0);
    lcd.print("B:");
    lcd.print(can_2);                 // Show candidate B votes
    lcd.setCursor(0,1);
    lcd.print("C:");
    lcd.print(can_3);                 // Show candidate C votes
    delay(1500);                      // Display counts for 1.5 seconds
   
    if(can_1==can_2 && can_2==can_3)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Result Tied");      // Three-way tie
      delay(1500);
    }
   
    // CHECK FOR TWO-WAY TIE: A and B
    // Candidates A and B tied, both ahead of C
    if(can_1==can_2 && can_1>can_3)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Tie b/w A and B"); // Two-way tie between A and B
      delay(1500);
    }
   
    if(can_2==can_3 && can_2>can_1)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Tie b/w B and C"); // Two-way tie between B and C
      delay(1500);
    }
    if(can_1==can_3 && can_1>can_2)
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Tie b/w A and C"); // Two-way tie between A and C
      delay(1500);
    }
   
    // DETERMINE CLEAR WINNER
    if(can_1>can_2)
    {
      if(can_1>can_3)
      {
        // Candidate A has the most votes
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Party A wins");
        delay(1500);
        votedifference();             // Display winning margin
      }
      else if(can_3>can_1)
      {
        // Candidate C beats A (which was ahead of B)
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Party C wins");
        delay(1500);
        votedifference();             // Display winning margin
      }
    }
   
    else
    {
      if(can_2>can_3 && can_1!=can_2)
      {
        // Candidate B has the most votes (and not tied with A)
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Party B wins");
        delay(1500);
        votedifference();             // Display winning margin
      }
      else if(can_3>can_2)
      {
        // Candidate C has the most votes
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Party C wins");
        delay(1500);
        votedifference();             // Display winning margin
  if(digitalRead(clearbutton)==LOW) 
  {
    // Clear entire EEPROM (512 bytes on Arduino Uno)
    for (int i = 0; i < 512; i++)
    {
      EEPROM.write(i, 0);             // Write 0 to each address
    }
    
    // Reset all vote counters to zero
    can_1=0;
    can_2=0;
    can_3=0;
    stat=0;                           // Reopen voting (set state to 0)
    
    // Display confirmation message
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Memory Cleared");
    delay(1500);
    
    // Return to initial voting prompt
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Press button");
    lcd.setCursor(0,1);
    lcd.print("to vote...");
  }
}

// End of Electronic Voting Machine Program   for (int i = 0; i < 512; i++)
    {
      EEPROM.write(i, 0);
    }
    can_1=0;
    can_2=0;
    can_3=0;
    stat=0;
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Memory Cleared");
    delay(1500);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Press button");
    lcd.setCursor(0,1);
    lcd.print("to vote...");
  }
}
