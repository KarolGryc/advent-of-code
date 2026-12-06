#include <unordered_set>
#include <unordered_map>
#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <ranges>
#include <algorithm>
#include <regex>
#include <string_view>

namespace rv = std::views;
namespace rng = std::ranges;
using u64 = uint64_t;
using i64 = int64_t;

auto readLineConnections(std::string_view s)
	-> std::pair<i64, std::unordered_set<i64>>
{
	const static auto reg = std::regex(R"raw((\d+)-((?:\d+,)*(?:\d+)))raw");
	std::match_results<std::string_view::const_iterator> match;
	if (not std::regex_match(s.begin(), s.end(), match, reg)) {
		return {};
	}

	i64 node = std::stoll(match[1].str());
	const auto rest = match[2].str();
	auto connectedTo = rv::split(rest, std::string_view(","))
					 | rv::transform([](auto range) { return std::string_view(range); })
					 | rv::transform([](auto s) -> i64 { 
						i64 val {};
					 	std::from_chars(s.data(), s.data() + s.size(), val); 
						return val;
					 })
					 | rng::to<std::unordered_set>();

	return {node, connectedTo};
}

auto bidirectGraph(const std::unordered_map<i64, std::unordered_set<i64>>& graph)
	-> std::unordered_map<i64, std::unordered_set<i64>>
{
	auto edges  = graph
			    | rv::transform([](const auto& tup) {
					const auto& [idx, cons] = tup;
					return rv::cartesian_product(rv::single(idx), cons);
				});

	std::unordered_map<i64, std::unordered_set<i64>> bidirGraph;
	rng::for_each(edges | rv::join, [&bidirGraph](auto edge) {
		auto [a, b] = edge;
		bidirGraph[a].insert(b);
		bidirGraph[b].insert(a);
	});
	return bidirGraph;
}

std::vector<i64> getCornerIds(const std::unordered_map<i64, std::unordered_set<i64>>& graph)
{
	return graph
		| rv::filter([](const auto& node) {
			const auto& [_, conns] = node;	
			return conns.size() == 2;
		})
		| rv::take(3)
		| rv::transform([](auto tup) {
			auto [idx, _] = tup;
			return idx;
		})
		| rng::to<std::vector>();
}

auto buildGrid(const std::unordered_map<i64, std::unordered_set<i64>>& graph) 
	-> std::vector<std::vector<i64>>
{
	auto corners = getCornerIds(graph);
	auto neighbours = graph.at(corners[0]) | rng::to<std::vector>(); 

	std::unordered_set<i64> visited {corners[0], neighbours[0], neighbours[1]};
	std::vector<std::vector<i64>> nodes {
		{corners[0], neighbours[0]},
		{neighbours[1]}
	};

	auto edgeIds = graph 
				 | rv::filter([](const auto& n) { return n.second.size() < 4; })
				 | rv::transform([](auto p) { return p.first; })
				 | rng::to<std::unordered_set>();

	for (auto i : rv::iota(2)) {
		auto prevNeighbours = graph.at(nodes[0][i - 1]);
		if (prevNeighbours.size() == 2) {
			break;
		}

		auto candidateIds = prevNeighbours | rv::filter([&](i64 idx){ 
			return not visited.contains(idx) and edgeIds.contains(idx); 
		});
		
		if (not rng::empty(candidateIds)) {
			auto added = candidateIds.front(); 	
			visited.insert(added);
			nodes[0].push_back(added);
		}
	}

	for (auto i : rv::iota(2)) {
		auto prevNeighbours = graph.at(nodes[i - 1][0]);
		if (prevNeighbours.size() == 2) {
			break;
		}

		auto candidateIds = prevNeighbours | rv::filter([&](i64 idx){ 
			return not visited.contains(idx) and edgeIds.contains(idx); 
		});
		
		if (not rng::empty(candidateIds)) {
			auto added = candidateIds.front(); 	
			visited.insert(added);
			nodes.push_back(std::vector{added});
		}
	}
	
	for (auto [y, x] : rv::cartesian_product(rv::iota(1ull, nodes.size()), rv::iota(1ull, nodes[0].size()))) {
		auto candidatesLf = graph.at(nodes[y][x - 1]);
		auto candidatesUp = graph.at(nodes[y - 1][x]);

		auto candidateIds = candidatesUp | rv::filter([&](i64 idx) {
			return not visited.contains(idx) and candidatesLf.contains(idx);
		});

		if (not rng::empty(candidateIds)) {
			auto added = candidateIds.front(); 	
			visited.insert(added);
			nodes[y].push_back(added);
		}
	}

	return nodes;
}

std::optional<std::pair<i64, i64>> findIdx(i64 idx, const std::vector<std::vector<i64>>& grid) {
	for (auto&& [y, row] : rv::enumerate(grid)) {
		if (auto it = rng::find(row, idx); it != row.end()) {
			i64 x = std::distance(row.begin(), it);
			return std::pair{ y,x };
		}
	}

	return std::nullopt;
}

//auto getTransformationMatrix(
//	std::pair<std::pair<i64,i64>, std::pair<i64,i64>> pointsA,
//	std::pair<std::pair<i64,i64>, std::pair<i64,i64>> pointsB,
//	std::pair<std::pair<i64,i64>, std::pair<i64,i64>> pointsC,
//) -> std::arrray<std::array<i64, 3>, 3>
//{
//	auto [oldA, newA] = pointsA;
//	auto [oldB, newB] = pointsB;
//	auto [oldC, newC] = pointsC;
//	return {
//		//currently no willpower to rewrite matrix operations from paper to cpp
//	};
//}

int main() {
	auto graph = rv::istream<std::string>(std::cin)
			   | rv::transform([](auto s){ return readLineConnections(s);})
			   | rng::to<std::unordered_map>();

	auto bidirGraph = bidirectGraph(graph);
	auto corners = getCornerIds(bidirGraph);	
	
	auto grid = buildGrid(bidirGraph);
	std::println("Idx in the center is: {}", grid[grid.size() / 2][grid[0].size() / 2]);

	std::println("Pos of 1: {}", findIdx(1, grid).value_or({}));	
	std::println("Pos of 2: {}", findIdx(2, grid).value_or({}));	
	std::println("Pos of 3: {}", findIdx(3, grid).value_or({}));	
	std::println("Pos of 2026: {}", findIdx(2026, grid).value_or({}));	
}
