# Vending Machine (C)

A console-based vending machine simulator written in C. Customers can browse
three products, pay with coins, and receive change, while an admin can log in
to restock inventory, update prices, and review sales — all from a simple
text menu.

## Features

**Customer side**
- Browse Product A, B, and C with live price and stock display
- Cancel and re-select a product at any point before paying
- Insert coins in `0.25`, `0.5`, or `1.00` AED denominations
- Automatic change calculation
- Out-of-stock protection (can't buy a product with 0 units left)
- Low-stock alert shown right after a purchase drops a product to its minimum threshold

**Admin side** (password protected)
- **Replenish Products** — restocks all three products with a random quantity (1–20)
- **Change Product Prices** — update the price of any product
- **Display Total Sales** — view total revenue, with an option to reset it to zero
- **Display Product Quantities** — view current stock for all products

## Program flow

```
Main Menu
├── 1. Purchase Product
│   ├── Select product (or 0 to cancel)
│   ├── Confirm selection (1) or choose another (-1)
│   ├── Insert coins until price is met (or -1 to cancel)
│   └── Receive product + change (low-stock alert if applicable)
├── 2. Admin Mode
│   ├── Enter password
│   ├── 1. Replenish Products
│   ├── 2. Change Product Prices
│   ├── 3. Display Total Sales
│   ├── 4. Display Product Quantities
│   └── 0. Exit Admin Mode
└── 3. Exit
```

## Getting started

### Prerequisites
Any standard C compiler (GCC, Clang, MSVC, etc.).

### Build & run

```bash
gcc Vending_Machine.c -o vending_machine
./vending_machine
```

On Windows:

```bash
gcc Vending_Machine.c -o vending_machine.exe
vending_machine.exe
```

## Usage

### Purchasing a product
1. Choose `1` from the main menu.
2. Pick a product (`1`, `2`, `3`) or `0` to go back.
3. Confirm with `1`, or enter `-1` to pick a different product.
4. Insert coins (`0.25`, `0.5`, or `1.00`) until the balance is covered, or enter `-1` to cancel and get a refund.
5. Collect the product and any change. If stock is now at or below the minimum threshold, an alert is shown.

### Admin mode
1. Choose `2` from the main menu and enter the password.
2. From the admin menu:
   - **1** — Replenish all products to a random quantity between 1 and 20
   - **2** — Enter new prices for Products A, B, and C
   - **3** — View total sales so far, with the option to reset it
   - **4** — View current stock levels
   - **0** — Return to the main menu

## Configuration

These are set as constants/globals at the top of `Vending_Machine.c` and can be edited directly:

| Setting | Variable | Default |
|---|---|---|
| Admin password | `PASSWORD` | `1234` |
| Minimum stock threshold (A / B / C) | `MIN_A`, `MIN_B`, `MIN_C` | `2` |
| Starting prices (AED) | `priceA`, `priceB`, `priceC` | `4.50`, `5.00`, `3.25` |
| Starting quantities | `qtyA`, `qtyB`, `qtyC` | `5`, `5`, `5` |

## Project structure

| File | Description |
|---|---|
| `Vending_Machine.c` | Source code for the vending machine program |
| `CSCI_291_Vending_Machine_Output_-_8959766.docx` | Annotated sample output for every menu path (main menu, purchasing, admin mode, edge cases like invalid coins/out-of-stock/wrong password) |

## Notes

- Accepted coin values must exactly match `0.25`, `0.5`, or `1.00`; other amounts are rejected.
- State (prices, stock, total sales) resets each time the program restarts — nothing is saved to disk.
- Input is read with `scanf`, so entering non-numeric text where a number is expected may cause unexpected behavior.

## Author
Ariz Mulla — CSCI 291
