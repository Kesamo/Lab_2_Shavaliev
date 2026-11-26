#include "AVL.hpp"

#include <gtest/gtest.h>

namespace {

struct Entry {
    int key;
    int value;
};

struct EntryLess {
    bool operator()(const Entry& a, const Entry& b) const {
        return a.key < b.key;
    }
};

}

TEST(AvlFindTest, FindsByKeyAndReturnsStoredValue) {
    AvlTree<Entry, EntryLess> tree;

    tree.insert({20, 200});
    tree.insert({10, 100});
    tree.insert({30, 300});

    const auto& constTree = tree;
    const Entry* found = constTree.find({10, 0});

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->value, 100);
    EXPECT_EQ(constTree.find({99, 0}), nullptr);
}