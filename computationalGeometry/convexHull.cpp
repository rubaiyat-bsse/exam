#include<bits/stdc++.h>
using namespace std;

/*
 1. Given directed line segments p0p1 and p0p2 determine whether p0p1
 is clockwise from p0p2 with respect to point p0?

 2. Given two line segments p0p1 and p1p2, if we traverse p0p1 and 
 p1p2, do we make a left turn at point p1?

 3. Do line segments p0p1 and p2p3 intersect?
*/

struct Point{
    double x;
    double y;
};

struct LineSegment{
    Point p1;
    Point p2;
};


double crossProduct(const Point& p1, const Point& p2){
    return p1.x*p2.y-p2.x*p1.y;
}

Point operator - (const Point& p1, const Point& p2){
    return {p1.x-p2.x, p1.y-p2.y};
}

/*
 1. if crossProduct(p1,p2) > 0; p1 is clockwise from p2
    if crossProduct(p1,p2) < 0; p1 is counterclockwise from p2

 2. if crossProduct(p2-p0, p1-p0) > 0; then we make a left turn at p1
    if crossProduct(p2-p0, p1-p0) < 0; then we make a right turn at p1
*/

bool isLeftTurn(const Point& p0, const Point& p1, const Point& p2){
    return crossProduct(p1 - p0, p2 - p0) > 0;
}

/*
bool isBoundingBoxStage_1(const LineSegment& l1, const LineSegment& l2){
    if( max(l1.p1.x, l1.p2.x) < min(l2.p1.x, l2.p2.x) ||
        min(l1.p1.x, l1.p2.x) > max(l2.p1.x, l2.p2.x) || 
        max(l1.p1.y, l1.p2.y) < min(l2.p1.y, l2.p2.y) ||
        min(l1.p1.y, l1.p2.y) > max(l2.p1.y, l2.p2.y)) return true;
    
    return false;
}

bool isIntersecting(const LineSegment& l1, const LineSegment& l2) {
    if (!isBoundingBoxStage_1(l1, l2)) return false;

    double cp1 = crossProduct(l2.p1 - l1.p2, l1.p1 - l1.p2);
    double cp2 = crossProduct(l2.p2 - l1.p2, l1.p1 - l1.p2);
    double cp3 = crossProduct(l1.p1 - l2.p2, l2.p1 - l2.p2);
    double cp4 = crossProduct(l1.p2 - l2.p2, l2.p1 - l2.p2);

    return (cp1 * cp2 <= 0) && (cp3 * cp4 <= 0);
}
*/
struct CompareY{
    bool operator()(const Point& a, const Point& b) const {
        if(a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    }
};

Point P0;

bool polarCmp(const Point& a, const Point& b){
    double cp = crossProduct(a - P0, b-P0);
    if(cp != 0) return cp > 0;

    double da = (a.x - P0.x)*(a.x - P0.x) + (a.y - P0.y)*(a.y - P0.y);
    double db = (b.x - P0.x)*(b.x - P0.x) + (b.y - P0.y)*(b.y - P0.y);
    return da < db;

}


stack<Point> GrahamScan(set<Point, CompareY> Q){
    vector<Point> points(Q.begin(), Q.end());
    stack<Point> S;

    P0 = points[0];

    sort(points.begin()+1, points.end(), polarCmp);

    S.push(points[0]);
    S.push(points[1]);
    S.push(points[2]);

    for(int i=3; i<points.size(); i++){
        while (S.size()>=2){
            Point top = S.top();
            S.pop();

            Point nextToTop = S.top();
            S.push(top);

            if(isLeftTurn(nextToTop, top, points[i])) break;
            S.pop();
        }
        S.push(points[i]);        
    }
    return S;
}

int main(){
    int n;
    cin >> n;

    set<Point, CompareY> points;
    for(int i = 0; i < n; i++){
        Point p;
        cin >> p.x >> p.y;
        points.insert(p);
    }

    if(points.size() < 3){
        cout << points.size()<< endl;
        for(const auto& p : points){
            cout << p.x << " " << p.y << endl;
        }
        return 0;
    }

    stack<Point> hullStack = GrahamScan(points);
    vector<Point> hull;
    while(!hullStack.empty()){
        hull.push_back(hullStack.top());
        hullStack.pop();
    }
    reverse(hull.begin(), hull.end());

    cout << hull.size() << "\n";
    for(const auto& p : hull){
        cout << p.x << " " << p.y << "\n";
    }

    return 0;
}





