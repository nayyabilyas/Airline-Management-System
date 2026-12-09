#include <iostream>
#include <string>
#include <windows.h>   // For colors on Windows
using namespace std;


// ------------------------------------------------------------
// CONSTANTS: Maximum limits for arrays
// ------------------------------------------------------------
const int MAX_FLIGHTS = 50;        // Max flights the system can store
const int MAX_PASSENGERS = 120;    // Max passengers
const int MAX_BOOKINGS = 300;      // Max bookings

// ------------------------------------------------------------
// STRUCTURES: Flight, Passenger, Booking
// ------------------------------------------------------------
struct Flight 
{
    string id;           // Flight ID, e.g., PK101
    string origin;       // Origin city
    string destination;  // Destination city
    string date;         // Date (YYYY-MM-DD)
    string time;         // Time (HH:MM)
    int capacity;        // Total seats
    int seatsBooked;     // Seats booked count
};

struct Passenger
{
    int id;              // Auto-increment passenger ID
    string name;         // Full name (single word recommended for cin)
    string passportId;   // Unique passport number
};

struct Booking {
    int bookingId;       // Auto-increment booking ID
    string flightId;     // Linked flight ID
    int passengerId;     // Linked passenger ID
    string status;       // CONFIRMED or CANCELLED
};

// ------------------------------------------------------------
// GLOBAL STORAGE: Arrays + counters + ID seeds
// ------------------------------------------------------------
Flight flights[MAX_FLIGHTS];

Passenger passengers[MAX_PASSENGERS];

Booking bookings[MAX_BOOKINGS];

int flightCount = 0;

int passengerCount = 0;

int bookingCount = 0;

int nextPassengerId = 1;   
   // Starts from 1
int nextBookingId = 1001;     // Starts from 1001 for visibility

// ------------------------------------------------------------
// UTILITY: Decorative printing helpers
// ------------------------------------------------------------
void lineThin() 
{
    cout << "-----------------------------------\n";
}

void lineThick() 
{
    cout << "===================================\n";
}

void printTitle(const string& title)
{
    lineThick();
    cout << title << "\n";
    lineThick();
}

// ------------------------------------------------------------
// FIND HELPERS: Search in arrays
// ------------------------------------------------------------
int findFlightById(const string& fid) 
{
    for (int i = 0; i < flightCount; i++) 
	{
        if (flights[i].id == fid) 
		{
            return i;
        }
    }
    return -1; // Not found
}
int findPassengerByPassport(const string& passportId)
{
    for (int i = 0; i < passengerCount; i++)
	{
        if (passengers[i].passportId == passportId) 
		{
            return passengers[i].id; // Return ID, not index
        }
    }
    return -1; // Not found
}
int findPassengerIndexById(int pid)
{
    for (int i = 0; i < passengerCount; i++)
	{
        if (passengers[i].id == pid)
		{
            return i;
        }
    }
    return -1; // Not found
}
int findBookingById(int bid)
{
    for (int i = 0; i < bookingCount; i++) 
	{
        if (bookings[i].bookingId == bid) 
		{
            return i;
        }
    }
    return -1; // Not found
}

// ------------------------------------------------------------
// DISPLAY HELPERS: Pretty printers
// ------------------------------------------------------------
void showFlightDetails(int index) 
{
    lineThin();
    cout << "Flight ID: " << flights[index].id << "\n";
    
    cout << "Route    : " << flights[index].origin << " -> " << flights[index].destination << "\n";
    
    cout << "Date/Time: " << flights[index].date << "  " << flights[index].time << "\n";
    
    cout << "Capacity : " << flights[index].capacity << "\n";
    
    cout << "Booked   : " << flights[index].seatsBooked << "\n";
    
    cout << "Free     : " << (flights[index].capacity - flights[index].seatsBooked) << "\n";
    
    lineThin();
}
void showPassengerDetails(int index)
{
    lineThin();
    cout << "Passenger ID: " << passengers[index].id << "\n";
    cout << "Name        : " << passengers[index].name << "\n";
    cout << "Passport    : " << passengers[index].passportId << "\n";
    lineThin();
}
void showBookingDetails(int index)
{
    lineThin();
    cout << "Booking ID : " << bookings[index].bookingId << "\n";
    cout << "Flight     : " << bookings[index].flightId << "\n";
    cout << "PassengerID: " << bookings[index].passengerId << "\n";
    cout << "Status     : " << bookings[index].status << "\n";
    lineThin();
}

