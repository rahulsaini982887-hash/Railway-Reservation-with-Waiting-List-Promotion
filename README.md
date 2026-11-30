# Train Reservation System (C++)

A console-based railway ticket reservation system written in C++ that simulates booking, cancellation, waiting-list promotion, and transaction logging for the **Rajdhani Express**.

## Features

* **Multi-Class Booking:** Supports three coach classes with distinct seating capacities:
  * **SL (Sleeper):** 4 Confirmed seats
  * **3A (AC 3-Tier):** 3 Confirmed seats
  * **2A (AC 2-Tier):** 2 Confirmed seats
* **Automated Waiting List (WL):** Automatically assigns passengers to a waiting list (up to 3 per class) once confirmed seats are full.
* **Auto-Promotion on Cancellation:** When a confirmed ticket is cancelled, the first passenger on that class's waiting list is automatically promoted to **Confirmed (`CNF`)**.
* **Unique PNR Generation:** Uses a static counter starting at `1001` to assign unique PNR numbers to every booking.
* **Input Validation & Exception Handling:** Validates passenger ages (`1–120`), coach classes, PNR existence, and over-booking limits using standard C++ exceptions (`invalid_argument`, `runtime_error`).
* **Transaction Logging:** Automatically records all successful bookings, cancellations, promotions, and failed attempts to a local `transactions.txt` file.
* **Reservation Chart:** Displays a live, formatted status chart of all confirmed and waiting-list passengers across every class.

## Project Structure

```text
├── main.cpp            # Complete source code (Passenger, Ticket, Coach, Train classes)
└── transactions.txt    # Auto-generated log file created at runtime
```

## Getting Started

### Prerequisites
* A C++ compiler supporting **C++11 or later** (e.g., `g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd your-repo-name
   ```

2. **Compile the code:**
   ```bash
   g++ -std=c++11 main.cpp -o reservation
   ```

3. **Run the executable:**
   ```bash
   ./reservation
   ```
   *(On Windows, run `reservation.exe`)*

## Usage Example

```text
1. Book  2. Cancel  3. Chart  0. Exit
Choice: 1
Class (SL/3A/2A): 2A
Number of passengers: 3
Passenger 1 name: Aarav Sharma
Age: 28
Booked: PNR 1001 Aarav Sharma [CNF]
Passenger 2 name: Priya Verma
Age: 34
Booked: PNR 1002 Priya Verma [CNF]
Passenger 3 name: Rohan Mehta
Age: 22
Booked: PNR 1003 Rohan Mehta [WL]

1. Book  2. Cancel  3. Chart  0. Exit
Choice: 2
PNR to cancel: 1001
PNR 1001 cancelled.
Waiting PNR 1003 promoted to CONFIRMED.
```

## Class Overview

* **`Passenger`**: Stores passenger name and validates age constraints.
* **`Ticket`**: Encapsulates ticket details (`PNR`, `Passenger`, `Class`, `Status`) and manages auto-incrementing PNRs.
* **`Coach`**: Manages fixed-size arrays for confirmed and waiting-list tickets per class, handling booking and FIFO waiting-list promotion.
* **`Train`**: Coordinates multiple `Coach` instances, handles file logging (`transactions.txt`), and generates the reservation chart.
