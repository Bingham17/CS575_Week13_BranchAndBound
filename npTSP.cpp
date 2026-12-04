#include <stdio.h>
#include <math.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

/*
Name: Christopher Bingham
Email: cbingha2@binghamton.edu
Assignment: Week 13 - NP Traveling Salesman Problem
*/

/*
////////////////////////////
RESULTS
////////////////////////////
Took some time to reflect on what we've learnt this semester and potential ways to get a potential solution
I thought about first using some type of Dynamic Programming approach for distance calculations to reduce the amount of calculations needed to be done
I also saw in the notes about finding potentially finding edge crossings and removing them to reduce the distance of the tour
I know the notes mentioned how a greedy approach is not guaranteed to find the optimal solution, but I thought it would be a good starting point to get a potential solution
Thus I used a combination of a greedy approach to find a potential solution and then used the 2-opt algorithm to remove edge crossings and improve the solution
Since Branch-and-Bound was too slow for larger inputs, I opted for this approach to get a potential solution in a reasonable amount of time
I also left the Branch-and-Bound function commented out for now, as it is not being used in the current implementation

tsp300.txt Results:

Best Order:
0 -> 106 -> 271 -> 56 -> 11 -> 99 -> 123 -> 253 -> 36 -> 61 -> 
31 -> 129 -> 6 -> 276 -> 118 -> 74 -> 219 -> 267 -> 240 -> 23 -> 
216 -> 98 -> 287 -> 40 -> 175 -> 155 -> 45 -> 145 -> 82 -> 230 -> 
5 -> 49 -> 185 -> 180 -> 139 -> 88 -> 42 -> 193 -> 77 -> 297 -> 
90 -> 167 -> 223 -> 149 -> 10 -> 242 -> 100 -> 124 -> 206 -> 280 -> 
136 -> 157 -> 28 -> 254 -> 172 -> 150 -> 25 -> 131 -> 293 -> 299 ->
133 -> 13 -> 76 -> 265 -> 43 -> 38 -> 212 -> 262 -> 222 -> 164 -> 
196 -> 204 -> 288 -> 220 -> 15 -> 66 -> 294 -> 292 -> 174 -> 154 -> 
173 -> 64 -> 116 -> 266 -> 95 -> 275 -> 210 -> 168 -> 35 -> 237 -> 
279 -> 62 -> 182 -> 188 -> 248 -> 110 -> 236 -> 244 -> 202 -> 54 -> 
241 -> 34 -> 239 -> 83 -> 233 -> 119 -> 281 -> 128 -> 264 -> 1 -> 
161 -> 63 -> 80 -> 255 -> 53 -> 58 -> 274 -> 52 -> 243 -> 24 -> 
85 -> 92 -> 177 -> 152 -> 135 -> 224 -> 91 -> 60 -> 208 -> 295 -> 
296 -> 289 -> 201 -> 78 -> 8 -> 158 -> 144 -> 86 -> 130 -> 141 -> 
215 -> 3 -> 46 -> 93 -> 50 -> 29 -> 12 -> 89 -> 205 -> 26 -> 
96 -> 249 -> 69 -> 127 -> 165 -> 247 -> 70 -> 19 -> 72 -> 213 -> 
273 -> 282 -> 22 -> 170 -> 39 -> 234 -> 147 -> 226 -> 178 -> 84 -> 
261 -> 278 -> 146 -> 142 -> 238 -> 229 -> 21 -> 184 -> 153 -> 217 ->
44 -> 16 -> 195 -> 114 -> 290 -> 176 -> 151 -> 256 -> 57 -> 55 -> 
163 -> 107 -> 268 -> 183 -> 207 -> 148 -> 48 -> 186 -> 112 -> 260 -> 
47 -> 134 -> 257 -> 27 -> 187 -> 120 -> 104 -> 218 -> 94 -> 41 -> 
235 -> 97 -> 258 -> 200 -> 105 -> 227 -> 156 -> 137 -> 277 -> 73 -> 
138 -> 225 -> 30 -> 252 -> 68 -> 298 -> 162 -> 211 -> 102 -> 259 ->
67 -> 117 -> 81 -> 160 -> 270 -> 284 -> 109 -> 250 -> 17 -> 125 -> 
159 -> 245 -> 263 -> 181 -> 251 -> 37 -> 51 -> 272 -> 32 -> 198 ->
286 -> 126 -> 269 -> 169 -> 203 -> 197 -> 191 -> 283 -> 111 -> 228 -> 
4 -> 20 -> 190 -> 7 -> 171 -> 115 -> 87 -> 9 -> 199 -> 121 -> 
194 -> 214 -> 122 -> 140 -> 33 -> 59 -> 65 -> 101 -> 108 -> 14 -> 
113 -> 166 -> 2 -> 192 -> 18 -> 79 -> 291 -> 75 -> 103 -> 285 -> 
179 -> 71 -> 143 -> 246 -> 209 -> 221 -> 232 -> 189 -> 231 -> 132 -> 0

Best Distance: 1449.94
*/



