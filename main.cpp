#include <iostream>
#include <iomanip>
#include <chrono>

#include "matrix.hpp"
#include "matrix_generators.hpp"
#include "Gauss_method_without_main_elem.hpp"
#include "Gauss_method_with_main_elem.hpp"
#include "lu_decompose.hpp"
#include "experiment_helpers.hpp"

void experiment1() {
    int sizes[] = {100, 200, 500, 1000};
    int sizeCount = 4;
    int currentSize = 0;

    std::cout << "========== Experiment 4.1 ==========\n";
    std::cout << "| n | Gauss_no_pivot (ms) | Gauss_pivot (ms) | LU_total (ms) | LU_decomp (ms) | LU_solve (ms) |\n";
    std::cout << "|---|---------------------|------------------|---------------|----------------|---------------|\n";

    for (currentSize = 0; currentSize < sizeCount; currentSize++) {
        int n = sizes[currentSize];
        Matrix A(n, n);
        Matrix L(n, n), U(n, n);
        double* b = nullptr;
        double* x = nullptr;
        double* x_lu = nullptr;

        generateRandomMatrix(A, n, -1.0, 1.0, 42);
        b = new double[n];
        generateRandomVector(b, n, -1.0, 1.0, 123);
        x = new double[n];
        x_lu = new double[n];

        double time_gauss_no = 0.0, time_gauss_pivot = 0.0;
        double time_lu_total = 0.0, time_lu_decomp = 0.0, time_lu_solve = 0.0;


        auto start = std::chrono::high_resolution_clock::now();
        int statusNo = GaussMethodWithoutMain(&A, b, x);
        auto end = std::chrono::high_resolution_clock::now();
        time_gauss_no = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
        if (statusNo == -1) time_gauss_no = -1.0;


        start = std::chrono::high_resolution_clock::now();
        int statusPivot = GaussMethodWithMain(&A, b, x);
        end = std::chrono::high_resolution_clock::now();
        time_gauss_pivot = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
        if (statusPivot == -1) time_gauss_pivot = -1.0;

        start = std::chrono::high_resolution_clock::now();
        int statusLU = decomposeLUMatrix(&A, &L, &U);
        end = std::chrono::high_resolution_clock::now();
        time_lu_decomp = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
        if (statusLU == -1) time_lu_decomp = -1.0;

        start = std::chrono::high_resolution_clock::now();
        getLUResult(&L, &U, b, x_lu);
        end = std::chrono::high_resolution_clock::now();
        time_lu_solve = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
        if (statusLU == -1) time_lu_solve = -1.0;
        time_lu_total = (time_lu_decomp >= 0 && time_lu_solve >= 0) ? time_lu_decomp + time_lu_solve : -1.0;

        std::cout << "| " << n << " | ";
        if (time_gauss_no < 0) std::cout << "failed | ";
        else std::cout << std::fixed << std::setprecision(2) << time_gauss_no << " | ";
        if (time_gauss_pivot < 0) std::cout << "failed | ";
        else std::cout << time_gauss_pivot << " | ";
        if (time_lu_total < 0) std::cout << "failed | ";
        else std::cout << time_lu_total << " | ";
        if (time_lu_decomp < 0) std::cout << "failed | ";
        else std::cout << time_lu_decomp << " | ";
        if (time_lu_solve < 0) std::cout << "failed | ";
        else std::cout << time_lu_solve << " |\n";

        delete[] b;
        delete[] x;
        delete[] x_lu;
    }
}


