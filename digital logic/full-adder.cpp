#include <iostream>
#include <utility>
#include <cstdlib>

// The three fundamental logic gates are : AND, OR, NOT. so we create all other operations with these
[[nodiscard]] constexpr bool xor_gate(bool a, bool b)
{
    return ((a | b) & !(a & b));
}

[[nodiscard]] constexpr std::pair<bool, bool> half_adder(bool a, bool b)
{
    return {xor_gate(a, b), (a & b)};
}

[[nodiscard]] constexpr std::pair<bool, bool> full_adder(bool a, bool b, bool c_in)
{
    auto [half_addition_1, carry_1] = half_adder(a, b);
    auto [half_addition_2, carry_2] = half_adder(half_addition_1, c_in);
    return {half_addition_2, (carry_1 | carry_2)};
}

[[nodiscard]] int test_xor()
{
    for (int i = 0; i < 4; i++)
    {
        bool a = (2 & i), b = (1 & i);

        bool result = xor_gate(a, b);
        bool expected = (a ^ b);

        if (result != expected)
        {
            std::cout << "Result didn't match the expected value for values (XOR): " << a << " " << b << "\n";
            std::cout << "Result: " << result << "\n";
            std::cout << "Expected: " << expected << "\n";
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

[[nodiscard]] int test_half_adder()
{
    for (int i = 0; i < 4; i++)
    {
        bool a = (2 & i), b = (1 & i);
        auto [half_addition, carry] = half_adder(a, b);

        int result = (carry << 1) | half_addition;
        int expected = a + b;

        if (result != expected)
        {
            std::cout << "Result didn't match the expected value for values (Half adder): " << a << " " << b << "\n";
            std::cout << "Result: " << result << "\n";
            std::cout << "Expected: " << expected << "\n";
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

[[nodiscard]] int test_full_adder()
{
    for (int i = 0; i < 8; i++)
    {
        bool a = (4 & i), b = (2 & i), c_in = (1 & i);
        auto [full_addition, carry] = full_adder(a, b, c_in);

        int result = (carry << 1) | full_addition;
        int expected = a + b + c_in;

        if (result != expected)
        {
            std::cout << "Result didn't match the expected value for values (Full adder): " << a << " " << b << " " << c_in << "\n";
            std::cout << "Result: " << result << "\n";
            std::cout << "Expected: " << expected << "\n";
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

int main()
{
    if (test_xor() != EXIT_SUCCESS)
        return EXIT_FAILURE;

    if (test_half_adder() != EXIT_SUCCESS)
        return EXIT_FAILURE;

    if (test_full_adder() != EXIT_SUCCESS)
        return EXIT_FAILURE;

    std::cout << "All tests passed!\n";
    return EXIT_SUCCESS;
}
