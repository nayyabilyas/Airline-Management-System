# ✈️ Airline Reservation System

A console-based Airline Reservation System developed in **C++**. It lets you manage flights, passengers, and bookings through a simple colorful menu.

## Features

- Add new flights
- Create and cancel bookings
- View a booking by Booking ID
- List all flights, or only flights with free seats
- Search flights by origin, destination, and date
- List all, confirmed, or cancelled bookings
- List all passengers
- Find a passenger by passport ID

## Concepts Used

- Structures (`Flight`, `Passenger`, `Booking`)
- Arrays with fixed limits
- Functions and modular design
- Loops and switch-case menu
- Input handling with `cin`

## Limits

| Item        | Max |
|-------------|-----|
| Flights     | 50  |
| Passengers  | 120 |
| Bookings    | 300 |

## How to Run

> Note: This program uses `windows.h`, so it runs on **Windows** only.

1. Clone the repository
   ```bash
   git clone https://github.com/nayyabilyas/Airline-Management-System.git
   ```
2. Open `Airline Management Systems.cpp` in Dev-C++, Code::Blocks, or Visual Studio.
3. Compile and run.

Or using g++:

```bash
g++ "Airline Management Systems.cpp" -o airline
airline
```

## Usage

Run the program and choose an option from the main menu:

```
[1] Add Flight
[2] Create Booking
[3] List Flights
[4] List Available Flights
[5] Search Flights
[6] Cancel Booking
[7] View Booking
[8] List Bookings
[9] List Confirmed Bookings
[10] List Cancelled Bookings
[11] List Passengers
[12] Show Passenger by Passport
[0] Exit
```

Tip: Enter names and cities as a single word (e.g., `Ali` or `Karachi`).

## Developed By

- Amaan Ali Zafar
- Nayyab Ilyas
- Sidra Qasim

## Future Improvements

- Save data to files so records are not lost on exit
- Support multi-word names
- Add input validation
