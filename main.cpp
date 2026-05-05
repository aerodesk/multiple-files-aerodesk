// ============================================================
// FILE     : main.cpp
// PROJECT  : AeroDeskPlus - Airline Reservation & Management System
// LANGUAGE : C++
// AUTHOR   : Student Project
// CONCEPTS :
//   Classes & Objects, Inheritance, Polymorphism,
//   Abstract Base Class, Templates, Exception Handling,
//   Operator Overloading, Static Members, File Handling,
//   Constructors, Destructors, Vectors
// ============================================================
// HOW TO COMPILE:
//   g++ main.cpp -o aerodesk
// HOW TO RUN:
//   ./aerodesk
// ============================================================

#include "models.h"
#include"types.h"
#include <limits>

// ============================================================
// SECTION 11: BOOKING SYSTEM (Main Controller Class)
// ============================================================
class BookingSystem {
private:
    vector<Airline*>  airlines;
    vector<Booking*>  bookings;
    FileHandler*      fileHandler;

    // Find a flight by its number across all airlines
    Flight* findFlight(string flightNum) {
        for (int i = 0; i < (int)airlines.size(); i++) {
            for (int j = 0; j < airlines[i]->getTotalFlights(); j++) {
                if (airlines[i]->getFlightAt(j)->getFlightNumber() == flightNum)
                    return airlines[i]->getFlightAt(j);
            }
        }
        return nullptr;
    }

public:
    BookingSystem() {
        fileHandler = new FileHandler("bookings.txt");
        loadSampleData();
    }

    ~BookingSystem() {
        for (int i = 0; i < (int)airlines.size(); i++) delete airlines[i];
        for (int i = 0; i < (int)bookings.size(); i++) delete bookings[i];
        delete fileHandler;
    }

    // Add sample airlines and flights for demo
    void loadSampleData() {
        Airline* indigo = new Airline("IndiGo", "6E");
        indigo->addFlight(new Flight("6E-101", "Delhi",     "Mumbai",  "2026-06-01", "08:00", "10:15"));
        indigo->addFlight(new Flight("6E-102", "Delhi",     "Mumbai",  "2026-06-05", "14:00", "16:15"));
        indigo->addFlight(new Flight("6E-103", "Delhi",     "Mumbai",  "2026-06-10", "20:00", "22:15"));
        airlines.push_back(indigo);

        Airline* airIndia = new Airline("Air India", "AI");
        airIndia->addFlight(new Flight("AI-201", "Mumbai",  "Chennai", "2026-06-01", "09:00", "11:00"));
        airIndia->addFlight(new Flight("AI-202", "Mumbai",  "Chennai", "2026-06-07", "15:00", "17:00"));
        airlines.push_back(airIndia);

        Airline* spiceJet = new Airline("SpiceJet", "SG");
        spiceJet->addFlight(new Flight("SG-301", "Bangalore","Kolkata", "2026-06-02", "07:30", "10:00"));
        spiceJet->addFlight(new Flight("SG-302", "Bangalore","Kolkata", "2026-06-08", "11:00", "13:30"));
        airlines.push_back(spiceJet);
    }

    // Search flights from source to destination
    void searchFlights(string from, string to) {
        cout << "\n==== Flights: " << from << " -> " << to << " ====" << endl;
        bool found = false;
        for (int i = 0; i < (int)airlines.size(); i++) {
            for (int j = 0; j < airlines[i]->getTotalFlights(); j++) {
                Flight* f = airlines[i]->getFlightAt(j);
                if (f->getSource() == from && f->getDestination() == to) {
                    cout << airlines[i]->getAirlineName() << " | " << *f << endl;
                    found = true;
                }
            }
        }
        if (!found) cout << "No flights found for this route." << endl;
    }

