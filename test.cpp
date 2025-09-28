#include <gtest/gtest.h>
#include "include/money.h"



TEST(MoneyConstructorTest, EmptyConstructor) {
    EXPECT_EQ(Money().to_string(), "0.00");
}
TEST(MoneyConstructorTest, StringConstructor) {
    EXPECT_EQ(Money("0").to_string(), "0.00");
    EXPECT_EQ(Money("1").to_string(), "0.01");
    EXPECT_EQ(Money("12").to_string(), "0.12");
    EXPECT_EQ(Money("123").to_string(), "1.23");
    EXPECT_EQ(Money("1234").to_string(), "12.34");
    EXPECT_EQ(Money("12345").to_string(), "123.45");
    EXPECT_EQ(Money("123456789").to_string(), "1234567.89");
}

TEST(MoneyConstructorTest, AnotherConstructors) {
    Money money1 = {'1', '0', '9', '9'};
    Money money2 = Money(money1);
    Money money3(5, '9');
    
    EXPECT_EQ(money1.to_string(), "10.99");
    EXPECT_EQ(money2.to_string(), "10.99");
    EXPECT_EQ(money3.to_string(), "999.99");
}

TEST(MoneyCloneTest, CloneCreatesEqualObject) {
    Money original("12345");
    Money clone = original.clone();
    
    EXPECT_TRUE(original.equal(clone));
    EXPECT_EQ(original.to_string(), clone.to_string());
    EXPECT_EQ(original.getLen(), clone.getLen());
}

TEST(MoneyEdgeCaseTest, AddZero) {
    Money money1("12345");
    Money money2("0");
    Money result = money1.add(money2);
    EXPECT_EQ(result.to_string(), "123.45");
}

TEST(MoneyEdgeCaseTest, SubtractZero) {
    Money money1("12345");
    Money money2("0");
    Money result = money1.subtract(money2);
    EXPECT_EQ(result.to_string(), "123.45");
}

TEST(MoneyEdgeCaseTest, ComplexAdd) {
    Money money1(5, '9');
    Money money2(money1);
    
    EXPECT_EQ(money1.add(money2).to_string(), "1999.98");
    EXPECT_EQ(money1.add(money1).to_string(), "1999.98");
    EXPECT_EQ(money1.subtract(money2).to_string(), "0.00");
    EXPECT_EQ(money1.subtract(money1).to_string(), "0.00");
}

TEST(MoneyComplexTest, MultipleOperations) {
    Money salary("150000");
    Money bonus("2500");
    Money tax("30000");
    
    Money total = salary.add(bonus);
    Money afterTax = total.subtract(tax);
    
    EXPECT_EQ(total.to_string(), "1525.00");
    EXPECT_EQ(afterTax.to_string(), "1225.00");
}

TEST(MoneyComplexTest, ChainOfOperations) {
    Money base("10000"); 
    Money result = base.add(Money("500")).subtract(Money("200"));
    
    EXPECT_EQ(result.to_string(), "103.00");
}
