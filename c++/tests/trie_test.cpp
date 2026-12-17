#include "test_helpers.hpp"
#include "data_structures/Trie/trie.hpp"

TEST(Trie, ContainsInsertedWords) {
    Trie trie;
    for (auto word : {"car", "cart", "care", "dog"}) trie.insert(word);
    for (auto word : {"car", "cart", "care", "dog"}) EXPECT_TRUE(trie.contains(word)) << word;
}

TEST(Trie, PrefixIsNotAWord) {
    Trie trie;
    trie.insert("cart");
    trie.insert("dogs");
    EXPECT_FALSE(trie.contains("car"));
    EXPECT_FALSE(trie.contains("ca"));
    EXPECT_FALSE(trie.contains("dog"));
}

TEST(Trie, MissingWords) {
    Trie trie;
    trie.insert("car");
    EXPECT_FALSE(trie.contains("cat"));
    EXPECT_FALSE(trie.contains("cars"));
    EXPECT_FALSE(trie.contains("bus"));
}

TEST(Trie, StartsWith) {
    Trie trie;
    trie.insert("cart");
    EXPECT_TRUE(trie.startsWith("c"));
    EXPECT_TRUE(trie.startsWith("car"));
    EXPECT_TRUE(trie.startsWith("cart"));
    EXPECT_FALSE(trie.startsWith("carts"));
    EXPECT_FALSE(trie.startsWith("d"));
}
