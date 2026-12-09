#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "mother_stack.hpp"
#include <sstream>
#include <string>

TEST_CASE("Stack: Basic operations and state") {
    Stack<int> stack;

    SUBCASE("Empty stack initialization") {
        CHECK(stack.empty() == true);
        CHECK(stack.size() == 0);
    }

    SUBCASE("Push and size increase") {
        stack.push(10);
        CHECK(stack.empty() == false);
        CHECK(stack.size() == 1);
        CHECK(stack.top() == 10);

        stack.push(20);
        CHECK(stack.size() == 2);
        CHECK(stack.top() == 20);
    }

    SUBCASE("Pop decreases size and removes last element") {
        stack.push(1);
        stack.push(2);

        stack.pop();
        CHECK(stack.size() == 1);
        CHECK(stack.top() == 1);

        stack.pop();
        CHECK(stack.size() == 0);
        CHECK(stack.empty() == true);
    }

    SUBCASE("Pop on empty stack does not crash") {
        stack.pop();
        CHECK(stack.empty() == true);
    }

    SUBCASE("Clear method empties the stack") {
        stack.push(1);
        stack.push(2);
        stack.push(3);

        stack.clear();
        CHECK(stack.empty() == true);
        CHECK(stack.size() == 0);
    }
}

TEST_CASE("Stack: Contains method") {
    Stack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    SUBCASE("Contains existing elements") {
        CHECK(stack.contains(10) == true);
        CHECK(stack.contains(20) == true);
        CHECK(stack.contains(30) == true);
    }

    SUBCASE("Does not contain missing elements") {
        CHECK(stack.contains(40) == false);
        CHECK(stack.contains(0) == false);
    }

    SUBCASE("Contains on empty stack") {
        Stack<int> empty_stack;
        CHECK(empty_stack.contains(10) == false);
    }
}

TEST_CASE("Stack: Reverse method") {
    Stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    SUBCASE("Reverse changes the top element") {
        CHECK(stack.top() == 3);
        stack.reverse();
        CHECK(stack.top() == 1);
    }

    SUBCASE("Reverse on empty stack does not crash") {
        Stack<int> empty_stack;
        empty_stack.reverse();
        CHECK(empty_stack.empty() == true);
    }
}

TEST_CASE("Stack: Power of two check (top_is_power_of_two)") {
    Stack<int> stack;

    SUBCASE("Returns true for powers of two") {
        stack.push(1); CHECK(stack.top_is_power_of_two() == true);
        stack.push(2); CHECK(stack.top_is_power_of_two() == true);
        stack.push(4); CHECK(stack.top_is_power_of_two() == true);
        stack.push(1024); CHECK(stack.top_is_power_of_two() == true);
    }

    SUBCASE("Returns false for non-powers of two") {
        stack.push(3); CHECK(stack.top_is_power_of_two() == false);
        stack.push(5); CHECK(stack.top_is_power_of_two() == false);
        stack.push(100); CHECK(stack.top_is_power_of_two() == false);
    }

    SUBCASE("Returns false for zero and negative numbers") {
        stack.push(0); CHECK(stack.top_is_power_of_two() == false);
        stack.push(-2); CHECK(stack.top_is_power_of_two() == false);
        stack.push(-8); CHECK(stack.top_is_power_of_two() == false);
    }

    SUBCASE("Returns false on empty stack") {
        CHECK(stack.top_is_power_of_two() == false);
    }
}

TEST_CASE("Stack: Print method") {
    Stack<int> stack;

    SUBCASE("Print empty stack") {
        std::stringstream ss;
        stack.print(ss);
        CHECK(ss.str() == "");
    }

    SUBCASE("Print elements in LIFO order (top to bottom)") {
        stack.push(10);
        stack.push(20);
        stack.push(30);

        std::stringstream ss;
        stack.print(ss);
        CHECK(ss.str() == "30, 20, 10");
    }
}
