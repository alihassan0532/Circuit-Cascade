# ⚡ Circuit Cascade

**Circuit Cascade** is a C++ console-based puzzle game developed as an academic project. It combines board manipulation, tile rotation, swapping, network detection, cascading mechanics, hints, and a scoring system.

The project was developed in multiple phases, starting with the core game logic and gradually improving its structure, reliability, and file handling.

## 🚀 Project Features

- Interactive game board.
- Tile rotation and swapping mechanics.
- Network detection system.
- Cascade mechanics.
- Hint system to assist players.
- Scoring system.
- High-score tracking with file handling.
- Input validation and error handling.
- Modular code structure using functions.

## 🛠️ Development Phases

### Phase 2: Game Logic and Testing

The game mechanics were implemented and tested using four fixed test boards with known answers.

These boards helped verify that the scoring and game logic worked correctly. For example:

- One rotation on the first test board must produce exactly **160 points**.
- One rotation on the third test board must produce exactly **310 points**.

Using fixed test boards made it easier to identify logical errors and verify that changes did not affect the expected results.

### Phase 3: Functions and File Handling

In Phase 3, I rebuilt a copy of the program using functions and introduced a high-score file.

The main objective was to improve the code structure without changing the game's existing behaviour.

**Key Improvements:**

- **Function-based structure:** The program now contains 56 functions. The `main()` function was reduced from 1,104 lines to just 18 lines.
- **No duplicated logic:** The network search, previously copied in four different places, was replaced with a single `findNetwork` function. Drawing, cascades, start-board checks, and hints all use this function.
- **Input handling:** Separate functions handle line reading, whitespace trimming, command splitting, and number validation.
- **Board and move management:** Rotation, swapping, board drawing, and powered-tile replacement are handled by separate functions.
- **High-score system:** `loadHighScores()` reads scores from `highscores.txt` at startup, while `saveHighScores()` saves new high scores.
- **File error handling:** A missing file produces an empty high-score table, while a damaged file generates a warning and an empty table.
- **Safer code:** Read-only arrays are declared `const`, and the program uses no global variables apart from constants.

**Result:** The game maintains the same behaviour while becoming easier to read, test, maintain, and extend. High scores are also preserved after the program closes.

## 🧩 Challenges Faced During Development

| Challenge | Solution |
|---|---|
| Name input bug | Read the complete input line, handle oversized input, and validate the name afterward. |
| Duplicated network search | Created a single reusable `findNetwork()` function. |
| Rotation formula | Used `(dir - rotation + 4) % 4` to calculate the correct open sides of rotated tiles. |
| Testing random boards | Used four fixed test boards with known expected results. |
| Hint system | Tested possible moves on a copy of the board to protect the player's actual board. |
| Safe file loading | Loaded data into temporary arrays and validated every value before updating the high-score table. |
| File location | Placed `highscores.txt` next to the `.cpp` file in the Visual Studio project folder. |

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

- Building a complete program from game rules to a working application.
- Working with one-dimensional and two-dimensional arrays.
- Using character arrays for text handling.
- Breaking large programs into smaller, reusable functions.
- Passing arrays and values by reference.
- Reading and writing files using `ifstream` and `ofstream`.
- Validating file data before using it.
- Testing programs with predefined expected results.
- Identifying and fixing logical and input-handling bugs.
- Refactoring a program without changing its original behaviour.

## 💡 Conclusion

Circuit Cascade provided an opportunity to apply classroom programming concepts to a complete interactive project.

I implemented board manipulation, tile rotation and swapping, network detection, cascading mechanics, hints, and a scoring system. I then reorganised the game using functions and introduced file handling to preserve high scores.

One of the most important lessons from this project was understanding the value of functions. Logic that was previously duplicated in four different places became a single reusable function, making the program easier to test, maintain, and trust.

## 👨‍💻 Project Developer

**Ali Hassan**  
Student ID: `26F-0532`

## 🎥 Demo

**Demo Video:** [Watch the Project Demo on LinkedIn]([paste-your-LinkedIn-post-link-here](https://lnkd.in/p/dCEHMmWp))

---

*Developed as an academic C++ programming project.*
