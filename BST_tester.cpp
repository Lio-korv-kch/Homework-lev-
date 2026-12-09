
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "BinaryTreee_mod.hpp"

TEST_CASE("Тестирование пустого дерева") {
    BinaryTree tree;

    SUBCASE("Пустое дерево не имеет листьев") {
        CHECK(tree.getLeaves().empty());
    }

    SUBCASE("Пустое дерево не имеет узлов с двумя детьми") {
        CHECK(tree.getFamily().empty());
    }
}

TEST_CASE("Тестирование дерева с одним элементом") {
    BinaryTree tree;
    tree.build({10});

    SUBCASE("Один элемент является листом") {
        std::vector<long long> expected = {10};
        CHECK(tree.getLeaves() == expected);
    }

    SUBCASE("Один элемент не имеет двух детей") {
        CHECK(tree.getFamily().empty());
    }

}

TEST_CASE("Тестирование стандартного дерева") {
    BinaryTree tree;
    tree.build({50, 30, 70, 20, 40, 60, 80});

    SUBCASE("Второй максимум") {
        CHECK(tree.get_sec_max() == 70);
    }

    SUBCASE("Поиск листьев") {
        std::vector<long long> expected = {20, 40, 60, 80};
        CHECK(tree.getLeaves() == expected);
    }

    SUBCASE("Поиск узлов с двумя детьми (family)") {
        std::vector<long long> expected = {50, 30, 70};
        CHECK(tree.getFamily() == expected);
    }
}

TEST_CASE("Тестирование дерева, где максимум имеет левого ребенка") {
    BinaryTree tree;
    tree.build({50, 30, 70, 80, 75});

    SUBCASE("Второй максимум находится в левом поддереве максимума") {
        CHECK(tree.get_sec_max() == 75);
    }

    SUBCASE("Листья") {
        std::vector<long long> expected = {30, 75};
        CHECK(tree.getLeaves() == expected);
    }

    SUBCASE("Узлы с двумя детьми") {
        std::vector<long long> expected = {50};
        CHECK(tree.getFamily() == expected);
    }
}

TEST_CASE("Тестирование дубликатов") {
    BinaryTree tree;
    tree.build({10, 10, 5, 15, 15, 10});

    SUBCASE("Дубликаты не ломают дерево") {
        std::vector<long long> expected = {5, 15};
        CHECK(tree.getLeaves() == expected);

        std::vector<long long> expected_family = {10};
        CHECK(tree.getFamily() == expected_family);

        CHECK(tree.get_sec_max() == 10);
    }
}
