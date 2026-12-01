#include <iostream>
#include <print>
#include <unordered_map>
#include <cstdint>
#include <ranges>
#include <algorithm>
#include <utility>
#include <vector>

using Id = uint64_t;

int main(int argc, char* argv[]) {
	if (std::cin.peek() == EOF) {
		std::println("Input stream is empty");
		return 1;
	}

	bool runLeastCommon = true;
	if (argc < 2 || argv[1] == std::string_view("--least")) {
		std::println(
			"Running for least common.\n"
			"To run for most common items pass --most as program parameter"
		);
	}
	else if (argv[1] == std::string_view("--most")){
		runLeastCommon = false;
		std::println("Running for most common");
	}

	std::unordered_map<Id, uint64_t> count;
	std::ranges::for_each(
		std::views::istream<Id>(std::cin),
		[&count](Id id){ count[id]++; }
	);

	std::vector<std::pair<Id, uint64_t>> elements(count.begin(), count.end());

	std::ranges::partial_sort(
		elements,
		elements.begin() + 3,
		[runLeastCommon](auto a, auto b) { return runLeastCommon ? a < b : a > b; },
		&std::pair<Id, uint64_t>::second
	);

	std::optional<uint64_t> res = std::ranges::fold_left_first(
		elements | std::views::take(3) | std::views::keys,
		std::multiplies{}
	);

	std::println("Result: {}", res.value_or(0));
}
