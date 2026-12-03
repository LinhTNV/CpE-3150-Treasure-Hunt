# CpE 3150 – Treasure Hunt

**Microcontroller:** ATmega324PB  
**Programming Language:** C

## 1. Project Overview

Treasure Hunt is a maze-based game controlled using a two-axis analog joystick. The player must navigate through a maze, avoid walls, and reach the treasure before the countdown reaches zero. Read EVERYTHING even it's not your part because it's a joint project, make no mistake.

The project is divided into three main responsibilities:
- **Linh:** Maze and game logic
- **Andrew:** Hardware
- **Connor:** Interface and timer

## 2. Game Rules

These rules apply to every member.

### 2.1 Maze
- The maze will initially use an 16x16 grid (proposed design).
- `#` represents a wall.
- `.` represents an empty space.
- `T` represents the treasure.
- `P` represents the player when displayed.
- The maze has a fixed starting position and treasure position.
- The maze must always have a valid path from the starting position to the treasure.
- The maze layout must not change during a game.

### 2.2 Player Movement
- The player can move UP, DOWN, LEFT, or RIGHT.
- Each accepted joystick action moves the player exactly one cell.
- The player cannot move through walls or outside the maze boundaries.
- Successful movements increase the move counter by 1.
- Invalid movements do not increase the move counter.
- The player must reach the treasure to win.

### 2.3 Difficulty and Timer

| Difficulty | Time limit |
|---|---:|
| Easy | 90 seconds |
| Medium | 60 seconds |
| Hard | 30 seconds |

- The countdown starts when the game begins.
- The countdown decreases once per second.
- The game ends immediately when the timer reaches zero.
- Replaying resets the timer according to the selected difficulty.

### 2.4 Game States

The game must have these four states:

| State | Meaning |
|---|---|
| `MENU` | Player is in the main menu |
| `PLAYING` | Game is running |
| `WIN` | Player reached the treasure |
| `LOSS` | Time expired |

Rules:
- The game starts in `MENU`.
- Selecting Start Game changes the state to `PLAYING`.
- Reaching the treasure changes the state to `WIN`.
- Timer reaching zero changes the state to `LOSS`.
- `WIN` and `LOSS` stop further player movement.
- After `WIN` or `LOSS`, the player can replay or return to the main menu.

## 3. Software Structure

The project will be divided into separate modules.

```text
TreasureHunt/
│
├── main.c
│
├── game.h
├── game.c
│
├── maze.h
├── maze.c
│
├── hardware.h
├── hardware.c
│
├── display.h
├── display.c
│
├── timer.h
└── timer.c
```

### 3.1 File Ownership

| Files | Responsible member |
|---|---|
| `maze.c` / `maze.h` | Linh – Game Logic |
| `game.c` / `game.h` | Linh – Game Logic |
| `hardware.c` / `hardware.h` | Andrew – Hardware |
| `display.c` / `display.h` | Connor – Interface |
| `timer.c` / `timer.h` | Connor – Timer |
| `main.c` | Shared responsibility / integration |

The person responsible for each module must maintain its corresponding header file.

## 4. Shared Data and Definitions

All members must use the same definitions.

### 4.1 Movement Directions

```c
typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;
```

- `DIR_NONE`: No movement.
- `DIR_UP`: Move one cell upward.
- `DIR_DOWN`: Move one cell downward.
- `DIR_LEFT`: Move one cell left.
- `DIR_RIGHT`: Move one cell right.

The hardware module must return these values. It must not use different direction numbers.

### 4.2 Game States

```c
typedef enum {
    MENU,
    PLAYING,
    WIN,
    LOSS
} GameState;
```

### 4.3 Difficulty

```c
typedef enum {
    EASY = 90,
    MEDIUM = 60,
    HARD = 30
} Difficulty;
```

### 4.4 Shared Game Data

The game logic module owns the following information:

```c
typedef struct {
    int playerRow;
    int playerCol;
    int moveCount;
    GameState state;
    Difficulty difficulty;
} GameData;
```

- The maze layout is maintained separately by the maze module.
- The timer module maintains the remaining time.
- The interface module reads the current values for display.
- No other module should independently change the player's position or move counter.

## 5. Module Responsibilities and Interfaces

### 5.1 Linh – Maze and Game Logic

**Main responsibility:** Control the actual game.

Implement:
1. Initialize the maze.
2. Store player coordinates.
3. Receive movement directions.
4. Calculate the next player position.
5. Check wall collisions.
6. Check maze boundaries.
7. Update player position.
8. Update the move counter.
9. Detect treasure collection.
10. Handle WIN and LOSS states.
11. Reset the game.

Proposed functions:

```c
void initMaze(void);

void movePlayer(Direction direction);

int checkWin(void);

void resetGame(void);

void updateGame(void);
```

Rules:
- Only this module changes player coordinates.
- Only this module changes the move counter.
- Only this module decides whether the player wins or loses.
- Movement is disabled when the state is not `PLAYING`.

### 5.2 Andrew – Hardware

**Main responsibility:** Read physical inputs and control physical outputs.

Implement:
1. Read joystick X-axis ADC.
2. Read joystick Y-axis ADC.
3. Convert ADC readings into movement directions.
4. Prevent repeated movement from one continuous joystick tilt.
5. Read switches for menu selection.
6. Control LEDs.
7. Control buzzer.

