#include <cstdio>
#include <algorithm>
#include <set>

using namespace std;

struct Point {
    int x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

Point points[200005];
int n;

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &points[i].x, &points[i].y);
    }

    sort(points, points + n);

    long long count = 0;

    for (int i = 0; i < n - 1; i++) {
        int y1 = points[i].y;
        set<int> y_set;

        for (int j = i + 1; j < n; j++) {
            int y2 = points[j].y;

            if (y1 < y2) {
                auto it = y_set.lower_bound(y1);
                if (it == y_set.end() || *it > y2) {
                    count++;
                }
            }

            y_set.insert(y2);
        }
    }

    printf("%lld\n", count);

    return 0;
}
