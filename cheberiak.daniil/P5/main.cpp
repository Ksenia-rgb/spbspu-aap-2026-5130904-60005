#include <iostream>
#include <cmath>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "complexquad.hpp"

namespace cheberiak {
    void printFigureInfo(const Shape& figure, double &total_Area){
        std::cout<<"    1)square: "<<figure.getArea()<<std::endl;
        total_Area+=figure.getArea();
        auto totalFrame = figure.getFrameRect();
        std::cout<<"    2)bounding rectangle: "<<std::endl;
        std::cout<<"    bounding rectangle`s width: "<<totalFrame.width<<std::endl;
        std::cout<<"    bounding rectangle`s height: "<<totalFrame.height<<std::endl;
        std::cout<<"    bounding rectangle`s coordinates: {"<<totalFrame.pos.x<<", "<<totalFrame.pos.y<<"}"<<std::endl;
    }

    void getTotalFrameRect(Shape* figures[], const size_t count) {
        rectangle_t frame = figures[0]->getFrameRect();
        double X_max=frame.pos.x + frame.width / 2;
        double X_min=frame.pos.x - frame.width / 2;
        double Y_max=frame.pos.y + frame.height / 2;
        double Y_min=frame.pos.y - frame.height / 2;
        for (size_t i=1; i<count; i++) {
            frame = figures[i]->getFrameRect();
            X_max=fmax(X_max, frame.pos.x + frame.width / 2);
            X_min=fmin(X_min, frame.pos.x - frame.width / 2);
            Y_max=fmax(Y_max, frame.pos.y + frame.height / 2);
            Y_min=fmin(Y_min, frame.pos.y - frame.height / 2);
        }
        double TotalFrameRect_X = X_max-X_min;
        double TotalFrameRect_Y=Y_max-Y_min;
        std::cout<<"general rectangle: "<<std::endl;
        std::cout<<"    general rectangle's width: "<<TotalFrameRect_X<<std::endl;
        std::cout<<"    general rectangle's height: "<<TotalFrameRect_Y<<std::endl;
        std::cout<<"    general rectangle's height coordinates: {"<<(X_max+X_min)/2<<", "<<(Y_max+ Y_min)/2<<"}"<<std::endl;
    }

    void printFiguresInfo(Shape* figures[], double &total_Area, const size_t count) {
        total_Area=0.0;
        const char* names[] = {"Rectangle", "Xquare", "Complexquad"};
        for (size_t i=0; i<count; i++) {
            std::cout<<""<<names[i]<<std::endl;
            printFigureInfo(*figures[i], total_Area);
        }
        std::cout<<"total square: "<<total_Area<<std::endl;
        getTotalFrameRect(figures, count);
    }

    void scaleAll(Shape* figures[], const size_t count, const point_t point, const double k) {
        for (size_t i=0; i<count; i++) {
            auto frameBefore = figures[i]->getFrameRect();
            figures[i]->scale(k);
            auto frameAfter = figures[i]->getFrameRect();
            double dx = point.x-(point.x-frameBefore.pos.x)*k-frameAfter.pos.x;
            double dy = point.y-(point.y-frameBefore.pos.y)*k-frameAfter.pos.y;
            figures[i]->move(dx, dy);
        }
    }
}
int main() {
    constexpr int SUCCESS = 0;
    constexpr int INPUT_ERROR = 1;
    constexpr int INVALID_ARGUMENT = 2;

    cheberiak::rectangle rect(4.0, 3.0, {2.0, 5.0});
    cheberiak::xquare square(2.0, {1.0, 1.0});
    cheberiak::complexquad quad(
        {0.0, 0.0},
        {4.0, 4.0},
        {0.0, 4.0},
        {4.0, 0.0}
    );
    cheberiak::Shape* figures[]={&rect, &square, &quad};
    constexpr size_t count_figures=3;
    double total_Area=0.0;
    try {
        cheberiak::printFiguresInfo(figures, total_Area, count_figures);
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        return INVALID_ARGUMENT;
    }
    std::cout << "------------------------------------------------------------" << std::endl;
    double move_X, move_Y, k;
    std::cout << "X-coordinate of the scaling point: ";
    std::cin >> move_X;
    std::cout << "Y-coordinate of the scaling point: ";
    std::cin >> move_Y;
    std::cout << "Scaling factor: ";
    std::cin >> k;
    if (std::cin.fail()) {
        std::cerr << "Invalid input\n";
        return INPUT_ERROR;
    }
    try {
        cheberiak::scaleAll(figures, count_figures, {move_X, move_Y}, k);
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        return INPUT_ERROR;
    }
    try {
        cheberiak::printFiguresInfo(figures, total_Area, count_figures);
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        return INVALID_ARGUMENT;
    }
    return SUCCESS;
}
