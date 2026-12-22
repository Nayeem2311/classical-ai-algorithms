#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<cmath>
#include<algorithm>
#include<set>
#include<queue>
using namespace std;

class Node{
    public:
    vector<vector<int>> grid;
    double f;
    int g;
    int h;
    Node *parent;

    Node(vector<vector<int>> b,int g_value,int h_value,Node *p,double w=1.0){
        grid=b;
        g=g_value;
        h=h_value;
        f=g+(w*h);
        parent=p;
    }

    bool operator>(const Node & other)const{
        return this->f>other.f;
    }
};


int ManhattanDistance(const vector<vector<int>>& grid, const vector<vector<int>>& FinalGrid, int n);
vector<vector<vector<int>>> getNeighbors(const vector<vector<int>>& currentGrid, int n);


struct CompareNode {
    bool operator()(Node* const& p1, Node* const& p2) {
        return p1->f > p2->f; 
    }
};

void printPath(Node* winningNode, ofstream& outFile, int n) {
    
    outFile << "Minimum number of moves = " << winningNode->g << endl << endl;
    
    
    vector<vector<vector<int>>> history;
    
    
    Node* current = winningNode;
    while (current != nullptr) {
        history.push_back(current->grid); 
        current = current->parent;        
    }
    
    
    for (int i = history.size() - 1; i >= 0; i--) {
        
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                outFile << history[i][r][c] << " "; 
            }
            outFile << endl;
        }
        outFile << endl; 
    }
}






bool isSolvable(int n,vector<vector<int>> grid){
    vector<int> flatGrid;
    int rowNoFromBottom=-1;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j]==0){
                rowNoFromBottom=n-i;
            }
            else{
                flatGrid.push_back(grid[i][j]);
            }
        }
    }
    int inversions=0;
    int ElementsNo=flatGrid.size();

    for(int i=0;i<ElementsNo;i++){
        for(int j=i+1;j<ElementsNo;j++){
            if(flatGrid[i]>flatGrid[j]){
                inversions++;
            }
        }
    }

    bool isSolvable=false;

    if(n%2!=0){
        if(inversions%2==0){
           isSolvable=true;
        }
    }
    else{
        if(rowNoFromBottom%2==0 && inversions%2!=0){
            isSolvable=true;
        }else if(rowNoFromBottom%2!=0&& inversions%2==0){
            isSolvable=true;
        }
    }
    if(isSolvable){
        return true;
    }
    else{
        return false;
    }

}



vector<vector<int>> GetGoalState(int n){
    vector<vector<int>> FinalGrid(n,vector<int>(n));
    int count=1;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            FinalGrid[i][j]=count;
            count++;
        }
    }
    FinalGrid[n-1][n-1]=0;

    return FinalGrid;
}

int HammingDistance(const vector<vector<int>>& grid,const vector<vector<int>>& FinalGrid,int n){
    int count=0;
    
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j]!=FinalGrid[i][j] && grid[i][j]!=0){
                count++;
            }
        }
    }
    return count;
}

int ManhattanDistance(const vector<vector<int>>& grid, const vector<vector<int>>& FinalGrid, int n) {
    int totalDistance = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val = grid[i][j];
            
            if (val != 0) {
                int rowDist = -1;
                int colDist = -1;
                
                for (int r = 0; r < n; r++) {
                    for (int c = 0; c < n; c++) {
                        if (FinalGrid[r][c] == val) {
                            rowDist = r;
                            colDist = c;
                        }
                    }
                }
                
                totalDistance += abs(i - rowDist) + abs(j - colDist);
            }
        }
    }
    return totalDistance;
}



float EuclideanDistance(const vector<vector<int>>& grid,const vector<vector<int>>&FinalGrid,int n ){
    float totalDistance=0.0;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int val=grid[i][j];
         if(val!=0){
            int rowDist = -1;
            int colDist = -1;
                
                for (int r = 0; r < n; r++) {
                    for (int c = 0; c < n; c++) {
                        if (FinalGrid[r][c] == val) {
                            rowDist = r;
                            colDist = c;
                        }
                    }
                }
            float distance = sqrt((i-rowDist) *(i-rowDist)) + ((j-colDist) * (j-colDist));    
            totalDistance=totalDistance+distance;
         }
        }
    }
    return totalDistance;
}


void findTarget(int val, const vector<vector<int>>& FinalGrid, int n, int& targetRow, int& targetCol) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (FinalGrid[r][c] == val) {
                targetRow = r;
                targetCol = c;
                return; 
            }
        }
    }
}

