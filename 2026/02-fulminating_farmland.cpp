#include <iostream>
#include <vector>

constexpr char normalize(const char c) {
    switch(c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: throw std::invalid_argument{""}; 
    }
}

int min_distance(const std::string& program) {
    char last = 0;
    int total = 0;

    for(const char current : program) {
        int distance = (6 + current - last) % 6;
        total += (distance == 0) ? 6 : distance;
        last = current;
    }

    return total;
}

std::string optimal_program(const std::string& program) {

    std::array<std::string, 6> strings;
    
    for(const char current : program) {
        strings[current] += current;
    }

    return [&strings]<std::size_t... I>(std::index_sequence<I...>) {
        return (strings[0] + ... + strings[5 - I]);
    }(std::make_index_sequence<5>{});
}

int main(int argc, char* argv[]) {

	const bool part1 = (argc > 1) ? (std::string_view{argv[1]} != "2") : false;

    std::string program;
    std::getline(std::cin, program);

    for(char& c : program) {
        c = normalize(c);
    }

    if (part1) {
        std::cout << min_distance(program) << std::endl;
    } else {
        std::cout << min_distance(optimal_program(program)) << std::endl;
    }

}