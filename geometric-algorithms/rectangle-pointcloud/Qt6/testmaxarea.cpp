#include "max_area_rectangle.h"
#include <QTest>
#include <random>
#include <iostream>
#include <chrono>

#define TIMING

class TestMaxArea : public QObject
{
    Q_OBJECT
private slots:
    void basic();
    void basic2();
    void random_points();
};

void TestMaxArea::basic()
{
    std::vector<point> points {
        {0, 0},
        {1, 0},
        {1, 1},
        {0, 1},
        };

    int area_naive = find_max_area_rectangle(points);
    int area_opt = find_max_area_rectangle(points, Method::OPTIMIZED);
    QCOMPARE(area_opt, area_naive);
}

void TestMaxArea::basic2()
{
    std::vector<point> points {
        {0, 0},
        {2, 0},
        {2, 3},
        {0, 3},
        };

    int area_naive = find_max_area_rectangle(points);
    int area_opt = find_max_area_rectangle(points, Method::OPTIMIZED);
    QCOMPARE(area_opt, area_naive);
}

void TestMaxArea::random_points()
{
    std::vector<point> points;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(-100, 100);

    int num_points = 500;
    for (int n = 0; n != num_points; ++n)
        points.push_back({dist(gen), dist(gen)});

#ifdef TIMING
    auto start = std::chrono::system_clock::now();
#endif
    int area_naive = find_max_area_rectangle(points);
#ifdef TIMING
    std::cout << "Naive implementation took: "
              << std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - start).count()
              << " ms\n";
    start = std::chrono::system_clock::now();
#endif
    int area_opt = find_max_area_rectangle(points, Method::OPTIMIZED);
#ifdef TIMING
    std::cout << "Optimized implementation took: "
              << std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - start).count()
              << " ms\n";
#endif
    QCOMPARE(area_opt, area_naive);
}

QTEST_MAIN(TestMaxArea)

#include "testmaxarea.moc"
