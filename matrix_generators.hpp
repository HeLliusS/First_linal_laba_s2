#ifndef LINALFIRSTLABA_MATRIX_GENERATORS_HPP
#define LINALFIRSTLABA_MATRIX_GENERATORS_HPP

#include "matrix.hpp"


void generateRandomMatrix(Matrix& A, int n, double low, double high, unsigned seed);

void generateRandomVector(double* b, int n, double low, double high, unsigned seed);

void generateHilbertMatrix(Matrix& H, int n);


void computeRHSFromTrueSolution(const Matrix& A, const double* x_true, double* b, int n);


#endif