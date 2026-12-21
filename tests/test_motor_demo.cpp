#include <gtest/gtest.h>

#include <array>
#include <cstdint>

#include "motor_demo/motor_demo.h"

namespace {

constexpr std::size_t kCapacity = 4U;

class RingBufTest : public ::testing::Test {
protected:
    void SetUp() override { ASSERT_EQ(motor_demo_init(&rb_, storage_.data(), storage_.size()), MOTOR_DEMO_OK); }

    std::array<std::uint8_t, kCapacity> storage_{};
    motor_demo_t rb_{};
};

TEST_F(RingBufTest, ReqRb001StartsEmpty)
{
    EXPECT_TRUE(motor_demo_is_empty(&rb_));
    EXPECT_FALSE(motor_demo_is_full(&rb_));
    EXPECT_EQ(motor_demo_count(&rb_), 0U);
}

TEST_F(RingBufTest, ReqRb002PreservesFifoOrder)
{
    for (std::uint8_t v : {10, 20, 30}) {
        ASSERT_EQ(motor_demo_push(&rb_, v), MOTOR_DEMO_OK);
    }
    std::uint8_t out = 0U;
    for (std::uint8_t expected : {10, 20, 30}) {
        ASSERT_EQ(motor_demo_pop(&rb_, &out), MOTOR_DEMO_OK);
        EXPECT_EQ(out, expected);
    }
    EXPECT_TRUE(motor_demo_is_empty(&rb_));
}

TEST_F(RingBufTest, ReqRb003RejectsPushWhenFullWithoutOverwriting)
{
    for (std::uint8_t v = 1U; v <= kCapacity; ++v) {
        ASSERT_EQ(motor_demo_push(&rb_, v), MOTOR_DEMO_OK);
    }
    EXPECT_TRUE(motor_demo_is_full(&rb_));
    EXPECT_EQ(motor_demo_push(&rb_, 99U), MOTOR_DEMO_ERR_FULL);

    std::uint8_t out = 0U;
    ASSERT_EQ(motor_demo_peek(&rb_, &out), MOTOR_DEMO_OK);
    EXPECT_EQ(out, 1U) << "oldest element must survive a rejected push";
}

TEST_F(RingBufTest, ReqRb004WrapsAroundTheEndOfStorage)
{
    std::uint8_t out = 0U;
    // Advance head/tail past the end several times.
    for (std::uint8_t round = 0U; round < 3U * kCapacity; ++round) {
        ASSERT_EQ(motor_demo_push(&rb_, round), MOTOR_DEMO_OK);
        ASSERT_EQ(motor_demo_pop(&rb_, &out), MOTOR_DEMO_OK);
        EXPECT_EQ(out, round);
    }
    EXPECT_TRUE(motor_demo_is_empty(&rb_));
}

TEST_F(RingBufTest, ReqRb005PopAndPeekOnEmptyReportError)
{
    std::uint8_t out = 0xAAU;
    EXPECT_EQ(motor_demo_pop(&rb_, &out), MOTOR_DEMO_ERR_EMPTY);
    EXPECT_EQ(motor_demo_peek(&rb_, &out), MOTOR_DEMO_ERR_EMPTY);
    EXPECT_EQ(out, 0xAAU) << "output must be untouched on error";
}

TEST_F(RingBufTest, ReqRb006ResetDiscardsContent)
{
    ASSERT_EQ(motor_demo_push(&rb_, 1U), MOTOR_DEMO_OK);
    motor_demo_reset(&rb_);
    EXPECT_TRUE(motor_demo_is_empty(&rb_));
}

TEST(RingBufArgs, ReqRb007RejectsInvalidArguments)
{
    motor_demo_t rb{};
    std::uint8_t storage[2] = {0U, 0U};
    std::uint8_t out = 0U;
    EXPECT_EQ(motor_demo_init(nullptr, storage, 2U), MOTOR_DEMO_ERR_NULL);
    EXPECT_EQ(motor_demo_init(&rb, nullptr, 2U), MOTOR_DEMO_ERR_NULL);
    EXPECT_EQ(motor_demo_init(&rb, storage, 0U), MOTOR_DEMO_ERR_SIZE);
    EXPECT_EQ(motor_demo_push(nullptr, 1U), MOTOR_DEMO_ERR_NULL);
    EXPECT_EQ(motor_demo_pop(nullptr, &out), MOTOR_DEMO_ERR_NULL);
    EXPECT_EQ(motor_demo_count(nullptr), 0U);
    EXPECT_FALSE(motor_demo_is_full(nullptr));
}

}  // namespace
