// This program estimates the total paint and labor costs of a paint job based on the wall area and paint price entered for each room.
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
// Function: getNumRooms
// Purpose: Collects and validates the number of rooms.
// Parameters: None
// Returns: int - the number of rooms.
// Preconditions: None
// Postconditions: Returns a whole number of at least 1.
int getNumRooms(); 

// Function: getRoomArea
// Purpose: Collects and validates the wall area of a room.
// Parameters: None
// Returns: double - the wall area in square feet.
// Preconditions: None
// Postconditions: Returns a wall area of 0 or greater.
double getRoomArea();

// Function: getRoomPaintPrice
// Purpose: Collects and validates the price of paint per gallon.
// Parameters: None
// Returns: double - the price of paint per gallon.
// Preconditions: None
// Postconditions: Returns a paint price of $10.00 or greater.
double getRoomPaintPrice();

// Function prototypes for calculations
// Function: calculateGallons
// Purpose: Calculates the total gallons of paint needed.
// Parameters: double totalSqFt - by value
// Returns: int - the total gallons of paint needed.
// Preconditions: totalSqFt >= 0 and the result fits in an int.
// Postconditions: Returns the total gallons rounded up to a whole number.
int calculateGallons(double totalSqFt);

// Function: calculateLaborHours
// Purpose: Calculates the total labor hours needed.
// Parameters: double totalSqFt - by value
// Returns: double - the total labor hours.
// Preconditions: totalSqFt >= 0.
// Postconditions: Returns the labor hours based on the combined wall area.
double calculateLaborHours(double totalSqFt);

// Function: calculatePaintCost
// Purpose: Calculates the total paint cost.
// Parameters: int totalGallons, double averagePaintPrice - both by value
// Returns: double - the total paint cost.
// Preconditions: totalGallons >= 0, averagePaintPrice >= 0.
// Postconditions: Returns the total gallons multiplied by the average paint price.
double calculatePaintCost(int totalGallons, double averagePaintPrice);

// Function: calculateLaborCost
// Purpose: Calculates the total cost of labor.
// Parameters: double laborHours - by value
// Returns: double - the total labor cost.
// Preconditions: laborHours >= 0.
// Postconditions: Returns the labor hours multiplied by the hourly labor rate.
double calculateLaborCost(double laborHours);

// Function: displayEstimate
// Purpose: Displays the final paint job estimate.
// Parameters: double totalSqFt, int totalGallons, double laborHours, double paintCost, double laborCost, double totalCost - all by value
// Returns: void
// Preconditions: All calculations have been completed.
// Postconditions: Displays the wall area, gallons, labor hours, paint cost, labor charges, and total estimated cost.
void displayEstimate(double totalSqFt, int totalGallons, double laborHours, double paintCost, double laborCost, double totalCost);

// Function: main
// Purpose: Manages the user input, calculations, and display of the paint job estimate.
// Parameters: None
// Returns: int - 0 upon successful completion.
// Preconditions: None
// Postconditions: The final paint job estimate has been displayed.
int main()
{
    cout << "Paint Job Estimator" << endl;

    int numRooms = getNumRooms();

    double totalSqFt = 0.0;
    double weightedPriceSum = 0.0;

    for (int room = 1; room <= numRooms; room++)
    {
        cout << "\nRoom " << room << endl;

        double roomSqFt = getRoomArea();
        double roomPaintPrice = getRoomPaintPrice();

        totalSqFt += roomSqFt;
        weightedPriceSum += roomSqFt * roomPaintPrice;
    }

    double averagePaintPrice = 0.0;

    if (totalSqFt > 0)
    {
        averagePaintPrice = weightedPriceSum / totalSqFt;
    }

    // Calculate the gallons needed and total labor hours
    int totalGallons = calculateGallons(totalSqFt);
    double laborHours = calculateLaborHours(totalSqFt);

    // Calculate the paint and labor costs
    double paintCost = calculatePaintCost(totalGallons, averagePaintPrice);
    double laborCost = calculateLaborCost(laborHours);
    double totalCost = paintCost + laborCost;

    // Display the final paint job estimate
    displayEstimate(totalSqFt, totalGallons, laborHours, paintCost, laborCost, totalCost);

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

int calculateGallons(double totalSqFt)
{
    return static_cast<int>(ceil(totalSqFt * gallonsPerSqFt));
}

double calculateLaborHours(double totalSqFt)
{
    return totalSqFt * laborHoursPerSqFt;
}

double calculatePaintCost(int totalGallons, double averagePaintPrice)
{
    return totalGallons * averagePaintPrice;
}

double calculateLaborCost(double laborHours)
{
    return laborHours * laborRate;
}

void displayEstimate(double totalSqFt, int totalGallons, double laborHours, double paintCost, double laborCost, double totalCost)
{
    cout << "\nPaint Job Estimate" << endl;
    cout << "------------------" << endl;

    cout << fixed << setprecision(2);

    cout << "Total wall area: " << totalSqFt << " sq ft" << endl;
    cout << "Gallons of paint needed: " << totalGallons << endl;
    cout << "Labor hours: " << laborHours << endl;
    cout << "Paint cost: $" << paintCost << endl;
    cout << "Labor charges: $" << laborCost << endl;
    cout << "------------------" << endl;
    cout << "Total estimated cost: $" << totalCost << endl;
}