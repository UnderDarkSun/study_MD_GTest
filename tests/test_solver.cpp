#include <gtest/gtest.h>
#include <limits>
#include "QuadraticSolver.h"


// Пункт 3. Написать тест, который проверяет, что для уравнения x^2+1 = 0 корней нет (возвращается пустой массив).
// x^2 + 0*x + 1 = 0  =>  D = 0 - 4 = -4 < 0
TEST(SolveTest, NoRealRoots) {
    EXPECT_TRUE(solve(1.0, 0.0, 1.0).empty());
}

// Пункт 5. Написать тест, который проверяет, что для уравнения x^2-1 = 0 есть два корня кратности 1 (x1=1, x2=-1)
// x^2 - 1 = 0  =>  x1 = 1, x2 = -1
TEST(SolveTest, TwoDistinctRoots) {
    auto roots = solve(1.0, 0.0, -1.0);
    ASSERT_EQ(roots.size(), 2);
    // Сравниваем с учётом плавающей точки
    EXPECT_NEAR(roots[0], -1.0, 1e-9);
    EXPECT_NEAR(roots[1], 1.0, 1e-9);
}

// Пункт 7. Написать тест, который проверяет, что для уравнения x^2+2x+1 = 0 есть один корень кратности 2 (x1= x2 = -1)
// x^2 + 2x + 1 = 0  =>  (x+1)^2 = 0  =>  x = -1 (кратность 2)
TEST(SolveTest, OneDoubleRoot) {
    auto roots = solve(1.0, 2.0, 1.0);
    ASSERT_EQ(roots.size(), 1);
    EXPECT_NEAR(roots[0], -1.0, 1e-9);
}

// Пункт 9. Написать тест, который проверяет, что коэффициент a не может быть равен 0. В этом случае solve выбрасывает исключение.
// Примечание. Учесть, что a имеет тип double и сравнивать с 0 через == нельзя.
TEST(SolveTest, ThrowsWhenAIsZero) {
    EXPECT_THROW(solve(0.0, 2.0, 1.0), std::invalid_argument);
    // Проверим и очень маленькое a, которое считается нулём
    EXPECT_THROW(solve(1e-15, 2.0, 1.0), std::invalid_argument);
}

// Пункт 11. С учетом того, что дискриминант тоже нельзя сравнивать с 0 через знак равенства, подобрать такие коэффициенты квадратного уравнения для случая одного корня кратности 2, 
// чтобы дискриминант был отличный от нуля, но меньше заданного эпсилон. 
// Эти коэффициенты должны заменить коэффициенты в тесте из п. 7.
// a=1, b=0.0003, c=2e-8  =>  D = 1e-8 (|D| < EPS, но D != 0)
// Ожидаем, что реализация вернёт один корень x = -b/(2a) = -0.00015
TEST(SolveTest, NearZeroDiscriminantTreatedAsDoubleRoot) {
    auto roots = solve(1.0, 0.0003, 2e-8);
    ASSERT_EQ(roots.size(), 1);
    EXPECT_NEAR(roots[0], -0.00015, 1e-9);
}

// Пункт 13. Посмотреть, какие еще значения могут принимать числа типа double, кроме числовых, и написать тест с их использованием для всех коэффициентов. solve должен выбрасывать исключение. 
TEST(SolveTest, ThrowsOnNonFiniteInput) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    EXPECT_THROW(solve(nan, 0.0, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, nan, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, 0.0, nan), std::invalid_argument);
    EXPECT_THROW(solve(inf, 0.0, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, inf, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, 0.0, inf), std::invalid_argument);
    EXPECT_THROW(solve(-inf, 0.0, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, -inf, 1.0), std::invalid_argument);
    EXPECT_THROW(solve(1.0, 0.0, -inf), std::invalid_argument);
}