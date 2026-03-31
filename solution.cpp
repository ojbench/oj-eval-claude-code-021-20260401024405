#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

struct Point {
    long long x, y;
    int id;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
        points[i].id = i;
    }

    // Sort points by x-coordinate
    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    long long count = 0;

    // For each pair of points that could be bottom-left and top-right corners
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long x1 = points[i].x;
            long long y1 = points[i].y;
            long long x2 = points[j].x;
            long long y2 = points[j].y;

            // Check if they can form a valid rectangle
            // (x1 < x2 already guaranteed by sorting)
            if (y1 >= y2) continue;

            // Now check if any other point lies inside or on the boundary
            // (excluding the two corners)
            bool valid = true;

            for (int k = 0; k < n; k++) {
                if (k == i || k == j) continue;

                long long px = points[k].x;
                long long py = points[k].y;

                // Check if point is inside or on boundary of rectangle
                if (px >= x1 && px <= x2 && py >= y1 && py <= y2) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                count++;
            }
        }
    }

    cout << count << endl;

    return 0;
}
