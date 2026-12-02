#include <iostream>
#include <string>
#include <limits>
using namespace std;

class Vehicle
{
private:
    int VehicleId;
    string brand;
    string model;
    string registrationNumber;
    double price;
    bool availability;

public:

    // Default Constructor
    Vehicle()
    {
        VehicleId = 0;
        brand = "";
        model = "";
        registrationNumber = "";
        price = 0.0;
        availability = false;
    }

    // Parameterized Constructor
    Vehicle(int id, string b, string m, string reg, double p, bool avail)
    {
        VehicleId = id;
        brand = b;
        model = m;
        registrationNumber = reg;
        price = p;
        availability = avail;
    }

    // Getter Functions
    int getVehicleId() const
    {
        return VehicleId;
    }

    string getRegistrationNumber() const
    {
        return registrationNumber;
    }

    bool isAvailable() const
    {
        return availability;
    }

    // Update Vehicle Details
    void updateDetails(string b, string m, string regNo, double p, bool avail)
    {
        brand = b;
        model = m;
        registrationNumber = regNo;
        price = p;
        availability = avail;
    }

    // Display Vehicle Details
    void displayVehicle() const
    {
        cout << "\nVehicle ID: " << VehicleId << endl;
        cout << "Vehicle Brand: " << brand << endl;
        cout << "Vehicle Model: " << model << endl;
        cout << "Vehicle Registration Number: " << registrationNumber << endl;
        cout << "Vehicle Price: " << price << endl;
        cout << "Availability: " << (availability ? "Available" : "Sold") << endl;
    }
};


class Inventory
{
private:
    Vehicle vehicles[100];
    int vehicleCount;

    // Find Vehicle By ID
    int findIndexById(int id)
    {
        for (int i = 0; i < vehicleCount; i++)
        {
            if (vehicles[i].getVehicleId() == id)
            {
                return i;
            }
        }
        return -1;
    }

    // Find Vehicle By Registration Number
    int findIndexByRegNo(string regNo)
    {
        for (int i = 0; i < vehicleCount; i++)
        {
            if (vehicles[i].getRegistrationNumber() == regNo)
            {
                return i;
            }
        }
        return -1;
    }

public:

    // Inventory Constructor
    Inventory()
    {
        vehicleCount = 0;
    }

