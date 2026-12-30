#include "unity.h"
#include "bus.h"
#include "status.h"

typedef struct
{
    uint8_t clock_calls;
    uint8_t read_calls;
    uint8_t write_calls;
    uint16_t last_addr;
    uint8_t last_data;
} bus_calls_t;

static uint8_t g_readback = 0;

static void set_readback(uint8_t readback)
{
    g_readback = readback;
    return;
}

static status_t test_clock(void *context)
{
    bus_calls_t* calls = (bus_calls_t*) context;
    calls->clock_calls++;
    return STATUS_SUCCESS;
}

static status_t test_read(void *context, uint16_t addr, uint8_t *data)
{
    bus_calls_t* calls = (bus_calls_t*) context;

    *data = g_readback;

    calls->read_calls++;
    calls->last_addr = addr;
    calls->last_data = *data;

    return STATUS_SUCCESS;
}

static status_t test_write(void *context, uint16_t addr, uint8_t data)
{
    bus_calls_t* calls = (bus_calls_t*) context;

    calls->write_calls++;
    calls->last_addr = addr;
    calls->last_data = data;

    return STATUS_SUCCESS;
}

void setUp()
{
    bus_init();
    set_readback(0);
}

void tearDown()
{
}

void test_bus_invalid_params(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &data,
      .address = 0,
      .size = 0,
    };

    status = bus_register_device(NUM_BUS_DEVICES, NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);

    status = bus_register_device(BUS_DEVICE_CPU, NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);

    status = bus_register_device(NUM_BUS_DEVICES, &device);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);
}

void test_bus_out_of_range_address(void)
{
    status_t status = STATUS_SUCCESS;
    uint8_t data = 0;

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &data,
      .address = 0xF000,
      .size = 0xF000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);
}

void test_bus_read_invalid_params(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = bus_read_byte(0x0, NULL);
    TEST_ASSERT_EQUAL(STATUS_EINVALIDPARAMS, status);
    TEST_ASSERT_EQUAL(0, calls.read_calls);
}

void test_bus_callback_read(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0, calls.read_calls);

    // Set value to be read back into rw_byte
    uint8_t readback_value = 0x42;
    set_readback(readback_value);

    uint8_t rw_byte = 0;
    uint16_t addr = 0x0AAA;  

    status = bus_read_byte(addr, &rw_byte);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(1, calls.read_calls);
    TEST_ASSERT_EQUAL(0, calls.write_calls);
    TEST_ASSERT_EQUAL(0, calls.clock_calls);

    TEST_ASSERT_EQUAL(readback_value, rw_byte);  
    TEST_ASSERT_EQUAL(addr, calls.last_addr);
}

void test_bus_callback_write(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0, calls.write_calls);

    uint8_t rw_byte = 0x57;
    uint16_t addr = 0x0BBB;  
    status = bus_write_byte(addr, rw_byte);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(0, calls.read_calls);
    TEST_ASSERT_EQUAL(1, calls.write_calls);
    TEST_ASSERT_EQUAL(0, calls.clock_calls);

    TEST_ASSERT_EQUAL(rw_byte, calls.last_data);
    TEST_ASSERT_EQUAL(addr, calls.last_addr);
}

void test_bus_callback_clock(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(0, calls.clock_calls);

    status = bus_execute_clock_cycle();
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(0, calls.read_calls);
    TEST_ASSERT_EQUAL(0, calls.write_calls);
    TEST_ASSERT_EQUAL(1, calls.clock_calls);
}

void test_bus_null_callbacks(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = NULL,
        .on_read = NULL,
        .on_write = NULL
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(0, calls.read_calls);
    TEST_ASSERT_EQUAL(0, calls.write_calls);
    TEST_ASSERT_EQUAL(0, calls.clock_calls);

    uint8_t read_byte = 0x42;
    status = bus_read_byte(0x0, &read_byte);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0, calls.read_calls);
    TEST_ASSERT_EQUAL(0x42, read_byte);         // Verify that the contents of read_byte aren't change in the event of a null read event

    status = bus_write_byte(0x0, 0x0);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0, calls.write_calls);

    status = bus_execute_clock_cycle();
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(0, calls.clock_calls);
}