    // Compare ticket prices of all airlines for a route
    void compareAirlines(string from, string to) {
        cout << "\n==== Price Comparison: " << from << " -> " << to << " ====" << endl;
        cout << "Airline       | Economy  | Business | First" << endl;
        cout << "--------------------------------------------" << endl;
        bool found = false;
        for (int i = 0; i < (int)airlines.size(); i++) {
            for (int j = 0; j < airlines[i]->getTotalFlights(); j++) {
                Flight* f = airlines[i]->getFlightAt(j);
                if (f->getSource() == from && f->getDestination() == to) {
                    cout << airlines[i]->getAirlineName()
                         << " | Rs." << f->getPriceByClass("Economy")
                         << "   | Rs." << f->getPriceByClass("Business")
                         << "  | Rs." << f->getPriceByClass("First") << endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) cout << "No airlines found for this route." << endl;
    }

    // Show all airlines list
    void displayAllAirlines() {
        cout << "\n==== Available Airlines ====" << endl;
        for (int i = 0; i < (int)airlines.size(); i++)
            cout << i + 1 << ". " << *airlines[i] << endl;
    }

    // Show price calendar for an airline
    void showPriceCalendar(string airlineName) {
        for (int i = 0; i < (int)airlines.size(); i++) {
            if (airlines[i]->getAirlineName() == airlineName) {
                airlines[i]->showPriceCalendar();
                return;
            }
        }
        cout << "Airline '" << airlineName << "' not found!" << endl;
    }

    // Show available seats for a flight
    void showAvailableSeats(string flightNum, string cls) {
        Flight* f = findFlight(flightNum);
        if (f) f->showAvailableSeats(cls);
        else   cout << "Flight not found!" << endl;
    }

    // Book a ticket - core function
    Booking* bookTicket(string passengerName, string flightNum, string cls, int seatNum) {
        Flight* f = findFlight(flightNum);
        if (!f) throw BookingException("Flight " + flightNum + " not found!");

        double price = f->bookSeat(seatNum); // may throw BookingException

        Booking* b = new Booking(passengerName, flightNum, f->getDate(), seatNum, cls, price);
        bookings.push_back(b);
        fileHandler->saveBooking(b);
        return b;
    }

    // Cancel a booking by ID
    void cancelTicket(int id) {
        for (int i = 0; i < (int)bookings.size(); i++) {
            if (bookings[i]->getBookingID() == id) {
                bookings[i]->cancelBooking();
                return;
            }
        }
        throw BookingException("Booking ID " + to_string(id) + " not found!");
    }

    // Show all bookings made in this session
    void showAllBookings() {
        cout << "\n==== My Bookings ====" << endl;
        if (bookings.empty()) { cout << "No bookings yet." << endl; return; }
        for (int i = 0; i < (int)bookings.size(); i++)
            cout << *bookings[i] << endl;
    }

    // Load bookings saved in file
    void loadSavedBookings() {
        fileHandler->loadAllBookings();
    }
};

// ============================================================
// SECTION 12: OOP DEMO FUNCTION
// ============================================================
void demonstrateOOPConcepts() {
    cout << "\n====== OOP CONCEPTS DEMO ======" << endl;

    // Template usage
    cout << "\n[1] Template - Pair<T1,T2>:" << endl;
    Pair<string, double> p1("Economy Class", 3000.0);
    Pair<string, int>    p2("Total Seats", 60);
    p1.display();
    p2.display();

    // Inheritance + Polymorphism
    cout << "\n[2] Inheritance + Polymorphism:" << endl;
    Passenger pass1("Rahul Sharma", 25, "9876543210", "IN1234567");
    Person* ptr = &pass1;     // base class pointer
    ptr->displayInfo();       // calls Passenger version (polymorphism!)

    // Operator overloading
    cout << "\n[3] Operator Overloading:" << endl;
    Passenger pass2("Priya Singh", 22, "9123456789", "IN7654321");
    cout << pass1 << endl;
    cout << pass2 << endl;
    cout << "Same passenger? " << (pass1 == pass2 ? "Yes" : "No") << endl;

    // Static member
    cout << "\n[4] Static Variable:" << endl;
    cout << "Total passengers created: " << Passenger::getTotalPassengers() << endl;

    // Exception handling
    cout << "\n[5] Exception Handling:" << endl;
    Seat s(5, "Economy", 3000.0);
    try {
        s.bookSeat();
        cout << "First booking: Success!" << endl;
        s.bookSeat();  // this will throw
    } catch (BookingException& e) {
        cout << "Exception caught: " << e.getMessage() << endl;
    }

    // Copy constructor
    cout << "\n[6] Copy Constructor:" << endl;
    Seat original(10, "Business", 8000.0);
    Seat copied = original;
    cout << "Original : " << original << endl;
    cout << "Copied   : " << copied   << endl;

    // Transport abstract class via Flight
    cout << "\n[7] Transport Abstract Class (via Flight):" << endl;
    Flight f("XX-999", "Shimla", "Delhi", "2026-06-01", "10:00", "11:00");
    Transport* t = &f;
    t->displayRoute(); // polymorphism through Transport pointer

    cout << "\n====== END OF DEMO ======" << endl;
}

// ============================================================
// SECTION 13: MENU AND MAIN FUNCTION
// ============================================================
void showMenu() {
    cout << "\n============================================" << endl;
    cout << "   AERODESK - Airline Reservation System    " << endl;
    cout << "============================================" << endl;
    cout << " 1. Search Flights" << endl;
    cout << " 2. View All Airlines" << endl;
    cout << " 3. Compare Airline Prices" << endl;
    cout << " 4. View Price Calendar" << endl;
    cout << " 5. Book a Ticket" << endl;
    cout << " 6. Cancel a Booking" << endl;
    cout << " 7. View My Bookings" << endl;
    cout << " 8. View Available Seats" << endl;
    cout << " 9. View Saved Bookings (File)" << endl;
    cout << "10. OOP Concepts Demo" << endl;
    cout << " 0. Exit" << endl;
    cout << "============================================" << endl;
    cout << "Enter choice: ";
}

void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    cout << "============================================" << endl;
    cout << "   Welcome to AeroDeskPlus!                " << endl;
    cout << "   Airline Reservation & Management System " << endl;
    cout << "============================================" << endl;

    BookingSystem system; // creates airlines and flights automatically
    cout << "System loaded successfully!" << endl;

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {

            case 1: { // Search Flights
                string from, to;
                cout << "Source city      : ";
                clearInput(); getline(cin, from);
                cout << "Destination city : ";
                getline(cin, to);
                system.searchFlights(from, to);
                break;
            }

            case 2: { // View Airlines
                system.displayAllAirlines();
                break;
            }

            case 3: { // Compare Prices
                string from, to;
                cout << "Source city      : ";
                clearInput(); getline(cin, from);
                cout << "Destination city : ";
                getline(cin, to);
                system.compareAirlines(from, to);
                break;
            }

            case 4: { // Price Calendar
                string name;
                cout << "Airline name (IndiGo / Air India / SpiceJet): ";
                clearInput(); getline(cin, name);
                system.showPriceCalendar(name);
                break;
            }

            case 5: { // Book Ticket
                string from, to, flightNum, cls, pName;
                int seatNum;
                cout << "\n-- Book a Ticket --" << endl;
                cout << "Source city      : ";
                clearInput(); getline(cin, from);
                cout << "Destination city : ";
                getline(cin, to);
                system.searchFlights(from, to);
                cout << "Flight number    : ";
                getline(cin, flightNum);
                cout << "Seat class (Economy / Business / First): ";
                getline(cin, cls);
                system.showAvailableSeats(flightNum, cls);
                cout << "Seat number      : ";
                cin >> seatNum;
                clearInput();
                cout << "Passenger name   : ";
                getline(cin, pName);
                try {
                    Booking* b = system.bookTicket(pName, flightNum, cls, seatNum);
                    b->printTicket();
                } catch (BookingException& e) {
                    cout << "\nBooking Failed! " << e.getMessage() << endl;
                }
                break;
            }

            case 6: { // Cancel Booking
                int id;
                cout << "Enter Booking ID to cancel: ";
                cin >> id;
                clearInput();
                try {
                    system.cancelTicket(id);
                } catch (BookingException& e) {
                    cout << "Error: " << e.getMessage() << endl;
                }
                break;
            }

            case 7: { // My Bookings
                system.showAllBookings();
                break;
            }

            case 8: { // Available Seats
                string flightNum, cls;
                cout << "Flight number: ";
                clearInput(); getline(cin, flightNum);
                cout << "Seat class (Economy / Business / First): ";
                getline(cin, cls);
                system.showAvailableSeats(flightNum, cls);
                break;
            }

            case 9: { // Load from File
                system.loadSavedBookings();
                break;
            }

            case 10: { // OOP Demo
                demonstrateOOPConcepts();
                break;
            }

            case 0: {
                cout << "\nThank you for using AeroDeskPlus. Goodbye!" << endl;
                break;
            }

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
