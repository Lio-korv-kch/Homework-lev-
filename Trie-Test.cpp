#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "trie_mod.hpp"
#include <string>

TEST_CASE("Testing insertion and containment (insert, contains)") {
    Trie trie;

    SUBCASE("Insert single word and check it contains") {
        trie.enplace("apple");
        CHECK(trie.contains("apple") == true);
    }

    SUBCASE("Insert multiple different words and verify all are present") {
        trie.enplace("apple");
        trie.enplace("banana");
        trie.enplace("cherry");

        CHECK(trie.contains("apple") == true);
        CHECK(trie.contains("banana") == true);
        CHECK(trie.contains("cherry") == true);
        CHECK(trie.contains("orange") == false);
    }

    SUBCASE("Insert duplicate word") {
        trie.enplace("apple");
        trie.enplace("apple");

        CHECK(trie.contains("apple") == true);
    }

    SUBCASE("Insert words where one is a prefix of another") {
        trie.enplace("car");
        trie.enplace("cart");
        trie.enplace("carpet");

        CHECK(trie.contains("car") == true);
        CHECK(trie.contains("cart") == true);
        CHECK(trie.contains("carpet") == true);
    }

    SUBCASE("Check for non-existent words") {
        trie.enplace("apple");

        CHECK(trie.contains("app") == false);
        CHECK(trie.contains("apples") == false);
        CHECK(trie.contains("applee") == false);
    }

    SUBCASE("Check for words that are only prefixes (should return false)") {
        trie.enplace("apple");

        CHECK(trie.contains("app") == false);
    }

    SUBCASE("Case sensitivity") {
        trie.enplace("Apple");

        CHECK(trie.contains("Apple") == true);
        CHECK(trie.contains("apple") == false);
    }
}

TEST_CASE("Testing prefix search (starts_with_prefix)") {
    Trie trie;

    SUBCASE("Check valid prefix that exists in the tree") {
        trie.enplace("apple");
        trie.enplace("application");

        CHECK(trie.starts_with_prefix("app") == true);
        CHECK(trie.starts_with_prefix("appl") == true);
    }

    SUBCASE("Check full word as a prefix") {
        trie.enplace("apple");

        CHECK(trie.starts_with_prefix("apple") == true);
    }

    SUBCASE("Check non-existent prefix") {
        trie.enplace("apple");

        CHECK(trie.starts_with_prefix("ban") == false);
        CHECK(trie.starts_with_prefix("apples") == false);
    }

    SUBCASE("Check empty prefix") {
        trie.enplace("apple");
        CHECK(trie.starts_with_prefix("") == true);
    }
}

TEST_CASE("Testing edge cases") {

    SUBCASE("Operations on a completely empty tree") {
        Trie empty_trie;

        CHECK(empty_trie.contains("a") == false);
        CHECK(empty_trie.starts_with_prefix("a") == false);
        CHECK(empty_trie.starts_with_prefix("") == true);
    }

    SUBCASE("Insert an empty string") {
        Trie trie;
        trie.enplace("");
        CHECK(trie.contains("") == true);
    }

    SUBCASE("Insert words consisting of a single character") {
        Trie trie;
        trie.enplace("a");
        trie.enplace("b");

        CHECK(trie.contains("a") == true);
        CHECK(trie.contains("b") == true);
        CHECK(trie.contains("c") == false);
    }

    SUBCASE("Insert very long strings") {
        Trie trie;
        std::string long_word(1000, 'a');
        trie.enplace(long_word);

        CHECK(trie.contains(long_word) == true);
        CHECK(trie.starts_with_prefix(long_word.substr(0, 500)) == true);
    }
}