//////GLOBAL VARIABLES//////

// Global variable to store the best distance found so far
double BEST_DISTANCE = 100000;

// Global variable to store the distance matrix between cities
vector<vector<double>> distanceMatrix; 

// Global variable to store the order of cities in the best tour found so far
vector<int> cityOrder;

////////////////////////////////

// Struct to represent a city's location with x and y coordinates
struct location {
    /*
    Store the x,y coordinates for each city to visit
    Attributes:
        x <double>: x coordinate of the city
        y <double>: y coordinate of the city
    */
    double x;
    double y;
};

void buildDistanceMatrix(vector<location> &locations) {
    /*
    Build a distance matrix between all cities to avoid recalculating distances
    Parameters:
        locations <vector<location>>: A vector of city locations
    Returns:
        None
    */

    // Get the appropriate size for the distance matrix based on the number of cities
    int nCities = locations.size();
    distanceMatrix.resize(nCities, vector<double>(nCities, 0.0));
    // Calculate the Euclidean distance between each pair of cities and store it in the distance matrix
    // This avoids recalculating distances multiple times during the algorithm
    for (int city1 = 0; city1 < nCities; city1++) {
        for (int city2 = city1 + 1; city2 < nCities; city2++) {
            double distanceX = locations[city1].x - locations[city2].x; // X = x2 - x1
            double distanceY = locations[city1].y - locations[city2].y; // Y = y2 - y1
            // Euclidean Distance Formula: sqrt( (x2 - x1) ^ 2 + (y2 - y1) ^ 2 )
            double euclideanDistance = sqrt(distanceX * distanceX + distanceY * distanceY); // sqrt( X^2 + Y^2 )
            distanceMatrix[city1][city2] = euclideanDistance;
            distanceMatrix[city2][city1] = euclideanDistance;
        }
    }
}

double calculateTourDistance(vector<int> &cityTour) {
    /*
    Calculate the total distance of a given tour of cities
    Parameters:
        cityTour <vector<int>>: A vector representing the order of cities in the tour
    Returns:
        totalDistance <double>: The total distance of the tour
    */
    double totalDistance = 0.0;     // Store the total distance of the tour
    int nCities = cityTour.size();
    // Calculate the distance for each leg of the tour
    for (int city = 0; city < nCities - 1; city++) {
        // Find the distance bettween the current and next cities using the solved matrix
        totalDistance += distanceMatrix[cityTour[city]][cityTour[city + 1]];
    }
    // Return the tour back to the starting city to complete the cycle
    totalDistance += distanceMatrix[cityTour[nCities - 1]][cityTour[0]];
    return totalDistance;
}

vector<int> cityNeighbor(int nCities) {
    double MAX = 100000; // Initialize the maximum distance to a large number
    vector<int> tour; // Store the order of cities in the tour
    vector<bool> visited(nCities, false); // Track which cities have been visited
    tour.reserve(nCities); // Reserve space for the tour to avoid reallocations

    int current = 0; // Start from the first city
    tour.push_back(current);
    visited[current] = true;

    for (int step = 1; step < nCities; step++) {
        int nextCity = -1;
        double minDist = MAX; // Initialize the minimum distance to a large number
        for(int city = 0; city < nCities; city++) {
            // Find the nearest unvisited city
            if (!visited[city] && distanceMatrix[current][city] < minDist) {
                minDist = distanceMatrix[current][city];
                nextCity = city;
            }
        }
        tour.push_back(nextCity); // Add the nearest city to the tour
        visited[nextCity] = true; // Mark the nearest city as visited
        current = nextCity; // Move to the next city
    }
    return tour; // Return the complete tour of cities
} 

void uncross2Opt(vector<int> &tour) {
    /*
    Attempt to improve the tour by removing crossings using the 2-opt algorithm
    Parameters:
        tour <vector<int>>: A vector representing the order of cities in the tour
    Returns:
        None
    */
    int nCities = tour.size();
    bool routeImproved = true; // Flag to track if the route has been improved

    while (routeImproved) {
        routeImproved = false;
        for (int i = 1; i < nCities - 1; i++) {
            for (int j = i + 1; j < nCities; j++) {
                int cityA = tour[i - 1];
                int cityB = tour[i];
                int cityC = tour[j];
                int cityD = tour[(j + 1) % nCities];

                double currentDistance = distanceMatrix[cityA][cityB] + distanceMatrix[cityC][cityD];
                double newDistance = distanceMatrix[cityA][cityC] + distanceMatrix[cityB][cityD];

                // If the new distance is shorter, reverse the segment to remove the crossing
                if (newDistance + 1e-9 < currentDistance) {
                    reverse(tour.begin() + i, tour.begin() + j + 1);
                    routeImproved = true;
                }
            }
        }
    }
}

