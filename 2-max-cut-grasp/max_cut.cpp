#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <utility>
#include <algorithm>

using namespace std;

struct Edge
{
    int u;
    int v;
    int weight;

    Edge(int u, int v, int w)
    {
        this->u = u;
        this->v = v;
        this->weight = w;
    }
};

class Graph
{
public:
    int n;
    int m;
    vector<vector<pair<int, int>>> adj;
    vector<Edge> edges;

    Graph()
    {
    }
    Graph(string filename)
    {
        ifstream infile(filename);
        if (!infile)
        {
        }

        infile >> n >> m;
        adj.resize(n + 1);
        for (int i = 0; i < m; i++)
        {
            int u, v, w;
            infile >> u >> v >> w;
            edges.push_back(Edge(u, v, w));
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }
        infile.close();
    }
};

class MaxCutSolver
{
private:
    Graph G;

    long long calculateTotalCutWeight(vector<int> &partition)
    {
        long long totalWeight = 0;
        for (Edge &e : G.edges)
        {
            if (partition[e.u] != -1 && partition[e.v] != -1)
            {
                if (partition[e.u] != partition[e.v])
                {
                    totalWeight = totalWeight + e.weight;
                }
            }
        }
        return totalWeight;
    }

    // targetGroup: 0 for X, 1 for Y.
    long long calculateSigma(int v, int targetGroup, vector<int> &partition)
    {
        long long sigma = 0;

        for (auto &neighborInfo : G.adj[v])
        {
            int neighbour = neighborInfo.first;
            long long weight = neighborInfo.second;

            if (partition[neighbour] == targetGroup)
            {
                sigma += weight;
            }
        }
        return sigma;
    }

public:
    MaxCutSolver(string filename)
    {
        G = Graph(filename);
        srand(time(0));
    }


    vector<int> generateRandomPartition()
    {
        vector<int> partition(G.n + 1, -1);
        for (int v = 1; v <= G.n; v++)
        {
            partition[v] = rand() % 2;
        }
        return partition;
    }

    long long randomizedHeuristic(int n_iterations)
    {
        long long totalCutWeight = 0;
        for (int i = 0; i < n_iterations; i++)
        {
            vector<int> partition = generateRandomPartition();
            totalCutWeight += calculateTotalCutWeight(partition);
        }
        return totalCutWeight / n_iterations;
    }

    long long greedyHeuristic()
    {
        vector<int> partition(G.n + 1, -1);

        Edge maxEdge = G.edges[0];

        for (Edge &e : G.edges)
        {
            if (e.weight > maxEdge.weight)
            {
                maxEdge = e;
            }
        }

        partition[maxEdge.u] = 0;
        partition[maxEdge.v] = 1;

        for (int z = 1; z <= G.n; ++z)
        {
            if (partition[z] != -1)
                continue;

            long long wX = calculateSigma(z, 1, partition);
            long long wY = calculateSigma(z, 0, partition);

            if (wX > wY)
            {
                partition[z] = 0;
            }
            else
            {
                partition[z] = 1;
            }
        }
        return calculateTotalCutWeight(partition);
    }

    vector<int> buildRCLValueBased(double alpha, vector<int> &partition)
    {
        long long w_min = -1;
        long long w_max = -1;
        bool firstVertexChecked = true;

        vector<long long> greedyValues(G.n + 1, 0);

        for (int v = 1; v <= G.n; ++v)
        {
            if (partition[v] == -1)
            {
                long long sigmaX = calculateSigma(v, 0, partition);
                long long sigmaY = calculateSigma(v, 1, partition);

                long long v_max = max(sigmaX, sigmaY);
                long long v_min = min(sigmaX, sigmaY);

                greedyValues[v] = v_max;

                if (firstVertexChecked)
                {
                    w_min = v_min;
                    w_max = v_max;
                    firstVertexChecked = false;
                }
                else
                {
                    w_min = min(w_min, v_min);
                    w_max = max(w_max, v_max);
                }
            }
        }

        double mu = w_min + alpha * (w_max - w_min);

        vector<int> rcl;
        for (int v = 1; v <= G.n; ++v)
        {
            if (partition[v] == -1)
            {
                if (greedyValues[v] >= mu)
                {
                    rcl.push_back(v);
                }
            }
        }

        return rcl;
    }

    vector<int> buildRCLCardinalityBased(int k, vector<int> &partition)
    {
        vector<pair<long long, int>> candidates;

        for (int v = 1; v <= G.n; ++v)
        {
            if (partition[v] == -1)
            {
                long long sigmaX = calculateSigma(v, 0, partition);
                long long sigmaY = calculateSigma(v, 1, partition);

                long long greedyValue = max(sigmaX, sigmaY);

                candidates.push_back(make_pair(greedyValue, v));
            }
        }

        sort(candidates.rbegin(), candidates.rend());

        vector<int> rcl;
        int limit = min(k, (int)candidates.size());

        for (int i = 0; i < limit; ++i)
        {
            rcl.push_back(candidates[i].second);
        }

        return rcl;
    }

