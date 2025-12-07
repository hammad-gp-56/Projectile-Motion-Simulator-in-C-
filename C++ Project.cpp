#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <vector>
#include <limits>

using namespace std;

const double g = 9.


double degToRad(double deg);
double calcTimeOfFlight(double u, double theta);
double calcMaxHeight(double u, double theta);
double calcRange(double u, double theta);
void printSummary(string name, double u, double deg, double T, double H, double R);
bool validateInputs(double u, double deg);
void saveToFile(string filename, string name, double u, double deg, double T, double H, double R);
void singleProjectile();
void compareProjectiles();
void loadFromFile();

int main() {
    int choice;
    do {
        cout << "\n================================="<<endl; 
		cout<<"   Projectile Motion Simulator "<<endl;
		cout<<"=================================\n";
        cout << "Select an option:\n";
        cout << "1) Simulate single projectile\n";
        cout << "2) Compare multiple projectiles\n";
        cout << "3) Load projectiles from file\n";
        cout << "4) Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: singleProjectile(); break;
            case 2: compareProjectiles(); break;
            case 3: loadFromFile(); break;
            case 4: cout <<endl<< "Exiting program. Thank you!\n"; break;
            default: cout << "Invalid choice! Enter 1-4.\n"; break;
        }
    } while (choice != 4);

    return 0;
}



double degToRad(double deg) {
    return deg * M_PI / 180.0;
}

double calcTimeOfFlight(double u, double theta) {
    return (2.0 * u * sin(theta)) / g;
}

double calcMaxHeight(double u, double theta) {
    return (u * u * sin(theta) * sin(theta)) / (2.0 * g);
}

double calcRange(double u, double theta) {
    return (u * u * sin(2.0 * theta)) / g;
}

void printSummary(string name, double u, double deg, double T, double H, double R) {
    cout << fixed << setprecision(3);
    cout << "\n--------- Projectile Summary ---------\n";
    cout << "Projectile Name   : " << name << endl;
    cout << "Initial Velocity  : " << u << " m/s" << endl;
    cout << "Angle of Projection: " << deg << " degrees" << endl;
    cout << "Time of Flight    : " << T << " s\n";
    cout << "Maximum Height    : " << H << " m\n";
    cout << "Horizontal Range  : " << R << " m\n";
    cout << "--------------------------------------\n";
}

bool validateInputs(double u, double deg) {
    return (u > 0 && deg >= 0 && deg <= 180);
}

void saveToFile(string filename, string name, double u, double deg, double T, double H, double R) {
    ofstream fout(filename, ios::app);
    if (!fout) {
        cout << "Error opening file!\n";
        return;
    }
    fout << fixed << setprecision(3);
    fout << "Projectile Name   : " << name << "\n";
    fout << "Initial Velocity  : " << u << " m/s\n";
    fout << "Angle of Projection: " << deg << " degrees\n";
    fout << "Time of Flight    : " << T << " s\n";
    fout << "Maximum Height    : " << H << " m\n";
    fout << "Horizontal Range  : " << R << " m\n";
    fout << "--------------------------------------\n";
    fout.close();
}


