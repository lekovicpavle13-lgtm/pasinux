# Reclaimable foreground process resources

PASINUX previously allocated user physical frames monotonically and leaked page
directories, page tables and open descriptors on every normal application exit.
With only 512 physical frames in the 2 MiB user pool, repeated use could exhaust
memory even when no applications remained active.

This feature introduces reusable frames with checked range freeing, privately
owned user mappings, page-wise ELF loading (no contiguous frame requirement),
and teardown after restoring the kernel CR3. The trap stack and open user file
descriptors are released on normal termination. A failed partial ELF load rolls
back every mapped page, table and directory. The shared higher half is never
destroyed. The scheduler still supports only one synchronous foreground user
program at a time; the kernel remains single-CPU.

## Verification

- Hosted PMM regression covers initial/exhausted state, bounds, double free,
  atomic rejection of partially unallocated ranges, fragmentation and reuse.
- QEMU starts the isolated ring-3 test, rejects duplicate mapping and active
  directory destruction, then runs the same ELF eight times. The ELF leaves a
  descriptor open intentionally and checks that the next invocation can obtain
  fd 2; it also checks initialized data and freshly zeroed BSS.
- Boot reserves all but five PMM frames, attempts another ELF launch and
  verifies the partial failure returns all acquired frames without freeing the
  reservation. The boot gate requires all eight ELF markers and the lifecycle
  success marker.

## Boundaries

This is groundwork for a richer process model, not multitasking, virtual memory
overcommit, hardware discovery or fault recovery. User exceptions still panic
the kernel; no user-fault termination, per-process concurrent FD table, SMP
synchronization or physical hardware validation is implemented. The QEMU boot
fixture does not exercise networking. No changes to the legacy duplicate tree.
