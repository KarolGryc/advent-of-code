#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <ranges>
#include <algorithm>
#include <functional>
#include <regex>
#include <unordered_set>

// c++26 manifest: regex should be deprecated

namespace rv = std::views;
namespace rng = std::ranges;
using u64 = uint64_t;
using i64 = int64_t;
using Instruction = std::function<i64(i64)>;

Instruction parseInstruction(std::string_view s) {
	const static auto reg = std::regex(
		"\\[("  
		"(oct)" 			// match 2: oct
		"|(bksp)" 			// match 3: bksp 
		"|(\\*(\\d))" 		// natch 4: *A 
		"|(/(\\d))" 		// match 7: /A 
		"|((\\d)->(\\d))"	// natch 9 and 10: A -> B 
		"|(\\d)" 			// match 11: A
		")\\]" 
	);

	std::match_results<std::string_view::const_iterator> match;
	if (not std::regex_match(s.begin(), s.end(), match, reg)) {
		return [](i64 n) { return n; };
	}
	if (match[2].length() > 0) { // [oct]
		return [](this auto self, i64 n) -> i64 { 
			return (n == 0ul ? 0ul : 10ul * self(n >> 3)) + (n & 0b111);
		};			
	}
	else if (match[3].length() > 0) {
		return [](i64 n) { return n / 10; };
	}
	else if (match[5].length() > 0) {
		i64 val = std::stoll(match[5].str());
		return [val](i64 n) { return n * val; };
	}
	else if (match[7].length() > 0) {
		i64 val = std::stoll(match[7].str());
		return [val](i64 n) { return n / val; };
	}
	else if (match[8].length() > 0) {
		i64 aVal = std::stoll(match[9].str());
		i64 bVal = std::stoll(match[10].str());
		return [aVal, bVal](this auto self, i64 n) -> i64 {
			if (n == 0) return aVal == 0 ? bVal : 0;	
			
			i64 units = n % 10 == aVal ? bVal : n % 10;
			i64 rest  = n / 10;
				
			if (rest > 0) return 10 * self(rest) + units; 
			else 		  return units;
		};
	}
	else if (match[11].length() > 0) {
		i64 val = std::stoll(match[11].str());
		return [val](i64 n) { return n * 10 + val; };
	}

	return [](i64 n) { return n; };
}

i64 sumOfReachableNumbers(i64 numSteps, std::span<Instruction> instructions) {
	std::unordered_set<i64> visited {0};
	std::vector<i64> previous {0};
	std::ranges::for_each(
		rv::iota(0,numSteps),
		[&](int){
			auto next = rv::cartesian_product(previous, instructions)
					  | rv::transform([](auto p){
					  	auto [num, instruction] = p;
					     return instruction(num);
					  })
					  | rv::filter([&visited](auto n) {
					  	return not visited.contains(n);
					  })
					  | rng::to<std::unordered_set>();
			
			visited.insert_range(next);
			previous = next | rng::to<std::vector>();
		}
	);

	return rng::fold_left_first(visited, std::plus{}).value_or(0);
}

i64 sumOfReachableNumbersUnlimited(std::span<Instruction> instructions) {
	std::unordered_set<i64> visited {0};
	std::vector<i64> previous {0};
	std::ranges::for_each(
		rv::iota(0) | rv::take_while([&](int){ 
			return not previous.empty(); 
		}),
		[&](int){
			auto next = rv::cartesian_product(previous, instructions)
					  | rv::transform([](auto p){
					  	auto [num, instruction] = p;
					     return instruction(num);
					  })
					  | rv::filter([&visited](auto n) {
					  	return not visited.contains(n) && n < 10'000;
					  })
					  | rng::to<std::unordered_set>();
			
			visited.insert_range(next);
			previous = next | rng::to<std::vector>();
		}
	);

	return rng::fold_left_first(visited, std::plus{}).value_or(0);
}

int main() { 
	auto instructions = rv::istream<std::string>(std::cin)
					  | rv::transform([](const auto& i){ return parseInstruction(i); })
					  | rng::to<std::vector>();

	std::println("First part answer: {}", sumOfReachableNumbers(3, instructions));	
	std::println("Second part answer: {}", sumOfReachableNumbersUnlimited(instructions));	
}
