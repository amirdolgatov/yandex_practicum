// https://contest.yandex.ru/contest/25070/run-report/176229480/
/*
 * B. Водный Мир
 *
 * ИДЕЯ РЕШЕНИЯ
 *
 * Представлен граф в непривычной форме - в виде карты "островов".
 * Особенностью этого графа является наличие до 4-х соседей у каждой вершины.
 * Очевидно, все известные алгоритмы для графов также будут справедливы и для представленного графа.
 * В задаче необходимо найти количество островов, легко видеть что количество островов суть количество
 * компонент связности, ибо каждый остров это связная компонента.
 * Таким образом, необходимо вычислить количество компонент связности.
 *
 * Можно перенести алгоритм DFS, приведенный в обучающем материале, использующий
 * три цвета для обхода графа.Но данный способ будет избыточным в рассматриваемой задаче.
 * Для поиска компонент связности достаточно два цвета, поскольку не нужен post order,
 * для этой задачи используется pre order, который проще.
 *
 * Условных цвета будет 2. Исходный цвет "земли" - символ '#', цвет посещенной ячейки - символ '-'.
 * Вместо привычного вектора color[], используется матрица color[][].
 * А вместо номера вершины v, в стек помещаются ее координаты std::pair.
 *
 * СЛОЖНОСТЬ
 *
 * В программе два вложенных цикла, в циклах происходит итерация по матрице color,
 * отчего получим сложность O(m * n), для каждой непосещенной ячейки вызывается DFS. Однако
 * количество вызовов DFS не может превышать m * n, поскольку вызовы происходят только
 * для непосещенных вершин. Внутри DFS для каждой вершины проверяются ее четыре возможных соседа,
 * производится порядка O(1) действий. Если в DFS обработано N вершин, то при последующих вызовах
 * будет обработано не более m * n - N.
 *
 * Таким образом общая сложность O(m * n)
 *
 * ПРОСТРАНСТВЕННАЯ СЛОЖНОСТЬ
 *
 * На входной контейнер потребуется O(m * n) памяти.
 * В алгоритме DFS стек может вырасти до размера O(m * n) памяти.
 *
 *  Итого O(m * n) для памяти
*/


#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>

// Простейшая матрица
template <class T>
class Matrix 
{
private:
    int rows, cols;
    std::vector<T> data; // Непрерывный блок памяти

public:
    Matrix(int r, int c) : rows(r), cols(c), data(r * c) {}

    // Доступ для изменения: mat(i, j) = 5;
    T& operator()(int i, int j)
    {
        return data[i * cols + j];
    }

    // Доступ только для чтения (для const-объектов)
    const T& operator()(int i, int j) const
    {
        return data[i * cols + j];
    }

    int dim_rows() const
    {
        return rows;
    }

    int dim_cols() const
    {
        return cols;
    }
};

int dx[] = {1, 0, -1, 0}; // возможные смещения по горизонтали
int dy[] = {0, 1, 0, -1}; // возможные смещения по вертикали

class graph
{
public:
	Matrix<char> color;

	graph(int m, int n): color(m, n)
	{}

	void add(int x, int y, char c)
	{
		color(x, y) = c;
	}

    bool is_inside(int x, int y)
    {
    	return (x >= 0) && (y >= 0) && (x < color.dim_rows()) && (y < color.dim_cols());
    }

	int DFS(std::pair<int, int> start_vertex) 
	{
	    std::stack<std::pair<int, int>> stack;
	    stack.push(start_vertex);  // Добавляем стартовую вершину в стек.

	    int component_size = 0;

	    while (!stack.empty()) 
	    {  
	    	// Пока стек не пуст:
	        // Получаем из стека очередную вершину.
	        // Это может быть как новая вершина, так и уже посещённая однажды.
	        auto [x, y] = stack.top();
	        stack.pop();

	        if (color(x, y) == '#')
	        {
	            // Красим вершину. Используем pre-order, обратный путь вспоминать необязательно.
	            color(x, y) = '-';
	            ++component_size;

	            // просматриваем соседние ячейки
	            for (int i = 0; i < 4; ++i)
	            {
	            	int nx = x + dx[i];
                	int ny = y + dy[i];

	            	if (!is_inside(nx, ny))
	            	{
	            		continue;
	            	}
	            	if (color(nx, ny) == '#')
	            	{
	            		// Теперь добавляем в стек все непосещённые соседние вершины,
	            		// вместо вызова рекурсии
	            		stack.emplace(nx, ny);
	            	}
	            }
	        } 
	    }
	    return component_size;
	}

	void ComponentsDFS() 
	{
		int component_count = 0;
		int max_component_size = 0;

	    for (int row = 0; row < color.dim_rows(); ++row) 
	    {
	    	for (int col = 0; col < color.dim_cols(); ++col)
	    	{
	    		// Перебираем непосещенные вершины
		        if (color(row, col) == '#')
		        {
		        	++component_count;
		            int component_size = DFS({row, col}); // Запускаем обход, стартуя с i-й вершины.

		            if (component_size > max_component_size)
		            {
		            	max_component_size = component_size;
		            }
		        }
	    	}
	    }
	    std::cout << component_count << " " << max_component_size << std::endl;
	} 
};

int main()
{
	int n, m;

	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	std::cin >> m;
	std::cin >> n;

	graph g(m, n);

	for (int i = 0; i < m; ++i)
	{
		for (int j = 0; j < n; ++j)
		{
			char c;
			std::cin >> c;
			g.add(i, j, c);
		}
	}

	g.ComponentsDFS();

	return 0;
}
