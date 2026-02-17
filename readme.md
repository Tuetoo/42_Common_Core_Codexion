*This project has been created as part of the 42 curriculum by jiezhang.*

# Codexion

## Description

**Codexion** is a concurrency simulation written in C using POSIX threads.  
It models a group of coders competing for limited shared resources (USB dongles) under strict timing constraints.

Each coder must acquire **two dongles simultaneously** in order to compile. After compiling, the coder enters debugging and refactoring phases before attempting to compile again. If a coder fails to start compiling within a given deadline, they **burn out**, immediately stopping the simulation.

The project focuses on:

- Thread synchronization
- Resource arbitration
- Deadlock prevention
- Starvation avoidance
- Precise time-based monitoring

Two scheduling policies are supported:

- **FIFO** (First In, First Out)
- **EDF** (Earliest Deadline First)

A dedicated monitor thread ensures accurate burnout detection within a **10 ms tolerance**, as required.

---

## Instructions

### Codexion Project Structure

```text
Codexion/
├── Makefile
├── README.md
├── coders/
│ ├── coder.c
│ ├── codexion.c
│ ├── dongle.c
│ ├── heap.c
│ ├── monitor.c
│ ├── scheduler.c
│ ├── scheduler_utils.c
│ ├── utils.c
│ ├── coder.h
│ ├── codexion.h
│ ├── dongle.h
│ ├── heap.h
│ ├── monitor.h
│ ├── scheduler.h
│ └── utils.h
```


### Overview of Modules

#### 1. **codexion.c**
- **Role:** Main entry point; handles parsing arguments, initializing the simulation context, coders, dongles, and scheduler, and launching the simulation threads.
- **Key responsibilities:**
  - `main()` – Parse CLI arguments, initialize context.
  - `init_context()` – Sets up simulation start time and mutexes.
  - `init_dongles()` – Creates `t_dongle` objects.
  - `init_scheduler()` – Sets up `t_scheduler` with policy (FIFO or EDF).
  - `init_coders()` – Initializes `t_coder` objects with thread information.
  - `run_simulation()` – Launch coder threads and monitor thread.
  - `cleanup_all()` – Destroys threads, mutexes, and frees memory.

---

#### 2. **coder.c**
- **Role:** Implements coder thread behavior.
- **Key responsibilities:**
  - `coder_routine()` – Main thread loop; executes compile → debug → refactor cycle.
  - `cycle()` – Handles scheduler acquisition, dongle usage, and logging.
  - `init_coders()` – Sets up each coder with `left` and `right` dongles, initial states, and mutexes.

---

#### 3. **dongle.c**
- **Role:** Manages shared resources (dongles) safely in multithreaded environment.
- **Key responsibilities:**
  - `dongle_create()` / `dongle_destroy()` – Allocate or free dongles.
  - `dongle_available()` – Check if dongle can be used based on cooldown.
  - `dongle_set_state()` – Mark dongle in use or released.
  - `init_dongles()` – Initialize array of dongle pointers.

---

#### 4. **scheduler.c & scheduler_utils.c**
- **Role:** Implements scheduling policy for coders to acquire dongles.
- **Key responsibilities:**
  - Maintain `t_scheduler` queue of requests (`t_request`).
  - `scheduler_acquire()` – Handles selection of coder based on policy and readiness.
  - `scheduler_release()` – Release dongles after compilation.
  - `sched_wait()` – Wait until coder is selected.
  - `find_and_check_selected()` – Check which coder can run safely without conflict.
  - Supports **FIFO** (first-come-first-serve) and **EDF** (earliest deadline first).

---

#### 5. **heap.c**
- **Role:** Implements priority queue operations used in scheduler.
- **Key responsibilities:**
  - `heap_up()` – Maintain heap invariant after insertion.
  - `heap_down()` – Maintain heap invariant after removal.
  - `swap_requests()` – Swap requests in the queue based on policy.
  - **Used to keep scheduler queue ordered** for EDF or FIFO.

---

#### 6. **monitor.c**
- **Role:** Monitor the coders for burnout or completion.
- **Key responsibilities:**
  - `monitor_routine()` – Periodically checks each coder.
  - `check_burnout()` – Ends simulation if a coder exceeds burnout time.
  - `check_completion()` – Ends simulation when required compiles are done.

