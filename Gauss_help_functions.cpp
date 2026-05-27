#include "Gauss_help_functions.hpp"
#include "matrix.hpp"


int fillLinSis(Matrix* linSis, const Matrix* cfsA, const double* cfsB) {
    int colNumb = 0, rowNumb = 0;

    for (rowNumb = 0; rowNumb < cfsA->getCols(); rowNumb++) {
        for (colNumb = 0; colNumb < cfsA->getRows(); colNumb++) {
            linSis->setElem(colNumb, rowNumb, cfsA->getElem(colNumb, rowNumb));
        }

        linSis->setElem(cfsA->getCols(), rowNumb, cfsB[rowNumb]);
    }

    return 0;
}


int subRow(Matrix* linSis, int rowNumb, int rowCfsNumb, int colFirstNumb, double cfs) {
    int colNumb = 0;

    for (colNumb = colFirstNumb; colNumb < linSis->getCols(); colNumb++) {
        linSis->setElem(colNumb, rowNumb, linSis->getElem(colNumb, rowNumb) - cfs * linSis->getElem(colNumb, rowCfsNumb));
    }

    return 0;
}

int cleanColumn(Matrix* linSis, int colCleanNumb) {
    int rowNumb = 0;
    double cfs = 0;

    for (rowNumb = colCleanNumb + 1; rowNumb < linSis->getRows(); rowNumb++) {
        cfs = linSis->getElem(colCleanNumb, rowNumb) / linSis->getElem(colCleanNumb, colCleanNumb);

        subRow(linSis, rowNumb, colCleanNumb, colCleanNumb, cfs);
    }

    return 0;
}


int getResult(Matrix* linSis, double* res) {
    int rowNumb = 0;
    int colNumb = 0;

    for (rowNumb = linSis->getRows() - 1; rowNumb >= 0; rowNumb--) {
        res[rowNumb] = linSis->getElem(linSis->getCols() - 1, rowNumb);

        for (colNumb = linSis->getCols() - 2; colNumb > rowNumb; colNumb--) {
            res[rowNumb] -= linSis->getElem(colNumb, rowNumb) * res[colNumb];
        }

        res[rowNumb] = res[rowNumb] / linSis->getElem(rowNumb, rowNumb);
    }

    return 0;
}

int getLResult(Matrix* linSis, double* res) {
    int rowNumb = 0;
    int colNumb = 0;

    for (rowNumb = 0; rowNumb < linSis->getRows(); rowNumb++) {
        res[rowNumb] = linSis->getElem(linSis->getCols() - 1, rowNumb);

        for (colNumb = 0; colNumb < rowNumb; colNumb++) {
            res[rowNumb] -= linSis->getElem(colNumb, rowNumb) * res[colNumb];
        }

        res[rowNumb] = res[rowNumb] / linSis->getElem(rowNumb, rowNumb);
    }

    return 0;
}

