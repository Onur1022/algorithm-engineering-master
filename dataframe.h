#ifndef PROJECT_DATAFRAME_H
#define PROJECT_DATAFRAME_H
#include <utility>
#include <vector>
#include <iostream>
#include <variant>

// class Point
class Point{
private:
    double x;
    double y;
    double prevdistance = 100;
public:
    // Constructor
    Point(double xCoord, double yCoord): x(xCoord), y(yCoord){};

    // Print the values
    void printIt() const{
        std::cout << x << " " << y << std::endl;
    }

    // Getter
    double getX() const{
        return x;
    }

    double getY() const{
        return y;
    }

    double getPrevDistance(){
        return prevdistance;
    }

    // Setter
    void setX(double value){
        x = value;
    }

    void setY(double value){
        y = value;
    }

    void setPrevDistance(double dis){
        prevdistance = dis;
    }

    double getDistance(Point p);
};

//##########################################################################
// Shapelist with shape objects
// getDistance funktion
double getDis(Point p1, Point p2);
double getDistance(Point p);

// class line for shape
class Line{
private:
    Point point;
    std::vector<double> direction;
public:
    Line(Point p1, Point p2) : point(p1){
        direction.push_back(p2.getX() - p1.getX());
        direction.push_back(p2.getY() - p1.getY());
    }

    double getDistance(Point p);
};

// class circle for shape
class Circle{
private:
    Point p1;
    double radius;
public:
    Circle(Point p, double r) : p1(p), radius(r){};

    double getDistance(Point p);
};

// class shapeList to save the different shapes in a list
class ShapeList{
private:
    std::vector<std::variant<Point, Line, Circle>> shapeList;
public:
    ShapeList(){};

    // returns the list saved in shape List
    std::vector<std::variant<Point, Line, Circle>> getShapeList(){
        return shapeList;
    }

    // adds a shape to the list
    void addShape(std::variant<Point, Line, Circle> obj) {
        shapeList.push_back(obj);
    }

};

//##########################################################################
// structure to get the right getDistance function
struct DistanceVisitor {
    const Point& point;

    DistanceVisitor(const Point& p) : point(p) {}

    template <typename T>
    double operator()(T& obj) {
        return obj.getDistance(point);
    }
};

//##########################################################################
// Point List
class PointList{
private:
    std::vector<Point> list;
    double mean_x, std_dev_x, mean_y, std_dev_y, pearson_correlation;

public:
    // constructor
    PointList()= default;

    // adds a Point to the List
    void addPoint(Point point){
        list.push_back(point);
    }

    // prints
    // for each obj point print the saved values
    void printAll(){
        for (Point p : list){
            p.printIt();
        }
    }
    void print_stats();

    // getter
    std::vector<Point> getList(){
        return list;
    }

    // setter
    void setList(std::vector<Point> ulist){
        list = ulist;
    }

    // calculating the statistics

    std::vector<double> calculateThemAll();
    double calculate_mean_x();
    double calculate_std_dev_x();
    double calculate_mean_y();
    double calculate_std_dev_y();
    double calculate_pearson_correlation();

    // functions to do the mathematical stuff

    void calcDistances(ShapeList shapeList);
    PointList perturb(ShapeList shapeList);
    bool fit(int random, ShapeList shape);
    bool isErrorOk(std::vector<double>prevStats);

    // returns a point by its row
    Point getPointByRow(int rowIndex) const{
        if (rowIndex >= 0 && rowIndex < list.size()) {
            return list[rowIndex];
        } else {
            // Handle an invalid row index, throw an exception
            std::cerr << "Invalid row index." << std::endl;
            return Point(0, 0);
        }
    }

    // sets the values of x and y of a given rowIndex number
    void setValues(int rowIndex, double x, double y) {
        if (rowIndex >= 0 && rowIndex < list.size()) {
            list[rowIndex].setX(x);
            list[rowIndex].setY(y);
        }
        else {
            // Handle an invalid row index, throw an exception
            std::cerr << "Invalid row index." << std::endl;
        }
    }
};



#endif //PROJECT_DATAFRAME_H
