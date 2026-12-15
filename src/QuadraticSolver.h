#pragma once

#include <iostream>
#include <vector>

// Решение квадратного уравнения ax^2 + bx + c = 0.
// Возвращает вектор корней.
// Выбрасывает std::invalid_argument, если a == 0 или любой коэффициент не является конечным числом.
std::vector<double> solve(double a, double b, double c);