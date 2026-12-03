# Sushi Restaurant Ordering and Billing System

## Project overview
This beginner-friendly C++ console program models a small sushi restaurant ordering process. A customer can view the menu, search for an item by its exact name (case-insensitive), add quantities to an order, view the final bill, and save a receipt to `receipt.txt`.

## Intended user and problem
The intended user is a customer or cashier at a small sushi restaurant. The program organizes menu prices and calculates an order total so the bill can be checked consistently.

## Main features
- Display six sushi and restaurant menu items with prices.
- Search for a menu item by name.
- Add quantities for multiple menu items.
- Validate menu choices and quantities.
- Calculate and display the total.
- Save the receipt in a text file.

## Course topics used
1. **Data, input, and expressions:** strings, doubles, integers, `cin`, and price-times-quantity calculations.
2. **Decisions and input validation:** `if` statements and validation of numeric ranges.
3. **Repetition structures:** `do-while` menu loop and `for` loops.
4. **Functions and decomposition:** separate functions for menu display, searching, input, totals, receipts, and saving.
5. **Arrays and searching:** parallel arrays store item names, prices, and quantities; `searchItem` searches the item array.
6. **File processing:** `ofstream` writes the final receipt to `receipt.txt`.

## How to compile and run

### Option A: C++ Shell / online compiler
1. Open a C++ Shell that supports standard C++ and file output.
2. Create a new C++ source file.
3. Copy the contents of `main.cpp` into it.
4. Choose C++11 or newer if the shell asks for a language standard.
5. Click **Run** or **Execute**.
6. Follow the menu prompts. The receipt file is created in the shell's working folder if file creation is supported.

### Option B: Terminal with g++
```bash
g++ -std=c++11 -Wall -Wextra -o sushi main.cpp
./sushi
```
On Windows, run:
```bash
g++ -std=c++11 -Wall -Wextra -o sushi.exe main.cpp
sushi.exe
```

## Example test
- Select `1` to view the menu.
- Select `2` and search for `Salmon Roll`.
- Select `3` and enter quantities.
- Select `4` to check out.
- Confirm the total and check for `receipt.txt`.

## Files
- `main.cpp` — C++ source code.
- `receipt-example.txt` — sample receipt format.
- `PowerPoint.pptx` — class presentation.
- `website/` — optional static website demo (not required to run the C++ program).

## Limitations
This is an educational demonstration. It does not process real payments, calculate tax or tips, connect to a database, or send orders to a kitchen. Menu search expects the full item name, though capitalization does not matter.
