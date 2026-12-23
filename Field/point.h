#ifndef POINT_H_
#define POINT_H_

class Point {
public:
    Point(int x, int y);
    int X() const;
    int Y() const;
    void ChangeCoordinates(int new_x, int new_y);
    int DistanceTo(const Point& other) const;
private:
    int x_;
    int y_;
};

#endif