#ifndef LINALFIRSTLABA_EXPERIMENT_HELPERS_HPP
#define LINALFIRSTLABA_EXPERIMENT_HELPERS_HPP

#include "matrix.hpp"


double vectorLength(const double* vec, int n);

double computeResidual(const Matrix& A, const double* x, const double* b, int n);

double relativeError(const double* x, const double* x_true, int n);


#endif