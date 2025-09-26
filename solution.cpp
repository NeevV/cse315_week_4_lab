#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <numeric>
#include <random>

using namespace std;

void write_board_csv(const vector<vector<int>>& board, bool first) {
    ios_base::openmode mode = ios::app;
    if (first) mode = ios::trunc;
    ofstream fout("game_output.csv", mode);
    if (!fout) return;
    for (int r=0;r<4;r++){
        for (int c=0;c<4;c++){
            fout<<board[r][c];
            if (!(r==3 && c==3)) fout<<",";
        }
    }
    fout<<"\n";
}

void print_board(const vector<vector<int>>& board, bool first) {
    // TODO: implement print_board here
    for (const auto &row : board) {
        for (auto val : row) {
            if (val == 0) cout << ".\t";
            else cout << val << "\t";
        }
        cout << "\n";
    }
    cout << endl;
    write_board_csv(board, first);
}

// TODO: use algorithms to spawn properly
void spawn_tile(vector<vector<int>>& board) {
    vector<pair<int, int>> empty_positions;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == 0) {
    // TODO: Feed this into chat GPT and have it correct the function for you
    // with proper prompting
                empty_positions.push_back({r, c});
            }
        }
    
    }
    
    if (empty_positions.empty()) return;
        static std::mt19937 gen(time(nullptr));
    std::uniform_int_distribution<> pos_dist(0, empty_positions.size() - 1);
    std::uniform_int_distribution<> val_dist(1, 10);
    
    // Select random position
    int idx = pos_dist(gen);
    pair<int, int> pos = empty_positions[idx];
    
    // 90% chance for 2, 10% chance for 4
    int value = (val_dist(gen) <= 9) ? 2 : 4;
    board[pos.first][pos.second] = value;
}

bool move_left(vector<vector<int>>& board){
// TODO: use reverse iterators
    bool moved = false;
    for (int r = 0; r < 4; r++) {
        vector<int> original_row = board[r];
        // smoosh nonzero left (copy_if skips 0s)
        vector<int> compressed;
        copy_if(original_row.begin(), original_row.end(), back_inserter(compressed), 
                [](int val) { return val != 0; });
        compressed.resize(4, 0);
        
        // merge same numbers side by side
        for (int i = 0; i < 3; i++) {
            if (compressed[i] != 0 && compressed[i] == compressed[i + 1]) {
                compressed[i] *= 2; // combine into bigger tile
                compressed[i + 1] = 0; // remove the other one
            }
        }
        
        // smoosh again after merge left blanks
        vector<int> final_row;
        copy_if(compressed.begin(), compressed.end(), back_inserter(final_row), 
                [](int val) { return val != 0; });
        final_row.resize(4, 0);
        
        // check if it actually changed anything
        board[r] = final_row;
        if (board[r] != original_row) {
            moved = true;
        }
    }
    return moved;
}

bool move_right(vector<vector<int>>& board){
    // TODO: use column traversal
    bool moved = false;
    for (int r = 0; r < 4; r++) {
        vector<int> original_row = board[r];
        // flip it around to cheat with left logic
        vector<int> reversed_row = board[r];
        reverse(reversed_row.begin(), reversed_row.end());
        
        vector<int> compressed;
        copy_if(reversed_row.begin(), reversed_row.end(), back_inserter(compressed), 
                [](int val) { return val != 0; });
        compressed.resize(4, 0);
        
        for (int i = 0; i < 3; i++) {
            if (compressed[i] != 0 && compressed[i] == compressed[i + 1]) {
                compressed[i] *= 2;
                compressed[i + 1] = 0;
            }
        }
        
        vector<int> final_row;
        copy_if(compressed.begin(), compressed.end(), back_inserter(final_row), 
                [](int val) { return val != 0; });
        final_row.resize(4, 0);
        
        reverse(final_row.begin(), final_row.end()); // flip back
        
        board[r] = final_row;
        if (board[r] != original_row) {
            moved = true;
        }
    }
    return moved;
}

// move all tiles upward, exact same pattern
bool move_up(vector<vector<int>>& board){
    // TODO: use column traversal with reverse
    bool moved = false;
    for (int c = 0; c < 4; c++) {
        vector<int> original_col;
        for (int r = 0; r < 4; r++) {
            original_col.push_back(board[r][c]);
        }
        
        vector<int> compressed;
        copy_if(original_col.begin(), original_col.end(), back_inserter(compressed), 
                [](int val) { return val != 0; });
        compressed.resize(4, 0);
        
        for (int i = 0; i < 3; i++) {
            if (compressed[i] != 0 && compressed[i] == compressed[i + 1]) {
                compressed[i] *= 2;
                compressed[i + 1] = 0;
            }
        }
        
        vector<int> final_col;
        copy_if(compressed.begin(), compressed.end(), back_inserter(final_col), 
                [](int val) { return val != 0; });
        final_col.resize(4, 0);
        
        for (int r = 0; r < 4; r++) {
            board[r][c] = final_col[r];
        }
        
        if (final_col != original_col) {
            moved = true;
        }
    }
    return moved;
}

// move all tiles upward, exact same pattern
bool move_down(vector<vector<int>>& board){
    bool moved = false;
    for (int c = 0; c < 4; c++) {
        vector<int> original_col;
        for (int r = 0; r < 4; r++) {
            original_col.push_back(board[r][c]);
        }
        
        vector<int> reversed_col = original_col;
        reverse(reversed_col.begin(), reversed_col.end());
        
        vector<int> compressed;
        copy_if(reversed_col.begin(), reversed_col.end(), back_inserter(compressed), 
                [](int val) { return val != 0; });
        compressed.resize(4, 0);
        
        for (int i = 0; i < 3; i++) {
            if (compressed[i] != 0 && compressed[i] == compressed[i + 1]) {
                compressed[i] *= 2;
                compressed[i + 1] = 0;
            }
        }
        
        vector<int> final_col;
        copy_if(compressed.begin(), compressed.end(), back_inserter(final_col), 
                [](int val) { return val != 0; });
        final_col.resize(4, 0);
        
        reverse(final_col.begin(), final_col.end());
        
        for (int r = 0; r < 4; r++) {
            board[r][c] = final_col[r]; // put col back in
        }
        
        if (final_col != original_col) {
            moved = true;
        }
    }
    return moved;
}


// TODO: compute score by summing board values
int compute_score(const vector<vector<int>>& board) {
    int total = 0;
    for (const auto& row : board) {
        total = accumulate(row.begin(), row.end(), total);
    }
    return total;
}

int main(){
    srand(time(nullptr));
    vector<vector<int>> board(4, vector<int>(4,0));
    spawn_tile(board);
    spawn_tile(board);

    stack<vector<vector<int>>> history;
    bool first=true;

    while(true){
        print_board(board, first);
        first=false;
        cout << "Score: " << compute_score(board) << "\n";
        cout<<"Move (w=up, a=left, s=down, d=right), u=undo, q=quit: ";
        char cmd;
        if (!(cin>>cmd)) break;
        if (cmd=='q') break;

        if (cmd=='u') {
            // TODO: Implement undo handling here using the history stack
            if (!history.empty()) {
                board = history.top();
                history.pop();
            }
            print_board(board,false);
            continue;
        }

        vector<vector<int>> prev = board;
        bool moved=false;
        if (cmd=='a') moved=move_left(board);
        else if (cmd=='d') moved=move_right(board);
        else if (cmd=='w') moved=move_up(board);
        else if (cmd=='s') moved=move_down(board);

        if (moved) {
            // TODO: push prev to history stack for undo
            history.push(prev);
            spawn_tile(board);
        }
    }
    return 0;
}