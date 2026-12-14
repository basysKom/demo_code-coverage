// test_io.cpp
#include "InputParser.h"
#include "OutputFormatter.h"
#include "Circle.h"
#include <gtest/gtest.h>

TEST(InputParserTest, ParseCircle) {
    std::string type;
    std::vector<double> params;
    bool ok = InputParser::parse("circle 5.0", type, params);

    EXPECT_TRUE(ok);
    EXPECT_EQ(type, "circle");
    ASSERT_EQ(params.size(), 1u);
    EXPECT_DOUBLE_EQ(params[0], 5.0);
}

TEST(InputParserTest, ParseRectangle) {
    std::string type;
    std::vector<double> params;
    bool ok = InputParser::parse("rectangle 3.0 4.0", type, params);

    EXPECT_TRUE(ok);
    EXPECT_EQ(type, "rectangle");
    ASSERT_EQ(params.size(), 2u);
    EXPECT_DOUBLE_EQ(params[0], 3.0);
    EXPECT_DOUBLE_EQ(params[1], 4.0);
}

TEST(OutputFormatterTest, FormatCircle) {
    Circle c(2.0);
    auto result = OutputFormatter::format(c);
    EXPECT_NE(result.find("Area:"), std::string::npos);
    EXPECT_NE(result.find("Perimeter:"), std::string::npos);
}
