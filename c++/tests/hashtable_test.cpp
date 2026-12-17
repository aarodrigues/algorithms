#include "test_helpers.hpp"
#include "data_structures/HashTable/hashtable.hpp"

TEST(HashTable, GetReturnsStoredValue) {
    HashTable<std::string> table;
    table.add("C", "Denise");
    table.add("A", "Simone");
    table.add("D", "Carla");
    EXPECT_EQ(table.get("C"), "Denise");
    EXPECT_EQ(table.get("A"), "Simone");
    EXPECT_EQ(table.get("D"), "Carla");
}

// The table has 10 buckets, so 100 keys force long collision chains.
TEST(HashTable, GetWorksWithCollisions) {
    HashTable<std::string> table;
    for (int i = 0; i < 100; i++) table.add("key" + std::to_string(i), "value" + std::to_string(i));
    for (int i = 0; i < 100; i++) {
        EXPECT_EQ(table.get("key" + std::to_string(i)), "value" + std::to_string(i)) << i;
    }
}

TEST(HashTable, RemoveDeletesOnlyThatKey) {
    HashTable<std::string> table;
    for (int i = 0; i < 30; i++) table.add("key" + std::to_string(i), "value" + std::to_string(i));
    table.remove("key7");
    EXPECT_EQ(table.get("key7"), "Not found!");
    EXPECT_EQ(table.elements_numbers, 29);
    for (int i = 0; i < 30; i++) {
        if (i != 7) EXPECT_EQ(table.get("key" + std::to_string(i)), "value" + std::to_string(i)) << i;
    }
}

TEST(HashTable, RemoveMissingKeyDoesNothing) {
    HashTable<std::string> table;
    for (int i = 0; i < 30; i++) table.add("key" + std::to_string(i), "v");
    table.remove("not-there");
    EXPECT_EQ(table.elements_numbers, 30);
}

TEST(HashTable, AddingExistingKeyUpdatesValue) {
    HashTable<std::string> table;
    table.add("k", "old");
    table.add("k", "new");
    EXPECT_EQ(table.get("k"), "new");
    EXPECT_EQ(table.elements_numbers, 1);
}
