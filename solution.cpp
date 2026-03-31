#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

struct Point {
    long long x, y;
    int idx;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
        points[i].idx = i;
    }

    // Sort points by x-coordinate
    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });

    long long count = 0;

    // For each starting point
    for (int i = 0; i < n; i++) {
        long long y1 = points[i].y;

        // Use a multiset to track y-coordinates of points we've seen
        multiset<long long> y_set;

        // For each potential endpoint
        for (int j = i + 1; j < n; j++) {
            long long y2 = points[j].y;

            // Check if they can form a valid rectangle
            if (y1 < y2) {
                // Check if any y-coordinate in y_set is in range [y1, y2]
                auto it = y_set.lower_bound(y1);
                if (it == y_set.end() || *it > y2) {
                    // No points in the rectangle, it's valid!
                    count++;
                }
            }

            // Add current point's y-coordinate to the set
            y_set.insert(y2);
        }
    }

    cout << count << endl;

    return 0;
}
