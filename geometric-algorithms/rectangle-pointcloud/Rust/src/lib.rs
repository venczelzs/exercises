use std::collections::HashMap;
use std::ops::Sub;

#[derive(Debug, PartialEq, Eq, Hash, Clone, Copy)]
pub struct Point(i32, i32);

impl Point {
    pub fn new(x: i32, y: i32) -> Point { Point(x, y) }
    pub fn x(&self) -> i32 { self.0 }
    pub fn y(&self) -> i32 { self.1 }
    pub fn scalar_product(&self, other: Point) -> i32 {
        self.0 * other.0 + self.1 * other.1
    }
    pub fn cross_product(&self, other: Point) -> i32 {
        self.0 * other.1 - self.1 * other.0
    }
}

impl Sub for Point {
    type Output = Point;
    fn sub(self, other: Self) -> Self::Output {
        Point(self.0 - other.0, self.1 - other.1)
    }
}

struct Segment<'a>(&'a Point, &'a Point);

impl<'a> Segment<'a> {
    fn length_squared(&self) -> i32 {
        let dx = self.0.x() - self.1.x();
        let dy = self.0.y() - self.1.y();
        dx*dx + dy*dy
    }
    fn double_midpoint(&self) -> Point {
        Point::new(self.0.x() + self.1.x(), self.0.y() + self.1.y())
    }
    fn cross_product(&self, other: &Self) -> i32 {
        let vx = self.0.x() - self.1.x();
        let vy = self.0.y() - self.1.y();
        let ux = other.0.x() - other.1.x();
        let uy = other.0.y() - other.1.y();
        vx * uy - ux * vy
    }
}

#[derive(Debug, PartialEq, Eq, Hash, Clone, Copy)]
struct Key(i32, Point);

pub fn find_rectangle_with_maximal_area_optimized(points: &Vec<Point>) -> i32 {
    if points.len() < 4 {
        return 0;
    }
    // Considerations: two lines segments make the two diagonals of a rectangle exactly when
    // a) they have the same length, and b) their midpoints coincide.
    // 1. iterate over each pair of points (p, q) and calculate
    //    - their distance
    //    - their midpoint
    // 2. maintain a HashMap that keeps track of each line segment indexed by a tuple of their
    //    length and modpoint.
    let mut buckets: HashMap<Key, Vec<Segment>> = HashMap::new();
    for i in 0..points.len() {
        for j in i+1..points.len() {
            let segment = Segment(&points[i], &points[j]);
            let key = Key(segment.length_squared(), segment.double_midpoint());
            let bucket = buckets.entry(key).or_insert(Vec::new());
            bucket.push(segment);
        }
    }
    // 3. iterate over each pair of segments in each entry in the HashMap buckets i.e., each bucket
    //    and calculate the double area of the respective rectangle (it is the double of the area
    //    because it is calculated as the cross product of the two diagonals which gives the double
    //    of the area.
    let mut max_double_area = 0;
    for bucket in buckets.iter() {
        for i in 0..bucket.1.len() {
            for j in i+1..bucket.1.len() {
                let r = &bucket.1[i];
                let s = &bucket.1[j];
                let double_area = r.cross_product(s);
                if double_area > max_double_area {
                    max_double_area = double_area;
                }
            }
        }
    }
    max_double_area / 2
}

pub fn find_rectangle_with_maximal_area_naive(points: &Vec<Point>) -> i32 {
    let mut max_area = 0;
    if points.len() < 4 {
        return max_area;
    }
    for p0 in points.iter() {
        for p1 in points.iter() {
            if p0 == p1 {
                continue;
            }
            for p2 in points.iter() {
                if p2 == p1 || p2 == p0 {
                    continue;
                }
                if (*p2 - *p1).scalar_product(*p1 - *p0) != 0 {
                    continue;
                }
                let p3 = *p2 - (*p1 - *p0);
                if let Some(_) = points.iter().find(|p| p.x() == p3.x() && p.y() == p3.y()) {
                    let area = ((*p1 - *p0).cross_product(p3 - *p0)).abs();
                    if area > max_area {
                        max_area = area;
                    }
                }
            }
        }
    }
    max_area
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn basic() -> () {
        let mut points: Vec<Point> = Vec::new();
        points.push(Point::new(0, 0));
        points.push(Point::new(1, 0));
        points.push(Point::new(1, 1));
        points.push(Point::new(0, 1));

        let max_area_naive = find_rectangle_with_maximal_area_naive(&points);
        assert_eq!(max_area_naive, 1);

        let max_area_opt = find_rectangle_with_maximal_area_optimized(&points);
        assert_eq!(max_area_opt, 1);
    }
}
