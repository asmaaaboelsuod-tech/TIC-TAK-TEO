#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Board {
    char cells[9];
public:
    Board() { reset(); }

    void reset() {
        for (int i = 0; i < 9; i++) cells[i] = ' ';
    }

    bool place(int i, char s) {
        if (i < 0 || i > 8 || cells[i] != ' ') return false;
        cells[i] = s;
        return true;
    }

    char winner() {
        int w[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (int i = 0; i < 8; i++) {
            char a = cells[w[i][0]], b = cells[w[i][1]], c = cells[w[i][2]];
            if (a != ' ' && a == b && b == c) return a;
        }
        return ' ';
    }

    int emptyCount() {
        int n = 0;
        for (int i = 0; i < 9; i++)
            if (cells[i] == ' ') n++;
        return n;
    }

    bool isDraw() { return emptyCount() == 0 && winner() == ' '; }

    void print() {
        cout << "\n";
        for (int i = 0; i < 9; i++) {
            cout << " " << (cells[i] == ' ' ? char('1' + i) : cells[i]) << " ";
            if (i % 3 != 2) cout << "|";
            else cout << "\n";
        }
    }
};

char opponent(char s) { return s == 'X' ? 'O' : 'X'; }

// ===== Strategies =====
class Strategy {
public:
    virtual int chooseMove(Board board, char s) = 0;
};

class RandomStrategy : public Strategy {    // Easy
public:
    int chooseMove(Board board, char s) {
        while (true) {
            int i = rand() % 9;
            if (board.place(i, s)) return i;
        }
    }
};

class MediumStrategy : public RandomStrategy {
public:
    int chooseMove(Board board, char s) {
        char marks[2] = {s, opponent(s)};   // first try to win, then to block
        for (int k = 0; k < 2; k++)
            for (int i = 0; i < 9; i++) {
                Board test = board;
                if (test.place(i, marks[k]) && test.winner() == marks[k]) return i;
            }
        return RandomStrategy::chooseMove(board, s);
    }
};

class MinimaxStrategy : public Strategy {   // Hard
    // Finds the best move for s and returns its score
    int minimax(Board board, char s, int &bestMove) {
        if (board.winner() != ' ') return -(board.emptyCount() + 1);  // s lost
        if (board.emptyCount() == 0) return 0;                        // draw

        int best = -100, reply;
        for (int i = 0; i < 9; i++) {
            Board test = board;
            if (!test.place(i, s)) continue;
            int score = -minimax(test, opponent(s), reply);
            if (score > best) {
                best = score;
                bestMove = i;
            }
        }
        return best;
    }
public:
    int chooseMove(Board board, char s) {
        int move = 0;
        minimax(board, s, move);
        return move;
    }
};

// Reads one digit from 1 to max (asks again if the input is wrong)
int ask(const char *question, int max) {
    char c = '0';
    while (c < '1' || c > '0' + max) {
        cout << question;
        if (!(cin >> c)) exit(0);
    }
    return c - '0';
}

// ===== Players =====
class Player {
public:
    char symbol;
    virtual int chooseMove(Board board) = 0;
};

class HumanPlayer : public Player {
public:
    int chooseMove(Board board) {
        cout << "Player " << symbol;
        return ask(", choose a cell (1-9): ", 9) - 1;
    }
};

class ComputerPlayer : public Player {
public:
    Strategy *strategy;
    int chooseMove(Board board) { return strategy->chooseMove(board, symbol); }
};

// ===== Game =====
class Game {
    Board board;
public:
    // Plays one round and returns the winner (' ' means draw)
    char playRound(Player *current, Player *other) {
        board.reset();
        while (true) {
            board.print();
            while (!board.place(current->chooseMove(board), current->symbol))
                cout << "Invalid move, try again.\n";

            if (board.winner() != ' ' || board.isDraw()) {
                board.print();
                return board.winner();
            }
            Player *temp = current;     // switch turns
            current = other;
            other = temp;
        }
    }
};

// ===== Test cases =====
void runTests() {
    int w[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    char marks[2] = {'X', 'O'};
    for (int k = 0; k < 2; k++)
        for (int i = 0; i < 8; i++) {
            Board b;
            for (int j = 0; j < 3; j++) b.place(w[i][j], marks[k]);
            cout << marks[k] << " win, line " << i + 1 << ": "
                 << (b.winner() == marks[k] ? "PASS" : "FAIL") << "\n";
        }

    Board d;
    const char *draw = "XOXXOOOXX";
    for (int i = 0; i < 9; i++) d.place(i, draw[i]);
    cout << "Draw: " << (d.isDraw() ? "PASS" : "FAIL") << "\n";
}

int main() {
    srand(time(0));

    int mode = ask("1) Player vs Player  2) Player vs Computer  3) Run tests : ", 3);
    if (mode == 3) {
        runTests();
        return 0;
    }

    HumanPlayer p1, p2;
    ComputerPlayer computer;
    RandomStrategy easy;
    MediumStrategy medium;
    MinimaxStrategy hard;

    p1.symbol = ask("Player 1 symbol: 1) X  2) O : ", 2) == 1 ? 'X' : 'O';
    p2.symbol = computer.symbol = opponent(p1.symbol);

    Player *first = &p1, *second = &p2;
    if (mode == 2) {
        int level = ask("Difficulty: 1) Easy  2) Medium  3) Hard : ", 3);
        if (level == 1) computer.strategy = &easy;
        else if (level == 2) computer.strategy = &medium;
        else computer.strategy = &hard;
        second = &computer;
    }

    if (ask("Who moves first? 1) Player 1  2) Player 2 / Computer : ", 2) == 2) {
        Player *temp = first;
        first = second;
        second = temp;
    }

    Game game;
    int xWins = 0, oWins = 0, draws = 0, choice = 1;
    while (choice != 3) {
        char result = game.playRound(first, second);
        if (result == 'X') xWins++;
        else if (result == 'O') oWins++;
        else draws++;

        if (result == ' ') cout << "Draw!\n";
        else cout << result << " wins!\n";
        cout << "Score  X: " << xWins << "  O: " << oWins << "  Draws: " << draws << "\n";

        choice = ask("1) New round  2) Reset score  3) Exit : ", 3);
        if (choice == 2) xWins = oWins = draws = 0;
    }
    return 0;
}