void experiment2() {
    int n_fixed = 500;
    int k = 0;
    int ks[] = {1, 10, 100};
    int kCount = 3;
    int kIdx = 0;

    std::cout << "\n========== Experiment 4.2 ==========\n";
    Matrix A_fixed(n_fixed, n_fixed);
    generateRandomMatrix(A_fixed, n_fixed, -1.0, 1.0, 42);

    std::cout << "| k | Gauss_with_pivot (ms) | LU_total (ms) | LU_solve_all (ms) |\n";
    std::cout << "|---|-----------------------|---------------|-------------------|\n";

    for (kIdx = 0; kIdx < kCount; kIdx++) {
        k = ks[kIdx];
        double** b_list = new double*[k];
        double** x_list = new double*[k];
        int i = 0;

        for (i = 0; i < k; i++) {
            b_list[i] = new double[n_fixed];
            generateRandomVector(b_list[i], n_fixed, -1.0, 1.0, 123 + i);
            x_list[i] = new double[n_fixed];
        }

        auto start = std::chrono::high_resolution_clock::now();
        for (i = 0; i < k; i++) {
            GaussMethodWithMain(&A_fixed, b_list[i], x_list[i]);
        }
        auto end = std::chrono::high_resolution_clock::now();
        double time_gauss_k = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;


        Matrix L(n_fixed, n_fixed), U(n_fixed, n_fixed);
        start = std::chrono::high_resolution_clock::now();
        decomposeLUMatrix(&A_fixed, &L, &U);
        double time_lu_decomp_k = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start).count() / 1000.0;

        start = std::chrono::high_resolution_clock::now();
        for (i = 0; i < k; i++) {
            getLUResult(&L, &U, b_list[i], x_list[i]);
        }
        end = std::chrono::high_resolution_clock::now();
        double time_lu_solve_k = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
        double time_lu_total_k = time_lu_decomp_k + time_lu_solve_k;

        std::cout << "| " << k << " | " << std::fixed << std::setprecision(2) << time_gauss_k << " | "
                  << time_lu_total_k << " | " << time_lu_solve_k << " |\n";

        for (i = 0; i < k; i++) {
            delete[] b_list[i];
            delete[] x_list[i];
        }
        delete[] b_list;
        delete[] x_list;
    }
}


void experiment3() {
    const int hilbSizes[] = {5, 10, 15};
    int hilbCount = 3;
    int hilbIdx = 0;

    std::cout << "\n========== Experiment 4.3 ==========\n";
    std::cout << "| n | Method               | Relative error | Residual |\n";
    std::cout << "|---|----------------------|----------------|----------|\n";

    for (hilbIdx = 0; hilbIdx < hilbCount; hilbIdx++) {
        int n = hilbSizes[hilbIdx];
        Matrix H(n, n);
        generateHilbertMatrix(H, n);

        double* x_true = new double[n];
        int i = 0;
        for (i = 0; i < n; i++) x_true[i] = 1.0;

        double* b = new double[n];
        computeRHSFromTrueSolution(H, x_true, b, n);

        double* x_sol = new double[n];
        double rel_err = 0.0, res = 0.0;

        int status = GaussMethodWithoutMain(&H, b, x_sol);
        if (status == -1) {
            std::cout << "| " << n << " | Gauss (no pivot)     | failed          | failed |\n";
        } else {
            rel_err = relativeError(x_sol, x_true, n);
            res = computeResidual(H, x_sol, b, n);
            std::cout << "| " << n << " | Gauss (no pivot)     | " << std::scientific << std::setprecision(2) << rel_err
                      << " | " << res << " |\n";
        }

        status = GaussMethodWithMain(&H, b, x_sol);
        if (status == -1) {
            std::cout << "| " << n << " | Gauss (with pivot)   | failed          | failed |\n";
        } else {
            rel_err = relativeError(x_sol, x_true, n);
            res = computeResidual(H, x_sol, b, n);
            std::cout << "| " << n << " | Gauss (with pivot)   | " << std::scientific << std::setprecision(2) << rel_err
                      << " | " << res << " |\n";
        }

        Matrix L(n, n), U(n, n);
        status = decomposeLUMatrix(&H, &L, &U);
        if (status == -1) {
            std::cout << "| " << n << " | LU                   | failed          | failed |\n";
        } else {
            getLUResult(&L, &U, b, x_sol);
            rel_err = relativeError(x_sol, x_true, n);
            res = computeResidual(H, x_sol, b, n);
            std::cout << "| " << n << " | LU                   | " << std::scientific << std::setprecision(2) << rel_err
                      << " | " << res << " |\n";
        }

        delete[] x_true;
        delete[] b;
        delete[] x_sol;
    }
}


int main() {
    experiment1();
    experiment2();
    experiment3();
}