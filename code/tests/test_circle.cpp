// test_circle.cpp
#include "Circle.h"
#include <gtest/gtest.h>
#include <numbers> 

TEST(CircleTest, Area) {
    Circle c(2.0);
    EXPECT_NEAR(c.area(), std::numbers::pi  * 4.0, 1e-9);
}

TEST(CircleTest, Perimeter) {
    Circle c(2.0);
    EXPECT_NEAR(c.perimeter(), 2 * std::numbers::pi  * 2.0, 1e-9);
}
