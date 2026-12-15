// QuadraticSolver.cpp: определяет точку входа для приложения.
//

#include "QuadraticSolver.h"

using namespace std;

std::vector<double> solve(double a, double b, double c) 
{
    constexpr double EPS_A = 1e-12; // Порог для проверки a == 0
    constexpr double EPS_D = 1e-6;  // Порог для дискриминанта

    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c)) {
        throw std::invalid_argument("Coefficients must be finite numbers.");
    }
    if (std::abs(a) < EPS_A) {
        throw std::invalid_argument("Coefficient 'a' must not be zero.");
    }

    double D = b * b - 4 * a * c;

    if (std::abs(D) < EPS_D) {
        return { -b / (2 * a) };
    }
    if (D > 0) {
        double sqrtD = std::sqrt(D);
        return { (-b - sqrtD) / (2 * a), (-b + sqrtD) / (2 * a) };
    }
    return {};
}
