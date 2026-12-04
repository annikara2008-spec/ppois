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

TEST(SetTest, SetOperations) {
    Set a("{a, b, {c}}");
    Set b("{b, {c}, d}");

    Set unionSet = a + b;
    EXPECT_EQ(unionSet, Set("{a, b, {c}, d}"));

    Set intersectSet = a * b;
    EXPECT_EQ(intersectSet, Set("{b, {c}}"));

    Set diffSet = a - b;
    EXPECT_EQ(diffSet, Set("{a}"));

    Set workingSet = a;
    workingSet += b;
    EXPECT_EQ(workingSet, unionSet);

    workingSet = a;
    workingSet *= b;
    EXPECT_EQ(workingSet, intersectSet);

    workingSet = a;
    workingSet -= b;
    EXPECT_EQ(workingSet, diffSet);
}

TEST(SetTest, BooleanSet) {
    Set s("{a, b}");
    Set b = s.boolean();
    EXPECT_EQ(b.cardinality(), 4);
    EXPECT_TRUE(b["{}"]);
    EXPECT_TRUE(b["{a}"]);
    EXPECT_TRUE(b["{b}"]);
    EXPECT_TRUE(b["{a, b}"]);
}

TEST(SetTest, StreamOperatorsAndExceptions) {
    Set s;
    stringstream ss("{1, 2, {3}}");
    ss >> s;
    EXPECT_EQ(s.cardinality(), 3);

    stringstream out;
    out << s;
    EXPECT_EQ(out.str(), "{1, 2, {3}}");

    EXPECT_THROW(Set("{a, b"), invalid_argument);
}