void test_bus_out_of_range_read_write(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    TEST_ASSERT_EQUAL(0, calls.read_calls);
    TEST_ASSERT_EQUAL(0, calls.write_calls);
    TEST_ASSERT_EQUAL(0, calls.clock_calls);

    uint8_t read_byte = 0;
    status = bus_read_byte(0x2000, &read_byte);
    TEST_ASSERT_EQUAL(STATUS_EFAILURE, status);
    TEST_ASSERT_EQUAL(0, calls.read_calls);

    status = bus_write_byte(0x2000, 0x0);
    TEST_ASSERT_EQUAL(STATUS_EFAILURE, status);
    TEST_ASSERT_EQUAL(0, calls.write_calls);
}

void test_bus_zero_size_device(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls = {0};

    bus_device_t device = {
      .events = {
        .on_clock_cycle = test_clock,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls,
      .address = 0x0,
      .size = 0x0,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    uint8_t data = 0x42;
    status = bus_read_byte(0x0, &data);
    TEST_ASSERT_EQUAL(STATUS_EFAILURE, status);
    TEST_ASSERT_EQUAL_HEX8(0x42, data);
    TEST_ASSERT_EQUAL(0, calls.read_calls);

    status = bus_write_byte(0x0, 0xA5);
    TEST_ASSERT_EQUAL(STATUS_EFAILURE, status);
    TEST_ASSERT_EQUAL(0, calls.write_calls);

    // Clock callbacks are not address-routed; they fire regardless of region size.
    status = bus_execute_clock_cycle();
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(1, calls.clock_calls);
}

void test_bus_multiple_devices(void)
{
    status_t status = STATUS_SUCCESS;
    bus_calls_t calls_a = {0};
    bus_calls_t calls_b = {0};

    bus_device_t device_a = {
      .events = {
        .on_clock_cycle = NULL,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls_a,
      .address = 0x0000,
      .size = 0x1000,
    };

    bus_device_t device_b = {
      .events = {
        .on_clock_cycle = NULL,
        .on_read = test_read,
        .on_write = test_write
      },
      .context = &calls_b,
      .address = 0x1000,
      .size = 0x1000,
    };

    status = bus_register_device(BUS_DEVICE_CPU, &device_a);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    status = bus_register_device(BUS_DEVICE_RAM, &device_b);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);

    uint8_t rw_byte = 0;

    // Upper boundary of device A triggers only A
    set_readback(0x42);
    status = bus_read_byte(0x0FFF, &rw_byte);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL_HEX8(0x42, rw_byte);
    TEST_ASSERT_EQUAL(1, calls_a.read_calls);
    TEST_ASSERT_EQUAL(0, calls_b.read_calls);
    TEST_ASSERT_EQUAL(0x0FFF, calls_a.last_addr);

    status = bus_write_byte(0x0010, 0x5A);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(1, calls_a.write_calls);
    TEST_ASSERT_EQUAL(0, calls_b.write_calls);
    TEST_ASSERT_EQUAL(0x0010, calls_a.last_addr);
    TEST_ASSERT_EQUAL(0x5A, calls_a.last_data);

    // Lower boundary of device B triggers only B
    set_readback(0xA5);
    status = bus_read_byte(0x1000, &rw_byte);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL_HEX8(0xA5, rw_byte);
    TEST_ASSERT_EQUAL(1, calls_a.read_calls);
    TEST_ASSERT_EQUAL(1, calls_b.read_calls);
    TEST_ASSERT_EQUAL(0x1000, calls_b.last_addr);

    status = bus_write_byte(0x1FFF, 0xA5);
    TEST_ASSERT_EQUAL(STATUS_SUCCESS, status);
    TEST_ASSERT_EQUAL(1, calls_a.write_calls);
    TEST_ASSERT_EQUAL(1, calls_b.write_calls);
    TEST_ASSERT_EQUAL(0x1FFF, calls_b.last_addr);
    TEST_ASSERT_EQUAL(0xA5, calls_b.last_data);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_bus_invalid_params);
    RUN_TEST(test_bus_out_of_range_address);
    RUN_TEST(test_bus_callback_read);
    RUN_TEST(test_bus_callback_write);
    RUN_TEST(test_bus_callback_clock);
    RUN_TEST(test_bus_null_callbacks);
    RUN_TEST(test_bus_out_of_range_read_write);
    RUN_TEST(test_bus_read_invalid_params);
    RUN_TEST(test_bus_zero_size_device);
    RUN_TEST(test_bus_multiple_devices);

    return UNITY_END();
}
