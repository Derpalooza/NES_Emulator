#include "unity.h"
#include "memory.h"
#include "status.h"
#include "nes_memory_map.h"

void setUp()
{
    memory_init();
}

void tearDown()
{

}

void test_memory_reset(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;

    for (uint32_t i = 0; i < NES_RAM_SIZE; i++)
    {
        status = memory_read(0x0, &data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
        TEST_ASSERT_EQUAL(0, data);
    }
}

void test_memory_read_invalid_params(void)
{
    status_t status = STATUS_SUCCESS;

    status = memory_read(0x0, NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);
}

void test_memory_read_write(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;

    status = memory_read(0x0, &data);
    TEST_ASSERT_EQUAL(0, data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = memory_write(0x0, 0xFF);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = memory_read(0x0, &data);
    TEST_ASSERT_EQUAL(0xFF, data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
}

void test_memory_mirroring(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;

    for (uint32_t i = 0; i < NES_RAM_MIRROR_END; i += NES_RAM_SIZE)
    {
        status = memory_read(0x0, &data);
        TEST_ASSERT_EQUAL(0, data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    }

    status = memory_write(0x0, 0xFF);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    for (uint32_t i = 0; i < NES_RAM_MIRROR_END; i += NES_RAM_SIZE)
    {
        status = memory_read(0x0, &data);
        TEST_ASSERT_EQUAL(0xFF, data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    }
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_memory_reset);
  RUN_TEST(test_memory_read_invalid_params);
  RUN_TEST(test_memory_read_write);
  RUN_TEST(test_memory_mirroring);
  return UNITY_END();
}
