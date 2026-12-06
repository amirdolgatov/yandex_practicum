#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

// Длины массивов равны числу вершин |V|.

enum class Color { WHITE, GRAY, BLACK };

class graph
{
public:
    std::vector<std::vector<int>> vertex;
    std::vector<Color> color;
    std::vector<int> distance;

    graph(int n):color(n + 1, Color::WHITE), vertex(n + 1), distance(n + 1)
    {}

    void add(int v, int w)
    {
        vertex[v].push_back(w);
        vertex[w].push_back(v); // неориентированный граф
    }

    void sort()
    {
        for (auto& list: vertex)
        {
            std::sort(list.begin(), list.end());
        }
    }

    void rsort()
    {
        for (auto& list: vertex)
        {
            std::sort(list.rbegin(), list.rend());
        }
    }

    void bfs(int s) 
    {
        // Создадим очередь вершин и положим туда стартовую вершину.
        std::queue<int> planned;
        planned.push(s);
        color[s] = Color::GRAY;
        distance[s] = 0;

        while (!planned.empty()) 
        {
            int u = planned.front();  // Возьмём вершину из очереди.
            planned.pop();

            for (int v : vertex[u]) 
            {
                if (color[v] == Color::WHITE) 
                {
                    color[v] = Color::GRAY;
                    distance[v] = distance[u] + 1;
                    planned.push(v);  // Запланируем посещение вершины.
                }
            }
        }
        auto max = std::max_element(distance.begin(), distance.end());
        std::cout << *max << std::endl; 
    }
};


int main()
{
    int v, w;
    int n, m;

    std::cin >> n;
    std::cin >> m;

    graph g(n);

    while (m--)
    {
        std::cin >> v;
        std::cin >> w;
        g.add(v, w);
    }

    int start;
    std::cin >> start;

    g.sort();
    g.bfs(start);

    return 0;
}