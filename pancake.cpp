#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

//Kahn's algorithm
std::vector<std::string> topological_sort(std::vector<std::vector<std::string>>& graph) {
	std::unordered_map<std::string, size_t> parents;
	std::queue<std::string> queue;
	std::vector<std::string> result;

	// BFS walony
	// zliczamy rodziców (krawędzie no)
	for (auto& vertex : graph) {
		for (auto& item : vertex) {
			if (item == vertex[0] && !parents.contains(item)) {
				parents[item] = 0;
			} else if (item != vertex[0]) {
				parents[item] = parents[item] + 1;
			}
		}
	}

	// bierzemy te z początku do kolejki (sieroty)
	for (auto& item : parents) {
		if (item.second == 0) {
			queue.emplace(item.first);
		}
	}

	// dla każdego sąsiada sieroty odejmujemy 1
	while (!queue.empty()) {
		auto q = queue.front();
		result.push_back(q);
		queue.pop();

		std::vector<std::string> neighbours;
		for (auto& vertex : graph) {
			if (vertex[0] == q) {
				for (size_t i = 1; i < vertex.size(); i++) {
					parents[vertex[i]] = parents[vertex[i]] - 1;

					// i sprawdzamy czy są już sierotami czy nie
					// jak tak to dodajemy do kolejki
					if (parents[vertex[i]] == 0) {
						queue.emplace(vertex[i]);
					}
				}
			}
		}
	}

	return result;
}

void print_graph(const std::vector<std::vector<std::string>>& graph) {
	for (auto& vertex : graph) {
		std::cout << vertex.front() << std::endl;
		for (size_t i = 1; i < vertex.size(); ++i) {
			std::cout << "\t-> " <<  vertex[i] << std::endl;;
		}
	}
}

void print_result(const std::vector<std::string>& result) {
	for (auto& item : result) {
		std::cout << "\t" << item << std::endl;
	}
}

std::vector<std::vector<std::string>> recipe_init() {
	std::vector<std::vector<std::string>> items{};
	std::vector<std::string> item{};

	item.emplace_back("1 jajko");
	item.emplace_back("ciasto naleśnikowe");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("1 łyżka oleju");
	item.emplace_back("ciasto naleśnikowe");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("3/4 szklanki mleka");
	item.emplace_back("ciasto naleśnikowe");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("1 szklanka proszku do pieczenia");
	item.emplace_back("ciasto naleśnikowe");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("ciasto naleśnikowe");
	item.emplace_back("ciasto naleśnikowe na patelni");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("gorąca patelnia");
	item.emplace_back("ciasto naleśnikowe na patelni");
	item.emplace_back("podgrzany syrop klonowy");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("ciasto naleśnikowe na patelni");
	item.emplace_back("obrócony naleśnik na patelni");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("obrócony naleśnik na patelni");
	item.emplace_back("naleśnik na talerzu");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("naleśnik na talerzu");
	item.emplace_back("pora na jedzonko (mniam mniam)");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("podgrzany syrop klonowy");
	item.emplace_back("pora na jedzonko (mniam mniam)");
	items.emplace_back(item);
	item.clear();

	item.emplace_back("pora na jedzonko (mniam mniam)");
	items.emplace_back(item);
	item.clear();

	return items;
}

int main() {
	std::cout << "pora na nalesniki! :)" << std::endl;
	std::cout << "graph:" << std::endl;
	auto graph = recipe_init();
	print_graph(graph);

	std::cout << std::endl << "result:" << std::endl;
	auto result = topological_sort(graph);
	print_result(result);

	return 0;
}
