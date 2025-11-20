#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Resident {
    string name;
    string phone;          // NEW
    string university;     // NEW
    string department;     // NEW
    int roomNumber;
    string complaint;
    int rent;
    int lastPaymentDay;
    int lastPaymentMonth;
};

vector<Resident> residents;

// Room configuration
int roomCapacity[51];

void setupRooms() {
    for(int i = 1; i <= 10; i++) roomCapacity[i] = 5;
    for(int i = 11; i <= 25; i++) roomCapacity[i] = 4;
    for(int i = 26; i <= 50; i++) roomCapacity[i] = 3;
}

int countResidentsInRoom(int room) {
    int count = 0;
    for(auto &r : residents) if(r.roomNumber == room) count++;
    return count;
}

bool isRoomAvailable(int room) {
    return countResidentsInRoom(room) < roomCapacity[room];
}

// Add Resident
void addResident() {
    Resident r;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, r.name);

    cout << "Enter Phone Number: ";          // NEW
    getline(cin, r.phone);

    cout << "Enter University: ";           // NEW
    getline(cin, r.university);

    cout << "Enter Department: ";           // NEW
    getline(cin, r.department);

    cout << "Enter Room Number (1-50): ";
    cin >> r.roomNumber;

    if(r.roomNumber < 1 || r.roomNumber > 50) {
        cout << "Invalid room number!\n";
        return;
    }
    if(!isRoomAvailable(r.roomNumber)) {
        cout << "Room is full!\n";
        return;
    }

    cout << "Enter Monthly Rent: ";
    cin >> r.rent;

    r.complaint = "";
    r.lastPaymentDay = 0;
    r.lastPaymentMonth = 0;

    residents.push_back(r);
    cout << "Resident added successfully!\n";
}

// View Residents
void viewResidents() {
    if(residents.empty()) {
        cout << "No residents found.\n";
        return;
    }

    cout << left << setw(15) << "Name"
         << setw(15) << "Phone"
         << setw(15) << "University"
         << setw(15) << "Department"
         << setw(10) << "Room"
         << setw(10) << "Rent"
         << "Complaint" << endl;

    for(auto &r : residents) {
        cout << left << setw(15) << r.name
             << setw(15) << r.phone
             << setw(15) << r.university
             << setw(15) << r.department
             << setw(10) << r.roomNumber
             << setw(10) << r.rent
             << r.complaint << endl;
    }
}

// Search Resident by Room
void searchResident() {
    int room;
    cout << "Enter Room Number to search: ";
    cin >> room;

    bool found = false;
    for(auto &r : residents) {
        if(r.roomNumber == room) {
            cout << "\n--- Resident Info ---\n";
            cout << "Name: " << r.name << endl;
            cout << "Phone: " << r.phone << endl;
            cout << "University: " << r.university << endl;
            cout << "Department: " << r.department << endl;
            cout << "Rent: " << r.rent << endl;
            cout << "Complaint: " << (r.complaint.empty() ? "None" : r.complaint) << endl;
            found = true;
        }
    }

    if(!found) cout << "Resident not found!\n";
}

// List Vacant Rooms
void listVacantRooms() {
    cout << "Vacant Rooms:\n";
    for(int i = 1; i <= 50; i++) {
        int vacantSeats = roomCapacity[i] - countResidentsInRoom(i);
        cout << "Room " << i << ": " << vacantSeats << " vacant seats\n";
    }
}

// Checkout Resident
void checkoutResident() {
    int room;
    cout << "Enter Room Number to checkout: ";
    cin >> room;

    for(auto it = residents.begin(); it != residents.end(); ++it) {
        if(it->roomNumber == room) {
            cout << it->name << " has been checked out.\n";
            residents.erase(it);
            return;
        }
    }

    cout << "Resident not found!\n";
}

// Add Complaint
void addComplaint() {
    int room;
    cout << "Enter Room Number to add complaint: ";
    cin >> room;

    for(auto &r : residents) {
        if(r.roomNumber == room) {
            cin.ignore();
            cout << "Enter complaint: ";
            getline(cin, r.complaint);
            cout << "Complaint added!\n";
            return;
        }
    }

    cout << "Resident not found!\n";
}

// Submit Monthly Fee
void submitFee() {
    int room, day, month;
    cout << "Enter Room Number: ";
    cin >> room;

    for(auto &r : residents) {
        if(r.roomNumber == room) {
            cout << "Enter Payment Day (1-31): ";
            cin >> day;
            cout << "Enter Month Number (1-12): ";
            cin >> month;

            if(day <= 0 || day > 31 || month <= 0 || month > 12) {
                cout << "Invalid day or month!\n";
                return;
            }

            int lateFee = 0;
            if(day > 5) lateFee = (day - 5) * 300;

            cout << "Rent: " << r.rent 
                 << ", Late Fee: " << lateFee
                 << ", Total: " << r.rent + lateFee << endl;

            r.lastPaymentDay = day;
            r.lastPaymentMonth = month;
            return;
        }
    }

    cout << "Resident not found!\n";
}

// Monthly Report
void monthlyReport() {
    int totalRent = 0;
    int totalLateFee = 0;

    for(auto &r : residents) {
        totalRent += r.rent;
        if(r.lastPaymentDay > 5)
            totalLateFee += (r.lastPaymentDay - 5) * 300;
    }

    cout << "\n--- Monthly Report ---\n";
    cout << "Total Residents: " << residents.size() << endl;
    cout << "Total Rent Collected: " << totalRent << endl;
    cout << "Total Late Fee Collected: " << totalLateFee << endl;
    cout << "Total Income: " << totalRent + totalLateFee << endl;

    listVacantRooms();
}

int main() {
    setupRooms();
    int choice;

    do {
        cout << "\n--- Capital Hostel ---\n";
        cout << "1. Add Resident\n2. View Residents\n3. Search Resident\n4. List Vacant Rooms\n";
        cout << "5. Checkout Resident\n6. Add Complaint\n7. Submit Monthly Fee\n8. Monthly Report\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addResident(); break;
            case 2: viewResidents(); break;
            case 3: searchResident(); break;
            case 4: listVacantRooms(); break;
            case 5: checkoutResident(); break;
            case 6: addComplaint(); break;
            case 7: submitFee(); break;
            case 8: monthlyReport(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while(choice != 0);

    return 0;
}
