//
// Created by nikla on 04.01.2024.
//

#ifndef PROJECT_CREATEPLOT_H
#define PROJECT_CREATEPLOT_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <filesystem>

#include "dataframe.h"
#include "supLibs/pbPlots.hpp"
#include "supLibs/supportLib.hpp"

// create the visual feedback of the program

// read the csv and create a list of points
PointList read_input(std::string filepath);

// read the shape csv, create a list of it
ShapeList read_shape(std::string filepath);

// draw the points seen in the plot (submethod for create_plot)
void drawPoint(double x, double y, RGBABitmapImageReference *imageReference, std::vector<double> xs, std::vector<double> ys);

// draw the png plot with its points, statistics and its grid
std::string create_plot(PointList pointList,std::vector<double> stats, int number);

// create a resulting .csv of our pointList after transforming it into the shape we want
void create_output(PointList pointList);

// get all the pngs and create a gif out of them
void create_gif(int numOfFrames);

#endif //PROJECT_CREATEPLOT_H
