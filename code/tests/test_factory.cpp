// test_factory.cpp
#include "ShapeFactory.h"
#include <gtest/gtest.h>
#include <numbers>

TEST(ShapeFactoryTest, CreateCircle) {
    auto shape = ShapeFactory::create("circle", {5.0});
    ASSERT_NE(shape, nullptr);
    EXPECT_NEAR(shape->area(), std::numbers::pi * 25.0, 1e-9);
}

TEST(ShapeFactoryTest, CreateRectangle) {
    auto shape = ShapeFactory::create("rectangle", {3.0, 4.0});
    ASSERT_NE(shape, nullptr);
    EXPECT_DOUBLE_EQ(shape->perimeter(), 14.0);
}

TEST(ShapeFactoryTest, CreateTriangle) {
    auto shape = ShapeFactory::create("triangle", {3.0, 4.0, 5.0});
    ASSERT_NE(shape, nullptr);
    EXPECT_DOUBLE_EQ(shape->area(), 6.0);
}

TEST(ShapeFactoryTest, InvalidInput) {
    auto shape = ShapeFactory::create("circle", {1.0, 2.0});
    EXPECT_EQ(shape, nullptr);
}
