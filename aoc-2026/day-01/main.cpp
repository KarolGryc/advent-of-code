#include <iostream>
#include <print>
#include <unordered_map>
#include <cstdint>
#include <ranges>
#include <algorithm>
#include <utility>
#include <vector>

using Id = uint64_t;

int main() {
	if (std::cin.peek() == EOF) {
		std::println("Input stream is empty");
		return 1;
	}

	auto count = std::unordered_map<Id, uint64_t>();
	std::ranges::for_each(
		std::views::istream<Id>(std::cin),
		[&count](Id id){ count[id]++; }
	);

	auto elements = std::vector<std::pair<Id, uint64_t>>(count.begin(), count.end());

	uint64_t nTaken = 3;
	std::ranges::sort(
		elements,
		std::ranges::greater{},
		&std::pair<Id, uint64_t>::second
	);

	std::optional<uint64_t> mostCommon = std::ranges::fold_left_first(
		elements | std::views::take(nTaken) | std::views::keys,
		std::multiplies{}
	);

	std::optional<uint64_t> leastCommon = std::ranges::fold_left_first(
		elements | std::views::reverse | std::views::take(nTaken) | std::views::keys,
		std::multiplies{}
	);

	std::println("Most common items hash: {}", mostCommon.value_or(0));
	std::println("Least common items hash: {}", leastCommon.value_or(0));
}
