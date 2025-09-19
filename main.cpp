#include "ThermalSolver.h"

int main() {
    const int nx = 50, ny = 50, nz = 50;

    ThermalSolver solver(nx, ny, nz);
    solver.setInitialCondition(20.0); // Начальная температура 20°C

    // Граничные условия: горячая грань x=0, холодная x=nx-1, остальные изолированы
    solver.addBoundaryCondition({0, ThermalSolver::BoundaryType::FIXED_TEMPERATURE, 100.0});
    solver.addBoundaryCondition({1, ThermalSolver::BoundaryType::FIXED_TEMPERATURE, 0.0});
    solver.addBoundaryCondition({2, ThermalSolver::BoundaryType::INSULATED});
    solver.addBoundaryCondition({3, ThermalSolver::BoundaryType::INSULATED});
    solver.addBoundaryCondition({4, ThermalSolver::BoundaryType::INSULATED});
    solver.addBoundaryCondition({5, ThermalSolver::BoundaryType::INSULATED});

    solver.solve(1000, 1e-5);

    solver.exportToCSV("temperature_field.csv");
    solver.exportToVTK("temperature_field.vtk");

    return 0;
}
