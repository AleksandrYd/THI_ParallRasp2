#include "Header.h"


void LabWorker::single_thread_matrices_calc()
{
	float average = 0;
	for (int i = 0; i < 10; i++)
	{
		auto start_time = std::chrono::high_resolution_clock::now();
		
		float summa;

		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				summa = 0;
				for (int k = 0; k < n; k++)
				{
					summa += A[i * n + k] * B[k * n + j];
				}


				C_serial[i * n + j] = summa;
			}
		}

		auto end_time = std::chrono::high_resolution_clock::now();
		std::chrono::microseconds duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

		std::cout << "[1-THREAD MATRICES] Время выполнения  " << i << "-ой попытки:  " << (float)duration.count() / (float)1000000 << " сек\n";

		average += (float)duration.count() / 1000000;
	}

	std::cout << "[1-THREAD MATRICES] Среднее время однопоточного перемножения матриц: " << average / (float)10 << '\n';

	

}