#include <array>
#include <iostream>
#include <string>
#include <print>
#include <ranges>
#include <algorithm>
#include <unordered_map>

constexpr std::array<std::array<int, 6>, 6> precomputeDistances() {
	std::array<std::array<int, 6>, 6> result;
	std::ranges::for_each(
		std::views::cartesian_product(std::views::iota(0,6), std::views::iota(0,6)),
		[&result](const auto& tuple) {
			auto [from, to] = tuple;
				result[from][to] = ((from + 1) * 5 + to) % 6 + 1;
		}
	);
	return result;
}

size_t pathLength(std::string_view path) {
	using std::views::pairwise_transform;
	using std::views::transform;

	constexpr auto distMatrix = precomputeDistances();
	std::unordered_map<char, int> idxMap = { 
		{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5} 
	};

	auto pathDistances = std::views::concat(std::string_view{"r"}, path)
		| pairwise_transform([&](char from, char to) { return std::pair{ idxMap[from], idxMap[to] }; })
		| transform([&](auto p) { return distMatrix[p.first][p.second]; });

	return std::ranges::fold_left_first(pathDistances, std::plus{}).value_or({});
}

int main() {
    std::string robotProgram;
	std::cin >> robotProgram;

	std::println("Result P1: {}", pathLength(robotProgram));

	std::unordered_map<char, int> colorCnt;
	std::ranges::for_each(robotProgram, [&colorCnt](char c){ colorCnt[c]++; });
	
	auto optPath = std::ranges::fold_left(
		std::array { 'r', 'v', 'b', 'g', 'y', 'o' },
		std::string {},
		[&colorCnt](std::string s, char c) { 
			return s + std::string(colorCnt[c], c);
		}
	);
	
	std::println("Result P2: {}", pathLength(optPath));
}
