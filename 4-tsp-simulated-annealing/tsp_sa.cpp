#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace std::chrono;

struct TourResult {
    vector<int> tour;
    double cost;
};

struct SAResult {
    TourResult bestTour;
    double initialCost;
    int totalIterations = 0;
    int acceptedMoves = 0;
    int worseMovesAccepted = 0;
    double execTime = 0.0;
};

//core

double calculateTourCost(const vector<int> &tour, const vector<vector<double>> &costMatrix) {
    double cost = 0.0;
    for (int i = 0; i < tour.size() - 1; ++i) {
        cost += costMatrix[tour[i]][tour[i + 1]];
    }
    return cost + costMatrix[tour.back()][tour[0]];
}

bool acceptMove(double delta, double currentTemp) {
    if (delta <= 0) return true;
    double probability = exp(-delta / currentTemp);
    return ((double)rand() / RAND_MAX) < probability;
}

//algos

int findNearestUnvisited(int current, int N, const vector<bool> &visited, const vector<vector<double>> &costMatrix) {
    double minCost = numeric_limits<double>::max();
    int nextCity = -1;
    for (int j = 0; j < N; ++j) {
        if (!visited[j] && costMatrix[current][j] < minCost) {
            minCost = costMatrix[current][j];
            nextCity = j;
        }
    }
    return nextCity;
}

TourResult greedyTSP(int N, const vector<vector<double>> &costMatrix) {
    TourResult result;
    vector<bool> visited(N, false);
    
    int currentCity = 0;
    result.tour.push_back(currentCity);
    visited[currentCity] = true;

    for (int step = 1; step < N; ++step) {
        currentCity = findNearestUnvisited(currentCity, N, visited, costMatrix);
        result.tour.push_back(currentCity);
        visited[currentCity] = true;
    }
    
    result.cost = calculateTourCost(result.tour, costMatrix);
    return result;
}

TourResult generateRandomTour(int N, const vector<vector<double>> &costMatrix) {
    TourResult result;
    for (int i = 0; i < N; ++i) result.tour.push_back(i);
    
    for (int i = N - 1; i > 1; --i) {
        int j = (rand() % i) + 1;
        swap(result.tour[i], result.tour[j]);
    }
    
    result.cost = calculateTourCost(result.tour, costMatrix);
    return result;
}

vector<int> generateNeighbor(vector<int> tour) {
    if (tour.size() <= 3) return tour;
    int N = tour.size();
    
    int i = (rand() % (N - 1)) + 1;
    int j = (rand() % (N - 1)) + 1;
    while (i == j) j = (rand() % (N - 1)) + 1;
    
    if (i > j) swap(i, j);
    reverse(tour.begin() + i, tour.begin() + j + 1);
    
    return tour;
}

SAResult simulatedAnnealing(int N, const vector<vector<double>> &costMatrix, const TourResult &initSolution,
                            double T0, double alpha, double Tmin, int maxIter) {
    SAResult sa = {initSolution, initSolution.cost, 0, 0, 0, 0.0};
    vector<int> currentTour = initSolution.tour;
    double currentCost = initSolution.cost;
    double T = T0;
    
    auto start = high_resolution_clock::now();

    while (T > Tmin && sa.totalIterations < maxIter) {
        for (int i = 0; i < 100 && sa.totalIterations < maxIter; ++i) {
            vector<int> newTour = generateNeighbor(currentTour);
            double newCost = calculateTourCost(newTour, costMatrix);
            double delta = newCost - currentCost;

            if (acceptMove(delta, T)) {
                currentTour = newTour;
                currentCost = newCost;
                sa.acceptedMoves++;
                if (delta > 0) sa.worseMovesAccepted++;
                
                if (currentCost < sa.bestTour.cost) {
                    sa.bestTour = {currentTour, currentCost};
                }
            }
            sa.totalIterations++;
        }
        T *= alpha; 
    }

    sa.execTime = duration_cast<microseconds>(high_resolution_clock::now() - start).count() / 1e6;
    return sa;
}

//io

bool readInput(const string &filename, int &N, vector<vector<double>> &costMatrix) {
    ifstream file(filename);
    if (!file.is_open()) return false;
    file >> N;
    costMatrix.assign(N, vector<double>(N, 0.0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> costMatrix[i][j];
    return true;
}

void printTour(ofstream &outFile, const vector<int> &tour) {
    for (int city : tour) outFile << city << " -> ";
    outFile << "0\n"; 
}

void printResults(const string &outputFile, int N, const TourResult &greedy, double greedyTime, 
                    const TourResult &randomInit, const SAResult &sa, double T0, double alpha) {
    ofstream outFile(outputFile);
    
    outFile << "========================================\n"
            << "TRAVELLING SALESMAN PROBLEM\n"
            << "========================================\n\n"
            << "Number of Cities: " << N << "\n\n";
    
    outFile << "--------- GREEDY METHOD ---------\nTour:\n";
    printTour(outFile, greedy.tour);
    outFile << "\nTotal Cost: " << greedy.cost << "\nExecution Time: " << greedyTime << " seconds\n\n\n";
    
    outFile << "--------- SIMULATED ANNEALING ---------\nInitial Solution:\n";
    printTour(outFile, randomInit.tour);
    outFile << "\nInitial Cost: " << sa.initialCost << "\n\nBest Tour Found:\n";
    printTour(outFile, sa.bestTour.tour);
    outFile << "\nBest Cost: " << sa.bestTour.cost << "\n\n"
            << "Initial Temperature: " << T0 << "\nCooling Rate: " << alpha 
            << "\nTotal Iterations: " << sa.totalIterations << "\n\n"
            << "Accepted Moves: " << sa.acceptedMoves << "\nWorse Moves Accepted: " << sa.worseMovesAccepted 
            << "\n\nExecution Time: " << sa.execTime << " seconds\n\n\n";
    
    outFile << "--------- COMPARISON ---------\n"
            << "Greedy Cost: " << greedy.cost << "\nSimulated Annealing Cost: " << sa.bestTour.cost << "\n\n"
            << "Best Method for This Run:\n";
            
    if (greedy.cost < sa.bestTour.cost) outFile << "Greedy method produced a better cost.\n";
    else if (greedy.cost > sa.bestTour.cost) outFile << "Simulated Annealing produced a better cost.\n";
    else outFile << "Both methods produced the same cost.\n";
    
    outFile << "========================================\n";
}

int main() {
    srand(time(0));
    int N;
    vector<vector<double>> costMatrix;
    string inputFile = "input.txt", outputFile = "output.txt";

    if (!readInput(inputFile, N, costMatrix)) {
        cout << "Error: Could not open " << inputFile << endl;
        return 1;
    }
    auto startGreedy = high_resolution_clock::now();
    TourResult greedyResult = greedyTSP(N, costMatrix);
    double greedyTime = duration_cast<microseconds>(high_resolution_clock::now() - startGreedy).count() / 1e6;

    

    double T0 = 1000.0, alpha = 0.995, Tmin = 0.001;
    TourResult randomInit = generateRandomTour(N, costMatrix);
    SAResult saResult = simulatedAnnealing(N, costMatrix, randomInit, T0, alpha, Tmin, 100000);

    
    
    printResults(outputFile, N, greedyResult, greedyTime, randomInit, saResult, T0, alpha);
    cout << "Execution successful! Results written to " << outputFile << endl;

    return 0;
}