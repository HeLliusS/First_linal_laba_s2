#include "Gauss_method_with_main_elem.hpp"
#include "Gauss_help_functions.hpp"
#include "matrix.hpp"
#include <iostream>

int swapRows(Matrix* linSis, int rowFirst, int rowSecond) {
    int colNumb = 0;
    double temp = 0;

    for(colNumb = rowFirst; colNumb < linSis->getCols(); colNumb++) {
        temp = linSis->getElem(colNumb, rowFirst);
        linSis->setElem(colNumb, rowFirst, linSis->getElem(colNumb, rowSecond));
        linSis->setElem(colNumb, rowSecond, temp);
    }

    return 0;
}

int findGoodRow(Matrix* linSis, int rowNumb) {
    int rowCheckNumb = 0;

    for (rowCheckNumb = rowNumb + 1; rowCheckNumb < linSis->getRows(); rowCheckNumb++) {
        if (linSis->getElem(rowNumb, rowCheckNumb) > 0.0001 || linSis->getElem(rowNumb, rowCheckNumb) < -0.0001)
            return swapRows(linSis, rowNumb, rowCheckNumb);
    }

    return -1;
}


int GaussMethodWithMain(const Matrix* cfsA, const double* cfsB, double* res) {
    int rowNumb = 0;
    Matrix linSis(cfsA->getCols() + 1, cfsA->getRows());

    fillLinSis(&linSis, cfsA, cfsB);

    for(rowNumb = 0; rowNumb < linSis.getRows(); rowNumb++) {
        res[rowNumb] = 0.;
    }

    for (rowNumb = 0; rowNumb < linSis.getRows(); rowNumb++) {
        if (linSis.getElem(rowNumb, rowNumb) < 1e-12 && linSis.getElem(rowNumb, rowNumb) > -1e-12) {
            if (findGoodRow(&linSis, rowNumb) != 0)
                return -1;
        }

        cleanColumn(&linSis, rowNumb);
    }

    getResult(&linSis, res);

    return 0;
}