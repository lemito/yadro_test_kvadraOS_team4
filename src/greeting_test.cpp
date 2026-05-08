#include <greeting.hpp>

#include <userver/utest/utest.hpp>

using task4_os::UserType;

UTEST(SayHelloTo, Basic) {
    EXPECT_EQ(task4_os::SayHelloTo("Developer", UserType::kFirstTime), "Hello, Developer!\n");
    EXPECT_EQ(task4_os::SayHelloTo({}, UserType::kFirstTime), "Hello, unknown user!\n");

    EXPECT_EQ(task4_os::SayHelloTo("Developer", UserType::kKnown), "Hi again, Developer!\n");
    EXPECT_EQ(task4_os::SayHelloTo({}, UserType::kKnown), "Hi again, unknown user!\n");
}