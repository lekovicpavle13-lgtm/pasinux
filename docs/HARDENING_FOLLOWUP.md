# Hardening integration and CI follow-up

The earlier corrections from JJTGG were merged upstream in [PR #1](https://github.com/lekovicpavle13-lgtm/pasinux/pull/1) and [PR #2](https://github.com/lekovicpavle13-lgtm/pasinux/pull/2). The exact earlier fix branch tip, `f9b98f48b7f040ad356e62c4d6988471f8d88af8`, is an ancestor of the baseline upstream commit `3f9079a1188cae28c9b49f2f3763fcffd79fadf1`. This follow-up does not resubmit the merged changes.

## Scope

- Separate native hosted, COFF kernel and ELF32 user toolchains; build all disk artifacts from source.
- Initialize the PMM at boot. Launch the ring-3 example from its own user mappings rather than exposing the higher-half kernel.
- Maintain the C calling convention across SYS_EXIT and clear the direction flag on interrupt entry.
- Clear complete ELF segment pages and user stack frames; separate code and writable data in user binaries.
- Run a tiny ELF32 program testing initialized data, BSS, writable user memory and invalid syscall pointer rejection.
- Replace stale autotools workflow with hosted sanitizer and PMM boundary checks. Require genuine boot, filesystem, timer, paging, ELF and TUI markers in the QEMU job.

## Verification

From repository root on Linux (GNU Make 4.3+):

```sh
make -C Kernel clean
make -C Kernel -j2
timeout 15s Kernel/kernel_sim </dev/null
make -C Kernel -j2 sanitize
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 Kernel/kernel_sim_san </dev/null
cc -std=c11 -Wall -Wextra -Werror -IKernel/mm tests/mm/test_pmm.c Kernel/mm/pmm.c -o /tmp/test_pmm
/tmp/test_pmm
# Install nasm, qemu-system-x86, gcc-multilib, gcc-mingw-w64-i686,
# binutils-mingw-w64-i686 before the next commands.
make -C Kernel clean
make -C Kernel -j2 image
readelf -l Kernel/SMOKE.elf
readelf -l Kernel/NOTEPAD.elf
timeout 30s make -C Kernel qemu-headless QEMU_NET="-nic none"
```

The QEMU timeout is intentional; the serial assertion in CI decides whether the kernel actually reached its milestones. A successful hosted run or ELF build alone is not proof of a successful boot.

## Boundaries

The canonical build is `Kernel/`; older duplicate source trees are left untouched. The follow-up process-lifecycle feature adds frame reclamation; see [process lifecycle](PROCESS_LIFECYCLE.md). The physical pool is still bounded to 2 MiB and x86 paging here has no NX support. The boot test does not verify physical hardware, the optional HTTP package fixture, comprehensive network parsing, or all ELF malformed-input cases. This is focused integration work, not a claim that the hobby OS is production-secure.
