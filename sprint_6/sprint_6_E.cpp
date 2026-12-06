#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>

enum Color 
{
	WHITE = 0, 
	GRAY = 1
};

class graph
{
public:
	std::vector<std::vector<int>> vertex;
	std::vector<int> color;

	graph(int n):color(n + 1, -1), vertex(n + 1)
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
			std::sort(list.rbegin(), list.rend());
		}
	}

	void DFS(int start_vertex, int component) 
	{
	    std::stack<int> stack;
	    stack.push(start_vertex);  // Добавляем стартовую вершину в стек.

	    while (!stack.empty()) 
	    {  // Пока стек не пуст:
	        // Получаем из стека очередную вершину.
	        // Это может быть как новая вершина, так и уже посещённая однажды.
	        int v = stack.top();
	        stack.pop();

	        if (color[v] == -1) 
	        {
	            // Красим вершину в серый. И сразу кладём её обратно в стек:
	            // это позволит алгоритму позднее вспомнить обратный путь по графу.
	            color[v] = 0;
	            stack.push(v);

	            // Теперь добавляем в стек все непосещённые соседние вершины,
	            // вместо вызова рекурсии
	            for (int w : vertex[v]) 
	            {
	                // Для каждого исходящего ребра (v, w):
	                if (color[w] == -1) 
	                {
	                    stack.push(w);
	                }
	            }
	        } 
	        else if (color[v] == 0) 
	        {
	            // Серую вершину мы могли получить из стека только на обратном пути.
	            // Следовательно, её следует перекрасить в чёрный.
	            color[v] = component;
	        }
	    }
	}

	void ComponentsDFS() 
	{
		int component_count = 0;
	    for (int i = 1; i < color.size(); ++i) 
	    {
	        // Перебираем варианты стартовых вершин, пока они существуют.
	        if (color[i] == -1)
	        {
	        	++component_count;
	            DFS(i, component_count); // Запускаем обход, стартуя с i-й вершины.
	        }
	    }
	    std::cout << component_count << '\n';

	    for (int component_color = 1; component_color <= component_count; ++component_color)
	    {
	    	for (int j = 1; j < color.size(); ++j)
	    	{
	    		if (color[j] == component_color)
	    		{
	    			std::cout << j << " ";
	    		}
	    	}
	    	std::cout << '\n';
	    }

	    // std::cout << "colors" << std::endl;
	    // for (int i = 0; i < color.size(); ++i)
	    // {
	    // 	std::cout << color[i] << " ";
	    // }
	    // std::cout << std::endl;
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

	g.ComponentsDFS();

	return 0;
}