---

#### 7. **utils.c**
- **Role:** Helper functions used across the program.
- **Key responsibilities:**
  - `get_time_ms()` – Current timestamp in milliseconds.
  - `sleep_ms()` – Sleep for a number of milliseconds.
  - `log_state()` – Thread-safe logging of coder states.
  - `parse_args()` – Parse CLI arguments and configure `t_context`.

---

### Key Data Structures

| Struct         | Description                                                                                    |
|----------------|------------------------------------------------------------------------------------------------|
| `t_context`    | Global simulation settings and state.                                                          |
| `t_coder`      | Represents each coder thread, stores state, last compile time, assigned dongles, and counters. |
| `t_dongle`     | Shared resource with mutex, in-use flag, and last release timestamp.                           |
| `t_scheduler`  | Manages queue of requests and scheduling policy.                                               |
| `t_request`    | A coder’s request to acquire dongles, including order and deadline.                            |
| `t_monitor`    | Monitors coders’ state for burnout or completion.                                              |

---

### How the Program Works

1. **Initialization (codexion.c)**
   - Arguments are parsed.
   - Context (`t_context`), coders (`t_coder`), dongles (`t_dongle`), and scheduler (`t_scheduler`) are initialized.
   - Mutexes, condition variables, and start time are set.

2. **Dongles (dongle.c)**
   - Each dongle is a shared resource between two coders (left and right).
   - Protected by a mutex to prevent simultaneous access.
   - Tracks state: `in_use` and `last_release` for cooldown.
   - Coders must acquire both left and right dongles before compiling.

3. **Coder Threads (coder.c)**
   - Each coder runs in its own thread.
   - Repeatedly executes the **cycle**:
     - Request scheduler permission (`scheduler_acquire`).
     - Acquire left and right dongles.
     - **Compile → Debug → Refactor**.
     - Release dongles and scheduler permission (`scheduler_release`).
   - Logs all state changes:
     - Taking dongle
     - Compiling
     - Debugging
     - Refactoring

4. **Scheduler (scheduler.c / scheduler_utils.c)**
   - Maintains requests from coders in a heap.
   - Chooses which coder can proceed based on policy: FIFO or EDF.
   - Checks fit conditions: whether required dongles are available.
   - Ensures no dongle conflicts between coders.

5. **Monitor (monitor.c)**
   - Runs in its own thread.
   - Checks for **burnout** (coder hasn’t compiled in time) and marks them dead.
   - Checks for **completion** (all coders reached required compile count) and ends simulation.
   - Signals scheduler to wake threads or stop simulation.
   - Computes minimal next deadline to decide sleep time (reduces CPU usage).

6. **Heap (heap.c)**
   - Maintains scheduler queue order according to policy.
   - `heap_up` and `heap_down` maintain the heap property when requests are added or removed.

7. **Utils (utils.c)**
   - Provides time functions: `get_time_ms()`, `sleep_ms()`.
   - Logging helper: `log_state()`.
   - Parses command-line arguments.

---

### Thread & Mutex Lifecycle Diagram
```text
[1] Initialize Resources
    ├─ pthread_mutex_init(&mutex)
    └─ Create other objects if needed

[2] Create Threads
    └─ pthread_create(&thread, NULL, thread_routine, arg)

[3] Threads Running Concurrently
    ├─ Each thread may lock/unlock mutex
    └─ Perform work (cycle, computation, etc.)

[4] Threads Finish
    └─ Thread routine ends (return NULL or pthread_exit)

[5] Join Threads (Main or other thread)
    └─ pthread_join(thread, NULL)
       ├─ Waits for thread to finish
       └─ Reclaims thread resources (stack, control block)

[6] Destroy Mutex/Cond
    └─ pthread_mutex_destroy(&mutex)
       └─ Releases system resources used by the mutex

[7] Free any heap memory
    └─ free(coders), free(dongles), etc.

[End] Program exits cleanly
```
---

### Build & Run

```bash
# Build
make
```

