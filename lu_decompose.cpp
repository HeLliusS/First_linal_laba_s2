#include <iostream>

#include "Gauss_help_functions.hpp"
#include "lu_decompose.hpp"
#include "matrix.hpp"

int cleanColumnLU(Matrix* L, Matrix* U, int colCleanNumb) {
    int rowNumb = 0;
    double cfs = 0;

    for (rowNumb = colCleanNumb + 1; rowNumb < U->getRows(); rowNumb++) {
        cfs = U->getElem(colCleanNumb, rowNumb) / U->getElem(colCleanNumb, colCleanNumb);

        L->setElem(colCleanNumb, rowNumb, cfs);

        subRow(U, rowNumb, colCleanNumb, colCleanNumb, cfs);
    }

    return 0;
}


int getLUMatrix(Matrix* L, Matrix* U) {
    int colNumb = 0;

    for (colNumb = 0; colNumb < U->getCols(); colNumb++) {
        if (U->getElem(colNumb, colNumb) < 1e-12 && U->getElem(colNumb, colNumb) > -1e-12)
            return -1;

        cleanColumnLU(L, U, colNumb);
    }

    return 0;
}


int decomposeLUMatrix(const Matrix* cfsA, Matrix* L, Matrix* U) {
    U->setMatrix(cfsA->getMatrix());

    int colNumb = 0, rowNumb = 0;

    for (colNumb = 0; colNumb < L->getCols(); colNumb++)
        for (rowNumb = 0; rowNumb < L->getRows(); rowNumb++)
            if (rowNumb == colNumb)
                L->setElem(colNumb, rowNumb, 1);
            else
                L->setElem(colNumb, rowNumb, 0);

    if (getLUMatrix(L, U) == -1)
        return -1;

    return 0;
}


int getLUResult(const Matrix* L, const Matrix* U, const double* cfsB, double* res) {
    Matrix linSis(L->getCols() + 1, L->getRows());

    fillLinSis(&linSis, L, cfsB);

    getLResult(&linSis, res);

    fillLinSis(&linSis, U, res);

    getResult(&linSis, res);

    return 0;
}

