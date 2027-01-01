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
    assert(pmm_free_frames(PMM_BASE, frames) == 0);
    assert(pmm_bytes_used() == 0u);
    assert(pmm_free_frames(PMM_BASE, 1) != 0);
    assert(pmm_free_frames(PMM_LIMIT, 1) != 0);
    assert(pmm_free_frames(PMM_BASE + 1u, 1) != 0);
    assert(pmm_free_frames(PMM_BASE, SIZE_MAX) != 0);

    uint32_t a = pmm_alloc_frames(2);
    uint32_t b = pmm_alloc_frame();
    uint32_t c = pmm_alloc_frames(frames - 3);
    assert(a == PMM_BASE && b == a + 2 * PMM_FRAME_SIZE);
    assert(c == b + PMM_FRAME_SIZE);
    assert(pmm_free_frames(a, 2) == 0);
    assert(pmm_free_frames(a + PMM_FRAME_SIZE, 2) != 0);
    assert(pmm_bytes_used() == (frames - 2) * PMM_FRAME_SIZE);
    assert(pmm_free_frames(c, frames - 3) == 0);
    assert(pmm_alloc_frames(frames - 1) == 0); /* fragmented */
    assert(pmm_alloc_frames(2) == a);
    assert(pmm_free_frames(a, 2) == 0);
    assert(pmm_free_frames(b, 1) == 0);
    assert(pmm_alloc_frames(frames) == PMM_BASE);
    assert(pmm_free_frames(PMM_BASE, frames) == 0);
    assert(pmm_bytes_free() == PMM_LIMIT - PMM_BASE);
    puts("PMM regression: OK");
    return 0;
}
