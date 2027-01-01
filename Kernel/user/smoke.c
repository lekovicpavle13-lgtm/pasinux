/* Boot-time ELF32 loader and syscall regression. No libc. */
typedef unsigned int u32;
static volatile u32 zeroed;
static volatile u32 initialized = 42u;

static u32 call(u32 nr, u32 arg, u32 arg2)
{
    u32 ret;
    __asm__ volatile ("int $0x80" : "=a"(ret) : "a"(nr), "b"(arg), "c"(arg2) : "memory");
    return ret;
}

void _start(void)
{
    if (zeroed == 0u && initialized == 42u &&
        call(0u, 0u, 0u) == 0xFFFFFFFFu &&
        call(0u, 0xC0000000u, 0u) == 0xFFFFFFFFu) {
        zeroed = 1u;
        /* Deliberately leave a file open; the next process must receive fd 2 again. */
        if (zeroed == 1u && call(3u, (u32)"KERNEL.BIN", 1u) == 2u) {
            call(0u, (u32)"[ELFTEST] ELF32 data, BSS and syscall validation OK\n", 0u);
        }
    }
    call(1u, 0u, 0u);
    for (;;) {}
}
