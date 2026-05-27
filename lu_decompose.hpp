#ifndef LINALFIRSTLABA_LU_DECOMPOSE_HPP
#define LINALFIRSTLABA_LU_DECOMPOSE_HPP

#include "matrix.hpp"


int cleanColumnLU(Matrix* L, Matrix* U, int colCleanNumb);
int getLUMatrix(Matrix* L, Matrix* U);

int decomposeLUMatrix(const Matrix* cfsA, Matrix* L, Matrix* U);

int getLUResult(const Matrix* L, const Matrix* U, const double* cfsB, double* res);

#endif //LINALFIRSTLABA_LU_DECOMPOSE_HPP