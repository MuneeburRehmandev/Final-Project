#include "Module6.h"
#include <iostream>
#include <string>
#include<fstream>
using namespace std;

void initializeStats(GameStats &stats)
{
    stats.gamesPlayed = 0;
    stats.gamesWon = 0;
    stats.gamesLost = 0;

    stats.currentStreak = 0;
    stats.longestStreak = 0;

    for (int i = 0; i < MAX_GUESSES; i++)
    {
        stats.guessDistribution[i] = 0;
    }
}
void loadStats(GameStats &stats)
{
    ifstream file("stats.txt");


    if (!file.is_open())
    {
        initializeStats(stats);
        return;
    }

    file >> stats.gamesPlayed;
    file >> stats.gamesWon;
    file >> stats.gamesLost;

    file >> stats.currentStreak;
    file >> stats.longestStreak;

    for (int i = 0; i < MAX_GUESSES; i++)
    {
        file >> stats.guessDistribution[i];
    }

    // Handle an empty or incomplete file
    if (file.fail())
    {
        initializeStats(stats);
    }

    file.close();
}



void saveStats(const GameStats &stats)
{
    ofstream file("stats.txt");

    if (!file.is_open())
    {
        cout << "Error: Could not save statistics." << endl;
        return;
    }

    file << stats.gamesPlayed << endl;
    file << stats.gamesWon << endl;
    file << stats.gamesLost << endl;

    file << stats.currentStreak << endl;
    file << stats.longestStreak << endl;

    for (int i = 0; i < MAX_GUESSES; i++)
    {
        file << stats.guessDistribution[i] << endl;
    }

    file.close();
}

void updateStats(GameStats &stats, bool won, int guesses)
{
    stats.gamesPlayed++;

    if (won)
    {
        stats.gamesWon++;
        stats.currentStreak++;
        if (stats.currentStreak > stats.longestStreak)
        {
            stats.longestStreak = stats.currentStreak;
        }

        if (guesses >= 1 && guesses <= MAX_GUESSES)
        {
            stats.guessDistribution[guesses - 1]++;
        }
    }
    else
    {
        stats.gamesLost++;

        stats.currentStreak = 0;
    }

    saveStats(stats);
}

void saveGameHistory(bool won, int guesses)
{
    ofstream file("game_history.txt", ios::app);

    if (!file.is_open())
    {
        cout << "Error: Could not save game history." << endl;
        return;
    }

    if (won)
    {
        file << "Result: Won | Guesses: " << guesses << endl;
    }
    else
    {
        file << "Result: Lost | Guesses: " << guesses << endl;
    }

    file.close();
}

void displayStats(const GameStats &stats) {
    double winPercentage = 0;

    if (stats.gamesPlayed > 0)
    {
        winPercentage =
            (static_cast<double>(stats.gamesWon) /
             stats.gamesPlayed) * 100;
    }

    cout << "\n========== GAME STATISTICS ==========" << endl;

    cout << "Games Played: " << stats.gamesPlayed << endl;
    cout << "Games Won: " << stats.gamesWon << endl;
    cout << "Games Lost: " << stats.gamesLost << endl;

    cout << "Win Percentage: " << winPercentage << "%" << endl;

    cout << "Current Winning Streak: "
         << stats.currentStreak << endl;

    cout << "Longest Winning Streak: "
         << stats.longestStreak << endl;

    cout << "\n------- GUESS DISTRIBUTION -------" << endl;

    for (int i = 0; i < MAX_GUESSES; i++)
    {
        cout << "Guesses in " << i + 1
             << " attempt(s): "
             << stats.guessDistribution[i] << endl;
    }

}

