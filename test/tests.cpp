#include <gtest/gtest.h>
#include "seven.h"

#include <sstream>
#include <stdexcept>

TEST(SevenTest, DefaultConstructor) {
    Seven s;
    EXPECT_EQ(s.getSize(), 0);
    std::stringstream ss;
    s.print(ss);
    EXPECT_EQ(ss.str(), "");
}

TEST(SevenTest, FillConstructorValid) {
    Seven s(4, '5');
    EXPECT_EQ(s.getSize(), 4);
    EXPECT_EQ(s.getItem(0), '5');
    EXPECT_EQ(s.getItem(1), '5');
    EXPECT_EQ(s.getItem(2), '5');
    EXPECT_EQ(s.getItem(3), '5');
    std::stringstream ss;
    s.print(ss);
    EXPECT_EQ(ss.str(), "5555");
}

TEST(SevenTest, FillConstructorInvalidDigit) {
    EXPECT_THROW(Seven(1, '7'), std::logic_error);
    EXPECT_THROW(Seven(1, '8'), std::logic_error);
    EXPECT_THROW(Seven(1, '/'), std::logic_error);
}

TEST(SevenTest, InitializerListConstructorValid) {
    Seven s({'1', '2', '3', '4'});
    EXPECT_EQ(s.getSize(), 4);
    EXPECT_EQ(s.getItem(0), '4');
    EXPECT_EQ(s.getItem(1), '3');
    EXPECT_EQ(s.getItem(2), '2');
    EXPECT_EQ(s.getItem(3), '1');
    std::stringstream ss;
    s.print(ss);
    EXPECT_EQ(ss.str(), "1234");
}

TEST(SevenTest, InitializerListConstructorInvalidDigit) {
    EXPECT_THROW(Seven({'1', '7'}), std::logic_error);
}

TEST(SevenTest, StringConstructorValid) {
    Seven s("1234");
    EXPECT_EQ(s.getSize(), 4);
    EXPECT_EQ(s.getItem(0), '4'); 
    EXPECT_EQ(s.getItem(1), '3');
    EXPECT_EQ(s.getItem(2), '2');
    EXPECT_EQ(s.getItem(3), '1');
    std::stringstream ss;
    s.print(ss);
    EXPECT_EQ(ss.str(), "1234");
}

TEST(SevenTest, StringConstructorInvalidDigit) {
    EXPECT_THROW(Seven("127"), std::logic_error);
}

TEST(SevenTest, CopyConstructor) {
    Seven original("123");
    Seven copy(original);
    EXPECT_TRUE(copy.equal(original));
    EXPECT_EQ(copy.getSize(), original.getSize());
    std::stringstream ss1, ss2;
    original.print(ss1);
    copy.print(ss2);
    EXPECT_EQ(ss1.str(), ss2.str());
}

TEST(SevenTest, MoveConstructor) {
    Seven original("123");
    Seven moved(std::move(original));
    EXPECT_EQ(moved.getSize(), 3);
    EXPECT_EQ(moved.getItem(0), '3');
    EXPECT_EQ(moved.getItem(1), '2');
    EXPECT_EQ(moved.getItem(2), '1');
    EXPECT_EQ(original.getSize(), 0);  
    std::stringstream ss;
    moved.print(ss);
    EXPECT_EQ(ss.str(), "123");
}

TEST(SevenTest, GetItemOutOfRange) {
    Seven s("12");
    EXPECT_EQ(s.getItem(0), '2');
    EXPECT_EQ(s.getItem(1), '1');
    EXPECT_THROW(s.getItem(2), std::out_of_range);
}

TEST(SevenTest, AddSimpleNoCarry) {
    Seven a("10");  // 10_7 = 7_10
    Seven b("3");   // 3_7 = 3_10
    Seven result = a.add(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "13");
}

TEST(SevenTest, AddWithCarry) {
    Seven a("6");
    Seven b("1");
    Seven result = a.add(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "10");
}

TEST(SevenTest, AddMultipleCarries) {
    Seven a("666");
    Seven b("1");
    Seven result = a.add(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "1000"); 
}

TEST(SevenTest, AddDifferentSizes) {
    Seven a("1000");
    Seven b("1");
    Seven result = a.add(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "1001");
}

TEST(SevenTest, AddZeros) {
    Seven a;
    Seven b;
    Seven result = a.add(b);
    EXPECT_EQ(result.getSize(), 0);
}

TEST(SevenTest, SubSimpleNoBorrow) {
    Seven a("10");  // 10_7 = 7_10
    Seven b("1");   // 1_7 = 1_10
    Seven result = a.sub(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "6"); 
}

TEST(SevenTest, SubWithBorrow) {
    Seven a("10");
    Seven b("3");
    Seven result = a.sub(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "4");
}

TEST(SevenTest, SubEqual) {
    Seven a("123");
    Seven b("123");
    Seven result = a.sub(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "0");
    EXPECT_EQ(result.getSize(), 1);
    EXPECT_EQ(result.getItem(0), '0');
}

TEST(SevenTest, SubLeadingZerosRemoval) {
    Seven a("100");
    Seven b("1");
    Seven result = a.sub(b);
    std::stringstream ss;
    result.print(ss);
    EXPECT_EQ(ss.str(), "66"); 
}

TEST(SevenTest, SubNegativeThrow) {
    Seven a("1");
    Seven b("2");
    EXPECT_THROW(a.sub(b), std::logic_error);
}

TEST(SevenTest, ComparisonEqual) {
    Seven a("123");
    Seven b("123");
    EXPECT_TRUE(a.equal(b));
    EXPECT_FALSE(a.more(b));
    EXPECT_FALSE(a.less(b));
}

TEST(SevenTest, ComparisonDifferentSizes) {
    Seven a("123");
    Seven b("12");
    EXPECT_TRUE(a.more(b));
    EXPECT_FALSE(a.less(b));
    EXPECT_FALSE(a.equal(b));
}

TEST(SevenTest, ComparisonSameSizeDifferentDigits) {
    Seven a("124");
    Seven b("123");
    EXPECT_TRUE(a.more(b));
    EXPECT_FALSE(a.less(b));
    EXPECT_FALSE(a.equal(b));

    Seven c("122");
    EXPECT_TRUE(c.less(b));
    EXPECT_FALSE(c.more(b));
    EXPECT_FALSE(c.equal(b));
}

TEST(SevenTest, ComparisonWithZeros) {
    Seven a("100");
    Seven b("66");
    EXPECT_TRUE(a.more(b));

    Seven zero("0");
    Seven empty;
    EXPECT_FALSE(zero.equal(empty)); 
}