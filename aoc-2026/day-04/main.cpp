#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <ranges>
#include <algorithm>

namespace rv = std::views;
namespace rng = std::ranges;

using u64 = uint64_t;

bool canCreateCode(std::string_view s, u64 len) {
	std::vector<char> pattern(len);
	auto satisfiedIdxs = rv::enumerate(s)
		| rv::transform([len](auto tup) { 
			auto [idx, ch] = tup;
			return std::tuple{idx, idx % len, ch};
		})
		| rv::take_while([&pattern](auto tup){
			auto [_, patIdx, ch] = tup;
			if (ch == '?') {
				return true;
			}

			char& currentChar = pattern[patIdx];
			if (currentChar == 0) {
				currentChar = ch;
				return true;
			}

			return currentChar == ch;
		})
		| rv::transform([](auto tup) {
			auto [idx, _, _] = tup;
			return static_cast<u64>(idx);
		});

	return rng::fold_left_first(satisfiedIdxs, rng::max).value_or(0ul) == s.length() - 1;
}

u64 minCodeLength(std::string_view s) {
	if (s.length() == 0) return 0;

	return rng::fold_left_first( 
		rv::iota(1ul)
			| std::views::take(s.length())
			| rv::take_while([s](u64 len) { return not canCreateCode(s, len); }),
		rng::max
	).value_or(0) + 1;
}

int main() {
	auto lines = rv::istream<std::string>(std::cin) | rng::to<std::vector>();

	auto minLineCodeSize = lines
		| rv::transform([](const auto& s) { return minCodeLength(s); });

	auto sizeSum = rng::fold_left_first(minLineCodeSize, std::plus{}).value_or(0);
	std::println("Minimum code line size sum {}", sizeSum);

	auto linesConnected = rng::fold_left_first(lines, std::plus{}).value_or("");
	std::println("Minimum code length for one large line: {}", minCodeLength(linesConnected));
}