Proposed functions:

```c
void initHardware(void);

Direction readJoystick(void);

int readSwitches(void);

void updateLED(int event);

void updateBuzzer(int event);
```

Rules:
- Hardware must return the agreed `Direction` values.
- Hardware must not directly change player coordinates.
- Hardware must not independently determine WIN or LOSS.
- Invalid movement and successful movement should produce different feedback.

### 5.3 Connor – Interface and Timer

**Main responsibility:** Display game information and maintain the countdown.

#### Interface functions

```c
void initDisplay(void);

void displayMenu(void);

void displayInstructions(void);

void displayDifficulty(void);

void displayMaze(void);

void displayResult(void);
```

Rules:
- Use USART to display the required text-based menu and gameplay screen on the computer terminal.
- Display the current maze, player position, remaining time, and move counter.
- Display WIN or LOSS when the game ends.
- Support replay and returning to the menu.
- An additional LCD can be used if the group wants, but it must not replace the required USART terminal output.

#### Timer functions

```c
void initTimer(void);

void startTimer(int seconds);

void stopTimer(void);

int getRemainingTime(void);
```

Rules:
- Countdown must use a hardware timer.
- Timer must decrease once per second.
- Easy, Medium, and Hard must use their specified time limits.
- Timer must notify the main program when time expires.
- Timer must be stopped when the game ends.
- Timer must be reset when replaying.
- The timer interrupt should not directly print to USART or execute the entire game logic. It should update timer information or set a timeout flag for the main program to handle.

## 6. Integration Rules

These rules apply to all members.

### Rule 1: No direct modification of another module's variables

For example:
- Hardware cannot change `playerRow`.
- Interface cannot change `moveCount`.
- Timer cannot directly change the game state.

The responsible module must handle those changes.

### Rule 2: Use the agreed function interfaces

If a function's name, parameter, or return value needs to change, discuss it with the group before changing it.

### Rule 3: One main program

`main.c` coordinates all modules.

The general gameplay sequence should be:

1. Initialize hardware, display, maze, and timer.
2. Display the main menu.
3. Wait for Start Game.
4. Select difficulty.
5. Initialize the maze and player position.
6. Start the countdown.
7. Read joystick input.
8. Pass movement direction to game logic.
9. Update player position when movement is valid.
10. Check whether the player wins.
11. Update the terminal display.
12. Check whether time has expired.
13. Display WIN or LOSS.
14. Allow replay or return to the menu.

### Rule 4: Every module must be independently testable

Each member must test their own code before integration.

### Rule 5: All members must agree before changing shared definitions

Changes to `game.h`, `maze.h`, shared enums, or function interfaces must be communicated to everyone.

## 7. Testing Requirements

The final integrated program must pass these tests.

| Test | Expected result |
|---|---|
| Move into an empty cell | Player moves |
| Move into a wall | Player stays in place |
| Move outside the maze | Player stays in place |
| Successful movement | Move counter increases |
| Invalid movement | Move counter unchanged |
| Reach treasure | WIN |
| Countdown reaches zero | LOSS |
| Select Easy | 90-second countdown |
| Select Medium | 60-second countdown |
| Select Hard | 30-second countdown |
| Replay | Player and game data reset |
| Return to menu | Main menu appears |

## 8. Assignment Requirements and Feedback

### 8.1 Main Menu

The main menu must include:
1. Start Game
2. Instructions
3. Difficulty
4. High Score / Best Result
5. Exit

The difficulty menu must include:
1. Easy
2. Medium
3. Hard
4. Return to Main Menu

Menu selections use switches. The joystick may optionally select a highlighted menu item.

### 8.2 Gameplay Display

The USART terminal should display:
- Selected difficulty.
- Remaining time.
- Move counter.
- Maze layout.
- Player position (`P`).
- Treasure (`T`).
- Walls (`#`).
- Instructions for joystick movement.

### 8.3 Hardware Feedback

| Event | Required feedback |
|---|---|
| Valid movement | Short beep |
| Invalid movement | Different short beep |
| WIN | LED0 → LED1 → LED2 → LED3, plus three short beeps |
| LOSS | All LEDs blink simultaneously, plus one long beep |

### 8.4 Optional Bonus Features

These features are optional and can earn additional points.

- **Moving obstacles:** Obstacles move every 3–5 seconds. Collision produces a warning and subtracts 5 seconds. Obstacles cannot occupy walls, treasure, or positions outside the maze.
- **Hidden treasure and hints:** The treasure is not displayed. LED or buzzer feedback indicates proximity, such as faster beeping when closer.
- **Collectible power-ups:** Power-ups can provide 10 extra seconds, protection against one obstacle penalty, or a temporary treasure direction hint. Each power-up can only be collected once per game.

## 9. Evaluation

| Evaluation category | Points |
|---|---:|
| USART menu and instructions | 15 |
| ADC joystick direction detection | 15 |
| Maze representation and movement | 15 |
| Timer, countdown, and difficulty | 15 |
| WIN/LOSS and replay/game states | 15 |
| Terminal display and responsiveness | 10 |
| Code quality and demonstration | 5 |
| **Total** | **90** |
