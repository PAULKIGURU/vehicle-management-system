#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;

string companyName = "AutoTech Industries";

class Vehicle {
protected:
    string brand;
    string model;
public:
    static int count;
    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++;
    }

    virtual void displayInfo() {
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }

    void updateModel() {
        string newModel;
        cout << "Enter new model: ";
        cin >> newModel;
        model = newModel;
    }

    virtual string getInfoString() {
        return brand + " " + model;
    }
};

int Vehicle::count = 0;

class Car : public Vehicle {
    int seats;
public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0)
            throw invalid_argument("Seats cannot be negative!");
        seats = s;
    }

    void displayInfo() override {
        cout << "[Car] Brand: " << brand << ", Model: " << model << ", Seats: " << seats << endl;
    }

    string getInfoString() override {
        return "Car " + brand + " " + model + " " + to_string(seats);
    }
};

class Motorbike : public Vehicle {
    int engineCapacity;
public:
    Motorbike(string b, string m, int cc) : Vehicle(b, m) {
        if (cc < 0)
            throw invalid_argument("Engine capacity cannot be negative!");
        engineCapacity = cc;
    }

    void displayInfo() override {
        cout << "[Motorbike] Brand: " << brand << ", Model: " << model << ", Engine: " << engineCapacity << "cc" << endl;
    }

    string getInfoString() override {
        return "Motorbike " + brand + " " + model + " " + to_string(engineCapacity);
    }
};

int main() {
    try {
        Vehicle* vehicles[4];

        vehicles[0] = new Car("Toyota", "Corolla", 5);
        vehicles[1] = new Car("Honda", "Civic", 4);
        vehicles[2] = new Motorbike("Yamaha", "MT07", 689);
        vehicles[3] = new Motorbike("Suzuki", "GSX", 750);

        cout << "Company: " << companyName << endl;
        cout << "Total Vehicles: " << Vehicle::count << "\n\n";

        cout << "Displaying Vehicle Information:\n";
        for (int i = 0; i < 4; i++) {
            vehicles[i]->displayInfo();
        }

        ofstream outfile("vehicles.txt");
        for (int i = 0; i < 4; i++) {
            outfile << vehicles[i]->getInfoString() << endl;
        }
        outfile.close();

        cout << "\nData written to vehicles.txt\n";

        ifstream infile("vehicles.txt");
        string line;
        cout << "\nReading file contents:\n";
        while (getline(infile, line)) {
            cout << line << endl;
        }
        infile.close();

    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
