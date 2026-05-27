#ifndef LINALFIRSTLABA_GAUSS_HELP_FUNCTIONS_HPP
#define LINALFIRSTLABA_GAUSS_HELP_FUNCTIONS_HPP

#include "matrix.hpp"

int fillLinSis(Matrix* linSis, const Matrix* cfsA, const double* cfsB);

int subRow(Matrix* linSis, int rowNumb, int rowCfsNumb, int colFirstNumb, double cfs);
int cleanColumn(Matrix* linSis, int colCleanNumb);

int getResult(Matrix* linSis, double* res);
int getLResult(Matrix* linSis, double* res);

#endif //LINALFIRSTLABA_GAUSS_HELP_FUNCTIONS_HPP