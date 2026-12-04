#include "max_area_rectangle.h"
#include <random>
#include <iostream>
#include <chrono>

int main(int argc, char *argv[])
{
    // QCoreApplication a(argc, argv);

    std::vector<point> points;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(-100, 100);

    const int num_points = 400;
    for (int n = 0; n != num_points; ++n)
        points.push_back({dist(gen), dist(gen)});

    std::cout << "Naive:\n";
    auto start = std::chrono::system_clock::now();
    std::cout << "Max area: " << find_max_area_rectangle(points) << std::endl;
    std::cout << "Elapsed time: " << std::chrono::duration_cast<std::chrono::milliseconds>(
                                         std::chrono::system_clock::now() - start).count()
              << " ms\n";

    std::cout << "Optimized:\n";
    start = std::chrono::system_clock::now();
    std::cout << "Max area: " << find_max_area_rectangle(points, Method::OPTIMIZED) << std::endl;
    std::cout << "Elapsed time: " << std::chrono::duration_cast<std::chrono::milliseconds>(
                                         std::chrono::system_clock::now() - start).count()
              << " ms\n";

    return 0; // a.exec();
}
