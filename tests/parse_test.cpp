#include "primes/parse.hpp"
#include <gtest/gtest.h>

TEST(ParseNumber, AcceptsNumbers)
{
	EXPECT_EQ(parseNumber("0"), 0);
	EXPECT_EQ(parseNumber("5000000"), 5000000);
	EXPECT_EQ(parseNumber("-7"), -7);
	EXPECT_EQ(parseNumber("2147483647"), 2147483647);
}

TEST(ParseNumber, RejectsInvalidText)
{
	for (const char* text : {"", "abc", "12abc", "1.5", " 5", "5 "})
	{
		EXPECT_EQ(parseNumber(text), std::nullopt) << text;
	}
}

TEST(ParseNumber, RejectsTooLargeNumbers)
{
	EXPECT_EQ(parseNumber("2147483648"), std::nullopt);
}
