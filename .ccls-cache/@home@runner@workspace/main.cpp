/*
  Basic Shapes Program (Abstract Class + Inheritance)
  Name: Marvin McCuller
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

using namespace std;

class BasicShape {
private:
    double area_;
    string name_;

public:
    BasicShape() : area_(0.0), name_("BasicShape") {}
    virtual ~BasicShape() = default;

    // Getters / Setters
    double getArea() const { return area_; }
    void setArea(double a) { area_ = a; }

    string getName() const { return name_; }
    void setName(const string& n) { name_ = n; }

    // Pure virtual
    virtual void calcArea() = 0;
};

class Circle : public BasicShape {
private:
    double xCenter_;
    double yCenter_;
    double radius_;

public:
    Circle(double x, double y, double r, const string& n = "Circle")
        : xCenter_(x), yCenter_(y), radius_(r) {
        setName(n);
        calcArea();
    }

    void calcArea() override {
        const double PI = acos(-1.0);
        setArea(PI * radius_ * radius_);
    }

    double getXCenter() const { return xCenter_; }
    double getYCenter() const { return yCenter_; }
    double getRadius() const { return radius_; }
};

class Rectangle : public BasicShape {
private:
    double length_;
    double width_;

public:
    Rectangle(double l, double w, const string& n = "Rectangle")
        : length_(l), width_(w) {
        setName(n);
        calcArea();
    }

    void calcArea() override {
        setArea(length_ * width_);
    }

    double getLength() const { return length_; }
    double getWidth() const { return width_; }
};

class Square : public Rectangle {
private:
    double side_;

public:
    Square(double s, const string& n = "Square")
        : Rectangle(s, s, n), side_(s) {
        // Rectangle constructor already set name + calculated area.
        // But instructions say Square should also call setName from BasicShape:
        setName(n);
    }

    double getSide() const { return side_; }
};

int main() {
    cout << fixed << setprecision(2);

    // Array of BasicShape pointers:
    const int SIZE = 5;
    BasicShape* shapes[SIZE];

    // Two Rectangles (unique properties + names)
    shapes[0] = new Rectangle(10.0, 4.5, "Rect A (10 x 4.5)");
    shapes[1] = new Rectangle(7.25, 3.0, "Rect B (7.25 x 3)");

    // Two Circles (unique properties + names)
    shapes[2] = new Circle(0.0, 0.0, 3.0, "Circle A (r=3)");
    shapes[3] = new Circle(2.5, -1.0, 5.5, "Circle B (r=5.5)");

    // One Square (unique property + name)
    shapes[4] = new Square(6.0, "Square (6 x 6)");

    cout << "----- Basic Shapes Test -----\n";
    for (int i = 0; i < SIZE; i++) {
        cout << shapes[i]->getName() << " | Area: " << shapes[i]->getArea() << "\n";
    }

    // Cleanup
    for (int i = 0; i < SIZE; i++) {
        delete shapes[i];
        shapes[i] = nullptr;
    }

    return 0;
}