The project is compiled with the following flags:

```bash
-Wall -Wextra -Werror -pthread
```


```bash
# Run simulation
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

example:
```bash
 ./codexion 4 200 50 10 10 2 40 edf
 ```

cleaning:
```bash
make clean   # Remove object files
make fclean  # Remove object files and executable
make re      # Rebuild from scratch
```


### Parameters

- **number_of_coders**  
  Number of coders and dongles (positive integer)

- **time_to_burnout (ms)**  
  Milliseconds before a coder burns out without compiling

- **time_to_compile (ms)**  
  Duration of compilation in milliseconds

- **time_to_debug (ms)**  
  Duration of debugging in milliseconds

- **time_to_refactor (ms)**  
  Duration of refactoring in milliseconds

- **number_of_compiles_required**  
  Number of successful compiles required per coder before normal termination

- **dongle_cooldown (ms)**  
  Milliseconds a dongle is unavailable after release

- **scheduler**  
  Arbitration policy: `fifo` or `edf`


## Resources

- **Dining Philosophers – 42 Guide**  
  [https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2](https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2)

- **Unix Threads in C (Video Series)**  
  [https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2](https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)

- **AI Tools**  
  ChatGPT (OpenAI) and Claude AI (Anthropic)

- **Valgrind Helgrind Manual**  
  [https://edf-hpc.github.io/verrou/hg-manual.html](https://edf-hpc.github.io/verrou/hg-manual.html)


## AI Usage

AI tools were used strictly as learning and productivity assistants, not as autonomous code generators.

AI was used to:

### Understand concepts and assist with the implementation of:
- Threads and concurrent execution
- Mutexes and mutual exclusion
- Condition variables and conditional waiting
- Deadlock scenarios and prevention strategies

### Assist with:
- Binary min-heap implementation for FIFO and EDF scheduling
- Time-Based Structure and Functions
- Code restructuring and readability improvements
- Identifying potential race conditions
- Restructure the responsibilities of each modules

All AI-assisted content was fully reviewed, understood, tested, and manually validated. The final implementation, architectural decisions, and algorithmic logic remain fully under the responsibility of the authors.


## Blocking Cases Handled

### 1. Deadlock Prevention (Coffman's Four Conditions)

The project prevents deadlock by breaking Coffman's necessary conditions:

- **Mutual Exclusion:** Unavoidable — dongles are inherently exclusive resources.  
- **Hold and Wait:** **BROKEN** — The scheduler implements atomic resource acquisition. Coders either acquire **both dongles simultaneously** or acquire none. The `scheduler_acquire()` function holds the global scheduler mutex while checking availability of both dongles, preventing partial acquisition.  
- **No Preemption:** Maintained — Coders voluntarily release dongles after compilation.  
- **Circular Wait:** **BROKEN** — The centralized scheduler with priority queue ordering eliminates circular wait chains. Requests are processed in a globally consistent order (FIFO sequence or EDF deadline), preventing cyclic dependencies.  

### 2. Starvation Prevention

- **FIFO Mode:** Strict request ordering guarantees every coder eventually gets served. The next sequence counter ensures **FCFS(First-Come, First-Served) fairness**.  
- **EDF Mode:** Deadlines naturally prioritize coders closer to burnout. The monitor thread ensures burnout detection occurs within **10ms**, preventing indefinite starvation. EDF uses the sequence number as a tie-breaker when deadlines are equal, maintaining FIFO ordering among equal-priority requests.  

### 3. Data Races

All shared state is protected:

- **Dongle state:** Protected by per-dongle mutexes (`dongle->mutex`)  
- **Coder state:** `compile_count` and `alive` protected by `coder->state_mutex`  
- **Timing data:** `last_compile_start` protected by `coder->time_mutex`  
- **Scheduler queue:** All queue operations protected by `sched->mutex`  
- **Logging:** Serialized via `ctx->log_mutex` to prevent interleaved output  
- **Simulation end flag:** Protected by `ctx->end_mutex`  

### 4. Cooldown Enforcement

The `dongle_cooldown` parameter is enforced in `dongle_available()`:

```c
available = !dongle->in_use && (now - dongle->last_release >= cooldown);
```
The `last_release` timestamp is atomically updated in `dongle_set_state()` when releasing, ensuring cooldown compliance before re-acquisition.

### 5. Precise Burnout Detection

The monitor thread dynamically calculates sleep time based on the earliest deadline:

```c
sleep_time = get_min_deadline(monitor);
if (sleep_time > 1)
    sleep_ms(sleep_time - 1);
