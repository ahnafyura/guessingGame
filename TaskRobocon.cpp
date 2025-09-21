#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

class Player {
private:
    string name;
    int score;
public:
    Player(string n) : name(n), score(0) {}

    void addScore(int s) {
        score += s;
    }

    int getScore() const {
        return score;
    }

    string getName() const {
        return name;
    }
};

// Class Level
class Level {
protected:
    int maxNumber;
    int maxTries;
public:
    Level(int maxN, int tries) : maxNumber(maxN), maxTries(tries) {}

    int getMaxNumber() const { return maxNumber; }
    int getMaxTries() const { return maxTries; }

    virtual void showInfo() {
        cout << "Tebak angka antara 1 sampai " << maxNumber
             << " dengan maksimal " << maxTries << " percobaan.\n";
    }
};

// Turunan Level
class Easy : public Level {
public:
    Easy() : Level(10, 5) {}
    void showInfo() override {
        cout << "[Mudah] Angka 1-10, maksimal 5 percobaan.\n";
    }
};

class Medium : public Level {
public:
    Medium() : Level(50, 7) {}
    void showInfo() override {
        cout << "[Sedang] Angka 1-50, maksimal 7 percobaan.\n";
    }
};

class Hard : public Level {
public:
    Hard() : Level(100, 10) {}
    void showInfo() override {
        cout << "[Sulit] Angka 1-100, maksimal 10 percobaan.\n";
    }
};

class Advance : public Level {
public:
    Advance() : Level(1000, 12) {}
    void showInfo() override {
        cout << "[Advance] Angka 1-1000, maksimal 12 percobaan.\n";
    }
};

// Class Game
class Game {
private:
    Player player;
    Level* level;
public:
    Game(string playerName, Level* chosenLevel)
        : player(playerName), level(chosenLevel) {}

    void start() {
        srand(time(0));
        int secret = rand() % level->getMaxNumber() + 1;
        int guess, tries = 0;

        cout << "\nSelamat datang " << player.getName() << "!\n";
        level->showInfo();

        while (tries < level->getMaxTries()) {
            cout << "Tebakan ke-" << (tries + 1) << ": ";
            cin >> guess;

            // Validasi input
            if (guess < 1 || guess > level->getMaxNumber()) {
                cout << "Input tidak valid! Masukkan angka antara 1 dan "
                     << level->getMaxNumber() << ".\n";
                continue;
            }

            tries++;

            if (guess == secret) {
                cout << "Benar! Kamu menebak angka dalam "
                     << tries << " percobaan.\n";
                player.addScore(100 - (tries * 10));
                cout << "Skor kamu: " << player.getScore() << endl;
                return;
            } else if (guess < secret) {
                cout << "Terlalu kecil!\n";
            } else {
                cout << "Terlalu besar!\n";
            }
        }

        cout << "Kamu kehabisan percobaan. Angkanya adalah " << secret << ".\n";
        cout << "Skor akhir: " << player.getScore() << endl;
    }
};

// Main
int main() {
    string name;
    int choice;

    cout << "=== GAME TEBAK ANGKA (OOP) ===\n";
    cout << "Masukkan nama pemain: ";
    cin >> name;

    cout << "\nPilih level:\n"
         << "1. Mudah\n"
         << "2. Sedang\n"
         << "3. Sulit\n"
         << "4. Advance\n"
         << "Pilihan: ";
    cin >> choice;

    Level* level;
    if (choice == 1) level = new Easy();
    else if (choice == 2) level = new Medium();
    else if (choice == 3) level = new Hard();
    else if (choice == 4) level = new Advance();
    else {
        cout << "Pilihan tidak valid, default ke [Mudah].\n";
        level = new Easy();
    }

    Game game(name, level);
    game.start();

    delete level;
    return 0;
}
