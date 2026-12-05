#include <iostream>
#include <vector>
#include <format>

int count_squares(const std::vector<std::string>& rows) {
    int count = 0;

    for(size_t row_idx = 0; row_idx < rows.size(); ++row_idx) {
        const std::string& row{rows[row_idx]};
        for (size_t i = 0; i < row.size(); ++i) {
            if (row[i] != '#') continue;
            for (size_t j = i + 1; j < row.size(); ++j) {
                if (row[j] != '#') continue;
                const size_t diff = j - i;
                if (row_idx + diff < rows.size() &&
                    rows[row_idx + diff][i] == '#' && 
                    rows[row_idx + diff][j] == '#') ++count;
            }
        }
    }
    return count;
}

int count_rhombuses(const std::vector<std::string>& rows) {
    int count = 0;

    const size_t row_count = rows.size();
    const size_t col_count = rows.at(1).size();

    for(size_t row_idx = 0; row_idx < row_count; ++row_idx) {
        for (size_t col_idx = 0; col_idx < col_count; ++col_idx) {
            if (rows[row_idx][col_idx] != '#') continue;

            for(size_t offset_x = 1; offset_x < col_count; ++offset_x) {
                for (size_t offset_y = 0; offset_y < row_count; ++offset_y) {

                    const size_t row_1 = row_idx;
                    const size_t col_1 = col_idx;
                    const size_t row_2 = row_idx + offset_y;
                    const size_t col_2 = col_idx + offset_x;
                    const size_t row_3 = row_idx + offset_x;
                    const size_t col_3 = col_idx - offset_y;
                    const size_t row_4 = row_idx + offset_x + offset_y;
                    const size_t col_4 = (col_idx + offset_x) - offset_y;

                    if (row_2 >= row_count || 
                        row_3 >= row_count || 
                        row_4 >= row_count ||
                        offset_y > col_idx ||
                        offset_y > col_idx + offset_x ||
                        col_2 >= col_count ||
                        col_3 >= col_count ||
                        col_4 >= col_count
                    ) continue;

                    if (rows[row_1][col_1] == '#' &&
                        rows[row_2][col_2] == '#' &&
                        rows[row_3][col_3] == '#' &&
                        rows[row_4][col_4] == '#'
                    ) count++;
                }
            }
        }
    }
    return count;
}

int main(int argc, char* argv[]) {

    std::vector<std::string> rows;

    for(std::string row; std::getline(std::cin, row);) {
        rows.push_back(row);
    }

    std::cout << "count= " << count_rhombuses(rows) << std::endl;
}