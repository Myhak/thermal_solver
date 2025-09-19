// src/ThermalSolver.cpp
#include "ThermalSolver.h"
#include <cmath>
#include <algorithm>
#include <iomanip>

ThermalSolver::ThermalSolver(int nx, int ny, int nz)
    : nx(nx), ny(ny), nz(nz),
      T(nx, std::vector<std::vector<double>>(ny, std::vector<double>(nz, 0.0))),
      T_new(nx, std::vector<std::vector<double>>(ny, std::vector<double>(nz, 0.0))) {}

void ThermalSolver::setInitialCondition(double initialTemp) {
    for (int i = 0; i < nx; ++i)
        for (int j = 0; j < ny; ++j)
            for (int k = 0; k < nz; ++k)
                T[i][j][k] = initialTemp;
}

void ThermalSolver::setInitialCondition(const std::vector<std::vector<std::vector<double>>>& initialField) {
    T = initialField;
}

void ThermalSolver::addBoundaryCondition(const BoundaryCondition& bc) {
    boundaryConditions.push_back(bc);
}

void ThermalSolver::applyBoundaryConditions() {
    for (const auto& bc : boundaryConditions) {
        switch (bc.face) {
            case 0: // x=0
                for (int j = 0; j < ny; ++j)
                    for (int k = 0; k < nz; ++k) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[0][j][k] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[0][j][k] = T[1][j][k]; // Нулевой градиент
                    }
                break;
            case 1: // x=nx-1
                for (int j = 0; j < ny; ++j)
                    for (int k = 0; k < nz; ++k) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[nx-1][j][k] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[nx-1][j][k] = T[nx-2][j][k];
                    }
                break;
            case 2: // y=0
                for (int i = 0; i < nx; ++i)
                    for (int k = 0; k < nz; ++k) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[i][0][k] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[i][0][k] = T[i][1][k];
                    }
                break;
            case 3: // y=ny-1
                for (int i = 0; i < nx; ++i)
                    for (int k = 0; k < nz; ++k) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[i][ny-1][k] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[i][ny-1][k] = T[i][ny-2][k];
                    }
                break;
            case 4: // z=0
                for (int i = 0; i < nx; ++i)
                    for (int j = 0; j < ny; ++j) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[i][j][0] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[i][j][0] = T[i][j][1];
                    }
                break;
            case 5: // z=nz-1
                for (int i = 0; i < nx; ++i)
                    for (int j = 0; j < ny; ++j) {
                        if (bc.type == BoundaryType::FIXED_TEMPERATURE)
                            T[i][j][nz-1] = bc.temperature;
                        else if (bc.type == BoundaryType::INSULATED)
                            T[i][j][nz-1] = T[i][j][nz-2];
                    }
                break;
        }
    }
}

double ThermalSolver::computeNode(int i, int j, int k) const {
    double sum = 0.0;
    int count = 0;

    if (i > 0)   { sum += T[i-1][j][k]; ++count; }
    if (i < nx-1) { sum += T[i+1][j][k]; ++count; }
    if (j > 0)   { sum += T[i][j-1][k]; ++count; }
    if (j < ny-1) { sum += T[i][j+1][k]; ++count; }
    if (k > 0)   { sum += T[i][j][k-1]; ++count; }
    if (k < nz-1) { sum += T[i][j][k+1]; ++count; }

    return count > 0 ? sum / count : T[i][j][k];
}

void ThermalSolver::iterateStep() {
    // Используем Гаусс-Зейдель: обновляем на месте
    double max_diff = 0.0;

    for (int i = 1; i < nx - 1; ++i) {
        for (int j = 1; j < ny - 1; ++j) {
            for (int k = 1; k < nz - 1; ++k) {
                double old_val = T[i][j][k];
                T[i][j][k] = computeNode(i, j, k);
                double diff = std::abs(T[i][j][k] - old_val);
                if (diff > max_diff) max_diff = diff;
            }
        }
    }

    applyBoundaryConditions();
}

void ThermalSolver::solve(int maxIterations, double tolerance) {
    for (int iter = 0; iter < maxIterations; ++iter) {
        iterateStep();
        double residual = computeResidual();
        if (residual < tolerance) {
            std::cout << "Сошлось за " << iter + 1 << " итераций. Остаток: " << residual << std::endl;
            return;
        }
    }
    std::cout << "Не сошлось за " << maxIterations << " итераций. Последний остаток: " << computeResidual() << std::endl;
}

double ThermalSolver::computeResidual() const {
    double max_diff = 0.0;
    for (int i = 1; i < nx - 1; ++i) {
        for (int j = 1; j < ny - 1; ++j) {
            for (int k = 1; k < nz - 1; ++k) {
                double computed = computeNode(i, j, k);
                double diff = std::abs(T[i][j][k] - computed);
                if (diff > max_diff) max_diff = diff;
            }
        }
    }
    return max_diff;
}

void ThermalSolver::exportToCSV(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл для записи: " << filename << std::endl;
        return;
    }

    file << "i,j,k,Temperature\n";
    for (int i = 0; i < nx; ++i)
        for (int j = 0; j < ny; ++j)
            for (int k = 0; k < nz; ++k)
                file << i << "," << j << "," << k << "," << T[i][j][k] << "\n";

    file.close();
    std::cout << "Экспорт в CSV завершен: " << filename << std::endl;
}

void ThermalSolver::exportToVTK(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл для записи: " << filename << std::endl;
        return;
    }

    file << "# vtk DataFile Version 3.0\n";
    file << "Thermal Field Export\n";
    file << "ASCII\n";
    file << "DATASET STRUCTURED_POINTS\n";
    file << "DIMENSIONS " << nx << " " << ny << " " << nz << "\n";
    file << "ORIGIN 0 0 0\n";
    file << "SPACING 1 1 1\n";
    file << "POINT_DATA " << nx * ny * nz << "\n";
    file << "SCALARS Temperature double 1\n";
    file << "LOOKUP_TABLE default\n";

    for (int k = 0; k < nz; ++k)
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i)
                file << std::setprecision(6) << T[i][j][k] << "\n";

    file.close();
    std::cout << "Экспорт в VTK завершен: " << filename << std::endl;
}