// ------------------------------------------------------------
// INPUT HELPERS: Safe, simple single-word inputs
// ------------------------------------------------------------
string readString(const string& prompt) 
{
    cout << prompt;
    string s;
    cin >> s;
    return s;
}
int readInt(const string& prompt) 
{
    cout << prompt;
    int x;
    cin >> x;
    return x;
}

// ------------------------------------------------------------
// CORE ACTIONS: Flights
// ------------------------------------------------------------
void addFlight() 
{
    printTitle("ADD FLIGHT");
    if (flightCount >= MAX_FLIGHTS)
	 {
        cout << "Cannot add more flights. Storage full.\n";
        return;
    }

    Flight f;
    f.id = readString("Enter Flight ID (e.g., PK101): ");
    
    f.origin = readString("Enter Origin (city): ");
    
    f.destination = readString("Enter Destination (city): ");
    
    f.date = readString("Enter Date (YYYY-MM-DD): ");
    
    f.time = readString("Enter Time (HH:MM): ");
    
    f.capacity = readInt("Enter Capacity (e.g., 100): ");
    
    f.seatsBooked = 0;

    flights[flightCount] = f;
    flightCount++;

    cout << "Flight added successfully.\n";
    lineThin();
}
void searchFlights()
{
    printTitle("SEARCH FLIGHTS");
    
    string o = readString("Enter Origin        : ");
    
    string d = readString("Enter Destination   : ");
    
    string dt = readString("Enter Date (YYYY-MM-DD): ");

    bool found = false;
    for (int i = 0; i < flightCount; i++)
	 {
        bool match = (flights[i].origin == o) &&
                     (flights[i].destination == d) &&
                     (flights[i].date == dt);
        if (match)
		 {
            showFlightDetails(i);
            found = true;
        }
    }
    if (!found)
	 {
        cout << "No matching flights found.\n";
    }
}
void listFlights()
{
    printTitle("LIST ALL FLIGHTS");
    if (flightCount == 0) 
	{
        cout << "No flights available.\n";
        return;
    }
    for (int i = 0; i < flightCount; i++) 
	{
        cout << "Index #" << i << " of " << flightCount << "\n";
        showFlightDetails(i);
    }
}
void listAvailableFlights()
{
    printTitle("LIST AVAILABLE FLIGHTS (SEATS FREE)");
    bool any = false;
    
    for (int i = 0; i < flightCount; i++)
	 {
        int freeSeats = flights[i].capacity - flights[i].seatsBooked;
        if (freeSeats > 0)
		 {
            showFlightDetails(i);
            any = true;
        }
    }
    if (!any)
	 {
        cout << "No flights with free seats.\n";
    }
}

// ------------------------------------------------------------
// CORE ACTIONS: Passengers
// ------------------------------------------------------------
void listPassengers()
{
    printTitle("LIST ALL PASSENGERS");
    if (passengerCount == 0) 
	{
        cout << "No passengers found.\n";
        return;
    }
    for (int i = 0; i < passengerCount; i++)
    {
        cout << "Record #" << (i + 1) << " of " << passengerCount << "\n";
        showPassengerDetails(i);
    }
}
void showPassengerByPassport()
{
    printTitle("VIEW PASSENGER BY PASSPORT");
    string passport = readString("Enter Passport ID: ");
    int pid = findPassengerByPassport(passport);
    if (pid == -1) 
	{
        cout << "No passenger found with passport: " << passport << "\n";
        return;
    }
    int pIndex = findPassengerIndexById(pid);
    if (pIndex == -1)
	{
        cout << "Internal error: passenger ID mapped but index not found.\n";
        return;
    }
    showPassengerDetails(pIndex);
}

