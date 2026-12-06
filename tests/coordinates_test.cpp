#include "coordinates.hpp"
#include <gtest/gtest.h>

TEST(Coordinates, ParsesNorwegianFindMyPosition) {
    const auto position = parseCoordinates("59,54806° N, 9,81357° Ø");
    ASSERT_TRUE(position);
    EXPECT_DOUBLE_EQ(position->latitude, 59.54806);
    EXPECT_DOUBLE_EQ(position->longitude, 9.81357);
}
TEST(Coordinates, FormatsExampleInThreeWays) {
    const Coordinates position{59.54806, 9.81357};
    EXPECT_EQ(decimalDegrees(position), "59.54806, 9.81357");
    EXPECT_EQ(degreesMinutes(position), "59° 32.8836' N, 9° 48.8142' E");
    EXPECT_EQ(degreesMinutesSeconds(position), "59° 32' 53.016\" N, 9° 48' 48.852\" E");
}
TEST(Coordinates, ParsesSignedDecimalDegrees) {
    const auto position = parseCoordinates(" -33.86880, 151.20930 ");
    ASSERT_TRUE(position);
    EXPECT_DOUBLE_EQ(position->latitude, -33.8688);
    EXPECT_DOUBLE_EQ(position->longitude, 151.2093);
}
TEST(Coordinates, ParsesSouthernAndWesternHemispheres) {
    const auto position = parseCoordinates(" 33,5° s; 70,25° w ");
    ASSERT_TRUE(position);
    EXPECT_DOUBLE_EQ(position->latitude, -33.5);
    EXPECT_DOUBLE_EQ(position->longitude, -70.25);
    EXPECT_EQ(degreesMinutes(*position), "33° 30.0000' S, 70° 15.0000' W");
}
TEST(Coordinates, AcceptsLowercaseNorwegianEast) {
    const auto position = parseCoordinates("59,5 n, 9,8 ø");
    ASSERT_TRUE(position);
    EXPECT_DOUBLE_EQ(position->longitude, 9.8);
}
TEST(Coordinates, RejectsAmbiguousOrInvalidInput) {
    EXPECT_FALSE(parseCoordinates("59,54806, 9,81357"));
    EXPECT_FALSE(parseCoordinates("91° N, 9° E"));
    EXPECT_FALSE(parseCoordinates("59° N, 181° E"));
    EXPECT_FALSE(parseCoordinates("-91, 0"));
    EXPECT_FALSE(parseCoordinates("0, -181"));
    EXPECT_FALSE(parseCoordinates("59° E, 9° N"));
    EXPECT_FALSE(parseCoordinates("59,5° N, 9,8° Ø extra"));
    EXPECT_FALSE(parseCoordinates("nan, inf"));
    EXPECT_FALSE(parseCoordinates(""));
}
TEST(Coordinates, AcceptsWorldBoundaries) {
    const auto position = parseCoordinates("90° N, 180° W");
    ASSERT_TRUE(position);
    EXPECT_DOUBLE_EQ(position->latitude, 90);
    EXPECT_DOUBLE_EQ(position->longitude, -180);
}
TEST(Coordinates, CarriesRoundedSecondsAndMinutesIntoDegrees) {
    EXPECT_EQ(degreesMinutesSeconds({12.99999999, 179.99999999}), "13° 0' 0.000\" N, 180° 0' 0.000\" E");
    EXPECT_EQ(degreesMinutes({12.99999999, 179.99999999}), "13° 0.0000' N, 180° 0.0000' E");
}
