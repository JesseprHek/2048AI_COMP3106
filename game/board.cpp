#include "board.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Board::Board() {
    Setup();
}

void Board::Setup() {
    score = 0;
    moves = 0;
    state.assign(4, std::vector<int>(4, 0));
    addTile();
    addTile();
}

std::vector<int> Board::mergeRow(const std::vector<int>& row, int& points) {
    std::vector<int> nonzero;
    for (int tile : row) {
        if (tile != 0) nonzero.push_back(tile);
    }

    std::vector<int> result;
    for (std::size_t i = 0; i < nonzero.size(); ++i) {
        if (i + 1 < nonzero.size() && nonzero[i] == nonzero[i + 1]) {
            int merged = nonzero[i] * 2;
            result.push_back(merged);
            points += merged;
            ++i; // A merged tile cannot merge again in the same move.
        }
        else {
            result.push_back(nonzero[i]);
        }
    }
    result.resize(4, 0);
    return result;
}

void Board::move(const std::string& direction, bool spawnTile) {
    if (direction != "up" && direction != "down" &&
        direction != "left" && direction != "right") {
        throw std::invalid_argument("Unknown direction: " + direction);
    }

    const auto previous = state;
    int points = 0;
    for (int i = 0; i < 4; ++i) {
        std::vector<int> line(4);
        for (int j = 0; j < 4; ++j) {
            if (direction == "left" || direction == "right")
                line[j] = state[i][j];
            else
                line[j] = state[j][i];
        }

        bool reverse = direction == "right" || direction == "down";
        if (reverse) std::reverse(line.begin(), line.end());
        line = mergeRow(line, points);
        if (reverse) std::reverse(line.begin(), line.end());

        for (int j = 0; j < 4; ++j) {
            if (direction == "left" || direction == "right")
                state[i][j] = line[j];
            else
                state[j][i] = line[j];
        }
    }

    if (state != previous) {
        score += points;
        if (spawnTile) {
            ++moves;
            addTile();
        }
    }
}

std::vector<std::vector<int>> Board::simMove(const std::string& direction) const {
    Board temp = *this;
    temp.move(direction, false);
    return temp.GetState();
}

std::vector<std::vector<int>> Board::GetState() const {
    return state;
}

void Board::setState(const std::vector<std::vector<int>>& newState) {
    if (newState.size() != 4) throw std::invalid_argument("Board must have 4 rows");
    for (const auto& row : newState) {
        if (row.size() != 4) throw std::invalid_argument("Board rows must have 4 columns");
        for (int tile : row) {
            if (tile < 0 || (tile != 0 && (tile & (tile - 1)) != 0) || tile == 1)
                throw std::invalid_argument("Tiles must be 0 or powers of two >= 2");
        }
    }
    state = newState;
}

bool Board::addTile() {
    std::vector<std::pair<int, int>> empty;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            if (state[r][c] == 0) empty.emplace_back(r, c);

    if (empty.empty()) return false;

    std::uniform_int_distribution<std::size_t> location(0, empty.size() - 1);
    std::uniform_int_distribution<int> value(1, 10);
    const auto [r, c] = empty[location(rng)];
    state[r][c] = value(rng) <= 9 ? 2 : 4;
    return true;
}

bool Board::lossState() const {
    return state == simMove("up") &&
        state == simMove("down") &&
        state == simMove("left") &&
        state == simMove("right");
}

int Board::largestTile() {
    int largest = 0;
    for (const auto& row : state) {
        for (int tile : row) {
            largest = std::max(largest, tile);
        }
    }
    return largest;
}