// ------------------------------------------------------------
// CORE ACTIONS: Bookings
// ------------------------------------------------------------
void listBookings()
{
    printTitle("LIST ALL BOOKINGS");
    if (bookingCount == 0) 
	{
        cout << "No bookings present.\n";
        return;
    }
    for (int i = 0; i < bookingCount; i++)
	 {
        cout << "Record #" << (i + 1) << " of " << bookingCount << "\n";
        showBookingDetails(i);
    }
}
void listCancelledBookings() 
{
    printTitle("LIST CANCELLED BOOKINGS");
    bool any = false;
    
    for (int i = 0; i < bookingCount; i++) 
	{
        if (bookings[i].status == "CANCELLED") 
		{
            showBookingDetails(i);
            any = true;
        }
    }
    if (!any) 
	{
        cout << "No cancelled bookings.\n";
    }
}
void listConfirmedBookings() 
{
    printTitle("LIST CONFIRMED BOOKINGS");
    bool any = false;
    
    for (int i = 0; i < bookingCount; i++) 
	{
        if (bookings[i].status == "CONFIRMED")
		{
            showBookingDetails(i);
            any = true;
        }
    }
    if (!any) 
	{
        cout << "No confirmed bookings.\n";
    }
}

// ------------------------------------------------------------
// CREATE BOOKING: Adds passenger if new, then books a seat
// ------------------------------------------------------------
void createBooking() 
{
    printTitle("CREATE BOOKING");

    // Read inputs
    string fid = readString("Enter Flight ID: ");
    
    string name = readString("Enter Passenger Name: ");
    
    string passport = readString("Enter Passport ID: ");

    // Validate flight
    int flightIndex = findFlightById(fid);
    if (flightIndex == -1) 
	{
        cout << "Flight not found.\n";
        return;
    }

    // Validate seat availability
    int booked = flights[flightIndex].seatsBooked;
    int capacity = flights[flightIndex].capacity;
    if (booked >= capacity) 
	{
        cout << "No seats available on this flight.\n";
        return;
    }

    // Check passenger by passport
    int pid = findPassengerByPassport(passport);
    if (pid == -1)
	{
        // Add new passenger if space permits
        if (passengerCount >= MAX_PASSENGERS) 
		{
            cout << "Cannot add more passengers. Storage full.\n";
            return;
        }
        Passenger p;
        p.id = nextPassengerId++;
        p.name = name;
        p.passportId = passport;
        passengers[passengerCount] = p;
        passengerCount++;
        pid = p.id;

        cout << "New passenger registered with ID: " << pid << "\n";
    } 
	else 
	{
        cout << "Existing passenger found with ID: " << pid << "\n";
    }

    // Create booking if storage permits
    if (bookingCount >= MAX_BOOKINGS) 
	{
        cout << "Cannot create more bookings. Storage full.\n";
        return;
    }
    Booking b;
    b.bookingId = nextBookingId++;
    b.flightId = fid;
    b.passengerId = pid;
    b.status = "CONFIRMED";

    bookings[bookingCount] = b;
    bookingCount++;

    // Update flight seats
    flights[flightIndex].seatsBooked++;

    cout << "Booking CONFIRMED. Booking ID: " << b.bookingId << "\n";
    cout << "Seat successfully reserved on flight " << fid << ".\n";
}

