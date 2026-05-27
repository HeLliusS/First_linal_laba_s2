#include "experiment_helpers.hpp"

#include <cmath>


double vectorLength(const double* vec, int n) {
    int elemNumb = 0;
    double sum = 0.0;
    double len = 0.0;

    for (elemNumb = 0; elemNumb < n; elemNumb++) {
        sum += vec[elemNumb] * vec[elemNumb];
    }
    len = sqrt(sum);
    return len;
}

double computeResidual(const Matrix& A, const double* x, const double* b, int n) {
    int rowNumb = 0, colNumb = 0;
    double residualLen = 0.0;

    double* Ax = new double[n];

    for (rowNumb = 0; rowNumb < n; rowNumb++) {
        Ax[rowNumb] = 0.0;
        for (colNumb = 0; colNumb < n; colNumb++) {
            Ax[rowNumb] += A.getElem(colNumb, rowNumb) * x[colNumb];
        }
        Ax[rowNumb] -= b[rowNumb];
    }

    residualLen = vectorLength(Ax, n);
    delete[] Ax;
    return residualLen;
}

double relativeError(const double* x, const double* x_true, int n) {
    double diffLen = 0.0;
    double trueLen = 0.0;
    int elemNumb = 0;

    double* diff = new double[n];

    for (elemNumb = 0; elemNumb < n; elemNumb++) {
        diff[elemNumb] = x[elemNumb] - x_true[elemNumb];
    }

    diffLen = vectorLength(diff, n);
    trueLen = vectorLength(x_true, n);
    delete[] diff;
    return diffLen / trueLen;
}


