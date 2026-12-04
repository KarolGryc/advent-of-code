#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <ranges>
#include <algorithm>

using i64 = int64_t;

inline bool isTree(const std::vector<std::string>& v, i64 y, i64 x) {
	constexpr char tree = '#';
	return tree == v[y][x]; 
}

// assumes the board is rectangular
inline bool pointInBounds(i64 y, i64 x, i64 nRows, i64 nCols) {
	return y >= 0 && y < nRows && x >= 0 && x < nCols;
}

int main() {
	using std::views::iota;
	using std::views::filter;
	using std::views::cartesian_product;
	using std::views::transform;

	auto v = std::views::istream<std::string>(std::cin)	
		   | std::ranges::to<std::vector>();
	
	if (v.empty()) {
		std::println("input empty");
		return 0;
	}
	
	auto nRows = static_cast<i64>(v.size());
	auto nCols = static_cast<i64>(v.front().size());

	// Part 1
	auto maxSquareSize = std::min(nRows, nCols);
	auto rowIdxs  = iota(0ll, nRows);
	auto colIdxs  = iota(0ll, nCols); 
	auto sizes    = iota(1ll, maxSquareSize);

	auto orthSqPos = cartesian_product(rowIdxs, colIdxs, sizes) 
				   | filter([v, nRows, nCols] (auto tup){
				   		// square fits in the grid and is made of trees
				   		auto [y, x, s] = tup;
						return y + s < nRows && x + s < nCols
							&& isTree(v,y,x) 
							&& isTree(v,y,x+s) 
							&& isTree(v,y+s,x) 
							&& isTree(v,y+s,x+s); 
				   });
 	   	
	auto numOrthogonalSquares = std::ranges::fold_left_first( 
		orthSqPos | transform([](auto) { return 1ull; }),
		std::plus{}
	).value_or(0ull);
	std::println("Number of tree squares {}", numOrthogonalSquares);

	// Part 2
	auto rotations = iota(0ll, maxSquareSize); 
	auto rotSquaresPos = cartesian_product(rowIdxs, colIdxs, sizes, rotations) 
					   | filter([&v, nRows, nCols](auto t) {
							// rotations number cannot be greater than size of square
					   		// check if it makes sense to check field and if rotation will fit
					   		auto [y, x, size, rot] = t;
							return size > rot && isTree(v, y, x) && pointInBounds(y + size, x + size, nRows, nCols);
					   })
					   | transform([](auto t) {
					   		auto [y, x, size, rot] = t;
							return std::array{
								std::pair{y + rot, x + size},
								std::pair{y + size, x + size - rot},
								std::pair{y + size - rot, x}
							};
					   })
					   | filter([&v](const auto& t){
					   		return std::ranges::all_of(t, [&v](auto point) {
								auto [y, x] = point;
								return isTree(v, y, x);
							});
					   });

	auto numTotalSquares = std::ranges::fold_left_first( 
		rotSquaresPos | transform([](auto) { return 1ull; }),
		std::plus{}
	).value_or(0ull);
	std::println("Number of rotated tree squares {}", numTotalSquares);
}	
