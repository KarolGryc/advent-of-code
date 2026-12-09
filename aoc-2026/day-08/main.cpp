#include <cmath>
#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <ranges>
#include <algorithm>

namespace rv = std::views;
namespace rng = std::ranges;
using u64 = uint64_t;
using i64 = int64_t;

struct PasswordRules {
	std::string seed;
	u64 start;
	u64 length;
};

PasswordRules loadPassword(std::istream& stream) {
	std::string tmp;
	PasswordRules password;
	stream >> tmp >> password.seed
		   >> tmp >> tmp >> password.start
		   >> tmp >> tmp >> password.length;

	return password;
}

std::string generatePasswordString(std::string_view seed, u64 requiredLength) {
	std::string result {seed};
	for (auto i : rv::iota(0)) {
		if (result.length() >= requiredLength) {
			break;
		}
		
		auto it = result.begin();
		auto substr = std::string_view(it + i, it + 2 * i + 1);
		result.insert(result.end(), substr.rbegin(), substr.rend()); 
	}

	return result;
}

std::string getPasswordNaive(const PasswordRules& rules) {
	u64 startIdx = rules.start - 1;
	u64 endIdx = startIdx + rules.length;
	std::string password = generatePasswordString(rules.seed, endIdx);
	return std::string(password.begin() + startIdx, password.begin() + endIdx); 
};

char getExpansionLetterAtIdx(std::string_view seed, u64 idx) {
	// nice one 
	idx -= 1 + seed.size(); // move index
	double x = (-1 + std::sqrtl(1 + 8 * static_cast<long double>(idx))) / 2;
	double a = std::floor(x);
	u64 segmentIdx = static_cast<u64>(a);
	u64 localIdx = a - std::floor((x - a) * std::floor(x + 1));
	auto passwordString = generatePasswordString(seed, segmentIdx + localIdx + 1);
	return passwordString[segmentIdx + localIdx];
}

std::string getPassword(const PasswordRules& rules) {
	if (rules.start <= rules.seed.length()) {
		return getPasswordNaive(rules); 
	}

	std::string ans{};

	for (auto i : rv::iota(rules.start, rules.start + rules.length)){
		ans += getExpansionLetterAtIdx(rules.seed, i);
	}

	return ans;
}

int main() {
	PasswordRules passwd = loadPassword(std::cin);
	std::println("Naive part 1: {}", getPassword(passwd));

	PasswordRules passwdPart2{
		.seed = passwd.seed,
		.start = passwd.start + 100000000000000,
		.length = passwd.length
	};
	
	std::println("Part 2: {}", getPassword(passwdPart2));
}
