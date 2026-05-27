#include "Gauss_method_without_main_elem.hpp"
#include "Gauss_help_functions.hpp"
#include "matrix.hpp"


int GaussMethodWithoutMain(const Matrix* cfsA, const double* cfsB, double* res) {
    int rowNumb = 0;
    Matrix linSis(cfsA->getCols() + 1, cfsA->getRows());

    fillLinSis(&linSis, cfsA, cfsB);

    for(rowNumb = 0; rowNumb < linSis.getRows(); rowNumb++) {
        res[rowNumb] = 0.;
    }

    for (rowNumb = 0; rowNumb < linSis.getRows(); rowNumb++) {
        if (linSis.getElem(rowNumb, rowNumb) < 0.0001 && linSis.getElem(rowNumb, rowNumb) > -0.0001) {
            return -1;
        }

        cleanColumn(&linSis, rowNumb);
    }

    getResult(&linSis, res);

    return 0;
}
