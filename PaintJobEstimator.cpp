// This program estimates the cost of a paint job based on square footage and paint price entered for each room. It calculates the total gallons of paint needed, and the overall cost of the paint job and labor.
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

// Global named constants
const double gallonsPerSqFt = 1.0 / 110.0;
const double laborHoursPerSqFt = 8.0 / 110.0;
const double laborRate = 25.0;

// Function prototypes
int getNumRooms(); // Function prototype for getting the number of rooms
double getRoomArea();
double getRoomPaintPrice();

// Function prototypes for calculations
int calculateGallons(double totalSqFt);
double calculateLaborHours(double totalSqFt);
double calculatePaintCost(int totalGallons, double averagePaintPrice);
double calculateLaborCost(double laborHours);

void displayEstimate(double totalSqFt, int totalGallons, double laborHours, double paintCost, double laborCost, double totalCost);

int main()
{
    cout << "Paint Job Estimator" << endl;

    // Test: Get the number of rooms to be painted 
    int numRooms = getNumRooms();

    cout << "Number of rooms: " << numRooms << endl;

    // Test: Get the wall area of a room
    double roomSqFt = getRoomArea();

    cout << "Wall area: " << roomSqFt << endl;

    // Test: Get the price of paint per gallon
    double roomPaintPrice = getRoomPaintPrice();

    cout << "Paint price: $" << fixed << setprecision(2) << roomPaintPrice << endl;

    return 0;
}

int getNumRooms()
{
    while (true)
    {
        int numRooms;

        cout << "Enter the number of rooms to be painted: ";
        cin >> numRooms;

        if (!cin)
        {
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Invalid input. Please enter a number.\n";
            continue; // Prompt the user again
        }
        
        if (numRooms < 1 || cin.peek() != '\n') // Check for numbers less than 1 and extra characters
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Please enter a whole number of at least 1.\n";
            continue; // Prompt the user again
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard any remaining input
        return numRooms; // Valid input, return the number of rooms
    }
    }

   double getRoomArea()
{
    while (true)
    {
        double roomSqFt;

        cout << "Enter the wall area in square feet: ";
        cin >> roomSqFt;

        if (!cin)
        {
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue; // Prompt the user again
        }

        // Check for negative numbers and extra characters
        if (roomSqFt < 0 || cin.peek() != '\n')
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid wall area of 0 or greater.\n";
            continue;
        }

        // Discard any remaining input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return roomSqFt;
    }
}

double getRoomPaintPrice()
{
    while (true)
    {
        double roomPaintPrice;

        cout << "Enter the price of paint per gallon: $";
        cin >> roomPaintPrice;

        if (!cin)
        {
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue; // Prompt the user again
        }

        if (roomPaintPrice < 10.0 || cin.peek() != '\n') // Check for prices less than $10 and extra characters
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid paint price of $10.00 or greater.\n";
            continue; // Prompt the user again
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard any remaining input
        return roomPaintPrice; // Valid input, return the paint price
    }
}
