#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>

using namespace std;

const int BINS_PER_SIDE = 6;
const int P1_STORE = 6;
const int P2_STORE = 13;
const int TOTAL_BINS = 14;
const int INITIAL_STONES = 4;

const int W1 = 2; 
const int W2 = 1; 
const int W3 = 3; 
const int W4 = 2; 

struct GameState {
    vector<int> board;
    int playerTurn; 
    int p1ExtraMoves, p2ExtraMoves;
    int p1Captured, p2Captured;

    GameState() {
        board.assign(TOTAL_BINS, 0); 
        for (int i = 0; i < BINS_PER_SIDE; ++i) {
            board[i] = INITIAL_STONES;       
            board[i + 7] = INITIAL_STONES;   
        }
        playerTurn = 1; 
        p1ExtraMoves = 0; p2ExtraMoves = 0;
        p1Captured = 0; p2Captured = 0;
    }

    bool makeMove(int startBin) {
        if (playerTurn == 1 && (startBin < 0 || startBin > 5)) return false; 
        if (playerTurn == 2 && (startBin < 7 || startBin > 12)) return false; 
        if (board[startBin] == 0) return false; 

        int stones = board[startBin];
        board[startBin] = 0;
        int currentBin = startBin;

        while (stones > 0) {
            currentBin = (currentBin + 1) % TOTAL_BINS; 

            if (playerTurn == 1 && currentBin == P2_STORE) continue;
            if (playerTurn == 2 && currentBin == P1_STORE) continue;

            board[currentBin]++;
            stones--; 
        }

        // Capture 
        if (board[currentBin] == 1) {
            int oppositeBin = 12 - currentBin; 

            if (playerTurn == 1 && currentBin >= 0 && currentBin <= 5 && board[oppositeBin] > 0) {
                int capturedAmount = board[currentBin] + board[oppositeBin];
                board[P1_STORE] += capturedAmount; 
                board[currentBin] = 0;
                board[oppositeBin] = 0;
                p1Captured += capturedAmount;
            }
            else if (playerTurn == 2 && currentBin >= 7 && currentBin <= 12 && board[oppositeBin] > 0) {
                int capturedAmount = board[currentBin] + board[oppositeBin];
                board[P2_STORE] += capturedAmount; 
                board[currentBin] = 0;
                board[oppositeBin] = 0;
                p2Captured += capturedAmount;
            }
        }

        // Extra turn
        if (playerTurn == 1 && currentBin == P1_STORE) {
            p1ExtraMoves++;
            return true; 
        }
        if (playerTurn == 2 && currentBin == P2_STORE) {
            p2ExtraMoves++;
            return true; 
        }

        // Switch player
        playerTurn = (playerTurn == 1) ? 2 : 1;
        return true; 
    }

    bool isGameOver() {
        int p1Stones = 0, p2Stones = 0;
        for (int i = 0; i <= 5; ++i) p1Stones += board[i];
        for (int i = 7; i <= 12; ++i) p2Stones += board[i];

        if (p1Stones == 0 || p2Stones == 0) {
            for (int i = 0; i <= 5; ++i) {
                board[P1_STORE] += board[i];
                board[i] = 0; 
            }
            for (int i = 7; i <= 12; ++i) {
                board[P2_STORE] += board[i];
                board[i] = 0; 
            }
            return true; 
        }
        return false; 
    }
};

vector<int> getValidMoves(const GameState& state) {
    vector<int> moves;
    int startBin = (state.playerTurn == 1) ? 0 : 7;
    int endBin = (state.playerTurn == 1) ? 5 : 12;
    
    for (int i = startBin; i <= endBin; ++i) {
        if (state.board[i] > 0) moves.push_back(i);
    }
    return moves;
}


vector<int> getOrderedMoves(const GameState& state) {
    vector<int> moves = getValidMoves(state);
    int storeBin = (state.playerTurn == 1) ? P1_STORE : P2_STORE;

    sort(moves.begin(), moves.end(), [&](int a, int b) {
        bool aExtra = ((a + state.board[a]) % TOTAL_BINS == storeBin);
        bool bExtra = ((b + state.board[b]) % TOTAL_BINS == storeBin);
        if (aExtra != bExtra) return aExtra > bExtra;
        return state.board[a] > state.board[b];
    });
    
    return moves;
}