```
By sleeping until 1ms before the earliest deadline, the monitor wakes frequently enough to detect burnout within the required 10ms window.

### 6. Single-Coder Edge Case

When `number_of_coders == 1`, there's only one dongle, but compilation requires two. The simulation immediately detects this impossibility and prints the **burnout message** after `time_to_burnout` elapses.  

### 7. Simulation Termination

Two conditions trigger clean termination:

- Any coder burns out → `simulation_end` flag set, all threads wake via broadcast  
- All coders complete required compiles → same termination mechanism  

The `ctx_simulation_end()` helper provides thread-safe checking throughout the codebase.

### 8. Log Serialization
All log messages are serialized through a dedicated mutex (ctx->log_mutex) to prevent interleaved output.

**Solution With Mutex:**
- The entire `printf()` call is wrapped in a critical section
- Each log line is printed atomically
- Output is guaranteed to be one complete line at a time

**Why This Matters:**
- Prevents garbled log output that's impossible to parse
- Ensures accurate timestamp ordering
- Allows reliable debugging and evaluation of the simulation


### 9. Helgrind False Positives

When running the program under Valgrind's Helgrind tool, errors like the following may be reported:
```
Thread #X: pthread_cond_{signal,broadcast}: associated lock is not held by calling thread
Thread #X: pthread_cond_{signal,broadcast}: dubious: associated lock is not held by any thread
```
These are **false positives**. According to the official Valgrind Helgrind manual:

> "Helgrind only partially correctly handles POSIX condition variables. This is because Helgrind can see inter-thread dependencies between a `pthread_cond_wait` call and a `pthread_cond_signal`/`pthread_cond_broadcast` call only if the waiting thread actually gets to the rendezvous first (so that it actually calls `pthread_cond_wait`). It can't see dependencies between the threads if the signaller arrives first. In the latter case, POSIX guidelines imply that the associated boolean condition still provides an inter-thread synchronisation event, but one which is invisible to Helgrind. The result of Helgrind missing some inter-thread synchronisation events is that it may report false positives."

#### POSIX Condition Variables and Mutex Synchronization

In this project, thread synchronization is implemented using a mutex (`sched->mutex`) and a condition variable (`sched->cond`).
Threads follow the standard POSIX pattern:

```c
pthread_mutex_lock(&sched->mutex);
while (!condition)
    pthread_cond_timedwait(&sched->cond, &sched->mutex, &ts);
pthread_mutex_unlock(&sched->mutex);
```

1. **Atomic Semantics** of `pthread_cond_wait`
According to the POSIX specification, `pthread_cond_wait` and `pthread_cond_timedwait` perform the following actions atomically:

- The calling thread is added to the condition variable waiting queue
- The associated mutex is released
- The thread is blocked

This guarantees that no race window exists where the mutex is released before the thread is properly waiting.

2. **Behavior** of `pthread_cond_broadcast`
`pthread_cond_broadcast` does not directly transfer ownership of the mutex to waiting threads.
Instead, it:

- Marks waiting threads as runnable
- Woken threads must re-acquire the mutex before resuming execution
- They can proceed only after the signaling thread releases the mutex


3. **Execution Flow**
- Waiting thread A calls `pthread_cond_timedwait`, releases the mutex, and enters the waiting queue
- Thread B acquires the mutex, updates shared state (e.g., releases dongles), and calls pthread_cond_broadcast
- Thread B unlocks the mutex
- Thread A wakes up, re-acquires the mutex, and re-checks the scheduling condition

```text
Timeline → 
Thread A                   Thread B
---------                  ---------
1. Lock mutex
2. Call pthread_cond_timedwait(&cond, &mutex, ts)
   → Atomic operation:
      - Release mutex
      - Enter the waiting queue
