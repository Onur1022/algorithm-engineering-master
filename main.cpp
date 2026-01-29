#include "createplot.h"
#include "dataframe.h"
#include "supLibs/progressbar.hpp"
#include <random>
#include <chrono>
#include <omp.h>
#include <filesystem>
#include <limits>

//for days: -t 2-10:20:30
//module load opemnpi/4.0.3
//mpirun -np 480 ./programname

namespace fs = std::filesystem;

bool fileExists(std::string folder, std::string filename) {
    fs::path filePath = fs::path(folder) / filename;
    return fs::exists(filePath);
}

std::string selectInput(const std::string& folder) {
    std::string filename;
    std::cout << "Name of the desired file: " << folder << ": ";
    std::cin >> filename;

    if (fileExists(folder, filename)) {
        std::cout << filename << " exists in " << folder << std::endl;
        return filename;
    } else {
        std::cout << filename << " does not exist in " << folder << std::endl;
        return selectInput(folder);
    }
}

int main(int argc, char* argv[]){
//######################################################################################################################
// "Preprocessing"
    // settings
    int mainChoice, underChoice;
    std::string folder1 = "pattern", folder2 = "shape";
    std::string pattern = "Datasaurus_data.csv", shape = "bullseye.csv";
    int iterations = 100'000;
    int numofframes = 25;
    int aftercom = 3;
    int spread = 3;
    int threads = 1;
    double min_temp = 0.001;

    if (!fs::exists("result")) {
        if (fs::create_directory("result")) {
        }
    }


    std::cout << "\n" << "Welcome, please select your preferences or directly start with default settings";
    std::cout << "\n" << "It is strongly advised to read the README if you want to customize the program" << std::endl;

    do {
        std::cout << "\n" << "Menu:" << std::endl;
        std::cout << "1. Change the settings" << std::endl;
        std::cout << "2. View current selection" << std::endl;
        std::cout << "3. Run the program" << std::endl;
        std::cout << "Enter your Choice: ";
        std::cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                do {
                    std::cout << "\n" << "Undermenu:" << std::endl;
                    std::cout << "1. Select start pattern" << std::endl;
                    std::cout << "2. Select target shape" << std::endl;
                    std::cout << "3. Change number of iterations (int)" << std::endl;
                    std::cout << "4. Change number of frames (int)" << std::endl;
                    std::cout << "5. Change number of threads (int)" << std::endl;
                    std::cout << "6. Information about the values / how to use them" << std::endl;
                    std::cout << "7. Go back to upper menu" << std::endl;
                    std::cout << "Enter your Choice: ";
                    std::cin >> underChoice;
                    switch (underChoice) {
                        case 1:
                            pattern = selectInput(folder1);
                            break;
                        case 2:
                            shape = selectInput(folder2);
                            break;
                        case 3:
                            std::cout << "Desired iteration number: ";
                            std::cin >> iterations;

                            while (!std::cin.good())
                            {
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input, the value of this paramter is resetted to original" << std::endl;
                                numofframes = 100'000;
                            }
                            break;
                        case 4:
                            std::cout << "Desired frame number: ";
                            std::cin >> numofframes;
                            while (!std::cin.good())
                            {
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input, the value of this paramter is resetted to original" << std::endl;
                                numofframes = 25;
                            }
                            break;
                        case 5:
                            std::cout << "Desired thread number: ";
                            std::cin >> threads;
                            if (!std::cin.good())
                            {
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input, the value of this paramter is resetted to original";
                                threads = 2;
                            }
                            break;
                        case 6:
                            std::cout << "For help please consult our README.md" << std::endl;
                            break;
                        case 7:
                            break;
                        default:
                            std::cout << "Invalid choice. Please selected one of the options." << std::endl;
                            break;
                    }

                    //Failstate if the input has a character and cin freaks out
                    if (!std::cin.good())
                    {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        // Assign selection so cin doesn't search for a input forever
                        // thus creating an infinite loop
                        underChoice = 10;
                    }

                } while (underChoice != 7);
                break;
            case 2:
                std::cout << "\n" << "Start pattern: " << pattern << ", target shape: " << shape << std::endl;
                std::cout << "Iterations: " << iterations << ", Number of frames: " << numofframes << std::endl;
                std::cout << "Number of threads: " << threads << ", minimum temparature: " << min_temp << std::endl;
                break;
            case 3:
                std::cout << "Buckle up your seatbelts." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please selected one of the options." << std::endl;
                break;
        }

        //Failstate if the input has a character and cin freaks out
        if (!std::cin.good())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            // Assign invalid selection so cin doesn't search for a input forever
            // thus creating an infinite loop
            mainChoice = 5;
        }

    } while (mainChoice != 3);

    // start the timer
    auto start = std::chrono::high_resolution_clock::now();

    // read the input
    std::cout << "Reading Input: ";
    PointList globalList = read_input("pattern/" + pattern);
    std::cout << "success!" << std::endl;

    // read the shape it will near
    std::cout << "Reading Shape: ";
    ShapeList shapeList = read_shape("shape/" + shape);
    std::cout << "success!" << std::endl;

    // calculate the shortest distances between the shape and the calcDistances
    globalList.calcDistances(shapeList);

    //https://github.com/gipert/progressbar, free license
    //https://github.com/gipert/progressbar

    progressbar bar(numofframes);

