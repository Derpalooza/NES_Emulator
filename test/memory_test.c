#include "unity.h"
#include "memory.h"
#include "status.h"
#include "nes_memory_map.h"

void setUp()
{
}

void tearDown()
{
}

void test_memory_init(void)
{
    status_t status = STATUS_SUCCESS;
    memory_t memory = {0};
    uint8_t data = 0;

    // Write a dirty bit to RAM
    memory.RAM[0x10] = 0xFF;

    status = memory_init(&memory);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    // Verify that memory is properly zeroed out
    for (uint32_t i = 0; i < NES_RAM_SIZE; i++)
    {
        status = memory_read(&memory, i, &data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
        TEST_ASSERT_EQUAL(0, data);
    }
}

void test_memory_invalid_params(void)
{
    status_t status = STATUS_SUCCESS;
    memory_t memory = {0};
    uint8_t data = 0;

    status = memory_init(NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);

    status = memory_read(&memory, 0x0, NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);

    status = memory_read(NULL, 0x0, &data);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);

    status = memory_write(NULL, 0x0, data);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);
}

void test_memory_read_write(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;
    memory_t memory = {0};

    status = memory_init(&memory);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = memory_read(&memory, 0x0, &data);
    TEST_ASSERT_EQUAL(0, data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = memory_write(&memory, 0x0, 0xFF);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = memory_read(&memory, 0x0, &data);
    TEST_ASSERT_EQUAL(0xFF, data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
}

void test_memory_mirroring(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;
    memory_t memory = {0};

    status = memory_init(&memory);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    for (uint32_t i = 0; i < NES_RAM_MIRROR_END; i += NES_RAM_SIZE)
    {
        status = memory_read(&memory, i, &data);
        TEST_ASSERT_EQUAL(0, data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    }

    status = memory_write(&memory, 0x0, 0xFF);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    for (uint32_t i = 0; i < NES_RAM_MIRROR_END; i += NES_RAM_SIZE)
    {
        status = memory_read(&memory, i, &data);
        TEST_ASSERT_EQUAL(0xFF, data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    }
}

void test_memory_out_of_range_read(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;
    memory_t memory = {0};

    status = memory_init(&memory);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    // Read should return success without doing anything (data should be unchanged)
    data = 0x42;
    status = memory_read(&memory, NES_RAM_MIRROR_END+1, &data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0x42, data);
}

void test_memory_out_of_range_write(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;
    memory_t memory = {0};

    status = memory_init(&memory);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    // Write to an address outside of the RAM range shouldn't affect RAM
    data = 0x42;    
    status = memory_write(&memory, NES_RAM_MIRROR_END+1, data);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    // Verify that memory is unaffected
    for (uint32_t i = 0; i < NES_RAM_SIZE; i++)
    {
        status = memory_read(&memory, i, &data);
        TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
        TEST_ASSERT_EQUAL(0, data);
    }
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_memory_init);
  RUN_TEST(test_memory_invalid_params);
  RUN_TEST(test_memory_read_write);
  RUN_TEST(test_memory_mirroring);
  RUN_TEST(test_memory_out_of_range_read);
  RUN_TEST(test_memory_out_of_range_write);

  return UNITY_END();
}
