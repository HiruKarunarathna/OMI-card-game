# Omi game reference implementation
- **4-Player Partnership Gameplay**:
  - **Team 1**: Player 1 (Human) & Player 3 (Computer partner)
  - **Team 2**: Player 2 & Player 4 (Computer opponents)
- **32-Card Deck**: Suits `Clubs`, `Diamonds`, `Hearts`, `Spades` with ranks `7`, `8`, `9`, `10`, `J`, `Q`, `K`, `A`.
- **Two-Stage Dealing**: 4 cards dealt per player before trump selection, followed by the remaining 4 cards after trump is chosen (8 tricks per deal).
- **Computer AI**: Selects trump by longest suit in the initial 4-card hand; plays the lowest winning card when opponents are ahead, or the lowest valid card when the partner is winning or no winning card is available.
- **File Persistence & Logging**:
  - `partner.txt` — Saves and reloads Player 3's hand state during each deal.
  - `game_log.txt` — Appends a full record of deals, trump suits, played cards, trick winners, and match scores.

## Rules Implemented

1. **Trump Selection & Lead**: The trump selector rotates clockwise each deal (starting with Player 1) and leads the first trick.
2. **Following Suit**: Players must follow the leading suit if possible; otherwise, any card may be played.
3. **Trick Winner**: Highest trump card wins the trick; if no trump is played, the highest card of the leading suit wins. The trick winner leads the next trick.
4. **Scoring**:
   - **1 point** if the trump-selecting team wins more than 4 tricks.
   - **2 points** if the non-selecting team wins more than 4 tricks.
   - **Draw (`4–4`)**: No points awarded immediately; the next decisive deal is worth **2 points**.
5. **Winning the Match**: First team to reach **10 points** wins.

## Project Structure

| File | Description |
| :--- | :--- |
| `main.c` | Menu interface, match loop, user input, and reporting |
| `deck.h` / `deck.c` | `Card` and `Player` structs, deck initialization, shuffling, and dealing |
| `player.h` / `player.c` | Hand display, move validation, and computer player AI |
| `game.h` / `game.c` | Trump selection, card comparison, trick resolution, and scoring |
| `file.h` / `file.c` | Partner hand persistence (`partner.txt`) and logging (`game_log.txt`) |
| `test_cases.txt` | Manual test scenarios checklist |
This is game interface 
<img width="1218" height="642" alt="Screenshot 2026-12-06 150143" src="https://github.com/user-attachments/assets/6ad8b721-3f04-40fb-b64d-4e4ab3782ccd" />
