#include <iostream>
#include <vector>
#include <cmath>
#include <random>

#include "dataframe.h"

// Point
// calculates the distance between a point object and a given point
double Point::getDistance(Point p) {
    return getDis(p, Point(x, y));
}

//#############################################################
// Line, Circle, Shape calculate Distances

// calculates the standard Distance between two points
double getDis(Point p1, Point p2) {
    return sqrt(pow((p1.getX()-p2.getX()),2) + pow((p1.getY()-p2.getY()),2));
}

// calculates the distance between a line object and a given point
double Line::getDistance(Point p) {
    // Formula: d = | AP x rv | / |rv|
    double distance, crossp, tempX, tempY;
    // AP
    tempX = p.getX()-point.getX();
    tempY = p.getY()-point.getY();

    // AP x rv, crossp
    tempX *= direction[1];
    tempY *= direction[0];
    crossp = tempX - tempY;

    // distance
    distance = crossp / sqrt(pow(direction[0], 2) + pow(direction[1], 2));

    return distance;
}

// calculates the distance between a circle object and a given point
double Circle::getDistance(Point p) {
    return (getDis(p, p1)-radius);
}

//##########################################################################
// Point List
// Print all Stats
void PointList::print_stats() {
    std::cout << "X mean: " << mean_x << std::endl;
    std::cout << "X SD: " << std_dev_x << std::endl;
    std::cout << "Y mean: " << mean_y << std::endl;
    std::cout << "Y SD: " << std_dev_y << std::endl;
    std::cout << "Pearson correlation: " << pearson_correlation << std::endl;
}

// Calculate the stats and return them
std::vector<double> PointList::calculateThemAll(){
    mean_x = calculate_mean_x();
    mean_y = calculate_mean_y();
    std_dev_x = calculate_std_dev_x();
    std_dev_y = calculate_std_dev_y();
    pearson_correlation = calculate_pearson_correlation();


    return {mean_x, mean_y, std_dev_x, std_dev_y, pearson_correlation};
}

// Calculate the mean of x
double PointList::calculate_mean_x() {
    double sum = 0.0;

    for (Point p : list) {
        sum += p.getX();
    }

    return sum / list.size();
}

// Calculate the standard deviation of y
double PointList::calculate_std_dev_x() {
    double sum = 0.0;

    for (Point p : list) {
        double diff = p.getX() - mean_x;
        sum += diff * diff;
    }

    return std::sqrt(sum / list.size());
}

// Calculate the mean of y
double PointList::calculate_mean_y() {
    double sum = 0.0;

    for (Point p : list) {
        sum += p.getY();
    }

    return sum / list.size();
}

// Calculate the standard deviation of y
double PointList::calculate_std_dev_y() {
    double sum = 0.0;

    for (Point p : list) {
        double diff = p.getY() - mean_y;
        sum += diff * diff;
    }

    return std::sqrt(sum / list.size());
}

// Calculate the Pearson Correlation
double PointList::calculate_pearson_correlation() {
    double sumXY = 0.0, sumX2 = 0.0, sumY2 = 0.0;

    for (Point p : list) {
        double diffX = p.getX() - mean_x;
        double diffY = p.getY() - mean_y;

        sumXY += diffX * diffY;
        sumX2 += diffX * diffX;
        sumY2 += diffY * diffY;
    }

    return sumXY / (std::sqrt(sumX2) * std::sqrt(sumY2));
}

// This function goes through each point of the list
// and calculates the shortest distance between it and the nearest shape.
void PointList::calcDistances(ShapeList shapeList){
    // calc every single
    for (int i = 0; i<list.size(); i++){
        double prevdistance = list[i].getPrevDistance();
        for (std::variant<Point, Line, Circle> obj : shapeList.getShapeList()){
            double newdistance = std::abs(std::visit(DistanceVisitor{list[i]}, obj));

            if (newdistance <= prevdistance)
                prevdistance = newdistance;

        }
        list[i].setPrevDistance(prevdistance);
    }
}

// This function selects random points and shakes them until it finds one, that fits the shape the same or better.
std::random_device rd;
PointList PointList::perturb(ShapeList shapeList) {
    // vals
    double movedPointx, movedPointy;
    int randomPointNumber;
    double randomShakeX, randomShakeY, randomTemp;
    PointList testList;

    for (int i=0; i<10000; i++) {
        // reset the testlist
        testList.setList(list);

        // a random number is generated to select the item from the list that we want to shake later
        std::mt19937 mt(rd());
        std::uniform_int_distribution<int> dist(0.0, list.size() - 1);
        randomPointNumber = dist(mt);

        // generate numbers that determine the direction and intensity of the shake
        std::uniform_real_distribution<double> shake(-3,3);
        randomShakeX = shake(mt);
        randomShakeY = shake(mt);

        std::uniform_real_distribution<double> am(0,1);
        randomTemp = am(mt);

        // get the test point we want to move
        Point pointoftest = testList.getPointByRow(randomPointNumber);

        // move it
        movedPointx = pointoftest.getX() + (randomShakeX * 0.2);
        movedPointy = pointoftest.getY() + (randomShakeY * 0.2);

        // apply the changes in our testlist
        testList.setValues(randomPointNumber, movedPointx, movedPointy);

        // test if the point matches the shape better now
        if (testList.fit(randomPointNumber, shapeList))
            return testList;

        // we also have to allow point changes that the fit would not accept in order to get the perfect result
        if(randomTemp < 0.001) {
            list[randomPointNumber].setPrevDistance(100);
            testList.fit(randomPointNumber, shapeList);
            return testList;
        }
    }

    // if we don't find a better fitting point, we return the previous testlist
    testList.setList(list);
    return testList;
}

// This function checks whether the distance between the point and the nearest shape decreases.
bool PointList::fit(int random, ShapeList shapeList){
    bool change = false;

    // get the prev shortest distance
    double prevdistance = list[random].getPrevDistance();

    // for every shape calc distance and get the smallest,
    // check whether the previous shortest distance has been exceeded
    for (std::variant<Point, Line, Circle> obj : shapeList.getShapeList()){
        // work with abs as the distance should not become negative
        double newdistance = std::abs(std::visit(DistanceVisitor{list[random]}, obj));

        if (newdistance <= prevdistance) {
            change = true;
            prevdistance = newdistance;
        }
    }

    // set new Distance
    list[random].setPrevDistance(prevdistance);
    return change;
}

// checks if the prevStats match the new Stats, if not the testlist is discarded
bool PointList::isErrorOk (std::vector<double> prevStats) {
    bool errorOk = true;
    std::vector<double> newStats = calculateThemAll();

    // for each statistic check if it matches the prev
    for (int i = 0; i < 5; ++i) {
        errorOk = errorOk && (int(prevStats[i] * 100) == int(newStats[i] * 100));
    }

    return errorOk;
}


