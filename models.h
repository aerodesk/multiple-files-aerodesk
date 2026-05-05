// ============================================================
// FILE     : models.h
// PROJECT  : AeroDeskPlus
// CONTAINS : Person, Passenger, Seat, Transport, Flight,
//            Airline, Booking, FileHandler
// INCLUDE  : #include "models.h"
// ============================================================

#pragma once
#include "types.h"
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

// ============================================================
// SECTION 3: ABSTRACT BASE CLASS - Person
// ============================================================
// Abstract class = cannot create its object directly
// It has at least one pure virtual function (= 0)
class Person {
protected:
    string name;
    int age;
    string contactNumber;

public:
    Person(string n, int a, string contact) {
        name = n;
        age = a;
        contactNumber = contact;
    }

    // Pure virtual function - child MUST implement this
    virtual void displayInfo() = 0;

    // Virtual destructor - always use with inheritance
    virtual ~Person() {}

    string getName()    { return name; }
    int getAge()        { return age; }
    string getContact() { return contactNumber; }
};

// ============================================================
// SECTION 4: PASSENGER CLASS (inherits Person)
// ============================================================
class Passenger : public Person {
private:
    string passportNumber;
    int bookingID;
    static int totalPassengers; // shared by all Passenger objects

public:
    // Constructor calls parent constructor using initializer list
    Passenger(string n, int a, string contact, string passport)
        : Person(n, a, contact) {
        passportNumber = passport;
        totalPassengers++;
        bookingID = totalPassengers;
    }

    // Destructor
    ~Passenger() {
        totalPassengers--;
    }

    // Implementing the pure virtual function (required!)
    void displayInfo() override {
        cout << "---- Passenger Details ----" << endl;
        cout << "Booking ID  : " << bookingID << endl;
        cout << "Name        : " << name << endl;
        cout << "Age         : " << age << endl;
        cout << "Contact     : " << contactNumber << endl;
        cout << "Passport No : " << passportNumber << endl;
    }

    // Operator overloading - compare two passengers
    bool operator==(const Passenger& other) const {
        return bookingID == other.bookingID;
    }

    // Overload << to print passenger easily
    friend ostream& operator<<(ostream& out, const Passenger& p) {
        out << "[Passenger] " << p.name << " | ID: " << p.bookingID;
        return out;
    }

    // Static function - called without any object
    static int getTotalPassengers() {
        return totalPassengers;
    }

    int getBookingID()   { return bookingID; }
    string getPassport() { return passportNumber; }
};

// Initialize static member outside the class
int Passenger::totalPassengers = 0;

// ============================================================
// SECTION 5: SEAT CLASS
// ============================================================
class Seat {
private:
    int seatNumber;
    string seatClass;   // Economy, Business, First
    bool isBooked;
    double price;

public:
    // Default constructor
    Seat() {
        seatNumber = 0;
        seatClass  = "Economy";
        isBooked   = false;
        price      = 0.0;
    }

    // Parameterized constructor
    Seat(int num, string cls, double p) {
        seatNumber = num;
        seatClass  = cls;
        isBooked   = false;
        price      = p;
    }

    // Copy constructor - creates a new seat as a copy of another
    Seat(const Seat& other) {
        seatNumber = other.seatNumber;
        seatClass  = other.seatClass;
        isBooked   = other.isBooked;
        price      = other.price;
    }

    // Operator overloading - compare seats by price
    bool operator<(const Seat& other) const {
        return price < other.price;
    }

    // Overload << for easy printing
    friend ostream& operator<<(ostream& out, const Seat& s) {
        out << "Seat " << s.seatNumber
            << " [" << s.seatClass << "]"
            << " Rs." << s.price
            << (s.isBooked ? " [BOOKED]" : " [AVAILABLE]");
        return out;
    }

    // Book this seat - throws exception if already booked
    void bookSeat() {
        if (isBooked) {
            throw BookingException("Seat " + to_string(seatNumber) + " is already booked!");
        }
        isBooked = true;
    }

    void cancelSeat() { isBooked = false; }

    int    getSeatNumber() { return seatNumber; }
    string getSeatClass()  { return seatClass; }
    bool   getIsBooked()   { return isBooked; }
    double getPrice()      { return price; }
};

// ============================================================
// SECTION 6: ABSTRACT BASE CLASS - Transport
// ============================================================
class Transport {
public:
    virtual string getSource()      = 0;
    virtual string getDestination() = 0;
    virtual void   displayRoute()   = 0;
    virtual ~Transport() {}
};

