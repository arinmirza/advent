#include <iostream>
#include <vector>

struct Point {
    int x, y;

    bool is_valid(size_t size_x, size_t size_y) const {
        return x >= 0 && y >= 0 && 
               x < static_cast<int>(size_x) && 
               y < static_cast<int>(size_y);
    }

    bool is_tree(const std::vector<std::string>& grid) const {
        return grid[x][y] == '#';
    }
};

struct Result {
    int square_count{0};
    int rhombus_count{0};
};


Result count_rhombuses(const std::vector<std::string>& grid) {
    int square_count = 0;
    int rhombus_count = 0;

    std::vector<Point> trees;
    const size_t size_x = grid.size();
    const size_t size_y = grid.at(1).size();

    for (size_t i = 0; i < size_x; ++i) {
        for (size_t j = 0; j < size_y; ++j) {
            if (grid[i][j] == '#') {
                trees.emplace_back(i, j);
            }
        }
    }

    for(size_t i = 0; i < trees.size(); ++i) {
        for (size_t j = i + 1; j < trees.size(); ++j) {
            const Point& tree_1 = trees[i];
            const Point& tree_2 = trees[j];
            int dx = tree_2.x - tree_1.x;
            int dy = tree_2.y - tree_1.y;
            if (dx < 0 || dy < 1) continue;
            const Point tree_3{tree_1.x + dy, tree_1.y - dx};
            const Point tree_4{tree_1.x + dy + dx, tree_1.y + dy - dx};
            if (tree_3.is_valid(size_x, size_y) && 
                tree_4.is_valid(size_x, size_y) && 
                tree_3.is_tree(grid) && 
                tree_4.is_tree(grid)) {
                    if (dx == 0) ++square_count;
                    ++rhombus_count;
                }
        }
    }

    return {square_count, rhombus_count};
}

int main(int argc, char* argv[]) {

    std::vector<std::string> grid;

    for(std::string row; std::getline(std::cin, row);) {
        grid.push_back(row);
    }

    const auto result{count_rhombuses(grid)};
    
    std::cout << "square count= " << result.square_count << " " 
              << "rhombus count=" << result.rhombus_count <<
    std::endl;
}