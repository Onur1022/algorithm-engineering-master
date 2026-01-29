//
// Created by nikla on 04.01.2024.
//

#include "createplot.h"

#define STB_IMAGE_IMPLEMENTATION
#include "supLibs/stb_image.h"
#include "supLibs/gif.h"

namespace fs = std::filesystem;

PointList read_input(std::string filepath) {
    // creating a filestream to the given input .csv
    std::ifstream file(filepath);

    // creating a pointList
    PointList pointList;

    // if there was an error, we stop the program
    if(!file.is_open()){
        throw std::runtime_error("The CSV input file could not be found!");
    }

    // getting the first line
    std::string line;
    std::getline(file, line);

    // a bool value to differentiate the subsequent procedure
    bool types = false;

    // There are two different representations of our .csv, we make sure that it reads them correctly.
    // Check whether there is a number or x in the header.
    if (line[0] == ','){
        // then the first line has no values but headings.
        types = true;
    }
    else{
        // then the first line has values and should save them correct
        std::stringstream ss0(line);
        std::string cell0;
        std::vector<double> row;

        // save x
        std::getline(ss0, cell0, ',');
        double buff = std::stod(cell0);
        row.push_back(buff);

        // save y
        std::getline(ss0, cell0, ',');
        buff = std::stod(cell0);
        row.push_back(buff);

        // add the point
        pointList.addPoint(Point(row[0], row[1]));
    }

    // get all rows
    while(std::getline(file, line)){
        std::vector<double> row;
        std::stringstream ss(line);
        std::string cell;

        // get the cols (between 2 and 3 values depending on the representation of the data)
        while(std::getline(ss, cell, ',')){
            double buff = std::stod(cell);
            row.push_back(buff);
        }

        // differentiate
        if (types)
            pointList.addPoint(Point(row[1], row[2]));
        else
            pointList.addPoint(Point(row[0], row[1]));
    }

    // close the file and give the PointList back
    file.close();
    return pointList;
}

ShapeList read_shape(std::string filepath){
    // creating a filestream for our shape .csv
    std::ifstream file(filepath);

    // creating the shapeList object
    ShapeList shapeList;

    // if file couldn't be found ...
    if(!file.is_open()){
        throw std::runtime_error("The CSV input file could not be found!");
    }

    // get the lines
    std::string line;
    std::getline(file, line);

    // Shapes have header given by our representation, so do nothing with the first line

    // read the lines of the csv
    while(std::getline(file, line)){
        std::vector<std::string> row;
        std::stringstream ss(line);
        std::string cell;

        // get the cols
        while(std::getline(ss, cell, ',')){
            row.push_back(cell);
        }
        // if the read object is a line
        if(row[0] == "line")
            shapeList.addShape(
                    Line(
                            Point(std::stod(row[1]), std::stod(row[2])),
                            Point(std::stod(row[3]), std::stod(row[4]))
                    )
            );
        // if the read object is a circle
        else if(row[0] == "circle")
            shapeList.addShape(
                    Circle(
                            Point(std::stod(row[1]), std::stod(row[2])),
                            std::stod(row[3])
                    )
            );

        // if the read object is a point
        else if (row[0] == "point")
            shapeList.addShape(
                    Point(std::stod(row[1]), std::stod(row[2])));

        // we don't know the object
        else
            throw std::runtime_error("An object described in your list does not meet our specified standards!");

        // of course there are many other objects that could be added to shapeList
    }

    // give the shapeList back
    return shapeList;
}

void drawPoint(double x, double y,RGBABitmapImageReference *imageReference, std::vector<double> xs, std::vector<double> ys){
    double x1 = MapXCoordinateAutoSettings(x, imageReference->image, &xs);
    double y1 = MapYCoordinateAutoSettings(y, imageReference->image, &ys);

    DrawFilledCircle(imageReference->image, x1, y1, 3, GetBlack());
}

