#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main()
{
	int v, w;
	int n, m;

	std::cin >> n;
	std::cin >> m;

	std::vector<std::vector<int>> graph;
	graph.resize(n + 1);

	while (m--)
	{
		std::cin >> v;
		std::cin >> w;

		graph[v].push_back(w);
	}

	for (int i = 1; i < graph.size(); i++)
	{

		std::cout << graph[i].size() << " ";
		std::sort(graph[i].begin(), graph[i].end());
		for (int v: graph[i])
		{
			std::cout << v << " ";
		}
		std::cout << std::endl;
	}
	return 0;
}