#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <map>

using namespace std;

// User authentication system for registration and login..
class User {
public:
    string username, password;
    
    //for user registration
    void registerUser() {
        cout << "Enter Username: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;
        ofstream file("users.txt", ios::app);
        file << username << " " << password << endl;
        file.close();
        cout << "User Registered Successfully!\n";
    }

    //for user login
    bool loginUser() {
        string u, p;
        cout << "Enter Username: ";
        cin >> u;
        cout << "Enter Password: ";
        cin >> p;
        ifstream file("users.txt");
        while (file >> username >> password) {
            if (username == u && password == p) {
                cout << "Login Successful!\n";
                return true;
            }
        }
        cout << "Invalid Credentials!\n";
        return false;
    }
};

// Train Class
class Train {
    public:
        int trainNo;
        string trainName, route;
        int availableSeats;
        double fare;  // Base fare
        string departureTime, arrivalTime;
    
       
        map<string, double> seatPrices = {
            {"General", 0},       
            {"Sleeper", 400},     
            {"AC", 800},
            {"First-Class", 1500} 
        };
    
        void inputTrain() {
            cout << "Enter Train No: ";
            cin >> trainNo;
            cout << "Enter Train Name: ";
            cin.ignore();
            getline(cin, trainName);
            cout << "Enter Route: ";
            getline(cin, route);
            cout << "Enter Departure Time: ";
            cin >> departureTime;
            cout << "Enter Arrival Time: ";
            cin >> arrivalTime;
            cout << "Enter Available Seats: ";
            cin >> availableSeats;
            cout << "Enter Base Fare: ";
            cin >> fare;
        }
    
        // // Function to calculate the final ticket price based on seat class
        double getFinalPrice(const string& seatClass) const {
            auto it = seatPrices.find(seatClass);
            if (it != seatPrices.end()) {
                return fare + it->second;  
            }
            return fare;  
        }
    
        void displayTrain() const {  
            cout << setw(10) << trainNo << setw(20) << trainName << setw(20) << route
                 << setw(10) << availableSeats << setw(10) << fare << setw(10) << departureTime
                 << setw(10) << arrivalTime << endl;
        }

        void saveToFile() const {
            ofstream outFile("trains.txt", ios::app);
            if (outFile) {
                outFile << trainNo << "|" << trainName << "|" << route << "|"
                        << departureTime << "|" << arrivalTime << "|"
                        << availableSeats << "|" << fare << endl;
            }
            outFile.close();
        }
};


// Ticket Class
class Ticket {
public:
    int pnr;
    string passengerName, seatClass;
    int age, trainNo, seatNo;
    double price;

    void displayTicket() const {
        cout << "PNR: " << pnr << " | Name: " << passengerName
             << " | Age: " << age << " | Train No: " << trainNo
             << " | Seat No: " << seatNo << " | Class: " << seatClass
             << " | Fare: " << price << endl;
    }


};

// Railway System class
class RailwaySystem {
private:
    vector<Train> trains;
    vector<Ticket> tickets;
    int pnrCounter = 1000;

public:

    void loadTrainsFromFile() {
        ifstream inFile("trains.txt");
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            Train t;
            string token;

            getline(ss, token, '|'); t.trainNo = stoi(token);
            getline(ss, t.trainName, '|');
            getline(ss, t.route, '|');
            getline(ss, t.departureTime, '|');
            getline(ss, t.arrivalTime, '|');
            getline(ss, token, '|'); t.availableSeats = stoi(token);
            getline(ss, token, '|'); t.fare = stod(token);

            trains.push_back(t);
        }
        inFile.close();
    }
    

    void addTrain() {
        Train t;
        t.inputTrain();
        t.saveToFile();
        trains.push_back(t);
        cout << "Train added successfully!\n";
    }

    void displayTrains() const {
        cout << "\nAvailable Trains:\n";
        cout << setw(10) << "Train No" << setw(20) << "Train Name"
             << setw(20) << "Route" << setw(10) << "Seats" << setw(10) << "Fare"
             << setw(10) << "Dep Time" << setw(10) << "Arr Time\n";
        for (const auto &t : trains)
            t.displayTrain();
    }

    void bookTicket() {
        int tNo;
        string seatClass;
        cout << "Enter Train No for Booking: ";
        cin >> tNo;

        for (auto &t : trains) {
            if (t.trainNo == tNo && t.availableSeats > 0) {
                Ticket tk;
                tk.pnr = pnrCounter++;
                cout << "Enter Passenger Name: ";
                cin.ignore();
                getline(cin, tk.passengerName);
                cout << "Enter Age: ";
                cin >> tk.age;
                cout << "Enter Seat Class (General/Sleeper/AC/First-Class): ";
                cin >> seatClass;
                tk.trainNo = tNo;
                tk.seatNo = t.availableSeats--;
                tk.seatClass = seatClass;
                tk.price = t.getFinalPrice(seatClass);

                tickets.push_back(tk);
                cout << "Ticket Booked Successfully! PNR: " << tk.pnr << " | Fare: " << tk.price << endl;
                return;
            }
        }
        cout << "Train Not Found or No Seats Available!\n";
    }

    void cancelTicket() {
        int pnr;
        cout << "Enter PNR for Cancellation: ";
        cin >> pnr;

        for (auto it = tickets.begin(); it != tickets.end(); ++it) {
            if (it->pnr == pnr) {
                for (auto &t : trains) {
                    if (t.trainNo == it->trainNo)
                        t.availableSeats++;
                }
                tickets.erase(it);
                cout << "Ticket Cancelled Successfully!\n";
                return;
            }
        }
        cout << "PNR Not Found!\n";
    }

    void viewBookings() {
        cout << "\nBooked Tickets:\n";
        for (const auto &tk : tickets)
            tk.displayTicket();
    }

    void checkPNR() {
        int pnr;
        cout << "Enter PNR to check status: ";
        cin >> pnr;
        for (const auto &tk : tickets) {
            if (tk.pnr == pnr) {
                cout << "PNR Found! Ticket Details:\n";
                tk.displayTicket();
                return;
            }
        }
        cout << "PNR Not Found!\n";
    }
};

int main() {
    RailwaySystem rs;
    User user;
    int choice;

    cout << "\n1. Register\n2. Login\nChoose: ";
    cin >> choice;
    if (choice == 1)
        user.registerUser();
    else if (choice == 2 && !user.loginUser())
        return 0;
    // load saved trains data...
    rs.loadTrainsFromFile();

    do {
        cout << "\nRailway Reservation System\n";
        cout << "1. Add Train\n2. View Trains\n3. Book Ticket\n";
        cout << "4. Cancel Ticket\n5. View Bookings\n6. Check PNR\n7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: rs.addTrain(); break;
            case 2: rs.displayTrains(); break;
            case 3: rs.bookTicket(); break;
            case 4: rs.cancelTicket(); break;
            case 5: rs.viewBookings(); break;
            case 6: rs.checkPNR(); break;
            case 7: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 7);

    return 0;
}
