#include <gtest/gtest.h>
#include <sstream>
#include "Set.h"
#include "Multiset.h"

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

TEST(MultisetTest, DuplicatesAndEquality) {
    Multiset m1("{a, a, c, {a, b, b}, {}}");
    Multiset m2("{{}, {b, a, b}, c, a, a}");
    Multiset m3("{a, c, {a, b}}");

    EXPECT_EQ(m1, m2);
    EXPECT_NE(m1, m3);
    EXPECT_EQ(m1.cardinality(), 5);

    m1.add("a");
    EXPECT_EQ(m1.cardinality(), 6);
    EXPECT_TRUE(m1.remove("a"));
    EXPECT_EQ(m1.cardinality(), 5);
}

TEST(MultisetTest, OperationsAndBoolean) {
    Multiset a("{a, a, b}");
    Multiset b("{a, b, b}");

    EXPECT_EQ(a + b, Multiset("{a, a, a, b, b, b}"));
    EXPECT_EQ(a * b, Multiset("{a, b}"));
    EXPECT_EQ(a - b, Multiset("{a}"));

    Multiset boolSet = Multiset("{x, x}").boolean();
    EXPECT_EQ(boolSet.cardinality(), 4);
    EXPECT_TRUE(boolSet["{x, x}"]);
}

TEST(MultisetTest, CopyStreamsAndErrors) {
    Multiset m1("{1, 1, {2}}");
    Multiset m2(m1);
    Multiset m3;
    m3 = m1;
    EXPECT_EQ(m1, m2);
    EXPECT_EQ(m1, m3);

    stringstream ss("{a, a}");
    ss >> m3;
    stringstream out;
    out << m3;
    EXPECT_EQ(out.str(), "{a, a}");

    EXPECT_THROW(Multiset("{a, a"), invalid_argument);
}


