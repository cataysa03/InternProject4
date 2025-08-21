#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>


using namespace std;

const int N = 4;

void clearScreen() {

    cout << string(80, '\n');
}

void printBoard(const vector<vector<int>>& b, int score, int highScore) {
    cout << string(80, '\n');

    int maxVal = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (b[i][j] > maxVal) maxVal = b[i][j];
    int W = 5;
    if (maxVal > 0) {
        int digits = (int)to_string(maxVal).size();
        if (digits > W) W = digits;
    }

    auto printBorder = [&](void) {
        cout << '+';
        for (int j = 0; j < N; ++j) {
            cout << string(W, '-') << '+';
        }
        cout << '\n';
    };

    cout << "==== 2048 (Mini) ====\n";
    cout << "W=Yukari  S=Asagi  A=Sol  D=Sag  Q=Cikis\n";
    cout << "Skor: " << score << "   En Iyi Skor: " << highScore << "\n\n";

    for (int i = 0; i < N; i++) {
        printBorder();
        for (int j = 0; j < N; j++) {
            cout << '|';
            if (b[i][j] == 0) {
                cout << string(W, ' ');
            } else {
                cout << setw(W) << b[i][j];
            }
        }
        cout << "|\n";
    }
    printBorder();
}

int loadHighScore(const string& path) {
    ifstream in(path);
    int hs = 0;
    if (in.is_open()) in >> hs;
    return hs;
}

void saveHighScore(const string& path, int hs) {
    ofstream out(path);
    if (out.is_open()) out << hs;
}

bool addRandomTile(vector<vector<int>>& b) {
    vector<pair<int,int>> empty;
    for (int i=0;i<N;i++)
        for (int j=0;j<N;j++)
            if (b[i][j]==0) empty.push_back({i,j});
    if (empty.empty()) return false;
    int k = rand() % empty.size();
    int r = empty[k].first, c = empty[k].second;
    b[r][c] = (rand()%10==0) ? 4 : 2;
    return true;
}

bool sameBoard(const vector<vector<int>>& a, const vector<vector<int>>& b) {
    for (int i=0;i<N;i++)
        for (int j=0;j<N;j++)
            if (a[i][j]!=b[i][j]) return false;
    return true;
}

int moveLeft(vector<vector<int>>& b) {
    int gained = 0;
    for (int i=0;i<N;i++) {
        vector<int> v;
        for (int j=0;j<N;j++) if (b[i][j]!=0) v.push_back(b[i][j]);

        vector<int> merged;
        for (size_t j=0;j<v.size(); j++) {
            if (j+1<v.size() && v[j]==v[j+1]) {
                merged.push_back(v[j]*2);
                gained += v[j]*2;
                j++;
            } else merged.push_back(v[j]);
        }
        while (merged.size()<N) merged.push_back(0);
        for (int j=0;j<N;j++) b[i][j]=merged[j];
    }
    return gained;
}

int moveRight(vector<vector<int>>& b) {
    int gained = 0;
    for (int i=0;i<N;i++) {
        for (int a=0,bj=N-1; a<bj; a++,bj--) std::swap(b[i][a], b[i][bj]);
    }
    gained = moveLeft(b);
    for (int i=0;i<N;i++) {
        for (int a=0,bj=N-1; a<bj; a++,bj--) std::swap(b[i][a], b[i][bj]);
    }
    return gained;
}

int moveUp(vector<vector<int>>& b) {
    int gained = 0;
    for (int j=0;j<N;j++) {
        vector<int> v;
        for (int i=0;i<N;i++) if (b[i][j]!=0) v.push_back(b[i][j]);

        vector<int> merged;
        for (size_t i=0;i<v.size(); i++) {
            if (i+1<v.size() && v[i]==v[i+1]) {
                merged.push_back(v[i]*2);
                gained += v[i]*2;
                i++;
            } else merged.push_back(v[i]);
        }
        while (merged.size()<N) merged.push_back(0);
        for (int i=0;i<N;i++) b[i][j]=merged[i];
    }
    return gained;
}

int moveDown(vector<vector<int>>& b) {
    int gained = 0;
    for (int j=0;j<N;j++) {
        for (int a=0,bx=N-1; a<bx; a++,bx--) std::swap(b[a][j], b[bx][j]);
    }
    gained = moveUp(b);
    for (int j=0;j<N;j++) {
        for (int a=0,bx=N-1; a<bx; a++,bx--) std::swap(b[a][j], b[bx][j]);
    }
    return gained;
}

bool canMove(const vector<vector<int>>& b) {
    for (int i=0;i<N;i++)
        for (int j=0;j<N;j++)
            if (b[i][j]==0) return true;
    for (int i=0;i<N;i++)
        for (int j=0;j<N-1;j++)
            if (b[i][j]==b[i][j+1]) return true;
    for (int j=0;j<N;j++)
        for (int i=0;i<N-1;i++)
            if (b[i][j]==b[i+1][j]) return true;
    return false;
}

int main() {
    srand((unsigned)time(0));

    vector<vector<int>> board(N, vector<int>(N, 0));
    int score = 0;
    const string HS_FILE = "highscore.txt";
    int highScore = loadHighScore(HS_FILE);

    addRandomTile(board);
    addRandomTile(board);

    printBoard(board, score, highScore);

    while (true) {
        char cmd;
        cout << "Hamle (W/A/S/D, Q): ";
        if (!(cin >> cmd)) break;

        if (cmd=='q' || cmd=='Q') {
            cout << "Cikis yapildi.\n";
            break;
        }

        vector<vector<int>> before = board;
        int gained = 0;

        if (cmd=='a' || cmd=='A') gained = moveLeft(board);
        else if (cmd=='d' || cmd=='D') gained = moveRight(board);
        else if (cmd=='w' || cmd=='W') gained = moveUp(board);
        else if (cmd=='s' || cmd=='S') gained = moveDown(board);
        else {
            cout << "Gecersiz tus.\n";
            continue;
        }

        if (!sameBoard(before, board)) {
            score += gained;
            addRandomTile(board);
            if (score > highScore) {
                highScore = score;
                saveHighScore(HS_FILE, highScore);
            }
        } else {
            cout << "Bu hamle bir degisiklik yapmadi.\n";
        }

        printBoard(board, score, highScore);

        if (!canMove(board)) {
            cout << "Oyun bitti! Son skor: " << score << "\n";
            if (score > highScore) {
                cout << "Tebrikler! Yeni en iyi skor: " << score << "\n";
                saveHighScore(HS_FILE, score);
            }
            break;
        }
    }

    return 0;
}
