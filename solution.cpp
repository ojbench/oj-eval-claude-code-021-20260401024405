#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    long long x, y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
    }

    // Sort points by x-coordinate
    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });

    long long count = 0;

    // For each pair of points that could be bottom-left and top-right corners
    for (int i = 0; i < n - 1; i++) {
        long long x1 = points[i].x;
        long long y1 = points[i].y;

        // Find minimum y among points to the right
        long long min_y_right = points[i + 1].y;
        long long max_y_right = points[i + 1].y;

        for (int j = i + 1; j < n; j++) {
            long long x2 = points[j].x;
            long long y2 = points[j].y;

            // Update min/max for pruning
            if (y2 < min_y_right) min_y_right = y2;
            if (y2 > max_y_right) max_y_right = y2;

            // Check if they can form a valid rectangle
            if (y1 >= y2) continue;

            // Early pruning: if there are many points in between, likely blocked
            int num_between = j - i - 1;
            if (num_between == 0) {
                // No points in between, this is valid
                count++;
                continue;
            }

            // Check if any point between indices i+1 and j-1 has y in [y1, y2]
            bool valid = true;

            for (int k = i + 1; k < j; k++) {
                long long py = points[k].y;
                if (py >= y1 && py <= y2) {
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
