// Single-CPU physical frame allocator. See pmm.h for the memory region.
#include "pmm.h"

#define FRAME_COUNT ((PMM_LIMIT - PMM_BASE) / PMM_FRAME_SIZE)

/* One byte per frame keeps the implementation simple (512 bytes total). */
static uint8_t allocated[FRAME_COUNT];
static size_t used;
static int ready;

void pmm_init(void)
{
    if (ready) return;
    for (size_t i = 0; i < FRAME_COUNT; ++i) allocated[i] = 0u;
    used = 0u;
    ready = 1;
}

uint32_t pmm_alloc_frame(void)
{
    return pmm_alloc_frames(1u);
}

uint32_t pmm_alloc_frames(size_t count)
{
    if (!ready || count == 0u || count > FRAME_COUNT - used) return 0u;

    size_t run = 0u;
    for (size_t i = 0u; i < FRAME_COUNT; ++i) {
        run = allocated[i] ? 0u : run + 1u;
        if (run == count) {
            const size_t first = i + 1u - count;
            for (size_t j = first; j <= i; ++j) allocated[j] = 1u;
            used += count;
            return PMM_BASE + (uint32_t)first * PMM_FRAME_SIZE;
        }
    }
    return 0u; /* No contiguous run of the requested length. */
}

int pmm_free_frames(uint32_t phys, size_t count)
{
    if (!ready || !count || phys < PMM_BASE || phys >= PMM_LIMIT ||
        (phys & (PMM_FRAME_SIZE - 1u))) return -1;
    const size_t first = (phys - PMM_BASE) / PMM_FRAME_SIZE;
    if (count > FRAME_COUNT - first) return -1;

    /* Validate the whole range before releasing any frames. */
    for (size_t i = first; i < first + count; ++i) {
        if (!allocated[i]) return -1;
    }
    for (size_t i = first; i < first + count; ++i) allocated[i] = 0u;
    used -= count;
    return 0;
}

uint32_t pmm_bytes_used(void)
{
    return ready ? (uint32_t)used * PMM_FRAME_SIZE : 0u;
}

uint32_t pmm_bytes_free(void)
{
    return ready ? PMM_LIMIT - PMM_BASE - pmm_bytes_used() : 0u;
}
