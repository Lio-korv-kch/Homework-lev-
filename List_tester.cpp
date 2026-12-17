#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "list_modifier.hpp"

TEST_CASE("Testing an empty list") {
    List<int> LIST;

    SUBCASE("Testing size()") {
        LIST.pop();
        CHECK(LIST.size() == 0);
    }

    SUBCASE("Testing empty()") {
        CHECK(LIST.empty() == true);
    }
}

TEST_CASE("Testing basic functions") {
    List<int> LIST;
    LIST.push_back(10);

    SUBCASE ("Basic_size_test") {
        CHECK(LIST.size() == 1);
    }

    SUBCASE ("Size after push_front()") {
        LIST.push_front(15);
        CHECK(LIST.size() == 2);
    }

    SUBCASE ("Size after push_back()") {
        LIST.push_back(15);
        CHECK(LIST.size() == 2);
    }

    SUBCASE ("Size after pop()") {
        LIST.pop();
        CHECK(LIST.size() == 0);
        CHECK(LIST.empty() == true);
    }

    SUBCASE ("Empty basic test") {
        LIST.push_front(15);
        CHECK(LIST.empty() == false);
    }

    SUBCASE ("Clear basic test") {
        LIST.push_front(15);
        LIST.clear();
        CHECK(LIST.size() == 0);
        CHECK(LIST.empty() == true);
    }

    SUBCASE ("Clear advansed test") {
        LIST.push_front(15);
        LIST.clear();
        LIST.push_front(15);
        LIST.push_front(15);
        LIST.push_front(15);
        LIST.push_front(15);
        CHECK(LIST.size() == 4);
        CHECK(LIST.empty() == false);
    }
}

TEST_CASE("Testing empty list") {
    List<int> LIST;

    SUBCASE ("pop") {
        LIST.pop();
        LIST.pop();
        LIST.pop();
        LIST.pop();
        LIST.pop();
        LIST.pop();
        CHECK(LIST.size() == 0);
        CHECK(LIST.empty() == true);
    }

    SUBCASE("pop after push_front & push_back") {
        LIST.push_front(1);
        LIST.push_back(2);
        LIST.push_front(3);
        LIST.push_back(4);

        CHECK(LIST.size() == 4);

        LIST.pop();
        LIST.pop();
        CHECK(LIST.size() == 2);

        LIST.clear();
        CHECK(LIST.size() == 0);
        CHECK(LIST.empty() == true);
    }
}