int evaluateBoard(const GameState& state, int aiPlayer, int heuristicType) {
    int myStore = (aiPlayer == 1) ? state.board[P1_STORE] : state.board[P2_STORE];
    int oppStore = (aiPlayer == 1) ? state.board[P2_STORE] : state.board[P1_STORE];
    
    int mySideStones = 0, oppSideStones = 0;
    if (aiPlayer == 1) {
        for (int i = 0; i <= 5; ++i) mySideStones += state.board[i];
        for (int i = 7; i <= 12; ++i) oppSideStones += state.board[i];
    } else {
        for (int i = 7; i <= 12; ++i) mySideStones += state.board[i];
        for (int i = 0; i <= 5; ++i) oppSideStones += state.board[i];
    }

    int myExtraMoves = (aiPlayer == 1) ? state.p1ExtraMoves : state.p2ExtraMoves;
    int myCaptures = (aiPlayer == 1) ? state.p1Captured : state.p2Captured;

    int h1 = myStore - oppStore;
    int h2 = (W1 * h1) + (W2 * (mySideStones - oppSideStones));
    int h3 = h2 + (W3 * myExtraMoves);
    int h4 = h3 + (W4 * myCaptures);

    switch (heuristicType) {
        case 1: return h1;
        case 2: return h2;
        case 3: return h3;
        case 4: return h4;
        default: return h1;
    }
}


