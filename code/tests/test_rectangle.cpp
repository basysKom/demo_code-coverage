// test_rectangle.cpp
#include "Rectangle.h"
#include <gtest/gtest.h>

TEST(RectangleTest, Area) {
    Rectangle r(3.0, 4.0);
    EXPECT_DOUBLE_EQ(r.area(), 12.0);
}

TEST(RectangleTest, Perimeter) {
    Rectangle r(3.0, 4.0);
    EXPECT_DOUBLE_EQ(r.perimeter(), 14.0);
}
