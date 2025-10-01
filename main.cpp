#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;


struct Pipe {
    string name;
    double length;
    int diameter;
    bool underRepair;
};


struct CompressorStation {
    string name;
    int totalWorkshops;
    int workingWorkshops;
    int stationClass;
};


void inputPipeData(Pipe& pipe) {
    cout << "Enter pipe name: ";
    cin.ignore();
    getline(cin, pipe.name);

    cout << "Enter pipe length (km): ";
    while (!(cin >> pipe.length) || pipe.length <= 0) {
        cout << "Invalid input! Enter positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter pipe diameter (mm): ";
    while (!(cin >> pipe.diameter) || pipe.diameter <= 0) {
        cout << "Invalid input! Enter positive integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Is pipe under repair? (1 - yes, 0 - no): ";
    while (!(cin >> pipe.underRepair) || (pipe.underRepair != 0 && pipe.underRepair != 1)) {
        cout << "Invalid input! Enter 1 or 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


void displayPipeData(const Pipe& pipe) {
    cout << "Pipe: " << pipe.name << endl;
    cout << "Length: " << pipe.length << " km" << endl;
    cout << "Diameter: " << pipe.diameter << " mm" << endl;
    cout << "Under repair: " << (pipe.underRepair ? "Yes" : "No") << endl;
    cout << "------------------------" << endl;
}


void changeRepairStatus(Pipe& pipe) {
    cout << "Current repair status: " << (pipe.underRepair ? "Under repair" : "Not under repair") << endl;
    cout << "Change repair status? (1 - yes, 0 - no): ";
    int choice;
    while (!(cin >> choice) || (choice != 0 && choice != 1)) {
        cout << "Invalid input! Enter 1 or 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (choice == 1) {
        pipe.underRepair = !pipe.underRepair;
        cout << "Repair status changed!" << endl;
    }
}


void inputStationData(CompressorStation& station) {
    cout << "Enter station name: ";
    cin.ignore();
    getline(cin, station.name);

    cout << "Enter total number of workshops: ";
    while (!(cin >> station.totalWorkshops) || station.totalWorkshops <= 0) {
        cout << "Invalid input! Enter positive integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter number of working workshops: ";
    while (!(cin >> station.workingWorkshops) || station.workingWorkshops < 0 ||
        station.workingWorkshops > station.totalWorkshops) {
        cout << "Invalid input! Enter number between 0 and " << station.totalWorkshops << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter station class: ";
    while (!(cin >> station.stationClass) || station.stationClass <= 0) {
        cout << "Invalid input! Enter positive integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


void displayStationData(const CompressorStation& station) {
    cout << "Station: " << station.name << endl;
    cout << "Total workshops: " << station.totalWorkshops << endl;
    cout << "Working workshops: " << station.workingWorkshops << endl;
    cout << "Station class: " << station.stationClass << endl;
    cout << "------------------------" << endl;
}


void manageWorkshop(CompressorStation& station) {
    cout << "Current working workshops: " << station.workingWorkshops << " out of " << station.totalWorkshops << endl;
    cout << "1. Start workshop" << endl;
    cout << "2. Stop workshop" << endl;
    cout << "0. Cancel" << endl;
    cout << "Enter your choice: ";

    int choice;
    while (!(cin >> choice) || choice < 0 || choice > 2) {
        cout << "Invalid input! Enter 0, 1 or 2: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    switch (choice) {
    case 1:
        if (station.workingWorkshops < station.totalWorkshops) {
            station.workingWorkshops++;
            cout << "Workshop started successfully!" << endl;
        }
        else {
            cout << "All workshops are already working!" << endl;
        }
        break;
    case 2:
        if (station.workingWorkshops > 0) {
            station.workingWorkshops--;
            cout << "Workshop stopped successfully!" << endl;
        }
        else {
            cout << "No workshops are working!" << endl;
        }
        break;
    case 0:
        cout << "Operation cancelled." << endl;
        break;
    }
}


void saveToFile(const Pipe& pipe, const CompressorStation& station, const string& filename) {
    ofstream file(filename);

    if (file.is_open()) {

        file << "PIPE" << endl;
        file << pipe.name << endl;
        file << pipe.length << endl;
        file << pipe.diameter << endl;
        file << pipe.underRepair << endl;


        file << "STATION" << endl;
        file << station.name << endl;
        file << station.totalWorkshops << endl;
        file << station.workingWorkshops << endl;
        file << station.stationClass << endl;

        file.close();
        cout << "Data saved to " << filename << " successfully!" << endl;
    }
    else {
        cout << "Error opening file for writing!" << endl;
    }
}


void loadFromFile(Pipe& pipe, CompressorStation& station, const string& filename) {
    ifstream file(filename);
    string line;

    if (file.is_open()) {

        getline(file, line);
        if (line == "PIPE") {
            getline(file, pipe.name);
            file >> pipe.length;
            file >> pipe.diameter;
            file >> pipe.underRepair;
            file.ignore();
        }


        getline(file, line);
        if (line == "STATION") {
            getline(file, station.name);
            file >> station.totalWorkshops;
            file >> station.workingWorkshops;
            file >> station.stationClass;
        }

        file.close();
        cout << "Data loaded from " << filename << " successfully!" << endl;
    }
    else {
        cout << "Error opening file for reading!" << endl;
    }
}


int main() {
    Pipe pipe;
    CompressorStation station;
    int choice;


    do {

        cout << "\n=== Pipeline Management System ===" << endl;
        cout << "1. Add pipe" << endl;
        cout << "2. Add compressor station" << endl;
        cout << "3. View all objects" << endl;
        cout << "4. Edit pipe" << endl;
        cout << "5. Edit compressor station" << endl;
        cout << "6. Save to file" << endl;
        cout << "7. Load from file" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";


        while (!(cin >> choice)) {
            cout << "Invalid input! Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }


        switch (choice) {
        case 1:
            cout << "\n=== Adding new pipe ===" << endl;
            inputPipeData(pipe);
            break;

        case 2:
            cout << "\n=== Adding new compressor station ===" << endl;
            inputStationData(station);
            break;

        case 3:
            cout << "\n=== All objects ===" << endl;
            if (!pipe.name.empty()) {
                displayPipeData(pipe);
            }
            else {
                cout << "No pipe data available." << endl;
            }

            if (!station.name.empty()) {
                displayStationData(station);
            }
            else {
                cout << "No station data available." << endl;
            }
            break;

        case 4:
            if (!pipe.name.empty()) {
                cout << "\n=== Editing pipe ===" << endl;
                changeRepairStatus(pipe);
            }
            else {
                cout << "No pipe data available. Please add pipe first." << endl;
            }
            break;

        case 5:
            if (!station.name.empty()) {
                cout << "\n=== Editing compressor station ===" << endl;
                manageWorkshop(station);
            }
            else {
                cout << "No station data available. Please add station first." << endl;
            }
            break;

        case 6:
            if (!pipe.name.empty() || !station.name.empty()) {
                cout << "\n=== Saving to file ===" << endl;
                saveToFile(pipe, station, "data.txt");
            }
            else {
                cout << "No data to save!" << endl;
            }
            break;

        case 7:
            cout << "\n=== Loading from file ===" << endl;
            loadFromFile(pipe, station, "data.txt");
            break;

        case 0:
            cout << "Exiting program. Goodbye!" << endl;
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }

    } while (choice != 0);

    return 0;
}