// ============================================================
// SECTION 7: FLIGHT CLASS (inherits Transport)
// ============================================================
class Flight : public Transport {
private:
    string flightNumber;
    string source;
    string destination;
    string date;
    string departureTime;
    string arrivalTime;
    vector<Seat> seats; // dynamic seat list using vector

public:
    Flight(string fNum, string src, string dest,
           string d, string dep, string arr) {
        flightNumber  = fNum;
        source        = src;
        destination   = dest;
        date          = d;
        departureTime = dep;
        arrivalTime   = arr;

        // Add 20 Economy, 20 Business, 20 First Class seats
        for (int i = 1;  i <= 20; i++) seats.push_back(Seat(i,  "Economy",  3000.0));
        for (int i = 21; i <= 40; i++) seats.push_back(Seat(i,  "Business", 8000.0));
        for (int i = 41; i <= 60; i++) seats.push_back(Seat(i,  "First",   15000.0));
    }

    // Implementing pure virtual functions from Transport
    string getSource()      override { return source; }
    string getDestination() override { return destination; }

    void displayRoute() override {
        cout << source << "  -->  " << destination << endl;
    }

    // Show flight info in a box
    void displayFlightInfo() {
        cout << "====================================" << endl;
        cout << "Flight : " << flightNumber << endl;
        cout << "Route  : " << source << " -> " << destination << endl;
        cout << "Date   : " << date << endl;
        cout << "Depart : " << departureTime << "  |  Arrive: " << arrivalTime << endl;
        cout << "Avail  : " << getAvailableSeats() << " seats left" << endl;
        cout << "====================================" << endl;
    }

    // Count total available seats
    int getAvailableSeats() {
        int count = 0;
        for (int i = 0; i < (int)seats.size(); i++) {
            if (!seats[i].getIsBooked()) count++;
        }
        return count;
    }

    // Show available seats of a specific class
    void showAvailableSeats(string cls) {
        cout << "\nAvailable " << cls << " seats on flight " << flightNumber << ":" << endl;
        bool found = false;
        for (int i = 0; i < (int)seats.size(); i++) {
            if (seats[i].getSeatClass() == cls && !seats[i].getIsBooked()) {
                cout << "  " << seats[i] << endl;
                found = true;
            }
        }
        if (!found) cout << "  No " << cls << " seats available!" << endl;
    }

    // Book a specific seat number - returns price paid
    double bookSeat(int seatNum) {
        if (seatNum < 1 || seatNum > 60)
            throw BookingException("Invalid seat number! Choose between 1 and 60.");

        for (int i = 0; i < (int)seats.size(); i++) {
            if (seats[i].getSeatNumber() == seatNum) {
                seats[i].bookSeat(); // throws if already booked
                return seats[i].getPrice();
            }
        }
        throw BookingException("Seat not found!");
    }

    // Cancel a booked seat
    void cancelSeat(int seatNum) {
        for (int i = 0; i < (int)seats.size(); i++) {
            if (seats[i].getSeatNumber() == seatNum) {
                if (!seats[i].getIsBooked())
                    throw BookingException("Seat " + to_string(seatNum) + " was not booked!");
                seats[i].cancelSeat();
                cout << "Seat " << seatNum << " cancelled on flight " << flightNumber << endl;
                return;
            }
        }
    }

    double getPriceByClass(string cls) {
        if (cls == "Economy")  return 3000.0;
        if (cls == "Business") return 8000.0;
        if (cls == "First")    return 15000.0;
        return 0.0;
    }

    // Operator overloading - compare flights by flight number
    bool operator==(const Flight& other) const {
        return flightNumber == other.flightNumber;
    }

    // Overload << for printing
    friend ostream& operator<<(ostream& out, const Flight& f) {
        out << f.flightNumber << " | " << f.source << " -> " << f.destination
            << " | Date: " << f.date << " | Dep: " << f.departureTime;
        return out;
    }

    string getFlightNumber()  { return flightNumber; }
    string getDate()          { return date; }
    string getDepartureTime() { return departureTime; }
    string getArrivalTime()   { return arrivalTime; }
};

// ============================================================
// SECTION 8: AIRLINE CLASS
// ============================================================
class Airline {
private:
    string airlineName;
    string airlineCode;
    vector<Flight*> flights; // pointers allow runtime polymorphism

public:
    Airline(string name, string code) {
        airlineName = name;
        airlineCode = code;
    }

    // Destructor frees heap memory
    ~Airline() {
        for (int i = 0; i < (int)flights.size(); i++) delete flights[i];
        flights.clear();
    }