int LinearConflict(const vector<vector<int>>& grid, const vector<vector<int>>& FinalGrid, int n) {
    int conflicts = 0;

    
    for (int r = 0; r < n; r++) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                
                int tileLeft = grid[r][i];
                int tileRight = grid[r][j];

                if (tileLeft == 0 || tileRight == 0) continue;

                int targetRowLeft, targetColLeft;
                int targetRowRight, targetColRight;

                findTarget(tileLeft, FinalGrid, n, targetRowLeft, targetColLeft);
                findTarget(tileRight, FinalGrid, n, targetRowRight, targetColRight);

                
                if (targetRowLeft == r && targetRowRight == r) {
                    if (targetColLeft > targetColRight) {
                        conflicts++;
                    }
                }
            }
        }
    }

    
    for (int c = 0; c < n; c++) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                
                int tileTop = grid[i][c];
                int tileBottom = grid[j][c];

                if (tileTop == 0 || tileBottom == 0) continue;

                int targetRowTop, targetColTop;
                int targetRowBottom, targetColBottom;

                
                findTarget(tileTop, FinalGrid, n, targetRowTop, targetColTop);
                findTarget(tileBottom, FinalGrid, n, targetRowBottom, targetColBottom);

                if (targetColTop == c && targetColBottom == c) {
                    if (targetRowTop > targetRowBottom) {
                        conflicts++;
                    }
                }
            }
        }
    }

    int manhattan = ManhattanDistance(grid, FinalGrid, n); 
    return manhattan + (2 * conflicts);
}

int custom(const vector<vector<int>>& grid, const vector<vector<int>>& FinalGrid, int n){
    int totalCost=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int val=grid[i][j];
            if(val!=0){
            int rowDist=-1;
            int colDist=-1;
            for(int r=0;r<n;r++){
                for(int c=0;c<n;c++){
                    if(FinalGrid[r][c]==val){
                         rowDist=r;
                         colDist=c;
                    }
                }
            }
            int dx=abs(i-rowDist);
            int dy=abs(j-colDist);
            totalCost =totalCost+ max(dx, dy);
        }
        }
    }
    return totalCost;
}


void AStar(vector<vector<int>> startGrid, const vector<vector<int>>& FinalGrid, int n, ofstream& outFile) {
    priority_queue<Node*, vector<Node*>, CompareNode> openList;
    set<vector<vector<int>>> closedList;

    int startH = ManhattanDistance(startGrid, FinalGrid, n);
    Node* startNode = new Node(startGrid, 0, startH, nullptr);
    openList.push(startNode);

    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();

        
        if (current->grid == FinalGrid) {
            printPath(current, outFile, n); 
            return; 
        }

        closedList.insert(current->grid);
        vector<vector<vector<int>>> neighbors = getNeighbors(current->grid, n);

        for (int i = 0; i < neighbors.size(); i++) {
            vector<vector<int>> nextGrid = neighbors[i];

            if (closedList.count(nextGrid)) continue; 

            int nextG = current->g + 1; 
            int nextH = ManhattanDistance(nextGrid, FinalGrid, n); 
            
            Node* neighborNode = new Node(nextGrid, nextG, nextH, current);
            openList.push(neighborNode);
        }
    }
    outFile << "No solution found." << endl;
}





vector<vector<vector<int>>> getNeighbors(const vector<vector<int>>& currentGrid, int n) {

    vector<vector<vector<int>>> neighbors;
    
    
    int zeroRow = -1;
    int zeroCol = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (currentGrid[i][j] == 0) {
                zeroRow = i;
                zeroCol = j;
                break;
            }
        }
        if (zeroRow != -1) break; 
    }
    

    int dRow[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};
    
    
    for (int i = 0; i < 4; i++) {
        int newRow = zeroRow + dRow[i];
        int newCol = zeroCol + dCol[i];
        
        
        if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < n) {
            
    
            vector<vector<int>> newGrid = currentGrid;
            
            swap(newGrid[zeroRow][zeroCol], newGrid[newRow][newCol]);
            
            neighbors.push_back(newGrid);
        }
    }
    
    return neighbors;
}









int main(){
ifstream inFile("input.txt");
ofstream outFile("output.txt");

int n;
inFile>>n;
vector<vector<int>> grid(n,vector<int>(n));

for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
        inFile>>grid[i][j];
    }
}
if(isSolvable(n,grid)){
  

    vector<vector<int>> FinalGrid=GetGoalState(n);
    AStar(grid,FinalGrid,n,outFile);

}
else{
    outFile<<"Unsolvable puzzle"<<endl;
}
return 0;
}