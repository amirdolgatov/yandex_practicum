#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>

enum class Color { WHITE, GRAY, BLACK };

class graph
{
public:
	std::vector<std::vector<int>> vertex;
	std::vector<Color> color;
	std::vector<int> entry;
	std::vector<int> leave;

	graph(int n):color(n + 1, Color::WHITE), vertex(n + 1), entry(n + 1, 0), leave(n + 1, 0){}

	void add(int v, int w)
	{
		vertex[v].push_back(w);
		// vertex[w].push_back(v); // неориентированный граф
	}

	void sort()
	{
		for (auto& list: vertex)
		{
			std::sort(list.rbegin(), list.rend());
		}
	}

	void DFS(int start_vertex) 
	{
		int time = -1;
	    std::stack<int> stack;
	    stack.push(start_vertex);  // Добавляем стартовую вершину в стек.

	    while (!stack.empty()) 
	    {  // Пока стек не пуст:
	        // Получаем из стека очередную вершину.
	        // Это может быть как новая вершина, так и уже посещённая однажды.
	        int v = stack.top();
	        stack.pop();

	        if (color[v] == Color::WHITE) 
	        {
	            // Красим вершину в серый. И сразу кладём её обратно в стек:
	            // это позволит алгоритму позднее вспомнить обратный путь по графу.
	            color[v] = Color::GRAY;
	            time += 1;
	            entry[v] = time;
	            stack.push(v);

	            // Теперь добавляем в стек все непосещённые соседние вершины,
	            // вместо вызова рекурсии
	            for (int w : vertex[v]) 
	            {
	                // Для каждого исходящего ребра (v, w):
	                if (color[w] == Color::WHITE) 
	                {
	                    stack.push(w);
	                }
	            }
	        } 
	        else if (color[v] == Color::GRAY) 
	        {
	            // Серую вершину мы могли получить из стека только на обратном пути.
	            // Следовательно, её следует перекрасить в чёрный.
	            color[v] = Color::BLACK;
	            time += 1;
	            leave[v] = time;
	        }
	    }
	    std::cout << std::endl;
	}

	void MainDFS() 
	{
	    for (int i = 0; i < color.size(); ++i) 
	    {
	        // Перебираем варианты стартовых вершин, пока они существуют.
	        if (color[i] == Color::WHITE)
	            DFS(i); // Запускаем обход, стартуя с i-й вершины.
	    }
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

	g.sort();
	g.DFS(1);

	for (int i = 1; i < n + 1; ++i)
	{
		std::cout << g.entry[i] << " " << g.leave[i] << '\n';
	}

	return 0;
}