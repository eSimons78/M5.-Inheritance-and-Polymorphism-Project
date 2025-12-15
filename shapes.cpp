// main.cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

class BasicShape {
private:
    double area{};
    std::string name{};

public:
    virtual ~BasicShape() = default;

    double getArea() const { return area; }
    void setArea(double a) { area = a; }

    std::string getName() const { return name; }
    void setName(const std::string& n) { name = n; }

    virtual void calcArea() = 0; // pure virtual
};

class Circle : public BasicShape {
private:
    double xCenter{};
    double yCenter{};
    double radius{};

public:
    Circle(double x, double y, double r, const std::string& n = "Circle")
        : xCenter(x), yCenter(y), radius(r) {
        setName(n);
        calcArea();
    }

    void calcArea() override {
        const double pi = 3.14159265358979323846;
        setArea(pi * radius * radius);
    }

    double getXCenter() const { return xCenter; }
    double getYCenter() const { return yCenter; }
    double getRadius()  const { return radius; }
};

class Rectangle : public BasicShape {
private:
    double length{};
    double width{};

public:
    Rectangle(double l, double w, const std::string& n = "Rectangle")
        : length(l), width(w) {
        setName(n);
        calcArea();
    }

    void calcArea() override {
        setArea(length * width);
    }

    double getLength() const { return length; }
    double getWidth()  const { return width; }
};

class Square : public Rectangle {
private:
    double side{};

public:
    Square(double s, const std::string& n = "Square")
        : Rectangle(s, s), side(s) {
        setName(n); // store name in BasicShape variable
        // Uses Rectangle::calcArea() automatically
    }

    double getSide() const { return side; }
};

int main() {
    BasicShape* shapes[5];

    shapes[0] = new Rectangle(10.0, 4.5, "Rect A");
    shapes[1] = new Rectangle(3.2, 8.0, "Rect B");
    shapes[2] = new Circle(0.0, 0.0, 2.0, "Circle A");
    shapes[3] = new Circle(5.0, -1.0, 4.0, "Circle B");
    shapes[4] = new Square(6.0, "Square A");

    std::cout << std::fixed << std::setprecision(2);
    for (BasicShape* s : shapes) {
        std::cout << s->getName() << " area = " << s->getArea() << "\n";
    }

    for (BasicShape* s : shapes) {
        delete s;
    }

    return 0;
}
