// https://contest.yandex.ru/contest/25070/run-report/176227566/
/*
 * A. Дорогая сеть
 *
 * ИДЕЯ РЕШЕНИЯ
 *
 * Решение на 99 % состоит из решения задачи нахождения минимального остовного дерева.
 * Рассуждения о безопасном ребре для минимального остова, справедливы и для максимального дерева.
 * Отличие алгоритмов лишь в том, что на каждой итерации следует выбирать ребро максимального веса.
 * Приоритетная очередь в stl по умолчанию возвращает максимальный элемент и может использоваться
 * без каких либо манипуляций.
 *
 * СЛОЖНОСТЬ
 *
 * Сложность алгоритма Прима O(∣E∣⋅log∣V∣), где ∣E∣ — количество рёбер в графе, ∣V∣ — количество вершин.
 *
 * ПРОСТРАНСТВЕННАЯ СЛОЖНОСТЬ
 *
 * Граф хранится в списках смежности, в векторе vertexes, это O(2∣E∣ + ∣V∣) памяти, 2∣E∣ - поскольку граф 
 * неориентированный.
 * Для маркирования входит ли вершина в остов применяется std::bitset<∣V∣> not_added. 
 * В std::bitset данные хранятся более сжато, однако можно принять, что потребуется не более O(∣V∣) памяти.
 * В приоритетной очереди не может находится более ∣E∣ объектов, возьмем эту верхнюю границу.
 *
 *  Итого пространственная сложность O(3∣E∣ + 2∣V∣) -> O(∣E∣ + ∣V∣).
*/
#include <iostream>
#include <vector>
#include <bitset>
#include <queue>

const int MAX_N = 100000;  // максимальное количество вершин в графе

struct edge
{
    int to;
    int weight;

    // Сравнивает рёбра по весу (для сортировки по убыванию в priority_queue).
    bool operator<(const edge& other) const
    {
        return weight < other.weight;
    }
};

struct vertex
{
    std::vector<edge> edges;
};

class graph
{
public:
    // Инициализирует граф с n вершинами (нумерация с 1).
    explicit graph(int n) : vertexes(n + 1), unvisited_count(n)
    {
        // Битсет по умолчанию заполнен нулями. 
        // Ставим 1 (true) для вершин от 1 до n.
        for (int i = 1; i <= n; ++i) 
        {
            not_added.set(i); 
        }
    }

    // Добавляет неориентированное ребро между вершинами u и v с весом w.
    void add_edge(int u, int v, int w)
    {
        // Петли и кратные рёбра не ломают алгоритм.
        vertexes[u].edges.push_back({v, w});
        vertexes[v].edges.push_back({u, w});
    }

    // Вычисляет вес максимального остовного дерева алгоритмом Прима.
    long long find_msp_weight()
    {
        add_vertex_msp(1);
        long long total = 0;

        while (!pq.empty())
        {
            edge e = pq.top();
            pq.pop();

            if (not_added.test(e.to))
            {
                total += e.weight;
                add_vertex_msp(e.to);
            }
        }
        return total;
    }

    // Проверяет, были ли посещены все вершины при последнем обходе.
    bool connected() const
    {
        return unvisited_count == 0; 
    }

private:
    // Включает вершину v в остов и добавляет её исходящие рёбра в очередь.
    void add_vertex_msp(int v) 
    { 
        if (not_added.test(v)) // Если вершина еще не была добавлена
        {
            not_added.reset(v); // Ставим 0 (false)
            unvisited_count--;  // Уменьшаем счетчик
        }
 
        for (const auto& e : vertexes[v].edges) 
        { 
            if (not_added.test(e.to)) 
            { 
                pq.push(e); 
            } 
        } 
    } 

    std::bitset<MAX_N> not_added; // Фиксированный размер
    int unvisited_count;          // Счетчик оставшихся вершин
    std::priority_queue<edge> pq;
    std::vector<vertex> vertexes;
};


int main()
{
    int n, m;
    std::cin >> n >> m;

    graph g(n);

    while (m--)
    {
        int u, v, w;
        std::cin >> u >> v >> w;
        g.add_edge(u, v, w);
    }

    long long result = g.find_msp_weight();

    if (!g.connected())
    {
        std::cout << "Oops! I did it again\n";
    }
    else
    {
        std::cout << result << '\n';
    }
    return 0;
}