//######################################################################################################################
// Starting the Algorithm
    std::cout << "Starting the process:" << std::endl;

    // PointLists for local and testing
    PointList localList, testList;
    localList = globalList;

    // Array of Point List for each Frame, to differentiate between the Algorithm and Producing the images/Gifs,
    // so we can parallelize the image process
    std::vector<PointList> savePL;

    // Calculate the initial statistics to reconcile and keep them constant later on
    std::vector<double> prevStats = localList.calculateThemAll();

    // In each iteration we look for a random point, shake it and see if it fits our shape better afterward.
    // If that's not the case, a new random point is selected.
    // The iteration ends when a point is found that could be approximated or none was found 10,000 times.
    // Then the next cycle for 'iterations' times.

    // No parallelization was performed in this step because the overhead on samples was so large,
    // that even with a point cloud of 10,000 points, the program ran significantly slower with
    // parallelization than without. (16 sec with 16 Cores, 6 sec with only one).

    for (int i = 0; i < iterations; i++ ) {
        // Call the Perturb function, it selects a point, shakes it until a better fit is found, like described above.
        testList = localList.perturb(shapeList);
        // Calculate the new Statistics
        testList.calculateThemAll();

        // Check whether the better fitting point does not change the statistics too much. If it doesn't then save it.
        if (testList.isErrorOk(prevStats))
            localList = testList;

        // Save the list so often that 'numofframes' images can be created at the end, and update the bar.
        if(i % (iterations / numofframes) == 0) {
            savePL.push_back(localList);
            bar.update();
        }
    }

    // Print out the time needed.
    auto endstart = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endstart - start);
    std::cout << std::endl << "Finished calculations in: " << duration.count()/1000.0 << " sec" << std::endl;

//######################################################################################################################
// Post Processing
// -> generate the images, output csv and gif
    std::cout << "Generating images: " << std::endl;

    // creating the images, only thing which showed a benefit from using parallel... from 5 sec to 1 sec at my PC
#pragma omp parallel for
    for (int i=0; i<numofframes; i++)
        create_plot(savePL[i], savePL[i].calculateThemAll(), (i) * 1000);

    // print the time needed
    auto end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - endstart);
    std::cout << "Finished generating images in: " << duration.count()/1000.0 << " sec" << std::endl;

    // output the resulting plotcreate_output(pointList);
    std::cout << "Generating CSV" << std::endl;
    create_output(localList);

    // create a gif out of all the resulting images
    std::cout << "Generating GIF" << std::endl;
    create_gif(numofframes);

    // end
    std::cout << "Program finished" << std::endl;

    return 0;
}

