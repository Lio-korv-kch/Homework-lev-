#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Heap_mod.hpp"

TEST_CASE("Basic states (Empty, Size, Top)") {
    MaxHeap heap;

    SUBCASE("Heap initialization") {
        CHECK(heap.size() == 0);
        CHECK(heap.empty() == true);
    }

    SUBCASE("Top() on empty heap") {
        CHECK(heap.top() == 0);
    }

    SUBCASE("Basic functions after insert()") {
        heap.insert(10);
        CHECK(heap.size() == 1);
        CHECK(heap.top() == 10);
        CHECK(heap.empty() == false);
    }

    SUBCASE("Basic top check (after top())") {
        heap.insert(25);
        heap.insert(20);
        heap.insert(1);
        CHECK(heap.size() == 3);
        CHECK(heap.empty() == false);
        CHECK(heap.top() == 25);

        heap.pop();
        CHECK(heap.size() == 2);
        CHECK(heap.empty() == false);
        CHECK(heap.top() == 20);
    }
}

TEST_CASE("Input and MaxHeap special heap functions (insert, HealUp)") {
    SUBCASE("Top after input (growing)") {
        MaxHeap heap;
        heap.insert(10);
        CHECK(heap.top() == 10);
        heap.insert(15);
        CHECK(heap.top() == 15);
        heap.insert(20);
        CHECK(heap.top() == 20);
        heap.insert(25);
        CHECK(heap.top() == 25);
    }

    SUBCASE("Top after input (lessening)") {
        MaxHeap heap;
        heap.insert(25);
        CHECK(heap.top() == 25);
        heap.insert(20);
        CHECK(heap.top() == 25);
        heap.insert(15);
        CHECK(heap.top() == 25);
        heap.insert(10);
        CHECK(heap.top() == 25);
    }

    SUBCASE("Top after input (negative numbers)") {
        MaxHeap heap;
        heap.insert(-25);
        heap.insert(-20);
        heap.insert(-1);
        CHECK(heap.top() == -1);
    }
}

TEST_CASE("Pop tests (pop, HealDamage)") { à
    SUBCASE("Pop on empty heap does not crash") {
        MaxHeap heap;
        CHECK(heap.empty() == true);
        CHECK(heap.size() == 0);
        CHECK_NOTHROW(heap.pop());
        CHECK(heap.empty() == true);
        CHECK(heap.size() == 0);
    }
}

TEST_CASE("MaxHeap: Multiple pop and pointer reassignment") {
    MaxHeap heap;
    long long values[] = {50, 30, 70, 20, 40, 60, 80, 10};
    for (long long v : values) {
        heap.insert(v);
    }

    REQUIRE(heap.size() == 8);
    CHECK(heap.top() == 80);

    heap.pop();
    CHECK(heap.size() == 7);
    CHECK(heap.top() == 70);

    heap.pop();
    CHECK(heap.size() == 6);
    CHECK(heap.top() == 60);

    heap.pop();
    CHECK(heap.size() == 5);
    CHECK(heap.top() == 50);

    heap.pop();
    CHECK(heap.size() == 4);
    CHECK(heap.top() == 40);

    heap.pop();
    CHECK(heap.size() == 3);
    CHECK(heap.top() == 30);

    heap.pop();
    CHECK(heap.size() == 2);
    CHECK(heap.top() == 20);

    heap.pop();
    CHECK(heap.size() == 1);
    CHECK(heap.top() == 10);

    heap.pop();
    CHECK(heap.size() == 0);
    CHECK(heap.empty() == true);
}

TEST_CASE("Builder and Arise methods") {
    MaxHeap heap;

    SUBCASE("Build from empty array") {
        heap.builder({});
        CHECK(heap.empty() == true);
        CHECK(heap.size() == 0);
    }

    SUBCASE("Build from single element array") {
        heap.builder({42});
        CHECK(heap.empty() == false);
        CHECK(heap.size() == 1);
        CHECK(heap.top() == 42);
    }

    SUBCASE("Build from unsorted array") {
        heap.builder({3, 1, 6, 5, 2, 4});
        CHECK(heap.size() == 6);
        CHECK(heap.top() == 6);

        long long expected[] = {6, 5, 4, 3, 2, 1};
        for (long long val : expected) {
            CHECK(heap.top() == val);
            heap.pop();
        }
        CHECK(heap.empty() == true);
    }

    SUBCASE("Overwrite existing heap with builder") {
        heap.insert(100);
        heap.insert(50);

        heap.builder({10, 20, 30});

        CHECK(heap.size() == 3);
        CHECK(heap.top() == 30);
    }
}

TEST_CASE("Clearing and Memory management (superNova, destructor)") {

    SUBCASE("Clear non-empty heap") {
        MaxHeap heap;
        heap.insert(10);
        heap.insert(20);
        heap.insert(30);

        heap.superNova();
        CHECK(heap.empty() == true);
        CHECK(heap.size() == 0);
        CHECK(heap.top() == 0);
    }

    SUBCASE("Use after clear") {
        MaxHeap heap;
        heap.insert(10);
        heap.superNova();
        heap.insert(99);
        CHECK(heap.size() == 1);
        CHECK(heap.top() == 99);
    }

    SUBCASE("Destructor does not crash ") {
        {
            MaxHeap tempHeap;
            tempHeap.insert(10);
            tempHeap.insert(20);
            tempHeap.insert(30);
            CHECK(tempHeap.size() == 3);
        }
        CHECK(true);
    }
}
