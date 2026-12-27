*This project has been created as part of the 42 curriculum by jifoo.*

# Codexion

## Description

A group of coders sits around a circular table, with one USB dongle between
each pair of neighbours. To compile, a coder needs **both** dongles next to
them, so neighbours cannot compile at the same time.

Each coder is a thread that repeats **compile, debug, refactor**. A coder who
goes longer than `time_to_burnout` without starting a new compile burns out,
which ends the simulation. It also ends once every coder has compiled the
required number of times.

The goal is to share the dongles fairly and safely, so that nobody burns out
when the timings make that possible. Three rules make this harder:

- **Cooldown:** a released dongle cannot be used again straight away.
- **Fair turns:** `fifo` serves whoever asked first; `edf` (earliest deadline
  first) serves whoever is closest to burning out.
- **Fast detection:** a burnout must be reported within 10 ms.

## Instructions

### Build

```bash
make          # builds ./codexion
make clean    # removes object files
make fclean   # removes object files and the binary
make re       # rebuilds from scratch
```

### Run

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

### Examples

```bash
./codexion 5 800 200 200 200 7 0 fifo    # no burnout
./codexion 4 410 200 100 100 10 0 edf    # tight timing, no burnout
./codexion 4 310 200 100 100 10 0 fifo   # a coder burns out at about 310 ms
./codexion 1 800 200 200 200 3 0 fifo    # only one dongle: burns out at 800 ms
```

### Check for memory leaks (Valgrind)

```bash
make re
valgrind --leak-check=full ./codexion 5 800 200 200 200 3 0 fifo
```

### Check for data races (ThreadSanitizer)

```bash
make re CFLAGS="-Wall -Wextra -Werror -pthread -g -fsanitize=thread"
./codexion 5 800 200 200 200 3 0 fifo
```

No `WARNING: ThreadSanitizer` in the output means that no data race was found.
Run `make re` afterwards to return to the normal build.

## Blocking cases handled

### Deadlock

A deadlock is when everyone waits for someone else, so nobody can move. It needs
all four of Coffman's conditions at once, so removing one is enough:

| Condition | In this project |
|---|---|
| Mutual exclusion | Kept: a dongle is used by one coder at a time |
| No preemption | Kept: a dongle is never taken away from a coder |
| Hold and wait | **Removed:** a coder takes both dongles, or neither |
| Circular wait | **Removed:** the lower-numbered dongle's mutex is always locked first |

### Starvation

Starvation is when a coder keeps being passed over. To prevent it, each dongle
has a **waiting list**, a priority queue (heap) written for this project:

- A coder joins the lists of both dongles, and may take them only when both are
  available **and** they are first in both lists.
- `fifo` orders the list by arrival ticket. `edf` orders it by burnout deadline
  (`last_compile_start + time_to_burnout`), using the ticket to break ties.
- At the start, all deadlines are equal, so long chains of waiting coders could
  form. Even-numbered coders therefore wait 1 ms, letting the odd-numbered ones
  go first.

### Dongle cooldown

Releasing a dongle records when it can be used again (`available_at`). Waiting
coders re-check at least every millisecond, so they notice when it is over.

### Precise burnout detection

A separate **monitor** thread checks every coder about every 0.5 ms, well within
the 10 ms limit.

### Log serialization

- Only one thread can print at a time, so lines never mix.
- A coder logs "is debugging" **before** releasing its dongles, so a neighbour's
  "has taken a dongle" always comes after it.
- The monitor stops the simulation and prints `burned out` in one uninterrupted
  step, so it is always the last line.

### Other cases

- **A single coder** has only one dongle, so they burn out as expected.
- **Clean finish:** waiting and sleeping coders keep checking the stop flag, so
  every thread ends before memory is freed.
- **Failed setup:** only what was successfully created is cleaned up.

## Thread synchronization mechanisms

- A **mutex** (`pthread_mutex_t`) is a lock that one thread can hold at a time.
- A **condition variable** (`pthread_cond_t`) is a waiting room, where a thread
  sleeps until another one signals a change.

| Name | Type | Purpose |
|---|---|---|
| `mutex` (per dongle) | mutex | Protects the dongle's state and waiting list |
| `cond` (per dongle) | condition | Where coders wait for that dongle |
| `compile_mutex` (per coder) | mutex | Protects the last compile time and compile count |
| `state_mutex` | mutex | Protects the start flag, stop flag and ticket counter |
| `state_changed` | condition | Start gate: threads wait here to begin together |
| `log_mutex` | mutex | Lets one thread print at a time |

### How the threads work together

- **Coder to coder:** if it is not their turn, a coder sleeps without holding
  any lock, so neighbours can carry on. Releasing a dongle wakes the coders
  waiting for it. The sleep also ends after 1 ms (`pthread_cond_timedwait`),
  because nothing signals the end of a cooldown.
- **Coder to monitor:** coders record their compile time and count under
  `compile_mutex`. The monitor copies them under the same mutex, then decides.
- **Monitor to coders:** the monitor sets a shared stop flag, which coders check
  in their main loop, while waiting and while sleeping.

### Race conditions prevented

| What could go wrong | How it is prevented |
|---|---|
| Two coders take the same dongle | It is checked and taken while its mutex is held |
| The monitor reads a time while it is changing | Both sides use `compile_mutex` |
| Two coders get the same ticket | The counter is updated under `state_mutex` |
| A message appears after `burned out` | Stopping and printing happen together under `log_mutex` |

Locks that are held together are always taken in the same order: the lower
dongle before the higher one, and `state_mutex` last.

## Resources

- Manual pages: `pthread_create`, `pthread_join`, `pthread_mutex_lock`,
  `pthread_cond_wait`, `pthread_cond_timedwait`, `gettimeofday`
- [POSIX: pthread_cond_timedwait](https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_cond_timedwait.html)
- E. G. Coffman, M. Elphick, A. Shoshani, *System Deadlocks*, ACM Computing
  Surveys, 1971
- C. L. Liu, J. W. Layland, *Scheduling Algorithms for Multiprogramming in a
  Hard-Real-Time Environment*, Journal of the ACM, 1973 (EDF)

### AI usage

Claude (Anthropic) was used as a tutor during the project, for:

- **Explanations:** mutexes, condition variables, Coffman's conditions, heaps.
- **Code review and testing:** finding bugs, running test scenarios, Valgrind
  and ThreadSanitizer.
- **Design guidance:** taking both dongles or neither, one heap per dongle and
  the 1 ms start delay were suggested by the AI, then implemented by me.
- **Norm:** splitting long functions without changing their logic.
