#ifndef PICTASK_CORE_H
#define PICTASK_CORE_H
#include <stdint.h>
#include <stdbool.h>
#define RAM_SIZE (4UL << 20)
bool core_init(uint8_t *ram, const char *path);
void core_done(void);
void core_step(int budget);
void core_tick(uint32_t elapsed_us);
void core_key(uint8_t scan);
const uint8_t *core_cells(void);
int core_cursor(void);
#endif
