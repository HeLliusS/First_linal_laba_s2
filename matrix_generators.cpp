#include "matrix_generators.hpp"

#include <random>
#include <cmath>


void generateRandomMatrix(Matrix& A, int n, double low, double high, unsigned seed) {
    int rowNumb = 0, colNumb = 0;
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(low, high);

    for (rowNumb = 0; rowNumb < n; rowNumb++) {
        for (colNumb = 0; colNumb < n; colNumb++) {
            double val = dist(gen);
            A.setElem(colNumb, rowNumb, val);
        }
    }
}

void generateRandomVector(double* b, int n, double low, double high, unsigned seed) {
    int elemNumb = 0;
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(low, high);

    for (elemNumb = 0; elemNumb < n; elemNumb++) {
        b[elemNumb] = dist(gen);
    }
}

void generateHilbertMatrix(Matrix& H, int n) {
    int rowNumb = 0, colNumb = 0;

    for (rowNumb = 0; rowNumb < n; rowNumb++) {
        for (colNumb = 0; colNumb < n; colNumb++) {
            double val = 1.0 / (rowNumb + colNumb + 1);
            H.setElem(colNumb, rowNumb, val);
        }
    }
}


void computeRHSFromTrueSolution(const Matrix& A, const double* x_true, double* b, int n) {
    int rowNumb = 0, colNumb = 0;

    for (rowNumb = 0; rowNumb < n; rowNumb++) {
        double sum = 0.0;
        for (colNumb = 0; colNumb < n; colNumb++) {
            sum += A.getElem(colNumb, rowNumb) * x_true[colNumb];
        }
        b[rowNumb] = sum;
    }
}



