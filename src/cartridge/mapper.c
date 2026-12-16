#include "mapper.h"

#include "nrom.h"

// According to the C standard, when using designated initializers, any gaps will
// be initialized to 0 (i.e NULL)
static mapper_api_t s_mapper_table[NUM_MAPPERS] = {
    [MAPPER_NROM] = {
            .mapper_load = nrom_load,
            .mapper_read = nrom_read,
            .mapper_write = nrom_write
        },
};

mapper_api_t* mapper_api_get(mapper_number_t mapper_number)
{
    if (mapper_number >= NUM_MAPPERS)
    {
        return NULL;
    }
    return &s_mapper_table[mapper_number];
}