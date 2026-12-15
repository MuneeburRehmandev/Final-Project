#pragma once
#include <string>
using namespace std;
const int MAX_GUESSES = 6;
struct GameStats
{
    int gamesPlayed;
    int gamesWon;
    int gamesLost;

    int currentStreak;
    int longestStreak;

    int guessDistribution[MAX_GUESSES];
};
void initializeStats(GameStats &stats);
void loadStats(GameStats &stats);
void saveStats(const GameStats &stats);
void updateStats(GameStats &stats, bool won, int guesses);
void saveGameHistory(bool won, int guesses);

void displayStats(const GameStats &stats);