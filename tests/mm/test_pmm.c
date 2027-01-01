#include "pmm.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const size_t frames = (PMM_LIMIT - PMM_BASE) / PMM_FRAME_SIZE;
    assert(pmm_alloc_frame() == 0u);
    pmm_init();
    assert(pmm_alloc_frames(0) == 0u);
    assert(pmm_alloc_frames(SIZE_MAX) == 0u);
    assert(pmm_alloc_frames(frames + 1) == 0u);
    assert(pmm_alloc_frame() == PMM_BASE);
    pmm_init();
    assert(pmm_alloc_frames(frames - 1) == PMM_BASE + PMM_FRAME_SIZE);
    assert(pmm_alloc_frame() == 0u);
    assert(pmm_bytes_free() == 0u);
    assert(pmm_bytes_used() == PMM_LIMIT - PMM_BASE);
    puts("PMM regression: OK");
    return 0;
}