3. Wait for signal or timeout
                              4. Lock mutex
                              5. Modify shared state (e.g., release dongle)
                              6. pthread_cond_broadcast(&cond)
                              7. Unlock mutex
8. A timeout expires
   → Remove from waiting queue
   → Try to re-acquire mutex
9. A acquires mutex and checks the condition
```

This strictly follows the POSIX synchronization model based on:
**mutex-protected shared conditions and condition variables**.
- The **scheduler mutex** protects all queue operations  
- Condition variables are used with proper mutex association  
- **Boolean conditions** provide synchronization (`simulation_end`, `dongle availability`) 

4. **Reason for Helgrind False Positives**
Valgrind Helgrind only partially models POSIX condition variables.
If a waiting thread times out or re-enters the wait loop before another thread signals:

- Synchronization still occurs through the shared boolean condition protected by the mutex
- However, Helgrind only detects direct wait ↔ signal relationships
- It cannot observe synchronization based on state variables and mutex protection

These warnings are false positives, caused by limitations in Helgrind’s internal model rather than incorrect synchronization in the program.Helgrind internally reasons as follows:

- No thread appears to be waiting on the condition variable
- The broadcast therefore seems unrelated to any mutex-protected wait
- As a result, Helgrind cannot verify that the condition variable is being used with a consistent mutex

This leads Helgrind to emit the warning. In the real execution, the mutex is held correctly and the program is properly synchronized.


**Reference:** Valgrind Helgrind Manual - Condition Variables


## Thread Synchronization Mechanisms

### 1. Mutex Types and Usage

#### Global Scheduler Mutex (`sched->mutex`)

- Protects the entire scheduler state: priority queue, size, next sequence counter  
- Serializes all acquire/release operations to ensure **atomic dongle pair allocation**  
- Critical section scope: request insertion, heap operations, dongle state checks, request removal  

#### Per-Dongle Mutexes (`dongle->mutex`)

- Protect individual dongle state: `in_use` flag and `last_release` timestamp  
- Fine-grained locking allows non-conflicting dongles to be checked concurrently  
- Held only during state queries and updates, **not during compilation**  

#### Per-Coder Mutexes

- `coder->time_mutex`: Protects `last_compile_start` for race-free deadline calculation  
- `coder->state_mutex`: Protects `compile_count` and `alive` flag  

#### Context Mutexes

- `ctx->log_mutex`: Serializes all `printf()` calls to prevent interleaved output  
- `ctx->end_mutex`: Protects `simulation_end` flag for clean shutdown  

### 2. Condition Variables

#### Scheduler Condition Variable (`sched->cond`)

- Used for **blocking coders** when their requested dongles aren't available  
- Woken via `pthread_cond_broadcast()` whenever:  
  - A coder releases dongles (potentially freeing resources)  
  - A new request is enqueued (changes scheduling order)  
  - Simulation ends (to wake all waiting threads for termination)  

#### Timed Wait with Timeout

```c
pthread_cond_timedwait(&sched->cond, &sched->mutex, &ts);
```
Prevents indefinite blocking by re-checking conditions every 10ms, allowing responsive simulation end detection.

### 3. Custom Priority Queue (Heap)

Implemented manually in `heap.c` since C89 lacks standard data structures:

- **Min-heap** based on request priority (order or deadline)  
- `heap_up()`: Percolates newly inserted requests to maintain heap property  
- `heap_down()`: Restores heap after removing the root element  
- **Thread-safe** via scheduler mutex protection during all heap operations  

### 4. Deadlock-Free Resource Allocation Algorithm

The `sched_wait()` function implements a sophisticated selection algorithm using:

```c
find_and_check_selected(sched, coder)
```

#### Algorithm

1. **Iterate through the priority queue** to build a conflict-free set of up to `num_dongles / 2` coders.
2. **For each candidate, verify:**
   - Both required dongles are available (cooldown expired, not in use).  
   - No conflict with already-selected coders (no shared dongles).
3. **Select the highest-priority coder** that satisfies both constraints.
4. **Return** whether the current coder is in the selected set.

#### This ensures:

- Multiple coders can acquire dongles concurrently (**parallelism**).  
- No two coders grab the same dongle (**mutual exclusion**).  
- Priorities are respected (**fairness under chosen policy**).

### 5. Race Condition Prevention Examples

#### Example 1: Burnout Detection

```c
pthread_mutex_lock(&coder->time_mutex);
elapsed = get_time_ms() - coder->last_compile_start;
pthread_mutex_unlock(&coder->time_mutex);

