#include "Header.h"


int main()
{
    LabWorker solution;

    char mode;

    while (1)
    {
        cout << "Что делаем? (а, бэ, цэ, дэ)";
        cin >> mode;

        switch (mode)
        {
        case 'a':
            solution.single_thread_proccess();
            break;

        case 'b':
            solution.multi_threads_omp_proccess();
            break;

        case 'c':
            solution.single_thread_matrices_calc();
            break;
        case 'd':
            solution.multi_threads_omp_matrices_calc();

            if (solution.check_matrices_function())
                std::cout << "Матрицы совпали)\n";
            else
                std::cout << "Матрицы не совпали(\n";
            break;

        }
    }
    return 0;
}

