// src/ThermalSolver.h
#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <thread>
#include <mutex>
#include <omp.h> // Для OpenMP (опционально)

class ThermalSolver {
public:
    enum class BoundaryType {
        FIXED_TEMPERATURE,
        INSULATED
    };

    struct BoundaryCondition {
        int face; // 0: x=0, 1: x=nx-1, 2: y=0, 3: y=ny-1, 4: z=0, 5: z=nz-1
        BoundaryType type;
        double temperature = 0.0; // Используется только для FIXED_TEMPERATURE
    };

    // Конструктор: размеры сетки
    ThermalSolver(int nx, int ny, int nz);

    // Установка начального состояния
    void setInitialCondition(double initialTemp);
    void setInitialCondition(const std::vector<std::vector<std::vector<double>>>& initialField);

    // Добавление граничного условия
    void addBoundaryCondition(const BoundaryCondition& bc);

    // Выполнение одного шага итерации (Гаусс-Зейдель)
    void iterateStep();

    // Выполнение итераций до сходимости или макс. числа шагов
    void solve(int maxIterations = 1000, double tolerance = 1e-6);

    // Экспорт в CSV
    void exportToCSV(const std::string& filename) const;

    // Экспорт в VTK (структурированная сетка)
    void exportToVTK(const std::string& filename) const;

    // Получение текущего поля — НЕКОНСТАНТНАЯ версия (для тестов и модификации)
    std::vector<std::vector<std::vector<double>>>& getField() { return T; }

    // Получение текущего поля — КОНСТАНТНАЯ версия (для безопасного чтения)
    const std::vector<std::vector<std::vector<double>>>& getField() const { return T; }

    // Получение размеров
    int getNx() const { return nx; }
    int getNy() const { return ny; }
    int getNz() const { return nz; }

private:
    int nx, ny, nz;
    std::vector<std::vector<std::vector<double>>> T;      // Текущее поле температур
    std::vector<std::vector<std::vector<double>>> T_new;  // Для Якоби (не используется в Гауссе-Зейделе)
    std::vector<BoundaryCondition> boundaryConditions;

    // Применение граничных условий
    void applyBoundaryConditions();

    // Вычисление одного узла (для параллелизма)
    double computeNode(int i, int j, int k) const;

    // Проверка сходимости
    double computeResidual() const;
};
