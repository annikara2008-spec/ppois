#include <gtest/gtest.h>
#include <sstream>
#include "Set.h"

using namespace std;

TEST(SetTest, EmptyAndCardinality) {
    Set emptySet;
    EXPECT_TRUE(emptySet.isEmpty());
    EXPECT_EQ(emptySet.cardinality(), 0);

    Set s("{a, b, c}");
    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(s.cardinality(), 3);
}

TEST(SetTest, NestedAndUnorderedEquality) {
    Set s1("{a, b, {c, d}, {}}");
    Set s2("{{}, {d, c}, b, a}");
    Set s3("{a, b, {c}}");

    EXPECT_EQ(s1, s2);
    EXPECT_NE(s1, s3);
    EXPECT_EQ(s1.cardinality(), 4);
}

TEST(SetTest, CopyConstructorAndAssignment) {
    Set s1("{x, {y, z}}");
    Set s2(s1);
    Set s3;
    s3 = s1;

    EXPECT_EQ(s1, s2);
    EXPECT_EQ(s1, s3);
}

TEST(SetTest, AddRemoveAndMembership) {
    Set s("{a, b}");
    s.add("c");
    s.add("a");
    s.add("{d, e}");

    EXPECT_EQ(s.cardinality(), 4);
    EXPECT_TRUE(s["c"]);
    EXPECT_TRUE(s["{e, d}"]);
    EXPECT_FALSE(s["z"]);

    EXPECT_TRUE(s.remove("b"));
    EXPECT_FALSE(s.remove("b"));
    EXPECT_EQ(s.cardinality(), 3);
}
