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

int getNumRooms();
double getRoomArea();
double getRoomPaintPrice();

int calculateGallons(double totalSqFt);
double calculateLaborHours(double totalSqFt);
double calculatePaintCost(int totalGallons, double averagePaintPrice);
double calculateLaborCost(double laborHours);

void displayEstimate(double totalSqFt, int totalGallons, double laborHours, double paintCost, double laborCost, double totalCost);

int main()
{
    cout << "Paint Job Estimator" << endl;

    return 0;
}
