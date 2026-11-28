#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

class Passenger {
    string name;
    int age, category;
public:
    void inputDetails() {
        cout << "Enter passenger name: ";
        getline(cin, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "\nPassenger category:\n";
        cout << "1. General  2. Student  3. Senior citizen  4. Person with disability\n";
        cout << "Enter category: ";
        cin >> category;
    }
    void displayDetails() const {
        cout << "Passenger: " << name << "\nAge: " << age << '\n';
    }
    int getAge() const { return age; }
    int getCategory() const { return category; }
};

class Route {
    string source, destination;
    double distance;
public:
    void inputRoute() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter source station: ";
        getline(cin, source);
        cout << "Enter destination station: ";
        getline(cin, destination);
        cout << "Enter distance in km: ";
        cin >> distance;
        while (distance <= 0) {
            cout << "Distance must be positive. Re-enter: ";
            cin >> distance;
        }
    }
    void displayRoute() const {
        cout << "Journey: " << source << " to " << destination << '\n';
        cout << "Distance: " << distance << " km\n";
    }
    double getDistance() const { return distance; }
};

class FareCalculator {
    double ratePerKm;
public:
    FareCalculator() { ratePerKm = 1.50; }
    double getClassMultiplier(int travelClass) const {
        if (travelClass == 1) return 1.0;
        else if (travelClass == 2) return 2.0;
        else if (travelClass == 3) return 3.0;
        else return 0.0;
    }
    double calculateBaseFare(double distance, int travelClass) const {
        return distance * ratePerKm * getClassMultiplier(travelClass);
    }
};

class Concession {
    double discountRate;
public:
    double getDiscountRate(int category, int age) {
        discountRate = 0.0;
        if (category == 2) discountRate = 0.50;
        else if (category == 3 && age >= 60) discountRate = 0.40;
        else if (category == 4) discountRate = 0.50;
        return discountRate;
    }
    double calculateDiscount(double baseFare, double rate) const {
        return baseFare * rate;
    }
};

class Ticket {
    double baseFare, discount, finalFare;
public:
    void generateTicket(double base, double disc) {
        baseFare = base;
        discount = disc;
        finalFare = baseFare - discount;
    }
    void displayTicket(const Passenger &p, const Route &r) const {
        cout << "\n========== RAILWAY TICKET ==========\n";
        p.displayDetails();
        r.displayRoute();
        cout << fixed << setprecision(2);
        cout << "Base fare: Rs. " << baseFare << '\n';
        cout << "Concession: Rs. " << discount << '\n';
        cout << "Final fare: Rs. " << finalFare << '\n';
        cout << "====================================\n";
    }
};

int main() {
    Passenger passenger;
    Route route;
    FareCalculator calculator;
    Concession concession;
    Ticket ticket;
    int travelClass;

    cout << "RAILWAY FARE CALCULATION SYSTEM\n";
    passenger.inputDetails();
    route.inputRoute();

    cout << "\nTravel class:\n";
    cout << "1. Sleeper  2. AC 3 Tier  3. AC 2 Tier\n";
    cout << "Enter choice: ";
    cin >> travelClass;
    while (travelClass < 1 || travelClass > 3) {
        cout << "Invalid choice. Enter 1, 2 or 3: ";
        cin >> travelClass;
    }

    double baseFare = calculator.calculateBaseFare(route.getDistance(), travelClass);
    double rate = concession.getDiscountRate(passenger.getCategory(), passenger.getAge());
    double discount = concession.calculateDiscount(baseFare, rate);

    ticket.generateTicket(baseFare, discount);
    ticket.displayTicket(passenger, route);
    return 0;
}