std::string create_plot(PointList pointList,std::vector<double> stats, int number){
    // we use pbPlots.cpp/hpp and supportLib.cpp/hpp from
    // https://github.com/InductiveComputerScience/pbPlots/tree/v0.1.9.1?tab=readme-ov-file
    // license is free

    // create the image reference object and specify the minimum and maximum of the axis values to be drawn
    RGBABitmapImageReference *imageReference = CreateRGBABitmapImageReference();
    std::vector<double> xs = {0, 115};
    std::vector<double> ys = {0, 115};

    // settings, function can be read in the GitHub repo
    ScatterPlotSeries* series = GetDefaultScatterPlotSeriesSettings();
    series->xs = &xs;
    series->ys = &ys;
    series->color = GetBlack();
    series->lineThickness = 2;
    series->linearInterpolation = false;

    ScatterPlotSettings *settings = GetDefaultScatterPlotSettings();
    settings->width = 1200;
    settings->height = 800;
    settings->showGrid = true;
    settings->xMax = 10;
    settings->xMin = -10;
    settings->yMax = 10;
    settings->yMin = -10;

    // Convert the settings object because a vector list is required for series
    std::vector<ScatterPlotSeries*> seriestemp;
    seriestemp.push_back(series);

    // apply the setting onto the series
    settings->scatterPlotSeries = &seriestemp;

    // draw the plot
    StringReference err{};
    DrawScatterPlotFromSettings(imageReference, settings, &err);

    // Draw all the points into it
    for (Point p : pointList.getList())
        drawPoint(p.getX(), p.getY(), imageReference, xs, ys);

    // draw the stats
    std::wstring str = L"X Mean: " + std::to_wstring(stats[0]);
    std::wstring str2 = L"Y Mean: " + std::to_wstring(stats[1]);
    std::wstring str3 = L"X SD: " + std::to_wstring(stats[2]);
    std::wstring str4 = L"Y SD: " + std::to_wstring(stats[3]);
    std::wstring str5 = L"Corr.: " + std::to_wstring(stats[4]);

    std::vector<wchar_t> vec(str.begin(), str.end());
    std::vector<wchar_t> vec2(str2.begin(), str2.end());
    std::vector<wchar_t> vec3(str3.begin(), str3.end());
    std::vector<wchar_t> vec4(str4.begin(), str4.end());
    std::vector<wchar_t> vec5(str5.begin(), str5.end());

    DrawFilledRectangle(imageReference->image, 860, 90, 180, 110, GetWhite());
    DrawText(imageReference->image, 870, 100, &vec, GetBlack());
    DrawText(imageReference->image, 870, 120, &vec2, GetBlack());
    DrawText(imageReference->image, 870, 140, &vec3, GetBlack());
    DrawText(imageReference->image, 870, 160, &vec4, GetBlack());
    DrawText(imageReference->image, 870, 180, &vec5, GetBlack());

    // save the pngData
    std::vector<double> *pngData = ConvertToPNG(imageReference->image);

    // create the right name for the plot
    std::string filename = "result/plot" + std::to_string(number) + ".png";

    // create the png File
    WriteToFile(pngData, filename);

    // free the memory
    DeleteImage(imageReference->image);

    // return the filename to save for later
    return filename;
}

void create_output(PointList pointList){
    // create the file
    std::ofstream outputFile("result/result.csv");

    if (!outputFile.is_open()) {
        throw std::runtime_error("The output CSV could not be created!");;
    }

    // create the header
    outputFile << "x,y" << std::endl;

    // and write the points
    for (Point p : pointList.getList()) {
        outputFile << p.getX() << "," << p.getY() << std::endl;
    }

    // close the file
    outputFile.close();
}

void create_gif(int numofframes){
    // we use gif.h from: https://github.com/charlietangora/gif-h, license is free

    // settings for the gif, must match the width and height of the pngs!
    int width = 1200;
    int height = 800;
    int channels = 4;
    auto fileName = "result/animation.gif";
    int delay = 20;

    // start the writer
    GifWriter g;
    GifBegin(&g, fileName, width, height, delay);

    std::vector<std::string> pngNameList;

    // create the names of the files here because a passed list would be unordered due to parallelism,
    // but we need one sorted in ascending order for the gif
    for (int i=0; i<numofframes; i++)
        pngNameList.push_back("result/plot" + std::to_string(i*1000) + ".png");

    // for each png apply it to the gif
    for (std::string const& pngName : pngNameList){
        const char* filename = pngName.c_str();
        // read in the .png file
        unsigned char* pngData = stbi_load(filename, &width, &height, &channels, 0);

        // convert them to uint8 and pass them to the gif
        GifWriteFrame(&g, pngData, width, height, delay);
    }

    // end the writer
    GifEnd(&g);
}