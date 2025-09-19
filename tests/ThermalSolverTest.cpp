// tests/ThermalSolverTest.cpp
#include "ThermalSolver.h"
#include <gtest/gtest.h>

// Тест 1: Проверка фиксированной границы
TEST(ThermalSolverTest, FixedBoundaryCondition) {
    ThermalSolver solver(5, 5, 5);
    solver.setInitialCondition(25.0);
    solver.addBoundaryCondition({0, ThermalSolver::BoundaryType::FIXED_TEMPERATURE, 100.0});
    solver.iterateStep(); // После шага граница должна остаться 100

    EXPECT_DOUBLE_EQ(solver.getField()[0][2][2], 100.0);
}

// Тест 2: Проверка изоляции (градиент = 0)
TEST(ThermalSolverTest, InsulatedBoundaryCondition) {
    ThermalSolver solver(5, 5, 5);
    solver.setInitialCondition(25.0);
    solver.getField()[1][2][2] = 30.0; // Соседнее значение — теперь разрешено!
    solver.addBoundaryCondition({0, ThermalSolver::BoundaryType::INSULATED});
    solver.iterateStep();

    // После применения изоляции: T[0][2][2] == T[1][2][2]
    EXPECT_DOUBLE_EQ(solver.getField()[0][2][2], 30.0);
}

// Тест 3: Сходимость на одномерной задаче с известным решением
TEST(ThermalSolverTest, Convergence1D) {
    const int nx = 11, ny = 3, nz = 3;
    ThermalSolver solver(nx, ny, nz);
    solver.setInitialCondition(50.0);

    // Левая грань = 100, правая = 0, остальные изолированы → линейный профиль
    solver.addBoundaryCondition({0, ThermalSolver::BoundaryType::FIXED_TEMPERATURE, 100.0});
    solver.addBoundaryCondition({1, ThermalSolver::BoundaryType::FIXED_TEMPERATURE, 0.0});
    for (int face = 2; face <= 5; ++face)
        solver.addBoundaryCondition({face, ThermalSolver::BoundaryType::INSULATED});

    solver.solve(1000, 1e-8);

    // Проверка линейного профиля вдоль оси X
    for (int i = 0; i < nx; ++i) {
        double expected = 100.0 - i * (100.0 / (nx - 1));
        double actual = solver.getField()[i][1][1];
        EXPECT_NEAR(actual, expected, 1e-3) << "i = " << i;
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
