*This project has been created as part of the 42 curriculum by dmavrovo.*

# Codexion

## Description

Codexion is a multi-threaded simulation of the classic Dining Philosophers
problem, reframed as coders in a shared co-working space. Each coder
alternates between compiling, debugging, and refactoring. Compiling requires
holding two USB dongles simultaneously — one shared with the coder to their
left, one shared with the coder to their right — so the program models
resource contention, deadlock avoidance, fairness, and precise deadline
monitoring using POSIX threads, mutexes, and condition variables.

The simulation stops either when a coder fails to start compiling within
`time_to_burnout` milliseconds of their last compile (they "burn out"), or
once every coder has completed at least `number_of_compiles_required`
compiles.

## Instructions

### Compilation

```bash
cd coders
make (or make re)
```

### Usage

./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler

| Argument | Description |
|---|---|
| number_of_coders | Number of coders (and dongles) |
| time_to_burnout | ms since last compile start before a coder burns out |
| time_to_compile | ms spent compiling |
| time_to_debug | ms spent debugging |
| time_to_refactor | ms spent refactoring |
| number_of_compiles_required | Simulation stops once every coder reaches this compile count |
| dongle_cooldown | ms a dongle stays unavailable after being released |
| scheduler | `fifo` or `edf` — how contested dongles are granted |

```bash
# 1. Compilation
make re

# 2. Basic run (no burnout, all finish)
./codexion 5 800 100 100 100 2 50 fifo

# 3. Burnout edge case
./codexion 4 200 100 100 100 10 50 edf

# 4. Valgrind leak check
valgrind --leak-check=full --show-leak-kinds=all ./codexion 5 800 100 100 100 1 50 fifo

# 5. Helgrind (with suppression)
valgrind --tool=helgrind --suppressions=codexion.supp ./codexion 5 800 100 100 100 1 50 fifo

# 6. EDF tie-breaker contention (2 coders, same deadline, higher ID should compile first)
./codexion 2 800 100 100 100 1 0 edf
```

### Blocking cases handled

Deadlock: Coders always grab the lower-address dongle first. This breaks circular wait — no coder can hold one dongle while waiting for another in a cycle.

Starvation: Each dongle has its own 2-slot queue. fifo serves requests in arrival order; edf serves the coder with the nearest burnout deadline. On an exact tie, the higher coder_id wins.

Cooldown: A dongle records free_since and refuses re-entry until dongle_cooldown ms have passed. Waiting coders use pthread_cond_timedwait to sleep until the exact expiry.

Burnout: The monitor polls every 1 ms. If now - last_compile_start >= time_to_burnout, it logs burnout, sets the stop flag, and wakes everyone.

Clean shutdown: When a coder is stopped while waiting in dongle_acquire, it removes itself from the dongle's queue with pqueue_remove before returning. Without this, the dead entry would block the paired coder forever.

Log races: All output goes through one mutex-protected function. Lines never interleave.

Progress races: last_compile_start and compile_count are read by the monitor but written by the coder thread. Both operations take the same per-coder progress_lock, so the monitor never reads a torn value.

### Thread synchronization mechanisms

pthread_mutex_t guards every shared variable: each dongle's state, each coder's progress_lock, the global stop flag, and the logger.

pthread_cond_t (one per dongle) lets waiting coders sleep instead of spin. pthread_cond_wait is used when waiting for another coder to release the dongle; pthread_cond_timedwait is used when the dongle is free but still on cooldown.

pthread_cond_broadcast is sent on every dongle_release and again by the monitor during shutdown. This guarantees no thread is left sleeping on a condition variable after the simulation has ended.

Atomic check-then-act: A coder can only take a dongle after passing my_turn (free, cooldown expired, and first in queue). This test only happens while holding the dongle's mutex, so two threads can never observe "free" simultaneously and both grab it.

Monitor → coder stop signal: The monitor sets a mutex-protected t_stop flag, then broadcasts on every dongle's condition variable. Coders blocked in dongle_acquire wake up, see the flag, clean their queue entry, and exit cleanly.

## Resources

- POSIX Threads Programming (LLNL): https://hpc-tutorials.llnl.gov/posix/
- `man pthread_mutex_lock`, `man pthread_cond_wait`, `man pthread_cond_timedwait`
- Dijkstra's Dining Philosophers problem and Coffman's deadlock conditions
- Earliest Deadline First scheduling (real-time scheduling theory)
- The Linux Programming Interface, Michael Kerrisk

AI was used for debugging Helgrind race-condition reports and reviewing condition-variable usage in dongle.c. The code was compiled and actually run against multiple scenarios during development.

Helgrind Suppression File
Save as codexion.supp and run with:
```bash
valgrind --tool=helgrind --suppressions=codexion.supp ./codexion ...
```
codexion.supp
{
   glibc-2.34-condvar-fp
   Helgrind:Misc
   obj:/usr/libexec/valgrind/vgpreload_helgrind-amd64-linux.so
   fun:__pthread_cond_wait_common
   fun:pthread_cond_timedwait@@GLIBC_2.3.2
   ...
   fun:dongle_acquire
}
