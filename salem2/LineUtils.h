#pragma once
#include <vector>

// Returns true if `symbol` fills 3 CONSECUTIVE cells in a row, column or diagonal.
inline bool has_three_in_row(const std::vector<std::vector<char>>& b, char symbol) {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };   // → ↓ ↘ ↙
    int rows = static_cast<int>(b.size());
    int cols = static_cast<int>(b[0].size());

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            for (auto& d : dirs) {
                int count = 0;
                for (int k = 0; k < 3; ++k) {
                    int rr = r + k * d[0], cc = c + k * d[1];
                    if (rr >= 0 && rr < rows && cc >= 0 && cc < cols && b[rr][cc] == symbol)
                        ++count;
                }
                if (count == 3) return true;
            }
    return false;
}
