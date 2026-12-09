#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>

using namespace std;

struct Room {
    int number;
    string type;
    double pricePerNight;
};

struct Booking {
    string guestName;
    string phone;
    int roomNumber;
    string checkInDate;
    int nights;
};

const string ROOMS_FILE = "rooms.txt";
const string BOOKINGS_FILE = "bookings.txt";

vector<Room> rooms = {
    {101, "Single", 1000}, {102, "Single", 1000},
    {201, "Double", 1800}, {202, "Double", 1800},
    {301, "Deluxe", 2500}
};
vector<Booking> bookings;

void saveRooms() {
    ofstream file(ROOMS_FILE);
    for (const Room& room : rooms)
        file << room.number << '|' << room.type << '|' << room.pricePerNight << '\n';
}

void saveBookings() {
    ofstream file(BOOKINGS_FILE);
    for (const Booking& b : bookings)
        file << b.guestName << '|' << b.phone << '|' << b.roomNumber << '|'
             << b.checkInDate << '|' << b.nights << '\n';
}

void loadData() {
    ifstream roomFile(ROOMS_FILE);
    if (roomFile) {
        vector<Room> loadedRooms;
        string line;
        while (getline(roomFile, line)) {
            stringstream ss(line);
            string number, type, price;
            if (getline(ss, number, '|') && getline(ss, type, '|') && getline(ss, price, '|')) {
                try { loadedRooms.push_back({stoi(number), type, stod(price)}); }
                catch (...) { }
            }
        }
        if (!loadedRooms.empty()) rooms = loadedRooms;
    } else {
        saveRooms();
    }

    ifstream bookingFile(BOOKINGS_FILE);
    string line;
    while (getline(bookingFile, line)) {
        stringstream ss(line);
        string name, phone, room, date, nights;
        if (getline(ss, name, '|') && getline(ss, phone, '|') &&
            getline(ss, room, '|') && getline(ss, date, '|') && getline(ss, nights)) {
            try { bookings.push_back({name, phone, stoi(room), date, stoi(nights)}); }
            catch (...) { }
        }
    }
}

bool isRoomBooked(int roomNumber) {
    for (const Booking& b : bookings)
        if (b.roomNumber == roomNumber) return true;
    return false;
}

Room* findRoom(int roomNumber) {
    for (Room& room : rooms)
        if (room.number == roomNumber) return &room;
    return nullptr;
}

void showRooms(bool onlyFree) {
    cout << "\nRoom No.   Type       Price/night   Status\n";
    cout << "---------------------------------------------\n";
    for (const Room& room : rooms) {
        bool booked = isRoomBooked(room.number);
        if (!onlyFree || !booked) {
            cout << left << setw(11) << room.number << setw(11) << room.type
                 << "Rs. " << setw(9) << fixed << setprecision(2) << room.pricePerNight
                 << (booked ? "Booked" : "Free") << '\n';
        }
    }
}

void bookRoom() {
    showRooms(true);
    int number, nights;
    cout << "\nEnter room number: ";
    if (!(cin >> number)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    Room* room = findRoom(number);
    if (!room) { cout << "Room does not exist.\n"; return; }
    if (isRoomBooked(number)) { cout << "That room is already booked.\n"; return; }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Booking b;
    cout << "Guest name: ";
    getline(cin, b.guestName);
    if (b.guestName.empty() || b.guestName.find('|') != string::npos) { cout << "Invalid guest name.\n"; return; }
    cout << "Phone number: ";
    getline(cin, b.phone);
    cout << "Check-in date (DD-MM-YYYY): ";
    getline(cin, b.checkInDate);
    cout << "Number of nights: ";
    if (!(cin >> nights) || nights <= 0) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid positive number of nights.\n"; return;
    }
    b.phone = b.phone.empty() ? "Not provided" : b.phone;
    b.roomNumber = number;
    b.nights = nights;
    bookings.push_back(b);
    saveBookings();
    cout << "Room booked successfully for " << b.guestName << ".\n";
}

void listBookings() {
    if (bookings.empty()) { cout << "\nNo current bookings.\n"; return; }
    cout << "\nCurrent bookings:\n";
    for (const Booking& b : bookings)
        cout << "Room " << b.roomNumber << " | " << b.guestName << " | "
             << b.phone << " | Check-in: " << b.checkInDate
             << " | Nights: " << b.nights << '\n';
}

void checkOut() {
    int number;
    cout << "Enter room number for check-out: ";
    if (!(cin >> number)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    for (auto it = bookings.begin(); it != bookings.end(); ++it) {
        if (it->roomNumber == number) {
            Room* room = findRoom(number);
            double total = (room ? room->pricePerNight : 0) * it->nights;
            cout << "\n----------- HOTEL BILL -----------\n";
            cout << "Guest       : " << it->guestName << '\n';
            cout << "Room number : " << it->roomNumber << '\n';
            cout << "Nights      : " << it->nights << '\n';
            cout << "Rate/night  : Rs. " << fixed << setprecision(2)
                 << (room ? room->pricePerNight : 0) << '\n';
            cout << "Total bill  : Rs. " << total << '\n';
            cout << "----------------------------------\n";
            bookings.erase(it);
            saveBookings();
            cout << "Check-out completed. Room is now free.\n";
            return;
        }
    }
    cout << "No active booking found for that room.\n";
}

int main() {
    loadData();
    int choice;
    do {
        cout << "\n====== HOTEL MANAGEMENT SYSTEM ======\n"
             << "1. Show free rooms\n2. Book a room\n3. Check out and print bill\n"
             << "4. List current bookings\n5. Show all rooms\n0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n"; continue;
        }
        switch (choice) {
            case 1: showRooms(true); break;
            case 2: bookRoom(); break;
            case 3: checkOut(); break;
            case 4: listBookings(); break;
            case 5: showRooms(false); break;
            case 0: saveRooms(); saveBookings(); cout << "Data saved. Goodbye!\n"; break;
            default: cout << "Invalid menu choice.\n";
        }
    } while (choice != 0);
    return 0;
}