void singleProjectile() {
    string name;
    double u, deg;

    cout << "\nEnter projectile name: ";
    cin >> name;
    cout << "Enter initial velocity (m/s): ";
    while (!(cin >> u)) {
        cout << "Invalid input. Enter numeric value: ";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter angle of projection (degrees): ";
    while (!(cin >> deg)) {
        cout << "Invalid input. Enter numeric value: ";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (!validateInputs(u, deg)) {
        cout << "Invalid inputs! Velocity must be >0 and angle between 0-180.\n";
        return;
    }

    double theta = degToRad(deg);
    double T = calcTimeOfFlight(u, theta);
    double H = calcMaxHeight(u, theta);
    double R = calcRange(u, theta);

    printSummary(name, u, deg, T, H, R);

    char saveChoice;
    cout << "Save results to file? (y/n): ";
    cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        string filename;
        cout << "Enter filename (e.g., results.txt): ";
        cin >> filename;
        saveToFile(filename, name, u, deg, T, H, R);
        cout << "Results saved to " << filename << endl;
    }
}


void compareProjectiles() {
    int n;
    cout << "\nEnter number of projectiles to compare: ";
    while (!(cin >> n) || n <= 1) {
        cout << "Enter an integer > 1: ";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<string> names(n);
    vector<double> velocities(n), angles(n), T(n), H(n), R(n);

    for (int i = 0; i < n; i++) {
        cout << "\nProjectile " << i+1 << " name: ";
        cin >> names[i];
        cout << "Initial velocity (m/s): ";
        while (!(cin >> velocities[i])) {
            cout << "Invalid input. Enter numeric value: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Angle of projection (degrees): ";
        while (!(cin >> angles[i])) {
            cout << "Invalid input. Enter numeric value: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (!validateInputs(velocities[i], angles[i])) {
            cout << "Invalid inputs for this projectile! Skipping...\n";
            velocities[i] = angles[i] = T[i] = H[i] = R[i] = 0;
            continue;
        }

        double theta = degToRad(angles[i]);
        T[i] = calcTimeOfFlight(velocities[i], theta);
        H[i] = calcMaxHeight(velocities[i], theta);
        R[i] = calcRange(velocities[i], theta);
    }

   
    cout << fixed << setprecision(3);
    cout << "\n---------------- Comparison Table ----------------\n";
    cout << setw(12) << "Name" << setw(12) << "Velocity" << setw(12) << "Angle" 
         << setw(12) << "T(s)" << setw(12) << "H(m)" << setw(12) << "R(m)\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << setw(12) << names[i] << setw(12) << velocities[i] << setw(12) << angles[i]
             << setw(12) << T[i] << setw(12) << H[i] << setw(12) << R[i] << "\n";
    }
    cout << "--------------------------------------------------\n";

    char saveChoice;
    cout << "Save comparison results to file? (y/n): ";
    cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        string filename;
        cout << "Enter filename (e.g., comparison.txt): ";
        cin >> filename;
        ofstream fout(filename, ios::app);
        if (!fout) { cout << "Error opening file!\n"; return; }
        fout << fixed << setprecision(3);
        fout << "---------------- Comparison Table ----------------\n";
        fout << setw(12) << "Name" << setw(12) << "Velocity" << setw(12) << "Angle" 
             << setw(12) << "T(s)" << setw(12) << "H(m)" << setw(12) << "R(m)\n";
        fout << "--------------------------------------------------\n";
        for (int i = 0; i < n; i++) {
            fout << setw(12) << names[i] << setw(12) << velocities[i] << setw(12) << angles[i]
                 << setw(12) << T[i] << setw(12) << H[i] << setw(12) << R[i] << "\n";
        }
        fout << "--------------------------------------------------\n";
        fout.close();
        cout << "Comparison saved to " << filename << endl;
    }
}

void loadFromFile() {
    string filename;
    cout << "\nEnter filename to load: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cout << "Error opening file!\n";
        return;
    }

    vector<string> names;
    vector<double> velocities, angles;
    string name;
    double u, deg;

    while (fin >> name >> u >> deg) {
        names.push_back(name);
        velocities.push_back(u);
        angles.push_back(deg);
    }
    fin.close();

    if (names.empty()) {
        cout << "No valid data found in file.\n";
        return;
    }

    
    cout << fixed << setprecision(3);
    cout << "\n----- Results from file -----\n";
    for (size_t i = 0; i < names.size(); i++) {
        double theta = degToRad(angles[i]);
        double T = calcTimeOfFlight(velocities[i], theta);
        double H = calcMaxHeight(velocities[i], theta);
        double R = calcRange(velocities[i], theta);
        printSummary(names[i], velocities[i], angles[i], T, H, R);
    }
}