    // Add Vehicle
    void addVehicle()
    {
        if (vehicleCount >= 100)
        {
            cout << "\nInventory is full! Maximum capacity reached.\n";
            return;
        }

        int id;
        string brand, model, regNo;
        double price;
        int availInput;

        cout << "\nEnter Vehicle ID: ";
        cin >> id;

        if (findIndexById(id) != -1)
        {
            cout << "Error: Vehicle ID already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Brand: ";
        getline(cin, brand);

        cout << "Enter Model: ";
        getline(cin, model);

        cout << "Enter Registration Number: ";
        getline(cin, regNo);

        if (findIndexByRegNo(regNo) != -1)
        {
            cout << "Error: Registration Number already exists.\n";
            return;
        }

        cout << "Enter Price: ";
        cin >> price;

        if (price < 0)
        {
            cout << "Invalid price!\n";
            return;
        }

        cout << "Is the vehicle available for sale? (1 for Yes, 0 for No): ";
        cin >> availInput;

        if (availInput != 0 && availInput != 1)
        {
            cout << "Invalid availability input!\n";
            return;
        }

        Vehicle newVehicle(id, brand, model, regNo, price, (availInput == 1));

        vehicles[vehicleCount] = newVehicle;
        vehicleCount++;

        cout << "\nVehicle added successfully!\n";
    }

    // View All Vehicles
    void viewAllVehicles()
    {
        if (vehicleCount == 0)
        {
            cout << "\nInventory is empty. No vehicle records to display.\n";
            return;
        }

        cout << "\n========== ALL VEHICLE RECORDS ==========\n";

        for (int i = 0; i < vehicleCount; i++)
        {
            vehicles[i].displayVehicle();
        }
    }

    // Search Vehicle
    void searchVehicle()
    {
        if (vehicleCount == 0)
        {
            cout << "\nInventory is empty.\n";
            return;
        }

        int searchChoice;

        cout << "\nSearch By:\n";
        cout << "1. Vehicle ID\n";
        cout << "2. Registration Number\n";
        cout << "Enter choice: ";
        cin >> searchChoice;

        int index = -1;

        if (searchChoice == 1)
        {
            int id;

            cout << "Enter Vehicle ID: ";
            cin >> id;

            index = findIndexById(id);
        }
        else if (searchChoice == 2)
        {
            string regNo;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Registration Number: ";
            getline(cin, regNo);

            index = findIndexByRegNo(regNo);
        }
        else
        {
            cout << "Invalid search option.\n";
            return;
        }

        if (index != -1)
        {
            cout << "\n========== VEHICLE FOUND ==========\n";
            vehicles[index].displayVehicle();
        }
        else
        {
            cout << "\nVehicle not found.\n";
        }
    }

    // Edit Vehicle
    void editVehicle()
    {
        if (vehicleCount == 0)
        {
            cout << "\nInventory is empty.\n";
            return;
        }

        int id;

        cout << "\nEnter Vehicle ID to edit: ";
        cin >> id;

        int index = findIndexById(id);

        if (index == -1)
        {
            cout << "Vehicle with ID " << id << " not found.\n";
            return;
        }

        string brand, model, regNo;
        double price;
        int availInput;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Brand: ";
        getline(cin, brand);

        cout << "Enter New Model: ";
        getline(cin, model);

        cout << "Enter New Registration Number: ";
        getline(cin, regNo);

        int regIndex = findIndexByRegNo(regNo);

        if (regIndex != -1 && regIndex != index)
        {
            cout << "Error: Registration Number already assigned to another vehicle.\n";
            return;
        }

        cout << "Enter New Price: ";
        cin >> price;

        if (price < 0)
        {
            cout << "Invalid price!\n";
            return;
        }

        cout << "Is the vehicle available for sale? (1 for Yes, 0 for No): ";
        cin >> availInput;

        if (availInput != 0 && availInput != 1)
        {
            cout << "Invalid availability input!\n";
            return;
        }

        vehicles[index].updateDetails(
            brand, model, regNo, price, (availInput == 1)
        );

        cout << "\nVehicle details updated successfully!\n";
    }

    // Delete Vehicle
    void deleteVehicle()
    {
        if (vehicleCount == 0)
        {
            cout << "\nInventory is empty.\n";
            return;
        }

        int id;

        cout << "\nEnter Vehicle ID to delete: ";
        cin >> id;

        int index = findIndexById(id);

        if (index == -1)
        {
            cout << "Vehicle with ID " << id << " not found.\n";
            return;
        }

        for (int i = index; i < vehicleCount - 1; i++)
        {
            vehicles[i] = vehicles[i + 1];
        }

        vehicleCount--;

        cout << "\nVehicle deleted successfully!\n";
    }

    // Display Available Vehicles
    void displayAvailableVehicles()
    {
        if (vehicleCount == 0)
        {
            cout << "\nInventory is empty.\n";
            return;
        }

        bool found = false;

        cout << "\n========== AVAILABLE VEHICLES ==========\n";

        for (int i = 0; i < vehicleCount; i++)
        {
            if (vehicles[i].isAvailable())
            {
                vehicles[i].displayVehicle();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No vehicles are currently available for sale.\n";
        }
    }
};


// Main Function
int main()
{
    Inventory inventory;
    int choice;

    do
    {
        cout << "\n===== VEHICLE INVENTORY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Vehicle\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Edit Vehicle\n";
        cout << "5. Delete Vehicle\n";
        cout << "6. Display Available Vehicles\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                inventory.addVehicle();
                break;

            case 2:
                inventory.viewAllVehicles();
                break;

            case 3:
                inventory.searchVehicle();
                break;

            case 4:
                inventory.editVehicle();
                break;

            case 5:
                inventory.deleteVehicle();
                break;

            case 6:
                inventory.displayAvailableVehicles();
                break;

            case 0:
                cout << "Exiting program. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}