// ------------------------------------------------------------
// CANCEL BOOKING: Frees a seat on success
// ------------------------------------------------------------
void cancelBooking() 
{
    printTitle("CANCEL BOOKING");

    int bid = readInt("Enter Booking ID to cancel: ");

    int bookingIndex = findBookingById(bid);
    if (bookingIndex == -1) 
	{
        cout << "Booking not found.\n";
        return;
    }
    if (bookings[bookingIndex].status == "CANCELLED")
	{
        cout << "Booking already cancelled.\n";
        return;
    }

    // Find the related flight
    int flightIndex = findFlightById(bookings[bookingIndex].flightId);
    
    if (flightIndex != -1 && flights[flightIndex].seatsBooked > 0)
	{
        flights[flightIndex].seatsBooked--; // seat freed
    }

    // Update booking status
    bookings[bookingIndex].status = "CANCELLED";

    cout << "Booking cancelled successfully. Seat is now free.\n";
}


// VIEW BOOKING

void viewBooking() 
{
    printTitle("VIEW BOOKING");
    
    int bid = readInt("Enter Booking ID: ");

    int bookingIndex = findBookingById(bid);
    
    if (bookingIndex == -1)
	{
        cout << "Booking not found.\n";
        return;
    }
    showBookingDetails(bookingIndex);
}

// MENU PRINTING

void colorfulMenu() 
{
    system("color 0A");    // Set console text color (Green on Black)

    cout << "=====================================\n";
    cout << "|           MAIN MENU               |\n";
    cout << "=====================================\n";

    cout << "|   [1] Add Flight                  |\n";
    cout << "|   [2] Create Booking              |\n";
    cout << "|   [3] List Flights                |\n";
    cout << "|   [4] List Available Flights      |\n";
    cout << "|   [5] Search Flights              |\n";
    cout << "|   [6] Cancel Booking              |\n";
    cout << "|   [7] View Booking                |\n";
    cout << "|   [8] List Bookings               |\n";
    cout << "|   [9] List Confirmed Bookings     |\n";
    cout << "|   [10] List Cancelled Bookings    |\n";
    cout << "|   [11] List Passengers            |\n";
    cout << "|   [12] Show Passenger by Passport |\n";
    cout << "|   [0] Exit                        |\n";
    cout << "=====================================\n";
  
}

// ------------------------------------------------------------
// MAIN LOOP: Handles user choices and routes to functions
// ------------------------------------------------------------
int main() 
{
    // Welcome banner
    printTitle("WELCOME TO OUR AIRLINE RESERVATION SYSTEM");
    
    lineThick();
    
    cout<<"YOUR COMFORT, OUR PRIORITY\n";
    
    lineThin();
    
    cout << "This is a user-friendly console application.\n";
    
    lineThin();
    
    cout<<"DEVOLEPED AND PRESENTED BY:\n";
    lineThick();
    
    cout<<"AMAAN ALI ZAFAR | NAYYAB ILYAS | SIDRA QASIM.\n";
    
    lineThick();
    
    cout << "Use the menu to add flights, create bookings, and review records.\n";
    
    lineThin();

    int choice;
    do
	 {
        colorfulMenu();
        
        choice = readInt("Enter choice: ");

        switch (choice)
		 {
            case 1:
            	
                addFlight();
                
                break;
            case 2:
            	
                createBooking();
                
                break;
            case 3:
            	
                listFlights();
                
                break;
            case 4:
            	
                listAvailableFlights();
                
                break;
            case 5:
            	
                searchFlights();
                
                break;
            case 6:
            	
                cancelBooking();
                
                break;
            case 7:
            	
                viewBooking();
                
                break;
            case 8:
            	
                listBookings();
                
                break;
            case 9:
            	
                listConfirmedBookings();
                
                break;
            case 10:
            	
                listCancelledBookings();
                
                break;
            case 11:
            	
                listPassengers();
                
                break;
            case 12:
            	
                showPassengerByPassport();
                
                break;
            case 0:
                printTitle("EXITING PROGRAM");
                
                cout << "Thank you for using the system.\n";
            
                lineThin();
                
                break;
            default:
            	
                cout << "Invalid choice. Please try again.\n";
                break;
        }

        
    } while (choice != 0);

    return 0;
}
