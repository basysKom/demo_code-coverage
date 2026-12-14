// test_triangle.cpp
#include "Triangle.h"
#include <gtest/gtest.h>
#include <cmath>

TEST(TriangleTest, Area) {
    Triangle t(3.0, 4.0, 5.0); // right triangle
    EXPECT_DOUBLE_EQ(t.area(), 6.0);
}

TEST(TriangleTest, Perimeter) {
    Triangle t(3.0, 4.0, 5.0);
    EXPECT_DOUBLE_EQ(t.perimeter(), 12.0);
}
