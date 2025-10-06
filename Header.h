#pragma once

#include <iostream>
#include <omp.h>
#include <conio.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <Windows.h>

using namespace std; 

class LabWorker
{
public:
	LabWorker()
	{
        setlocale(LC_ALL, "Russian");

        SYSTEM_INFO sysinfo;
        GetSystemInfo(&sysinfo);
        numCores = sysinfo.dwNumberOfProcessors;

        //1027*768
        images.push_back(cv::imread("image1_1.jpg", cv::IMREAD_COLOR));
        images.push_back(cv::imread("image1_2.jpg", cv::IMREAD_COLOR));
        //1280*960
        images.push_back(cv::imread("image2_1.jpg", cv::IMREAD_COLOR));
        images.push_back(cv::imread("image2_2.jpg", cv::IMREAD_COLOR));
        //2048*1363
        images.push_back(cv::imread("image3_1.jpg", cv::IMREAD_COLOR));
        images.push_back(cv::imread("image3_2.jpg", cv::IMREAD_COLOR));

        for (auto& img : images)
        {
            if (img.empty())
            {
                std::cout << "Ошибка открытия файла" << std::endl;
            }
        }

        proccessed_images.push_back(cv::Mat(images[0].rows, images[0].cols, CV_8UC1));
        proccessed_images.push_back(cv::Mat(images[2].rows, images[2].cols, CV_8UC1));
        proccessed_images.push_back(cv::Mat(images[4].rows, images[4].cols, CV_8UC1));

        
        A = new float[n * n];
        B = new float[n * n];
        C_serial = new float[n * n];
        C_multithreads = new float[n * n];

        srand(time(NULL) % 100);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i * n + j] = rand() % 10;
                B[i * n + j] = rand() % 10;
                C_serial[i * n + j] = 0;
                C_multithreads[i * n + j] = 0;
            }
        }
	}

    bool check_matrices_function()
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (C_multithreads[i * n + j] != C_serial[i * n + j])
                    return false;
            }
        }
        return true;
    }

	void single_thread_proccess();
    void multi_threads_omp_proccess();
    void single_thread_matrices_calc();
    void multi_threads_omp_matrices_calc();

    int numCores;

    const int n = 1024;
	vector<cv::Mat> images;
	vector<cv::Mat> proccessed_images;
    float* C_serial;
    float* C_multithreads;
    float* A;
    float* B;
};