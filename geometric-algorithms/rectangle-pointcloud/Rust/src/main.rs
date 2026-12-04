// main.rs

use geovis::{find_rectangle_with_maximal_area_naive, Point};

fn main() {
    let mut points: Vec<Point> = Vec::new();
    points.push(Point::new(0, 0));
    points.push(Point::new(1, 0));
    points.push(Point::new(1, 1));
    points.push(Point::new(0, 1));

    let max_area = find_rectangle_with_maximal_area_naive(&points);
    println!("Max area: {max_area}");
}
