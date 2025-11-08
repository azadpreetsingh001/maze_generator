#include <bits/stdc++.h>
using namespace std;

// Direction vectors for N, S, E, W
int dx[] = {0, 0, 1, -1};
int dy[] = {-1, 1, 0, 0};

struct Cell {
    int x, y;
    bool visited = false;
    bool walls[4] = {true, true, true, true}; // N, S, E, W
};

// Maze dimensions
int width, height;
vector<vector<Cell>> maze;

// Check if coordinates are inside the maze
bool isValid(int x, int y) {
    return (x >= 0 && y >= 0 && x < width && y < height);
}

// Utility to remove walls between two cells
void removeWall(Cell &a, Cell &b) {
    int dx = b.x - a.x;
    int dy = b.y - a.y;
    if (dx == 1) { a.walls[2] = false; b.walls[3] = false; }     // East
    else if (dx == -1) { a.walls[3] = false; b.walls[2] = false; } // West
    else if (dy == 1) { a.walls[1] = false; b.walls[0] = false; }  // South
    else if (dy == -1) { a.walls[0] = false; b.walls[1] = false; } // North
}

// -------------------------
// Maze Generation (DFS)
// -------------------------
void generateMaze(int cx, int cy) {
    maze[cy][cx].visited = true;

    // Random order of directions
    vector<int> dirs = {0, 1, 2, 3};
    random_shuffle(dirs.begin(), dirs.end());

    for (int dir : dirs) {
        int nx = cx + dx[dir];
        int ny = cy + dy[dir];
        if (isValid(nx, ny) && !maze[ny][nx].visited) {
            removeWall(maze[cy][cx], maze[ny][nx]);
            generateMaze(nx, ny);
        }
    }
}

// -------------------------
// Maze Solver using BFS or DFS
// -------------------------
vector<pair<int, int>> solveMaze(string method = "BFS") {
    vector<vector<bool>> visited(height, vector<bool>(width, false));
    map<pair<int,int>, pair<int,int>> parent;
    queue<pair<int,int>> q;
    stack<pair<int,int>> s;

    pair<int,int> start = {0, 0};
    pair<int,int> end = {width - 1, height - 1};
    visited[start.second][start.first] = true;

    if (method == "BFS") q.push(start);
    else s.push(start);

    bool found = false;

    while ((!q.empty() && method == "BFS") || (!s.empty() && method == "DFS")) {
        pair<int,int> current;
        if (method == "BFS") {
            current = q.front(); q.pop();
        } else {
            current = s.top(); s.pop();
        }

        int x = current.first, y = current.second;
        if (current == end) { found = true; break; }

        for (int i = 0; i < 4; i++) {
            if (!maze[y][x].walls[i]) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                if (isValid(nx, ny) && !visited[ny][nx]) {
                    visited[ny][nx] = true;
                    parent[{nx, ny}] = {x, y};
                    if (method == "BFS") q.push({nx, ny});
                    else s.push({nx, ny});
                }
            }
        }
    }

    // Reconstruct path
    vector<pair<int, int>> path;
    if (found) {
        pair<int,int> p = end;
        while (p != start) {
            path.push_back(p);
            p = parent[p];
        }
        path.push_back(start);
        reverse(path.begin(), path.end());
    }
    return path;
}

// -------------------------
// Display Maze in Console
// -------------------------
void displayMaze(const vector<pair<int, int>> &path = {}) {
    vector<vector<char>> display(2 * height + 1, vector<char>(2 * width + 1, '#'));

    // Create maze structure
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int cx = 2 * x + 1;
            int cy = 2 * y + 1;
            display[cy][cx] = ' ';

            if (!maze[y][x].walls[0]) display[cy - 1][cx] = ' ';
            if (!maze[y][x].walls[1]) display[cy + 1][cx] = ' ';
            if (!maze[y][x].walls[2]) display[cy][cx + 1] = ' ';
            if (!maze[y][x].walls[3]) display[cy][cx - 1] = ' ';
        }
    }

    // Mark the path if exists
    for (auto &p : path) {
        int cx = 2 * p.first + 1;
        int cy = 2 * p.second + 1;
        display[cy][cx] = '.';
    }

    // Print
    for (auto &row : display) {
        for (char c : row) cout << c;
        cout << endl;
    }
}

// -------------------------
// Main Function
// -------------------------
int main() {
    srand(time(0));
    cout << "Enter maze width: ";
    cin >> width;
    cout << "Enter maze height: ";
    cin >> height;

    maze.resize(height, vector<Cell>(width));
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            maze[y][x] = {x, y};

    generateMaze(0, 0);

    cout << "\nGenerated Maze:\n";
    displayMaze();

    cout << "\nChoose solving algorithm (BFS/DFS): ";
    string alg;
    cin >> alg;

    vector<pair<int,int>> path = solveMaze(alg);
    if (path.empty()) cout << "No path found!\n";
    else {
        cout << "\nSolved Maze (" << alg << "):\n";
        displayMaze(path);
    }

    return 0;
}