    long long semiGreedyHeuristic(double alpha)
    {
        vector<int> partition(G.n + 1, -1);
        int unassignedCount = G.n;

        Edge maxEdge = G.edges[0];
        for (Edge &e : G.edges)
        {
            if (e.weight > maxEdge.weight)
                maxEdge = e;
        }
        partition[maxEdge.u] = 0;
        partition[maxEdge.v] = 1;
        unassignedCount -= 2;

        while (unassignedCount > 0)
        {
            vector<int> rcl = buildRCLValueBased(alpha, partition);

            int randomIdx = rand() % rcl.size();
            int chosenV = rcl[randomIdx];

            long long sigmaX = calculateSigma(chosenV, 0, partition);
            long long sigmaY = calculateSigma(chosenV, 1, partition);

            if (sigmaY > sigmaX)
            {
                partition[chosenV] = 0;
            }
            else
            {
                partition[chosenV] = 1;
            }
            unassignedCount--;
        }
        return calculateTotalCutWeight(partition);
    }



    long long localSearch(vector<int>& partition) {
        bool improvementFound = true;

        while (improvementFound) {
            improvementFound = false;
            
            int bestVertex = -1;
            long long maxDelta = 0; 


            for (int v = 1; v <= G.n; ++v) {
                long long sigmaX = calculateSigma(v, 0, partition);
                long long sigmaY = calculateSigma(v, 1, partition);
                
                long long delta = 0;

                if (partition[v] == 0) { 
                    delta = sigmaX - sigmaY;
                } else if (partition[v] == 1) { 
                    delta = sigmaY - sigmaX;
                }

                if (delta > maxDelta) {
                    maxDelta = delta;
                    bestVertex = v;
                }
            }

            if (bestVertex != -1 && maxDelta > 0) {
                partition[bestVertex] = 1 - partition[bestVertex];
                improvementFound = true; 
            }
        }
        return calculateTotalCutWeight(partition);
    }



    vector<int> generateSemiGreedyPartition(double alpha) {
        vector<int> partition(G.n + 1, -1);
        int unassignedCount = G.n;

        Edge maxEdge = G.edges[0];
        for (const Edge& e : G.edges) {
            if (e.weight > maxEdge.weight) maxEdge = e;
        }
        partition[maxEdge.u] = 0; 
        partition[maxEdge.v] = 1; 
        unassignedCount -= 2;


        while (unassignedCount > 0) {
            vector<int> rcl = buildRCLValueBased(alpha, partition);
            
            int randomIdx = rand() % rcl.size();
            int chosenV = rcl[randomIdx];

            long long sigmaX = calculateSigma(chosenV, 0, partition);
            long long sigmaY = calculateSigma(chosenV, 1, partition);

            if (sigmaY > sigmaX) {
                partition[chosenV] = 0; 
            } else {
                partition[chosenV] = 1; 
            }
            unassignedCount--;
        }

        return partition; 
    }



    long long runGRASP(int max_iterations, double alpha) {
        long long bestGlobalWeight = 0;
        for (int iter = 0; iter < max_iterations; ++iter) {
            vector<int> currentPartition = generateSemiGreedyPartition(alpha);
            long long localOptimumWeight = localSearch(currentPartition);
            
            if (localOptimumWeight > bestGlobalWeight) {
                bestGlobalWeight = localOptimumWeight;
            }
        }
        
        return bestGlobalWeight;
    }
};


int main() {
    string filename = "g1.rud"; 
    cout << "Loading graph from " << filename << "..." << endl;
    MaxCutSolver solver(filename); 
    
    int iterations = 50; 
    double alpha = 0.5; 
    
    cout << "\n--- MAX-CUT RESULTS ---" << endl;

    long long randomWeight = solver.randomizedHeuristic(iterations);
    cout << "Randomized Heuristic (Avg): " << randomWeight << endl;

    long long greedyWeight = solver.greedyHeuristic();
    cout << "Greedy Heuristic:           " << greedyWeight << endl;

    long long semiGreedyWeight = solver.semiGreedyHeuristic(alpha);
    cout << "Semi-Greedy (alpha=" << alpha << "):    " << semiGreedyWeight << endl;

    vector<int> initPartition = solver.generateRandomPartition();
    long long localSearchWeight = solver.localSearch(initPartition);
    cout << "Local Search (from Random): " << localSearchWeight << endl;

    long long graspWeight = solver.runGRASP(iterations, alpha);
    cout << "GRASP (Best of " << iterations << " runs):  " << graspWeight << endl;
    
    cout << "-----------------------" << endl;

    return 0;
}