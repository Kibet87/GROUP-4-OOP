#include <iostream>
#include <fstream>
using namespace std;

string companyName = "Kabarak Motors";

class Vehicle {
protected:
    string brand, model;

public:
    static int count;

    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++;
    }

    virtual void display() {
        cout << brand << " " << model;
    }
};
int Vehicle::count = 0;

class Car : public Vehicle {
    int seats;

public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0) {
            cout << "Invalid seats. Setting to 0" << endl;
            seats = 4;
        } else seats = s;
    }

    void display() override {
        cout << "[CAR] " << brand << " " << model
             << " | Seats: " << seats << endl;
    }
};

class Bike : public Vehicle {
    int cc;

public:
    Bike(string b, string m, int c) : Vehicle(b, m) {
        if (c < 0) {
            cout << "Invalid CC. Setting to 0" << endl;
            cc = 70;
        } else cc = c;
    }

    void display() override {
        cout << "[BIKE] " << brand << " " << model
             << " | CC: " << cc << endl;
    }
};

int main() {

    Car c1("Toyota", "Premio", 5);
    Car c2("Honda", "Fit", -3);  

    Bike b1("Yamaha", "R1", 998);
    Bike b2("Suzuki", "GSX", -200);

    Vehicle* list[4] = { &c1, &c2, &b1, &b2 };

    cout << "\nCompany: " << companyName << endl;
    cout << "Total Vehicles: " << Vehicle::count << "\n\n";

    for (int i = 0; i < 4; i++) {
        list[i]->display();
    }

    ofstream out("vehicles.txt");
    for (int i = 0; i < 4; i++) {
        out << "Saved: ";
        list[i]->display();
        out << endl;
    }
    out.close();

    cout << "\nReading from file:\n";
    ifstream in("vehicles.txt");
    string line;
    while (getline(in, line))
        cout << line << endl;

    return 0;
}
