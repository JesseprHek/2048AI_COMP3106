#pragma once

#include <random>
#include <string>
#include <vector>

class Board {
public:
    Board();
    void Setup();
    void move(const std::string& direction, bool spawnTile = true);
    std::vector<std::vector<int>> simMove(const std::string& direction) const;
    std::vector<std::vector<int>> GetState() const;
    void setState(const std::vector<std::vector<int>>& newState);
    bool addTile();
    bool lossState() const;
    int getScore() const { return score; }
    int getMoves() const { return moves; }
    void seed(unsigned int value) { rng.seed(value); }
	int largestTile();

private:
    std::vector<std::vector<int>> state;
    int score = 0;
    int moves = 0;
    std::mt19937 rng{ std::random_device{}() };

    static std::vector<int> mergeRow(const std::vector<int>& row, int& points);
};