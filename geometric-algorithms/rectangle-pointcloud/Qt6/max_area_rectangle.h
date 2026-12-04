#ifndef MAX_AREA_RECTANGLE_H
#define MAX_AREA_RECTANGLE_H

#include <map>
#include <vector>
#include <algorithm>
#include <iostream>

// #define DEBUG

using point = std::pair<int, int>;
using vect = std::pair<int, int>;

vect operator+(point const& p, point const& q)
{
    return {p.first + q.first, p.second + q.second};
}

vect operator-(point const& p, point const& q)
{
    return {p.first - q.first, p.second - q.second};
}

int scalar_product(vect const& u, vect const& v)
{
    return u.first * v.first + u.second * v.second;
}

int cross_product(vect const& u, vect const& v)
{
    return u.first * v.second - u.second * v.first;
}

enum class Method
{
    NAIVE,
    OPTIMIZED
};

int find_max_area_rectangle_opt(std::vector<point> const& points)
{
    if (points.size() < 4)
        return 0;

    int max_area_doubled = 0;
    using key = std::pair<int, point>;
    std::map<key, std::vector<vect>> buckets;

    // 1. for each pair of points calculate the double midpoint and the square of their distance
    // and push the point pair into the map buckets indexed by the pair of midpoint and squared distance
    for (int i = 0; i < points.size() - 1; i++)
    {
        for (int j = i + 1; j < points.size(); j++)
        {
            point double_mid_point = points[i] + points[j];
            vect diag = points[i] - points[j];
            int dist_squared = diag.first * diag.first + diag.second * diag.second;
            key k {dist_squared, double_mid_point};
            buckets[k].push_back(diag);
        }
    }

    // 2. iterate over each bucket and for each pair of point pairs calculate the area
    for (auto const& iter : buckets)
    {
        std::vector<vect> const& bucket = iter.second;

#ifdef DEBUG
        std::cout << "bucket[" << iter.first.first
                  << ", " << iter.first.second.first
                  << ", " << iter.first.second.second
                  << "] = " << bucket.size()
                  << "\n";
#endif

        for (int i = 0; i < bucket.size() - 1; i++)
        {
            for (int j = i + 1; j < bucket.size(); j++)
            {
                int area_doubled = std::abs(cross_product(bucket[i], bucket[j]));
#ifdef DEBUG
                std::cout << "(" << bucket[i].first
                          << ", " << bucket[i].second
                          << ") X (" << bucket[j].first
                          << ", " << bucket[j].second
                          << ") = " << area_doubled
                          << "\n";
#endif
                if (area_doubled > max_area_doubled) max_area_doubled = area_doubled;
            }
        }
    }
    return max_area_doubled / 2;
}

int find_max_area_rectangle_naive(std::vector<point> const& points)
{
    if (points.size() < 4)
        return 0;

    int max_area = 0;
    for (auto const& p0 : points)
    {
        for (auto const& p1 : points)
        {
            if (p0 == p1)
                continue;

            for (auto const& p2 : points)
            {
                if (p0 == p2 || p1 == p2)
                    continue;

                if (scalar_product(p2 - p1, p1 - p0) != 0)
                    continue;

                point p3 = p2 - (p1 - p0);
                if (std::find(points.begin(), points.end(), p3) != points.end())
                {
                    int area = std::abs(cross_product(p2 - p1, p1 - p0));
                    if (area > max_area)
                        max_area = area;
                }
            }
        }
    }
    return max_area;
}

int find_max_area_rectangle(std::vector<point> const& points, Method method = Method::NAIVE)
{
    if (method == Method::NAIVE)
        return find_max_area_rectangle_naive(points);
    else
        return find_max_area_rectangle_opt(points);
}

#endif // MAX_AREA_RECTANGLE_H