int minimax(GameState state, int depth, int alpha, int beta, int aiPlayer, int heuristicType) {
    if (depth == 0 || state.isGameOver()) {
        return evaluateBoard(state, aiPlayer, heuristicType);
    }

    vector<int> moves = getOrderedMoves(state);
    if (moves.empty()) {
        return evaluateBoard(state, aiPlayer, heuristicType);
    }

    if (state.playerTurn == aiPlayer) {
        int maxEval = -100000; 
        for (int move : moves) {
            GameState nextState = state; 
            nextState.makeMove(move); 
            
            int eval = minimax(nextState, depth - 1, alpha, beta, aiPlayer, heuristicType);
            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);
            if (beta <= alpha) break; 
        }
        return maxEval;
    } else {
        int minEval = 100000; 
        for (int move : moves) {
            GameState nextState = state; 
            nextState.makeMove(move);    
            
            int eval = minimax(nextState, depth - 1, alpha, beta, aiPlayer, heuristicType);
            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

int getBestMove(GameState state, int depth, int aiPlayer, int heuristicType) {
    state.p1ExtraMoves = 0; state.p2ExtraMoves = 0;
    state.p1Captured = 0;   state.p2Captured = 0;

    vector<int> moves = getOrderedMoves(state);
    if (moves.empty()) return -1;
    
    int bestMove = moves[0];
    int bestValue = -100000;

    for (int move : moves) {
        GameState nextState = state;
        nextState.makeMove(move);
        
        int moveValue = minimax(nextState, depth - 1, -100000, 100000, aiPlayer, heuristicType);
        
        if (moveValue > bestValue) {
            bestValue = moveValue;
            bestMove = move;
        }
    }
    return bestMove;
}


void runHeuristicTournament(int gamesPerPair, int depth) {
    cout << "\n";
    cout << "EXPERIMENT 1: HEURISTIC TOURNAMENT\n";
    cout << "\n";
    vector<int> wins(5, 0), losses(5, 0), tiesTotal(5, 0), gamesPlayed(5, 0);

    for (int h1 = 1; h1 <= 4; ++h1) {
        for (int h2 = h1 + 1; h2 <= 4; ++h2) {
            int h1W = 0, h2W = 0, ties = 0;
            for (int g = 1; g <= gamesPerPair; ++g) {
                GameState game;
                int p1H = (g % 2 == 1) ? h1 : h2;
                int p2H = (g % 2 == 1) ? h2 : h1;

                while (!game.isGameOver()) {
                    int curH = (game.playerTurn == 1) ? p1H : p2H;
                    int move = getBestMove(game, depth, game.playerTurn, curH);
                    if (move == -1 || !game.makeMove(move)) break;
                }

                int p1Score = game.board[P1_STORE];
                int p2Score = game.board[P2_STORE];

                if (p1Score > p2Score) {
                    (p1H == h1) ? h1W++ : h2W++;
                } else if (p2Score > p1Score) {
                    (p2H == h1) ? h1W++ : h2W++;
                } else {
                    ties++;
                }
            }

            wins[h1] += h1W; losses[h1] += h2W; tiesTotal[h1] += ties; gamesPlayed[h1] += gamesPerPair;
            wins[h2] += h2W; losses[h2] += h1W; tiesTotal[h2] += ties; gamesPlayed[h2] += gamesPerPair;

            cout << "H" << h1 << " vs H" << h2 << " -> H" << h1 << ": " << h1W 
                 << " Wins | H" << h2 << ": " << h2W << " Wins | Ties: " << ties << "\n";
        }
    }

    cout << "\n";
    cout << "FINAL HEURISTIC WIN RATES:\n";
    cout << "\n";
    cout << "Heuristic\tWins\tLosses\tTies\tWin Rate (%)\n";

    for (int i = 1; i <= 4; ++i) {
        double rate = (gamesPlayed[i] > 0) ? (wins[i] * 100.0 / gamesPlayed[i]) : 0.0;
        cout << "H" << i << "\t\t" 
             << wins[i] << "\t" 
             << losses[i] << "\t" 
             << tiesTotal[i] << "\t" 
             << fixed << setprecision(2) << rate << "%\n";
    }
    cout << "\n";
}


void runDepthTournament(int heuristicType, vector<int> depths, int gamesPerPair) {
    cout << "\n";
    cout << "  EXPERIMENT 2: SEARCH DEPTH TOURNAMENT \n";
    cout << "Using Heuristic: H" << heuristicType << "\n";
    cout << "\n";

    for (int i = 0; i < depths.size(); ++i) {
        for (int j = i + 1; j < depths.size(); ++j) {
            int d1 = depths[i];
            int d2 = depths[j];
            int d1Wins = 0, d2Wins = 0, ties = 0;

            for (int g = 1; g <= gamesPerPair; ++g) {
                GameState game;
                int p1Depth = (g % 2 == 1) ? d1 : d2;
                int p2Depth = (g % 2 == 1) ? d2 : d1;

                while (!game.isGameOver()) {
                    int curDepth = (game.playerTurn == 1) ? p1Depth : p2Depth;
                    int move = getBestMove(game, curDepth, game.playerTurn, heuristicType);
                    if (move == -1 || !game.makeMove(move)) break;
                }

                int p1Score = game.board[P1_STORE];
                int p2Score = game.board[P2_STORE];

                if (p1Score > p2Score) {
                    (p1Depth == d1) ? d1Wins++ : d2Wins++;
                } else if (p2Score > p1Score) {
                    (p2Depth == d1) ? d1Wins++ : d2Wins++;
                } else {
                    ties++;
                }
            }

            cout << "Depth " << d1 << " vs Depth " << d2 << " -> "
                 << "D" << d1 << " Wins: " << d1Wins << " | "
                 << "D" << d2 << " Wins: " << d2Wins << " | "
                 << "Ties: " << ties << "\n";
        }
    }
    cout << "\n";
}

void runSingleGame(int h1_type, int d1, int h2_type, int d2) {
    GameState game;
    int moveCount = 1;

    cout << "\n";
    cout << "              SINGLE GAME           \n";
    cout << "  Player 1: Heuristic H" << h1_type << " (Depth " << d1 << ")\n";
    cout << "  Player 2: Heuristic H" << h2_type << " (Depth " << d2 << ")\n";
    cout << "\n";

    while (!game.isGameOver()) {
        int curTurn = game.playerTurn;
        int curH = (curTurn == 1) ? h1_type : h2_type;
        int curDepth = (curTurn == 1) ? d1 : d2;

        int move = getBestMove(game, curDepth, curTurn, curH);
        if (move == -1) break;

        cout << "Move " << moveCount++ << " | Player " << curTurn 
             << " (H" << curH << ", D" << curDepth << ") plays Bin " << move << "\n";

        if (!game.makeMove(move)) break;
    }

    int p1Score = game.board[P1_STORE];
    int p2Score = game.board[P2_STORE];

    cout << "\n";
    cout << "GAME OVER - FINAL SCORES\n";
    cout << "\n";
    cout << "Player 1 Score: " << p1Score << "\n";
    cout << "Player 2 Score: " << p2Score << "\n";

    if (p1Score > p2Score) {
        cout << "VERDICT: Player 1 (H" << h1_type << " at Depth " << d1 << ") Wins!\n";
    } else if (p2Score > p1Score) {
        cout << "VERDICT: Player 2 (H" << h2_type << " at Depth " << d2 << ") Wins!\n";
    } else {
        cout << "VERDICT: Draw Game!\n";
    }
    cout << "\n";
}

int main() {
    int choice;
    cout << "1. Run Experiments\n";
    cout << "2. Run Single Game\n";
    cin >> choice;

    if (choice == 1) {
        runHeuristicTournament(20, 5);                   
        runDepthTournament(4, {2, 4, 6}, 20);   
    }
     else if (choice == 2) {
        int h1, d1, h2, d2;
        cout << "\n--- Player 1 Setup ---\n";
        cout << "Enter Heuristic (1-4): "; cin >> h1;
        cout << "Enter Search Depth: "; cin >> d1;

        cout << "\n--- Player 2 Setup ---\n";
        cout << "Enter Heuristic (1-4): "; cin >> h2;
        cout << "Enter Search Depth: "; cin >> d2;

        runSingleGame(h1, d1, h2, d2);
    }
    return 0;
}