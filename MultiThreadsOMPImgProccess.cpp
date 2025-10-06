#include "Header.h"


void LabWorker::multi_threads_omp_proccess()
{
    for (int attempt = 0; attempt < 10; attempt++)
    {
        std::chrono::high_resolution_clock::time_point start_time = std::chrono::high_resolution_clock::now();

        
        for (int i = 0; i < 6; i += 2)
        {
            #pragma omp parallel for num_threads(8)
            for (int r = 0; r < images[i].rows; ++r)
            {
                cv::Vec3b* row_ptr1 = images[i].ptr<cv::Vec3b>(r);
                cv::Vec3b* row_ptr2 = images[i + 1].ptr<cv::Vec3b>(r);
                for (int c = 0; c < images[i].cols; ++c)
                {
                    int intensity1 = (row_ptr1[c][0] + row_ptr1[c][1] + row_ptr1[c][2]) / 3;
                    int intensity2 = (row_ptr2[c][0] + row_ptr2[c][1] + row_ptr2[c][2]) / 3;

                    int sum_intensity = intensity1 + intensity2;

                    int halftone_intensity = 255 * sum_intensity / 510;

                    proccessed_images[i / 2].at<uchar>(r, c) = halftone_intensity;
                }
            }
            string name = "proccessed img" + to_string(i / 2) + ".jpg";
            cv::imwrite(name, proccessed_images[i / 2]);
        }

        std::chrono::high_resolution_clock::time_point end_time = std::chrono::high_resolution_clock::now();
        std::chrono::microseconds duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        std::cout << "[MULTITHREAD IMG PROC] Время выполнения " << attempt << "-ой попытки: " << (float)duration.count() / (float)1000000 << " сек\n";
    }
}