/*
Leaving this finished function commented out for now, as it is not being used in the current implementation.
Currently takes too long due to the NP nature of the problem, but can be used for smaller inputs to guarantee optimality.
Will revisit this function in the future to improve its performance and make it more efficient for larger inputs.
*/
// void tryCities(int citiesRemaining, vector<int> &cities, int orderNum, vector<int> &ordered, double distanceTraveled) {
//     /*
//     Recursive function to explore all possible tours of cities using Branch-and-Bound
//     Parameters:
//         citiesRemaining <int>: The number of cities left to visit
//         cities <vector<int>>: A vector of city indices that are yet to be visited
//         orderNum <int>: The current position in the ordered tour
//         ordered <vector<int>>: A vector representing the current order of cities in the tour
//         distanceTraveled <double>: The total distance traveled so far in the current tour
//     Returns:
//         None
//     */
//     if (citiesRemaining == 0) {
//         // Calculate the total distance including returning to the starting city
//         double totalDistance = distanceTraveled + distanceMatrix[ordered[orderNum - 1]][ordered[0]];
//         // Update the best distance and order if a shorter tour is found
//         if (totalDistance < BEST_DISTANCE) {
//             BEST_DISTANCE = totalDistance;
//             cityOrder = ordered;
//         }
//         return;
//     }

//     for (int i = 0; i < citiesRemaining; i++) {
//         int nextCity = cities[i];
//         double stepDistance = distanceMatrix[ordered[orderNum - 1]][nextCity];

//         // Prune branches that exceed the best known distance
//         if (distanceTraveled + stepDistance >= BEST_DISTANCE) {
//             continue;
//         }

//         ordered[orderNum] = nextCity;
//         swap(cities[i], cities[citiesRemaining - 1]); // Move the chosen city to the end

//         tryCities(citiesRemaining - 1, cities, orderNum + 1, ordered, distanceTraveled + stepDistance);

//         swap(cities[i], cities[citiesRemaining - 1]); // Restore the cities vector for the next iteration
//     }
// }

void readFile(ifstream &inputFile, vector<location> &locations, int &numCities) {
    /*
    Read city coordinates from a file and store them in a vector of locations
    Parameters:
        inputFile <ifstream>: The input file stream containing city coordinates
        locations <vector<location>>: A vector to store the city locations
    Returns:
        None
    */
    inputFile >> numCities; // Read the number of cities
    locations.resize(numCities); // Resize the locations vector to hold all cities 
    for (int i = 0; i < numCities; i++) {
        inputFile >> locations[i].x >> locations[i].y; // Read the x and y coordinates for each city
    }
    inputFile.close(); // Close the input file after reading

    return;
}

void printBestTour() {
    /*
    Print the best tour found and its total distance
    Parameters:
        None
    Returns:
        None
    */
    cout << "Best Tour Order: " << endl;
    for (int city = 0; city < cityOrder.size(); city++) {
        cout << cityOrder[city] << " -> "; // Print the order of cities in the best tour
    }
    cout << cityOrder[0] << endl; // Return to the starting city
    cout << endl;
    cout << "Best Distance: " << BEST_DISTANCE << endl;
}

int main(int argc, char *argv[]) {
    ifstream inputFile;
    vector<location> locations;
    int numCities;

    // Handle command line arguments for input file
    if (argc != 2) {
        string fileName;
        cout << "Enter File Name: ";
        cin >> fileName;
        inputFile.open(fileName);
    } else {
        inputFile.open(argv[1]);
    }

    if (!inputFile.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    readFile(inputFile, locations, numCities); // Read city data from the input file
    buildDistanceMatrix(locations); // Build the distance matrix for the cities

    cityOrder = cityNeighbor(numCities); // Get an initial tour using the nearest neighbor heuristic
    uncross2Opt(cityOrder); // Improve the tour by removing crossings using 2-opt
    BEST_DISTANCE = calculateTourDistance(cityOrder); // Calculate the distance of the improved tour

    // vector<int> cities(numCities - 1); // Vector to hold indices of cities to visit (excluding the starting city)
    // vector<int> ordered(numCities); // Vector to hold the current order of cities in the tour
    // ordered[0] = 0; // Start from the first city

    // for (int i = 1; i < numCities; i++) {
    //     cities[i - 1] = i; // Fill the cities vector with indices of remaining cities
    // }

    // tryCities(numCities - 1, cities, 1, ordered, 0.0); // Start the Branch-and-Bound algorithm

    printBestTour(); // Print the best tour found
    return 0;
}