#ifndef LINALFIRSTLABA_GAUSS_METHOD_WITH_MAIN_ELEM_HPP
#define LINALFIRSTLABA_GAUSS_METHOD_WITH_MAIN_ELEM_HPP

#include "matrix.hpp"

int swapRows(Matrix* linSis, int rowFirst, int rowSecond);
int findGoodRow(Matrix* linSis, int rowNumb);

int GaussMethodWithMain(const Matrix* cfsA, const double* cfsB, double* res);

#endif //LINALFIRSTLABA_GAUSS_METHOD_WITH_MAIN_ELEM_HPP