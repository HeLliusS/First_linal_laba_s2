#include <iostream>
#include <ostream>

#include "Matrix.hpp"


Matrix::Matrix() : Matrix(3, 3) {}

Matrix::Matrix(int param) : Matrix(param, param) {}

Matrix::Matrix(int cols, int rows) {
    this->rows = rows;
    this->cols = cols;
    this->value = new double[rows * cols]();
}


void Matrix::setMatrix(const double value[]) {
    for (int numElem = 0; numElem < cols * rows; numElem++)
        this->value[numElem] = value[numElem];
}

void Matrix::setElem(int column, int row, double value) {
    this->value[row * cols + column] = value;
}


double *Matrix::getMatrix() const{
    return value;
}

double Matrix::getElem(int column, int row) const{
    return value[row * cols + column];
}

int Matrix::getCols() const {
    return this->cols;
}

int Matrix::getRows() const {
    return this->rows;
}


Matrix::~Matrix() {
    if (value != nullptr)
        delete[] value;

    value = nullptr;
}




