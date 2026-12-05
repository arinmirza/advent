#include <iostream>
#include <vector>
#include <unordered_map>

constexpr size_t k = 3;
constexpr bool descending = true;

int main(int argc, char* argv[]) {

	std::unordered_map<int, int> counts; // (id, count)

	for(int id; std::cin >> id;) { 
		++counts[id];  
	}

	std::vector<std::pair<int, int>> ranking; // (count, id)
	ranking.reserve(counts.size());

	for (const auto& entry : counts) {
		ranking.emplace_back(entry.second, entry.first);
	}

	if constexpr (descending) {
		std::sort(ranking.begin(), ranking.end(), std::greater<>{});
	} else {
		std::sort(ranking.begin(), ranking.end());
	}

	for (size_t i = 0; (i < k) && (i < ranking.size()); ++i) {
		const auto& [count, id] = ranking[i];
		std::cout 
			<< "id=" 	<< id 	 << " " 
			<< "count=" << count << " "
		<< std::endl;
	}

}
