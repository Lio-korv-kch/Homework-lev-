#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "UnordredMap.hpp"

struct TestKey {
    char str[32];
    int len;

    TestKey(const char* s = "") {
        len = 0;
        while (s[len] != '\0' && len < 31) {
            str[len] = s[len];
            len++;
        }
        str[len] = '\0';
    }

    int length() const { return len; }
    char operator[](int i) const { return str[i]; }
    bool operator==(const TestKey& other) const {
        if (len != other.len) return false;
        for (int i = 0; i < len; ++i) {
            if (str[i] != other.str[i]) return false;
        }
        return true;
    }
};

TEST_CASE("Testing basic operations (insert, get, contains, size)") {
    Unordred_map<TestKey, int> map;

    SUBCASE("Check that a new map is empty") {
        CHECK(map.size() == 0);
        CHECK(map.contains(TestKey("apple")) == false);
    }

    SUBCASE("Insert a new key and check its value and presence") {
        map.insert(TestKey("apple"), 10);

        CHECK(map.size() == 1);
        CHECK(map.contains(TestKey("apple")) == true);
        CHECK(map.get(TestKey("apple")) == 10);
    }

    SUBCASE("Insert multiple keys and check sizes and values") {
        map.insert(TestKey("apple"), 10);
        map.insert(TestKey("banana"), 20);
        map.insert(TestKey("cherry"), 30);

        CHECK(map.size() == 3);
        CHECK(map.get(TestKey("apple")) == 10);
        CHECK(map.get(TestKey("banana")) == 20);
        CHECK(map.get(TestKey("cherry")) == 30);
    }

    SUBCASE("Overwrite an existing key via insert()") {
        map.insert(TestKey("apple"), 10);
        map.insert(TestKey("apple"), 99);

        CHECK(map.size() == 1);
        CHECK(map.get(TestKey("apple")) == 99);
    }
}

TEST_CASE("Testing update method") {
    Unordred_map<TestKey, int> map;
    map.insert(TestKey("apple"), 10);

    SUBCASE("Update an existing key with a new value") {
        map.update(TestKey("apple"), 50);
        CHECK(map.get(TestKey("apple")) == 50);
        CHECK(map.size() == 1);
    }

    SUBCASE("Attempt to update a non-existent key") {
        CHECK_THROWS(map.update(TestKey("banana"), 20));
    }
}

TEST_CASE("Testing exceptions (invalid access)") {
    Unordred_map<TestKey, int> map;
    map.insert(TestKey("apple"), 10);

    SUBCASE("Get a non-existent key") {
        CHECK_THROWS(map.get(TestKey("banana")));
    }

    SUBCASE("Remove a non-existent key") {
        CHECK_THROWS(map.remove(TestKey("banana")));
    }
}

TEST_CASE("Testing removal (remove, clear)") {
    Unordred_map<TestKey, int> map;
    map.insert(TestKey("apple"), 10);
    map.insert(TestKey("banana"), 20);

    SUBCASE("Remove an existing key and verify it's gone") {
        map.remove(TestKey("apple"));

        CHECK(map.size() == 1);
        CHECK(map.contains(TestKey("apple")) == false);
        CHECK(map.contains(TestKey("banana")) == true);

        CHECK_THROWS(map.get(TestKey("apple")));
    }

    SUBCASE("Clear a populated map") {
        map.clear();

        CHECK(map.size() == 0);
        CHECK(map.contains(TestKey("apple")) == false);
        CHECK(map.contains(TestKey("banana")) == false);
        map.insert(TestKey("cherry"), 30);
        CHECK(map.size() == 1);
        CHECK(map.get(TestKey("cherry")) == 30);
    }
}

TEST_CASE("Testing rehashing") {
    Unordred_map<TestKey, int> map;

    SUBCASE("Insert more elements than the initial bucket count (8)") {
        for (int i = 0; i < 20; ++i) {
            char buf[16];
            buf[0] = 'k'; buf[1] = 'e'; buf[2] = 'y'; buf[3] = '_';
            buf[4] = '0' + (i / 10);
            buf[5] = '0' + (i % 10);
            buf[6] = '\0';

            map.insert(TestKey(buf), i);
        }

        CHECK(map.size() == 20);
        for (int i = 0; i < 20; ++i) {
            char buf[16];
            buf[0] = 'k'; buf[1] = 'e'; buf[2] = 'y'; buf[3] = '_';
            buf[4] = '0' + (i / 10);
            buf[5] = '0' + (i % 10);
            buf[6] = '\0';

            CHECK(map.contains(TestKey(buf)) == true);
            CHECK(map.get(TestKey(buf)) == i);
        }
    }
}
