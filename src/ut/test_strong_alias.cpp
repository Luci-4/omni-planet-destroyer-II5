#include <gtest/gtest.h>
#include "strong_alias.hpp"

using namespace testing;

namespace alias
{

TEST(TestStrongAlias, TestAllOperations)
{
    DECLARE_STRONG_TYPE(uint32_t, StrongType, alias::properties::All);
    StrongType a {};
    EXPECT_EQ(a.get(), 0);
    StrongType b {10};
    ++a;
    auto c {a + b};
    EXPECT_EQ(c.get(), 11);
    --c;
    EXPECT_EQ(c.get(), 10);
       
    c = c + 10;
    EXPECT_EQ(c.get(), 20);
    
    c = c - 10;
    EXPECT_EQ(c.get(), 10);
    
    EXPECT_LT(a, c);
    EXPECT_EQ(b, c);
    EXPECT_GT(c + c, c);
}

}
