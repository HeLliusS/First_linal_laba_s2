#ifndef LINALFIRSTLABA_MATRIX_H
#define LINALFIRSTLABA_MATRIX_H


class Matrix {
private:
    double* value;
    int cols, rows;
public:
    Matrix(int cols, int rows);
    Matrix(int param);
    Matrix();




    void setMatrix(const double value[]);
    void setElem(int column, int row, double value);

    double* getMatrix() const;
    double getElem(int column, int row) const;
    int getCols() const;
    int getRows() const;

    ~Matrix();
};



#endif //LINALFIRSTLABA_MATRIX_H