// In its own file: if HashTable<int> doesn't compile, only these tests are
// "Not Run" and the other hash table tests still run.
#include "test_helpers.hpp"
#include "hashtable.hpp"

TEST(HashTableIntValues, AddAndGet) {
    HashTable<int> table;
    table.add("one", 1);
    table.add("two", 2);
    EXPECT_EQ(table.get("one").value(), 1);
    EXPECT_EQ(table.get("two").value(), 2);
}

TEST(HashTableIntValues, Remove) {
    HashTable<int> table;
    table.add("one", 1);
    table.add("two", 2);
    table.remove("one");
    EXPECT_EQ(table.elements_numbers, 1);
    EXPECT_EQ(table.get("two").value(), 2);
}