if (elapsed >= ctx->time_to_burnout) 
{
    pthread_mutex_lock(&coder->state_mutex);
    if (coder->alive) 
    {
        coder->alive = 0;
        log_state(coder, "burned out");
    }
    pthread_mutex_unlock(&coder->state_mutex);
}
```
- The **double-check pattern** prevents duplicate burnout logs if multiple threads detect the condition simultaneously.

#### Example 2: Atomic Request Enqueue
```c
pthread_mutex_lock(&sched->mutex);
sched->queue[sched->size] = (t_request){coder, sched->next++, deadline};
heap_up(sched->queue, sched->size, sched->policy);
sched->size++;
pthread_cond_broadcast(&sched->cond);
```
- All queue modifications occur atomically under mutex protection, preventing heap corruption.

#### Example 3: Simulation End Broadcast
```c
pthread_mutex_lock(&ctx->end_mutex);
ctx->simulation_end = 1;
pthread_mutex_unlock(&ctx->end_mutex);
scheduler_wake_all(sched);
```
- Ensures all threads observe the end flag and terminate cleanly without busy-waiting.

### 6. Thread-Safe Communication Between Coders and Monitor
The monitor thread and coder threads communicate safely through shared state protected by mutexes. Here are specific examples:

#### Example 1: Monitor Reading Coder Timing Data
Monitor Thread:
```c
static int check_burnout(t_monitor *monitor) 
{
    int i = -1;
    long elapsed;
    
    while (++i < monitor->ctx->number_of_coders) 
    {
        pthread_mutex_lock(&monitor->coders[i].time_mutex);
        elapsed = get_time_ms() - monitor->coders[i].last_compile_start;
        pthread_mutex_unlock(&monitor->coders[i].time_mutex);
        
        if (elapsed >= monitor->ctx->time_to_burnout) 
        {
            pthread_mutex_lock(&monitor->coders[i].state_mutex);
            if (monitor->coders[i].alive) 
            {
                monitor->coders[i].alive = 0;
                log_state(&monitor->coders[i], "burned out");
            }
            pthread_mutex_unlock(&monitor->coders[i].state_mutex);
            return 1;
        }
    }
    return 0;
}
```
Coder Thread (updating timing):
```c
pthread_mutex_lock(&coder->time_mutex);
coder->last_compile_start = get_time_ms();
pthread_mutex_unlock(&coder->time_mutex);
```
Communication Flow:
- Coder atomically updates `last_compile_start` under `time_mutex`
- Monitor atomically reads `last_compile_start` under the same `time_mutex`
- No data race possible - reads and writes are serialized

#### Example 2: Monitor Reading Compilation Progress
Monitor Thread:
```c
static int check_completion(t_monitor *monitor) 
{
    int i = 0;
    int count;
    
    while (i < monitor->ctx->number_of_coders) 
    {
        pthread_mutex_lock(&monitor->coders[i].state_mutex);
        count = monitor->coders[i].compile_count;
        pthread_mutex_unlock(&monitor->coders[i].state_mutex);
        
        if (count < monitor->ctx->number_of_compiles_required)
            return 0;
        i++;
    }
    return 1;
}
```
Coder Thread (updating count):
```c
pthread_mutex_lock(&coder->state_mutex);
coder->compile_count++;
pthread_mutex_unlock(&coder->state_mutex);
```
Communication Flow:
- Coder increments `compile_count` under `state_mutex` after each compile
- Monitor reads all coders' `compile_count` values to check completion
- Atomic operations prevent torn reads (seeing partial updates)

#### Example 3: Monitor Signaling Termination to Coders
Monitor Thread (when burnout detected):
```c
pthread_mutex_lock(&monitor->ctx->end_mutex);
monitor->ctx->simulation_end = 1;
pthread_mutex_unlock(&monitor->ctx->end_mutex);
scheduler_wake_all(monitor->sched);
```

Coder Thread (checking termination):
```c
static void cycle(t_coder *coder) 
{
    if (scheduler_acquire(coder->sched, coder))
        return;
    if (ctx_simulation_end(coder->ctx))
        return (scheduler_release(coder->sched, coder));
}

