#include <iostream>
#include <vector>

class Matrix 
{
private:
    int rows, cols;
    std::vector<int> data; // Непрерывный блок памяти

public:
    Matrix(int r, int c) : rows(r), cols(c), data(r * c, 0) 
    {
        std::cout << "rows = " << r << " cols = " << cols << std::endl;
    }

    // Доступ для изменения: mat(i, j) = 5;
    int& operator()(int i, int j) 
    {
        return data[i * cols + j];
    }

    // Доступ только для чтения (для const-объектов)
    const int& operator()(int i, int j) const 
    {
        return data[i * cols + j];
    }

    void print()
    {
        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < cols; ++j)
            {
                std::cout << data[i * cols + j] << " ";
            }
            std::cout << '\n';
        }
    }
};

int main() 
{
    int n, m;
    std::cin >> n >> m;

    Matrix matrix(n, n);

    int u, v;

    while (m--)
    {
        std::cin >> u >> v;
        matrix(u - 1, v - 1) = 1;
    }

    matrix.print();
    
    return 0;
}