    void addFlight(Flight* f) { flights.push_back(f); }

    void displayAllFlights() {
        cout << "\n=== " << airlineName << " Flights ===" << endl;
        for (int i = 0; i < (int)flights.size(); i++)
            cout << i + 1 << ". " << *flights[i] << endl;
    }

    void showPriceCalendar() {
        cout << "\n==== Price Calendar - " << airlineName << " ====" << endl;
        cout << "Date         | Economy  | Business | First" << endl;
        cout << "--------------------------------------------" << endl;
        for (int i = 0; i < (int)flights.size(); i++) {
            cout << flights[i]->getDate()
                 << " | Rs." << flights[i]->getPriceByClass("Economy")
                 << "   | Rs." << flights[i]->getPriceByClass("Business")
                 << "  | Rs." << flights[i]->getPriceByClass("First") << endl;
        }
    }

    friend ostream& operator<<(ostream& out, const Airline& a) {
        out << "Airline: " << a.airlineName << " (" << a.airlineCode << ")";
        return out;
    }

    string  getAirlineName()     { return airlineName; }
    string  getAirlineCode()     { return airlineCode; }
    int     getTotalFlights()    { return flights.size(); }
    Flight* getFlightAt(int idx) { return flights[idx]; }
};

// ============================================================
// SECTION 9: BOOKING CLASS
// ============================================================
class Booking {
private:
    int    bookingID;
    string passengerName;
    string flightNumber;
    string flightDate;
    int    seatNumber;
    string seatClass;
    double amountPaid;
    string status;
    static int bookingCounter;

public:
    Booking(string pName, string fNum, string fDate,
            int seat, string cls, double amount) {
        bookingCounter++;
        bookingID     = bookingCounter;
        passengerName = pName;
        flightNumber  = fNum;
        flightDate    = fDate;
        seatNumber    = seat;
        seatClass     = cls;
        amountPaid    = amount;
        status        = "CONFIRMED";
    }

    // Print a proper ticket
    void printTicket() {
        cout << "\n============================================" << endl;
        cout << "        AERODESK  -  AIRLINE TICKET         " << endl;
        cout << "============================================" << endl;
        cout << "Booking ID     : BK" << bookingID << endl;
        cout << "Passenger      : " << passengerName << endl;
        cout << "Flight         : " << flightNumber << endl;
        cout << "Date           : " << flightDate << endl;
        cout << "Seat No        : " << seatNumber << endl;
        cout << "Class          : " << seatClass << endl;
        cout << "Amount Paid    : Rs." << amountPaid << endl;
        cout << "Status         : " << status << endl;
        cout << "============================================" << endl;
    }

    void cancelBooking() {
        if (status == "CANCELLED")
            throw BookingException("Booking BK" + to_string(bookingID) + " already cancelled!");
        status = "CANCELLED";
        cout << "Booking BK" << bookingID << " cancelled successfully." << endl;
    }

    // Convert to CSV string for file saving
    string toString() {
        return to_string(bookingID) + "," + passengerName + "," + flightNumber + ","
             + flightDate + "," + to_string(seatNumber) + "," + seatClass + ","
             + to_string(amountPaid) + "," + status;
    }

    friend ostream& operator<<(ostream& out, const Booking& b) {
        out << "BK" << b.bookingID << " | " << b.passengerName
            << " | " << b.flightNumber
            << " | Seat: " << b.seatNumber
            << " | " << b.status;
        return out;
    }

    int    getBookingID()     { return bookingID; }
    string getPassengerName() { return passengerName; }
    string getStatus()        { return status; }
};

int Booking::bookingCounter = 0;

// ============================================================
// SECTION 10: FILE HANDLER CLASS
// ============================================================
class FileHandler {
private:
    string filename;
public:
    FileHandler(string fname) { filename = fname; }

    // Append a booking to file
    void saveBooking(Booking* b) {
        ofstream file(filename, ios::app);
        if (!file.is_open())
            throw BookingException("Cannot open file: " + filename);
        file << b->toString() << endl;
        file.close();
        cout << "Booking saved to '" << filename << "' successfully!" << endl;
    }

    // Read and display all bookings from file
    void loadAllBookings() {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No saved bookings found." << endl;
            return;
        }
        cout << "\n==== Bookings Loaded from File ====" << endl;
        string line;
        int count = 0;
        while (getline(file, line)) {
            if (!line.empty()) { cout << line << endl; count++; }
        }
        file.close();
        cout << "Total: " << count << " booking(s) found." << endl;
    }
};