int ctx_simulation_end(t_context *ctx) 
{
    int end;
    pthread_mutex_lock(&ctx->end_mutex);
    end = ctx->simulation_end;
    pthread_mutex_unlock(&ctx->end_mutex);
    return end;
}
```
Communication Flow:
- Monitor detects termination condition (burnout or completion)
- Monitor sets `simulation_end = 1` under `end_mutex`
- Monitor broadcasts to condition variable (wakes waiting coders)
- Coders check `simulation_end` flag at multiple points
- All coders observe the flag and exit gracefully

#### Example 4: Bidirectional Communication via Scheduler

Coder to Scheduler (requesting resources):
```c
int scheduler_acquire(t_scheduler *sched, t_coder *coder) 
{
    pthread_mutex_lock(&sched->mutex);
    
    // Coder communicates its deadline
    pthread_mutex_lock(&coder->time_mutex);
    deadline = coder->last_compile_start + coder->ctx->time_to_burnout;
    pthread_mutex_unlock(&coder->time_mutex);
    
    // Add request to queue
    sched->queue[sched->size] = (t_request){coder, sched->next++, deadline};
    heap_up(sched->queue, sched->size, sched->policy);
    sched->size++;
    
    // Signal other threads
    pthread_cond_broadcast(&sched->cond);
    
    // Wait for turn
    while (!find_and_check_selected(sched, coder)) 
    {
        pthread_cond_timedwait(&sched->cond, &sched->mutex, &ts);
    }
    
    pthread_mutex_unlock(&sched->mutex);
}
```
Communication Pattern:
- Coder → Scheduler: Passes request with priority information
- Scheduler → Coder: Grants access when resources available
- Coder → Other Coders: Broadcasts when releasing resources
- All communication protected by `sched->mutex`

#### Key Safety Properties:
- Atomicity: Each read/write of shared data is atomic
- Mutual Exclusion: Only one thread accesses shared data at a time
- Visibility: Changes made by one thread are visible to others after mutex unlock
- Ordering: Mutex acquire/release provides memory barriers

### 7. Monitor Thread Communication

The monitor thread operates independently, periodically checking:

- **Burnout conditions** by comparing `get_time_ms()` with `last_compile_start + time_to_burnout`  
- **Completion conditions** by summing `compile_count` across all coders  

On detecting termination conditions, it:

- Sets the `simulation_end` flag  
- Broadcasts to the scheduler condition variable  
- All coder threads wake from `sched_wait()` and exit gracefully  

This decoupled architecture separates **timing enforcement** (monitor) from **resource management** (scheduler).


## Conclusion

Codexion is a carefully designed concurrency simulation that demonstrates safe resource management, precise time-based monitoring, and robust scheduling in a multithreaded environment.  

Through this project, the following skills were exercised and showcased:

- Thread synchronization using mutexes and condition variables
- Deadlock prevention and starvation avoidance
- Priority-based scheduling (FIFO and EDF)
- Safe communication between threads under strict timing constraints
- Accurate monitoring of simulation events and burnout detection

This project serves as a practical illustration of how theoretical concepts like the Dining Philosophers problem, priority queues, and real-time scheduling can be implemented and tested in C with POSIX threads.  

**Acknowledgments:**  
- 42 Curriculum for guiding project requirements  
- Open-source tutorials and documentation for POSIX threads  
- AI tools (ChatGPT, Claude AI) used as learning and productivity assistants  

**Next Steps / Extensions:**  
- Extend scheduler policies (e.g., priority inheritance)  
- Visualize simulation execution using logging
- Introduce variable compile/debug/refactor times per coder to simulate more realistic workloads  

Codexion provides a strong foundation for understanding concurrent programming and safe resource management in complex systems.