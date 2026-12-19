# TNRP Declassified · Hybrid Core Architecture

*Volume 03 · The Nimbus Recompilation Project · December 2026*

[PDF](TNRP-Declassified-Hybrid-Core-Architecture.pdf) · [Reader](index.html) · [Field lab](field-lab/README.md) · [Contents](#p4)

<a id="p1"></a>

![Cover](figures/cover.svg)

<a id="p2"></a>

### Two ways through one address

*Print page 002*

**A call arrives at `0x802499EC`. The executable contains a generated PowerPC translation and an adapted C implementation called `MatrixStack__Upload`. Which one runs, and how does it get back?**

That decision is the subject of this book. In a hybrid core, static recompilation supplies an executable path through the program. Matching decompilation recovers individual routines in a form people can name, check and change. A third source of speed comes from writing native code for a particular block of work. All three can contribute to one call.

The difficult part is preserving the exact state the next instruction will observe. An optimized block may have to leave a register value for generated code, charge the guest clock, update a reservation, write a graphics command and return to a caller with a suspended host stack. The caller observes the whole transaction.

![One guest entry can have two compiled bodies. The native block shown here accelerates part of a body.](figures/fork.svg)

*One guest entry can have two compiled bodies. The native block shown here accelerates part of a body.*

The case study is Dragon Ball Z: Sagas, the GameCube program identified by `GZEE70`. Its final C19B Linux core makes this concrete. We will follow its code down to the return checks, then follow a draw out to the renderer.

Records  ·  [A02](#ref-A02) · [A12](#ref-A12) · [A13](#ref-A13) · [D3](#ref-D3)

<a id="p3"></a>

### How to read the evidence

*Print page 003*

**A build name identifies an experiment. A digest identifies bytes. A test tells you what those bytes did under a particular set of conditions.**

The chapters use three kinds of material. The historical account comes from the development archive, the source trees, the benchmark logs and the retained core libraries. The working route starts with Nimbus Lifter. The field lab lets you exercise selected mechanisms in isolation.

#### A note on time

The core work took place in October 2026. The first Linux package followed in November. The December toolchain makes techniques from those experiments available to other projects. A command you can run today and a dated benchmark have separate records.

| Key | What it opens |
| --- | --- |
| A | A dated record, source inventory, executable check or test report |
| N · D | Nimbus Lifter and the Sagas address book |
| K · G | Kintoun and Eye of Providence |
| L · V | LLVM documentation and the earlier TNRP volumes |

#### What to keep open

Keep `functions.tsv` beside you when you reach the call bridge. It connects the public names to selected addresses and zero-based replacement slots. Use `builds.tsv` to follow compiler attempts and `identities.tsv` to identify outputs.

> **Counter discipline**  
> A field, a game frame, a present and a command each count a different event. Every timing example keeps its unit, scene and configuration. Run the lab with no game files, or use your own input when following the porting instructions.

Records  ·  [A01](#ref-A01) · [A05](#ref-A05) · [A24](#ref-A24) · [A26](#ref-A26) · [A27](#ref-A27)

<a id="p4"></a>

### Contents

*Print page 004*

### The starting point

- [01. The first fight](#p6) · page 6

- [02. First steps with Nimbus Lifter](#p12) · page 12

- [03. Giving the addresses names](#p18) · page 18

- [04. How Kintoun grew](#p24) · page 24

### Making two paths work as one

- [05. When a match can enter the core](#p30) · page 30

- [06. A call in both directions](#p36) · page 36

- [07. The transformations after lifting](#p44) · page 44

- [08. From samples to native kernels](#p52) · page 52

- [09. Memory, clocks and interruptions](#p60) · page 60

### From the CPU to a draw

- [10. Finding the functions that draw](#p66) · page 66

- [11. One ordered graphics stream](#p73) · page 73

### Choosing a release

- [12. How the team chose a core](#p79) · page 79

- [13. The last plain builds](#p86) · page 86

- [14. Teaching the compiler real play](#p93) · page 93

- [15. After the linker](#p99) · page 99

- [16. Reading the finish line](#p105) · page 105

### A working bench

- [17. Take the method to a new port](#p111) · page 111

- [18. The field lab](#p117) · page 117

### The record

- [19. The build register](#p131) · page 131

- [20. Read the implementation](#p151) · page 151

- [21. Source notes](#p168) · page 168

<a id="p5"></a>

### Reader’s map

*Print page 005*

**Trace a mixed call**  
Name the address, follow the adapter and watch the guest return through LR.  
[Chapter 3](#p18) · [Chapter 5](#p30) · [Chapter 6](#p36)

**Inspect a transformation**  
Trace register ownership, hand-tuned regions, memory and time.  
[Chapter 2](#p12) · [Chapter 7](#p44) · [Chapter 8](#p52) · [Chapter 9](#p60)

**Follow one draw**  
Find the store, inspect the record and verify the arithmetic.  
[Chapter 10](#p66) · [Chapter 11](#p73) · [Chapter 18](#p117)

**Compare two builds**  
Reconstruct the measurements, training and release decision.  
[Chapter 1](#p6) · [Chapter 12](#p79) · [Chapter 13](#p86) · [Chapter 14](#p93) · [Chapter 15](#p99) · [Chapter 16](#p105)

**Take the tools to another project**  
Find the matching tools, program-specific boundaries and original sources.  
[Chapter 4](#p24) · [Chapter 17](#p111) · [Chapter 19](#p131) · [Chapter 20](#p151) · [Chapter 21](#p168)

## 1. The first fight

<a id="p6"></a>

### Eleven thousand four hundred fields

*Print page 006*

**On October 19 the all-generated, optimized build took a formatted memory card through the menu, loaded The Arrival and reached a fight. Both sides took damage. The script finished 11,400 video fields without a hang.**

The run crossed 4,846 functions. It was already a substantial executable program. It also gave the team a repeatable way to ask why the game felt slow. The first useful experiment was to remove the display work while keeping the exact same input.

![The two runs produced the same recorded execution trace, ending in e7aa7b4d79d8d85d. These are elapsed seconds.](figures/first.svg)

*The two runs produced the same recorded execution trace, ending in `e7aa7b4d79d8d85d`. These are elapsed seconds.*

The headless path consumed about 53.8 fields per second. With the original window path running on llvmpipe, a software graphics driver, throughput fell to about 19.1 fields per second. Both figures use 11,400 divided by the wall time. The machine was busy.

The 386-second difference includes everything that changed when the window and software rendering were enabled. It is a reason to inspect graphics submission, copies and synchronization. A stopwatch alone cannot assign that entire difference to one rendering function.

> **The first measurement rule**  
> Preserve the route that reaches the interesting work. The first menu can be fast while the first skinned mesh, collision query or sound mix consumes the frame budget.

Records  ·  [A01](#ref-A01) · [A02](#ref-A02) · [A04](#ref-A04)

<a id="p7"></a>

### When more matched C ran slower

*Print page 007*

**An early menu comparison took 25.8 seconds on generated code and 35.6 seconds on the hybrid. The team had made more of the program readable and paid a substantial price to call it.**

A recovered C routine may call a guest routine that has only a generated body. If the guest yields or an interrupt becomes due before that routine finishes, the host cannot discard the C caller’s unfinished stack. An early solution switched execution contexts at these boundaries.

In one measurement, 39.6 million context switches produced 6.8 seconds of system time. The general-purpose switch made two system calls per change. A narrower x86-64 switch reduced wall time from 43.4 to 30.0 seconds on an 8,000-field navigation workload. These figures belong to a separate comparison from the 25.8 and 35.6 second pair.

| Experiment | Earlier | Later |
| --- | --- | --- |
| Context switching on menu route | 43.4 s | 30.0 s |
| Same-thread nesting, switches | 271 million | 9.18 million |
| Budgeted path, paired elapsed time | 150.14 s generated | 142.79 s hybrid |

The last two rows come from overnight gameplay work. One earlier fast comparison had reversed the ordering under compile load. The stronger engineering result was learning which call-outs could stay on the same thread and when a continuation was actually necessary.

#### A useful investment

A correct generated body makes it possible to decline a fast call safely. A named C body makes the reason for the call legible. Efficient cooperation requires a third piece, the agreement at the boundary. Chapter 6 follows it step by step.

Records  ·  [A02](#ref-A02) · [A04](#ref-A04) · [A08](#ref-A08)

<a id="p8"></a>

### Dispatch had its own price

*Print page 008*

**In a headless gameplay profile the team counted 88,600 dispatches and 42,600 guest calls per field. At that frequency, a few saved nanoseconds matter.**

A guest branch-and-link names a target and a return address. A straightforward translation stores both in the guest state and hands control back to a loop. The loop looks up the target, checks events and calls another compiled body. That route works even when the target is discovered at run time.

When the target is known and safe, the same host stack can carry the call. The caller sets the guest return address, invokes the destination and tests the resulting program counter. An unexpected destination still returns to the main loop.

![The prototype’s counts cover the same headless gameplay route. A direct call still executes the callee.](figures/dispatch.svg)

*The prototype’s counts cover the same headless gameplay route. A direct call still executes the callee.*

User CPU time in the hot-set prototype fell from 66.5 to 52.8 seconds. The count fell much farther than the time. Most of the work inside a block still had to happen.

The whole-tree pass subsequently recognized 42,089 of 42,227 direct branch-and-link sites. Its first default depended on the execution mode. Trace comparisons preserved the old path. A run with the new calls enabled needed its own gameplay check.

> **Try the arithmetic**  
> The prototype avoided about 793 million dispatcher visits. Dividing 13.7 seconds by that difference gives about 17 ns per avoided visit. That average covers every change in the prototype. Measuring one instruction would require a different experiment.

Records  ·  [A02](#ref-A02) · [A09](#ref-A09) · [N3](#ref-N3)

<a id="p9"></a>

### A benchmark with two ceilings

*Print page 009*

**The October 20 hardware comparison put the character at the initial spawn in The Arrival. The scene stayed still. That was a deliberate choice for measuring a steady workload.**

The static C build used an emulator-derived service and graphics backend at this stage. The reference was stock Dolphin 2609a. Both used OpenGL on the laptop’s Intel Arc GPU, the same window size and no vertical sync or multisampling. Each setting got two 30-second trials, reversing order for the second trial.

| Mode | Static C | Reference |
| --- | --- | --- |
| 1× · normal rate | 29.97 FPS | 29.97 FPS |
| 5× · normal rate | 29.97 FPS | 29.97 FPS |
| 1× · uncapped | 57.04 FPS | 266.79 FPS |
| 5× · uncapped | 57.10 FPS | 106.23 FPS |

The static build barely changed when internal resolution went from 1× to 5×. The reference slowed substantially. This gave the team two questions. What kept the static path near 57 FPS, and how much picture quality could it buy before the GPU became the limit?

The reference and port used different Mesa releases. They also had different backends and thread arrangements. The numbers describe the configurations a player could run on that day. They do not isolate a universal cost of C, a JIT or a particular compiler.

_The comparable normal-rate figures describe the original roughly 30 FPS game. Uncapping also advances simulation faster. The experimental true 60 FPS setting changes a different part of the game._

Records  ·  [A04](#ref-A04) · [A05](#ref-A05) · [A06](#ref-A06)

<a id="p10"></a>

### What the profiler could see

*Print page 010*

**One thread used 26.282 CPU seconds in a 26.524-second observation. It spent only 0.163 seconds runnable but waiting for the scheduler. The immediate question was what instructions it was executing.**

The team used two 30-second CPU-clock profiles at 199 Hz with call stacks, then lower-overhead 25-second observations at 99 Hz. The uncapped profile permits a disjoint breakdown. Each sample belongs to one row.

![Uncapped process CPU samples. The unknown stack fraction stays visible. The bars do not measure GPU busy time.](figures/cpu.svg)

*Uncapped process CPU samples. The unknown stack fraction stays visible. The bars do not measure GPU busy time.*

The 65.90% subtree contains generated work, functions it calls and low-level services beneath it. Removing the outer dispatch loop would leave most of those instructions in place.

Look at the leaf costs alongside the call tree. Generated function bodies accounted for 36.94% of the uncapped samples. PowerPC helpers used another 11.10%. An out-of-line fused multiply-add helper alone used 4.59%. Those percentages use a different grouping from the figure.

> **Read the denominator first**  
> The 14.50% in graphics processing is already outside the generated subtree. Adding an inclusive rendering caller from inside that subtree a second time would count some samples twice.

Records  ·  [A05](#ref-A05) · [A06](#ref-A06) · [A30](#ref-A30)

<a id="p11"></a>

### Where names change the work

*Print page 011*

**The profile’s hot address `0x802437FC` becomes a question an engineer can act on once it has a name. What does `RenderInstance__DrawGeometry` do every time a mesh is submitted?**

| Address | Recovered name | Inclusive share |
| --- | --- | --- |
| 8020743C | RenderInstance / Render | 23.23% |
| 802437FC | RenderInstance / DrawGeometry | 21.65% |
| 802499EC | MatrixStack / Upload | 12.71% |
| 80248E24 | MatrixStack / Load | 10.51% |
| 801AB608 | Matrix / Invert | 6.75% |

These are overlapping call paths from the October 20 uncapped test. The profile identifies the address first. A symbol table supplies the name. The recovered C for Upload supplies the next level of detail. It branches on matrix mode and can call back into generated inversion and graphics routines.

The named outer routine also points to a test fixture. Save the input matrices and the stack pointer, observe which mode is active, and record the output and the order of GX calls. Now a faster matrix implementation has a precise set of obligations.

In recorded fight 1, the largest named self cost was the free-list search in `MemHeap__FindBestFitBlock` at 1.89%. DrawGeometry accounted for 1.08% self and 5.67% inclusive. Movement changed the work. The team needed a second route before deciding which routines to replace.

_Chapter 8 returns to DrawGeometry. Chapter 11 follows the work it emits, including a draw that starts in one place and receives its vertices elsewhere._

Records  ·  [A06](#ref-A06) · [A14](#ref-A14) · [D1](#ref-D1) · [D3](#ref-D3)

## 2. First steps with Nimbus Lifter

<a id="p12"></a>

### From an executable to source

*Print page 012*

**Use Nimbus Lifter to begin. Start with a copy of your own executable and an empty output directory. You want to see what the compiler can discover before you teach it anything about this game.**

From the pinned Kit 07 checkout, run the following on Linux. Set `DOL` to the path of your input in this shell. The kit also accepts a GameCube disc image containing the executable.

**Field procedure · a first translation**

```sh
./nimbus-lift --verify
DOL=/path/to/main.dol
sha256sum "$DOL"
./nimbus-lift --target gc --input "$DOL" --out ../ppc
cd ../ppc/source
sha256sum --check --strict --quiet SOURCE-SHA256SUMS
make -j4 CC=clang-20
nm -u lifted.o
```

Read `SOURCES.txt` before selecting translation units yourself. A generated tree may contain combined listings and the separate bodies they include. Compiling every C file recursively can define the same function twice. The supplied build files already know which files belong in the link.

#### What the first artifact proves

The default make target produces a relocatable object. Its remaining imports tell the next engineer about services the environment must provide. A working game also needs a memory map, clocks, graphics, audio, input, disc services and a host that can resume the translated program.

> **Keep this checkpoint**  
> Save the input digest, kit revision, profile, range list, emission report and source checksums. A change to any one can alter the identity of a later build.

Records  ·  [N1](#ref-N1) · [N2](#ref-N2) · [A27](#ref-A27)

<a id="p13"></a>

### Put a guest address on the disc

*Print page 013*

**A program counter is an address in the guest machine. To find its instruction in the input file, first locate the section that maps it.**

The Sagas executable is 3,709,120 bytes. Its two text sections cover 3,161,792 bytes. It also has five populated data sections. The entry point is `0x80003100`. The October reconstruction notes and the later lifter input have the same SHA-1, which lets us compare the address maps directly.

![The two text spans meet at 0x800034A0. Widths are schematic. All upper bounds are exclusive.](figures/sections.svg)

*The two text spans meet at 0x800034A0. Widths are schematic. All upper bounds are exclusive.*

The DOL header carries parallel arrays of file offsets, load addresses and sizes in big-endian order. For a request of length `n`, find a nonempty section where the whole request fits. Then translate the displacement within that section.

**Worked translation · all inputs are nonnegative**

```python
def locate(sections, pc, n, file_size):
    for offset, base, size in sections:
        if size and base <= pc and n <= size - (pc - base):
            start = offset + (pc - base)
            if n <= file_size - start:
                return start
    raise ValueError("range outside file-backed sections")
```

An address in zero-initialized storage has no corresponding load bytes. Another common mistake is reading a word at the right offset in host byte order. Verify the entry and a known second instruction before trusting later names.

Records  ·  [A01](#ref-A01) · [A27](#ref-A27) · [N1](#ref-N1)

<a id="p14"></a>

### The eight ranges between counts

*Print page 014*

**The matching project tracks 9,961 function starts. The Sagas build supplies 9,969 generated entries. A join on the actual start addresses accounts for the difference exactly.**

The two lists share all 9,961 mapped starts. The range file covers the remaining text with eight explicit gap entries. Those entries keep code-space coverage intact without pretending the team recovered eight more original function names.

| Start | End, exclusive | Bytes | After |
| --- | --- | --- | --- |
| 80003328 | 80003334 | 12 | ClearGqrRegisters |
| 8000348C | 800034A0 | 20 | InitializeProcessorState |
| 8015B664 | 8015B694 | 48 | HandleWatchpointRequest |
| 8015BE84 | 8015C05C | 472 | SaveExceptionSpecialRegisters |
| 8015C424 | 8015C47C | 88 | RedirectExceptionToHandler |
| 8015CB68 | 8015CB70 | 8 | IsDeviceAccessWatched |
| 80168944 | 8016894C | 8 | Divide64Signed |
| 80306FBC | 80306FC0 | 4 | OSFreeToHeap |

#### Reconstruct the total

The mapped functions cover 3,161,132 bytes. Add the 660 gap bytes to recover 3,161,792, the executable’s entire text extent. Every end in the range file equals the next start. Every mapped size agrees with the public function inventory.

Check both set equality and order. A missing interval and a duplicated one can cancel out in a sum. The field lab supplies the eight intervals and the name immediately before each, with no game bytes.

Records  ·  [A01](#ref-A01) · [A12](#ref-A12) · [A27](#ref-A27) · [D1](#ref-D1)

<a id="p15"></a>

### How a boundary becomes executable

*Print page 015*

**Static lifting turns the effects of instructions into host-compilable operations. The guest program counter still determines where a suspended program must resume.**

Take an invented block. It loads a big-endian word from guest memory, adds seven with 32-bit wraparound, and returns through the guest link register. A compact model of the common path looks like this.

**Instruction effects · illustrative C**

```c
void block(State *s) {
    s->remaining -= 3;
    uint32_t v = read_be32(s, s->gpr[4]);
    if (s->exception) return;
    s->gpr[3] = v + 7u;
    s->pc = s->lr & ~3u;
}
```

The subtraction is an illustrative charge. The generated core assigns costs by its own block rules. Here the memory helper must also know what to do with an invalid address and which guest PC to expose on a fault. The caller observes that state if the helper exits early.

#### A branch with a return address

A PowerPC `bl` records a return in LR. A normal return might consume it immediately. A tail transfer, a guest thread switch or an exception can change the path. The host language returning from `block` only tells the host that this invocation ended. The caller must examine the resulting guest state.

> **An early test**  
> Start just before the load with a valid word, then repeat with a faulting address. Check the PC, destination register, exception and cycle charge in both cases. A test that reads only the successful return value misses the harder half.

Records  ·  [N1](#ref-N1) · [N2](#ref-N2) · [A09](#ref-A09) · [A12](#ref-A12)

<a id="p16"></a>

### A function can enter in the middle

*Print page 016*

**A compiler can see a direct branch inside a function. It cannot assume every future entry arrives through the first instruction of that function.**

An interrupted block, a jump table or the saved return from an earlier call can place the PC at an interior label. A compiled function therefore needs an entry protocol. The common case can start at the first block. A secondary entry path dispatches to valid interior locations and reconstructs the locals required there.

![A completed call resumes at its link address. An unexpected PC exits to the dispatcher with the guest state published.](figures/resume.svg)

*A completed call resumes at its link address. An unexpected PC exits to the dispatcher with the guest state published.*

A symbol table that says `f` owns a range answers which body may handle a PC. It does not say every byte is a legal entry, that a local initialized at the top is valid on re-entry, or that a saved C stack can be reconstructed from a guest address.

#### The first guard to add

Try entering a post-call label with a destination register set by the callee. Poison the host locals first. If the generated body reads an old local instead of reloading the register, the normal entry test may still pass. Chapter 7 returns to this exact class of error.

Records  ·  [A09](#ref-A09) · [N2](#ref-N2) · [N3](#ref-N3) · [N12](#ref-N12)

<a id="p17"></a>

### The same input with different knowledge

*Print page 017*

**An unassisted discovery run and a run supplied with a checked address map can partition the same executable differently. Record which one you measured.**

| Saved translation | Generated entries | Scope |
| --- | --- | --- |
| Earlier typed intake | 10,024 | Automatic discovery and entry probe |
| December base run | 9,981 | A different compiler configuration |
| GX profile with the range file | 9,969 | Explicit guest ranges |
| Sagas bind run | 9,969 | Ranges and 5,935 replacement records |

The entry probe stopped at a special-purpose register read after 12 dispatches. That is a useful host boundary to inspect. The bind run’s replacement addresses match all 5,935 in the historical table. Its batch count and transformations differ from the release build.

#### Separate the public kit from the integration

The portable driver initializes `matched_c` to false. It can produce a complete translation without a private library of adaptations. A port that owns a replacement registers it with the host and prevents direct calls from bypassing its hook. That binding policy is part of the host’s design.

For the worked route, start with Nimbus Lifter. For performance history, identify the measured program by its build and date. The December builds recorded compilation and probe results. All October game rates in this volume come from the corresponding historical experiments.

> **Check the boundary**  
> If an expected function vanishes after discovery, compare addresses, lengths and input hashes. An equal number of output functions can conceal a different partition.

Records  ·  [A12](#ref-A12) · [A27](#ref-A27) · [N1](#ref-N1) · [N2](#ref-N2) · [N16](#ref-N16)

## 3. Giving the addresses names

<a id="p18"></a>

### Recovering the shape of a program

*Print page 018*

**The disc contained an executable with no original debug map. For profiling, a guest address was enough to find expensive code. To change it safely, the engineers needed to know what it did.**

Start with a caller that passes an address to a known library routine. Follow the values placed in argument registers just before the call. Trace each load back to an object, a fixed data address or the caller’s stack. Compare several callers before giving a field a type.

A C++ virtual call offers another clue. An object points at a table. Calls through the same slot across related objects suggest a common role. A slot offset alone cannot distinguish a draw callback from a state update. Look at who writes the table and which objects reach the call.

![A name is an annotation on a stable address. It can improve without changing the instructions at that address.](figures/name.svg)

*A name is an annotation on a stable address. It can improve without changing the instructions at that address.*

The October 15 project record counted 892 named functions and 118 matched. By the October 21 archive the naming record and the function database each had 9,281 named entries. The same database identified 6,153 matches.

#### Keep an evidence trail

Record the call site, argument locations and observed return use with each proposed name. A later engineer can revise the annotation without changing the comparison key. This is also how a profile recorded before a naming pass can acquire useful names afterward.

Records  ·  [A01](#ref-A01) · [A06](#ref-A06) · [D1](#ref-D1) · [D7](#ref-D7)

<a id="p19"></a>

### Read a call chain before reading instructions

*Print page 019*

**The address `0x802499EC` occupies 916 bytes in the original program. The first six lines of its named body expose the data shapes that matter.**

[MatrixStack / Upload · public matched source](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/MatrixStack/Upload.c#L24-L29)

```c
void MatrixStack__Upload(void) {
    f32 gx[12];
    f32 a[16];
    f32 b[16];
    s32 mode = lbl_803DCDE8;
    if (mode == 0) {
```

Two 16-float matrices hold intermediate values. The 12-float array is large enough for three rows of four values. Follow the three branches before attaching additional meanings to the buffers.

| Mode | Purpose | Calls visible in the recovered C |
| --- | --- | --- |
| 0 | Projection | Transpose a 4×4 matrix and call GXSetProjection |
| 1 | Model view | Load position, attempt inversion, transpose, load normals |
| 2 | Texture | Read the active stage, select a matrix ID, load texture matrix |

[The inversion result controls the copy](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/MatrixStack/Upload.c#L101-L105)

```c
        Matrix__ToGXMtx(a, gx);
        GXLoadPosMtxImm(gx, 0);
        if (Matrix__Invert(a, b) != 0) {
        a[0] = b[0];
        a[1] = b[1];
```

Now the question is specific. What remains in `a` when inversion fails? The copy from `b` is conditional. An implementation that always uses the inverse can place uninitialized or stale data in the normal matrix.

_The function names describe reverse-engineered roles. The code and the recorded calls still determine the behavior._

Records  ·  [A06](#ref-A06) · [A13](#ref-A13) · [D1](#ref-D1) · [D3](#ref-D3)

<a id="p20"></a>

### Three sorts of progress

*Print page 020*

**A name, a source match and an enabled replacement answer three separate engineering questions. Store them in separate columns.**

![The October 21 naming and matching figures use 9,961 mapped functions. The adapter count belongs to a later build.](figures/measures.svg)

*The October 21 naming and matching figures use 9,961 mapped functions. The adapter count belongs to a later build.*

The October 21 progress file contains a stale top-level counter as well as a longer matched list. The list, the detailed totals and the database agree on 6,153. The snapshot in the October 22 build plan has 6,175. The later public table reports 6,636. An address may have acquired a new status after a release was sealed.

In the published snapshot, 6,636 of 9,961 functions are matched. They occupy 991,716 of 3,161,132 mapped code bytes. That is 66.62% by function count and 31.37% by size. A successful run through many small helpers moves the first number faster.

#### A fourth denominator

Neither number predicts the fraction of execution time replaced. A tiny allocator, called millions of times, can outweigh a long function that runs only on a rare menu transition. Count actual calls or sampled time on the route you care about.

Records  ·  [A01](#ref-A01) · [A08](#ref-A08) · [A12](#ref-A12) · [A27](#ref-A27) · [D1](#ref-D1) · [D7](#ref-D7)

<a id="p21"></a>

### Find the compiler that left the code

*Print page 021*

**Two adjacent addresses can belong to code produced by different compilers. A perfect C expression under the wrong compiler can leave you chasing a match that its scheduler will never produce.**

The team compared compilations against target words. The game-code configuration settled on SN Systems ProDG 3.9.3 through Wine, based on GCC 2.95.3, with `-O2`. Several package revisions produced identical output on the test functions. That pins a useful reproducer without uniquely dating the original compiler.

| Address band or example | Source family | Starting compiler |
| --- | --- | --- |
| 800032C0 | Reset on pad combination | MWCC GC 1.x |
| 8015AB00–8015DA44 | Debug stub routines | MWCC GC 1.x |
| 80169938–8017D798 | OS and device libraries | MWCC GC 1.x |
| 802CEA28–802E9CD0 | Matrix, AX and GX routines | MWCC GC 1.x |
| 802E9CD0–802EB23C | Virtual memory routines | MWCC GC 2.0 |
| Most game logic | Game modules | ProDG 3.9.3 |

A stack allocation followed by link-register handling or the reverse order can suggest a compiler family. Check the whole prologue, epilogue and surrounding routines before changing presets. A short leaf may have neither stack nor saved LR.

> **Practical check**  
> Use several known matches to validate the compiler, flags, includes and small-data bases. A single successful leaf gives very little information about instruction scheduling.

Records  ·  [A01](#ref-A01) · [D2](#ref-D2) · [K7](#ref-K7)

<a id="p22"></a>

### Rebuild the missing link step

*Print page 022*

**A compiler can leave parts of the instruction stream unresolved until a linker places the program. Comparing those object bytes directly with an installed function can report a difference created solely by placement.**

Suppose a branch-and-link instruction is placed at `0x1000` and its target is `0x1040`. The displacement is `0x40`. For a relative branch with link set, the final word in this example is `0x48000041`. Moving both addresses by the same amount preserves that displacement. Moving the target alone changes it.

**Worked example · a relative PowerPC branch**

```python
def branch_link(pc, target):
    delta = target - pc
    if delta % 4 or not -(1 << 25) <= delta < (1 << 25):
        raise ValueError("invalid relative branch")
    word = 0x48000001 | (delta & 0x03fffffc)
    return word.to_bytes(4, "big")
```

Data addressing has its own trap. If an upper immediate is followed by an addition of a signed low half, `0x12348000` needs upper half `0x1235` and low half `0x8000` interpreted as −32,768. An unsigned OR sequence follows a different rule.

Kintoun reads the object’s relocation type, function position, external symbols and small-data bases. Reconstructing those values is part of verification. Substituting a convenient address from the test executable can hide the very mismatch you were trying to diagnose.

Records  ·  [K1](#ref-K1) · [K2](#ref-K2) · [K7](#ref-K7) · [D2](#ref-D2)

<a id="p23"></a>

### Which code runs at a named address?

*Print page 023*

**Look up the address in the public source inventory. Then look it up again in the release replacement table. Finally, inspect the generated body for a native region.**

| Routine | Later public C | Slot | Implementation detail |
| --- | --- | --- | --- |
| MatrixStack / Load | Matched | 4279 | May call Upload directly |
| MatrixStack / Upload | Matched | 5802 | Adapter plus generated callees |
| MemHeap / FindBestFitBlock | Matched | — | Native free-list work in generated code |
| RenderInstance / DrawGeometry | Unmatched | — | Entry and bone regions accelerated |
| GXSetArray | Unmatched | 5934 | Scoped adapter in the build overlay |

The inventory and the executable are different snapshots with different acceptance rules. A dash means no entry in this replacement table. It says nothing about whether a developer optimized a block inside the generated function.

The selected addresses expose both apparent contradictions. A readable routine can exist in the public project without being installed in this core. A compiled adapter can exist for a routine whose public file is still marked unmatched. The core’s admission process examined behavior on the host as well as the origin of the source.

> **Follow the join yourself**  
> Sort `functions.tsv` by the last column. Locate slot 5802 and then slot 5934. The latter is the final slot in a zero-based table of 5,935. The current public status alone cannot recover that ordering.

Records  ·  [A12](#ref-A12) · [A14](#ref-A14) · [A18](#ref-A18) · [A27](#ref-A27) · [D1](#ref-D1)

## 4. How Kintoun grew

<a id="p24"></a>

### A workshop for thousands of functions

*Print page 024*

**Finding one equivalent expression is a compiler problem. Finding thousands requires a way to distribute work, remember failed attempts, keep the good candidates and decide whether a new search strategy helps.**

The October Sagas archive preserves the pieces side by side. A table records each address, name, size, status and best score. Another records attempts. A queue gives the next worker a target. Separate engine experiments have development sets, held-out functions, solved controls and a shared findings log.

![The inner loop evaluates C. The outer loop evaluates the search engine itself. They use different evidence.](figures/search.svg)

*The inner loop evaluates C. The outer loop evaluates the search engine itself. They use different evidence.*

The archive contains 20,170 commit records in its work database. Of those, 6,992 have a match event label. The function table has 6,153 matched entries. An event can revisit an address. Counting events as unique functions would overstate the result.

The team could now ask two distinct questions. Did a candidate solve the current address? Would a proposed change to the search engine help with the next set of addresses? The first question belongs to a verifier. The second needs a controlled trial on unseen work.

Records  ·  [A01](#ref-A01) · [A03](#ref-A03) · [A28](#ref-A28) · [K6](#ref-K6)

<a id="p25"></a>

### From the Sagas tools to a standalone program

*Print page 025*

**The October work used the TKV family of tools. The public Kintoun line begins in November. The chronology explains how a particular game’s matching needs turned into a reusable tool.**

The early workflow tried alternate C expressions, compiler configurations and repair strategies. One experiment used the lifted output as a source of candidate expressions. It removed explicit CPU-state operations to obtain cleaner seeds, then ran the existing search. A seed gives the next attempt a starting point. Only the target comparison can close the task.

The standalone TKVX tree and the first renamed Kintoun revision share 20 Python modules. Comparing their parsed syntax trees after normalizing package names and removing documentation strings found agreement in all 20. This is a source relationship, separate from any particular match score.

| Milestone | What the next user could do |
| --- | --- |
| 0.1 | Compile candidate C, place its PowerPC ELF code and compare |
| 0.2 | Repair raw seeds and search PowerPC, MIPS and ARM targets |
| 0.3 | Queue jobs, preserve useful candidates and revisit near misses |
| 0.4–0.6 | Identify compiler bands, use cross-references and import projects |
| 0.7 | Test changes to the engine on held-out functions and roll them back |
| 0.8 | Benchmark search and assisted editing under explicit budgets |

_The Sagas October counts precede the public version names. The comparison above uses TKVX revision 97ed315 and Kintoun revision ab3105e. The public workflow here targets Kintoun 0.8.0._

Records  ·  [A03](#ref-A03) · [A28](#ref-A28) · [K6](#ref-K6) · [K8](#ref-K8)

<a id="p26"></a>

### Compile, place, compare

*Print page 026*

**A candidate has to survive several different tests before it can be called a source match. Keeping the failure states separate saves time.**

The verifier first screens candidate text for disallowed assembly and raw data constructs. It compiles with the selected backend, reads the object and identifies the target function. A single unambiguous definition can be bound to the target. Multiple candidates without an unambiguous match are an error.

The object still carries unresolved references. The linker uses the guest address, named symbols, placement information, data segments and the small-data bases. When the required placement cannot be established, the engineer has a linking problem to solve.

[Kintoun · final PowerPC byte comparison](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/arch/ppc_elf.py#L133-L147)

```python
def compare_bytes(ours: bytes, target: bytes) -> dict[str, Any]:
    """Byte-exact comparison between relocated candidate bytes and target bytes."""
    offsets = [
        i
        for i in range(max(len(ours), len(target)))
        if i >= len(ours) or i >= len(target) or ours[i] != target[i]
    ]
    return {
        "verified": bool(target) and not offsets,
        "ours_bytes": len(ours),
        "target_bytes": len(target),
        "different_bytes": len(offsets),
        "first_offsets": offsets[:24],
        "instruction_mismatches": len({offset // 4 for offset in offsets}),
    }
```

The loop extends through the longer buffer. If every byte of a 36-byte candidate agrees with the first 36 bytes of a 40-byte target, the last four offsets still differ. An empty target cannot verify. The final decision is deliberately simpler than the search that produced the candidate.

Records  ·  [D2](#ref-D2) · [K1](#ref-K1) · [K2](#ref-K2) · [K7](#ref-K7)

<a id="p27"></a>

### What a useful near miss looks like

*Print page 027*

**Suppose a target and candidate execute the same arithmetic, but the compiler keeps a temporary live for one extra statement. A register assignment moves and several machine words differ.**

First compare the instruction shapes and find which operand diverges. If the mismatch propagates from the first use of a temporary, try shortening its lifetime. If a sign extension is missing, first inspect the width and signedness of the load.

**Search example · two layouts to try**

```c
unsigned first(const unsigned *p, unsigned i) {
    unsigned a = p[i];
    unsigned b = p[i + 1];
    return (a ^ 5u) + b;
}

unsigned second(const unsigned *p, unsigned i) {
    unsigned a = p[i] ^ 5u;
    return a + p[i + 1];
}
```

For ordinary valid, immutable input these two forms have the same arithmetic. Either compiler may collapse them to identical instructions. The experiment is to observe the selected target compiler, then keep variants that move the candidate closer.

Kintoun uses directed mutations, seed repair and a bounded set of promising candidates. A strict byte mismatch can remain after the instructions align well. An aligned score guides the search. It never overrides a failed relocation or byte comparison.

Records  ·  [K1](#ref-K1) · [K2](#ref-K2) · [K3](#ref-K3)

<a id="p28"></a>

### Use the verifier on the running example

*Print page 028*

**Begin with one known, named routine. If you cannot reproduce that result, investigate the tools before spending an hour generating variations.**

From a Sagas source checkout, use the Kintoun project configuration linked as K7. It expects the executable under `orig/GZEE70/sys` and the symbol file under `config/GZEE70`. Supply your own compatible compiler and use a separate scratch copy for edits.

**Field procedure · after installing Kintoun**

```sh
export PRODG_DIR=/path/to/prodg_393
cp src/MatrixStack/Upload.c candidate.c
kintoun verify candidate.c --func MatrixStack__Upload
kintoun verify candidate.c --func 0x802499EC --json
```

| Outcome | Next action |
| --- | --- |
| COMPILE_ERROR | Fix declarations, headers, compiler selection and syntax. |
| UNRESOLVED | Find the missing target symbol, relocation or literal placement. |
| MISMATCH | Inspect the first different instruction and its dependent uses. |
| VERIFIED | Keep the code, target identity, flags and comparison result together. |

Try the mutation search on a disposable, near-matching copy with `kintoun permute candidate.c --func MatrixStack__Upload`. Keep the target fixed. Investigate why the best candidate changed and run the strict verifier on that file independently.

_This procedure needs the project inputs and compiler. The bundled field lab works without either. The match status reported in this book comes from the inventory._

Records  ·  [D3](#ref-D3) · [D6](#ref-D6) · [K1](#ref-K1) · [K7](#ref-K7) · [K8](#ref-K8)

<a id="p29"></a>

### How a better matcher earns its place

*Print page 029*

**One improvement on a favorite function can make other functions worse. Engine Lab separates development work from the unseen cases used to decide promotion.**

Builders alter isolated copies. Their development targets enter a seen ledger. The promotion run samples a new set, uses the same rows for the live and candidate engines, and compares results. A previously solved control group can protect older matches.

| Check in the 0.7+ engine | Default decision |
| --- | --- |
| Two valid reports, identical row hash | Required |
| Distinct test functions | At least four |
| Exact matches gained | At least one |
| Previous exact names lost | None on unseen or supplied solved controls |
| Mean aligned score | Increase by at least 0.01 percentage point |
| Share reaching the close threshold | Must hold or increase |

A change from 9 exact to 10 exact can still fail if it loses a previous match and gains two others. That is why the implementation compares sets of names as well as totals. Removing one candidate change at a time helps isolate which edit earned a gain.

In the published 0.2 test, raw seeds from 15 GameCube functions went from zero compiling under 0.1 to all 15 compiling under 0.2. One became exact. Mean alignment reached 73.6%. On a separate 60-function PS2 test, headless 0.8 search compiled 38 and verified nine. The tasks and budgets differ.

> **Distinct gates**  
> A search engine can improve without a new game core. A verified C function still has to cross the host adaptation boundary. That is where the next chapter starts.

Records  ·  [A03](#ref-A03) · [K4](#ref-K4) · [K5](#ref-K5)

## 5. When a match can enter the core

<a id="p30"></a>

### The second compiler changes the question

*Print page 030*

**Byte matching asks what a particular PowerPC compiler emitted. A host replacement has to preserve everything the next participant in a running program can observe.**

Consider an expression that reads a pointer from a structure and increments it. On GameCube, a pointer stored in memory occupies four bytes. On the 64-bit host a native pointer generally occupies eight. The bytes in guest memory also have a different byte order. Reusing the declaration alone changes the operation.

![The original compiler checks the recovered source. The host compiler builds the adapter. Their outputs answer different questions.](figures/admission.svg)

*The original compiler checks the recovered source. The host compiler builds the adapter. Their outputs answer different questions.*

An adapter keeps guest addresses in 32-bit values, preserves field offsets, uses memory helpers and converts arguments between the guest registers and the C implementation. A value used only as a private intermediate can live in a host local. If the program takes its address and passes it to another guest routine, that location may have to exist on the guest stack.

There is an important benefit to keeping the generated body. An adaptation can be refused at a boundary the engineer does not yet understand. The rest of the program can continue running, and the generated behavior provides a comparison target for the next attempt.

Records  ·  [A08](#ref-A08) · [A12](#ref-A12) · [D2](#ref-D2) · [K1](#ref-K1)

<a id="p31"></a>

### The pointer that survived the menu

*Print page 031*

**A hybrid build reached a menu and failed during mission loading at field 4,840. A virtual call went to address zero. The first wrong operation happened earlier.**

The engineering board ties the failure to `MainMenu__SetWidgetGroupPositions` at `0x801301B8`. The recovered expression advanced a pointer by `0x1C0` elements. The target instruction added `0x1C0` bytes. At the four-byte guest pointer width, the adapted expression stepped 1,792 bytes instead of 448.

**Arithmetic check · offsets relative to an invented base**

```c
uint32_t base = 0x80001000u;
uint32_t by_bytes = base + 0x1c0u;
uint32_t by_slots = base + 0x1c0u * 4u;
/* by_bytes = 0x800011c0
   by_slots = 0x80001700 */
```

The team disabled a group of seven suspect replacements and completed the 11,400-field route. Re-enabling this one routine reproduced the failure. Re-enabling either of two other suspects individually did not. The first successful workaround kept the suspect address on generated execution.

#### What the bisection proved

This test located the responsible substitution on that route. It did not establish that every other candidate in the group was safe. A later version expanded the quarantine list, and the gameplay regression became part of selecting a successor.

Records  ·  [A02](#ref-A02) · [A08](#ref-A08)

<a id="p32"></a>

### The test that needed a nonempty world

*Print page 032*

**The table in `Game__LoadCurrentWorldDatabase` begins with a count. A test that always supplies zero can pass while both the start address and the stride are wrong.**

[The recovered pointer expressions at the start of the loop](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/Game/LoadCurrentWorldDatabase.c#L87-L94)

```c
    if (temp_r3 != NULL) {
        var_r26 = 0;
        if (var_r26 < (s32) *temp_r3) {
            var_r27 = temp_r3 + 4;
            do {
                temp_r30 = *var_r27;
                var_r27 += 4;
                temp_r11 = M2C_FIELD(temp_r30, s32 *, 4) * 0xC;
```

One variable is declared as a pointer to 16-bit values. The next is a pointer to pointers. Scaling both additions by their C element sizes sent the first access to byte 8 and advanced by 16 bytes. The observed guest layout required a first offset of four bytes and a stride of four.

| Entry | Correct offset | Old adapted offset |
| --- | --- | --- |
| 0 | 4 | 8 |
| 1 | 8 | 24 |
| 2 | 12 | 40 |
| 3 | 16 | 56 |

The new fixture forced counts from zero through sixteen. It checked curve construction arguments, resulting pointers, guest memory, failure exits and return conventions. It also covered streamed and resident archive work. The old 5,835-entry build failed the nonempty world case. The repaired suite reported 340 cases with zero failures.

> **A test design worth keeping**  
> Make each entry point at distinguishable data. Correcting the first offset alone must still fail at entry one. Correcting only the stride must fail at entry zero.

Records  ·  [A08](#ref-A08) · [D4](#ref-D4)

<a id="p33"></a>

### The adaptation ledger

*Print page 033*

**Every new address had to become callable from the rest of the program. The total moved in uneven steps because different steps solved different problems.**

| Enabled entries | What changed |
| --- | --- |
| 5,802 | Pinned hybrid with 4,167 generated fallback ranges |
| 5,803 | MatrixStack / Upload admitted |
| 5,805 | Render-state additions and family routing |
| 5,809 | Four matrix-stack routines including Push and MultMatrix |
| 5,810 | DrawMesh candidate with controlled callbacks |
| 5,835 | Twenty-five additional qualified adapters |
| 5,910 | 37 exact-store additions, 34 adapted cases and four service leaves |
| 5,935 | A further 25 entries carried into the LLVM foundation |

The final count is recoverable from three places. The preparation plan records 5,910 prior entries and 25 additions. The final function table names 5,935 addresses. The archived binary also exposes 5,935 corresponding `hy_` symbols. The 25 additions occupy the last 25 slots.

In the October 22 plan, 275 entries still had pending reasons. They include unresolved references, hardware or interrupt behavior, variadic calls, structures passed by value, stack layouts and tests that failed. The pending list has its own membership rules. Do not form it by subtracting one top-level counter from another.

_The October build plan counted 6,175 source matches. Its 5,935 replacements also include deliberately handwritten services. Neither list is a strict description of the other._

Records  ·  [A04](#ref-A04) · [A07](#ref-A07) · [A08](#ref-A08) · [A12](#ref-A12)

<a id="p34"></a>

### The special-case catalog

*Print page 034*

**A privileged register operation, an embedded trap word and a tail shared by multiple functions present different obstacles to a plain-C match. Each still needs execution semantics.**

The project tracked 524 exceptional addresses in a separate catalog. The October 21 module linked them all across 137 families. The two execution routes had different signatures. A native entry accepted guest state, while a generated chunk also had to resume at a valid guest PC.

![Of the 524 catalog entries, 38 gained a higher-level implementation and 486 retained generated C.](figures/solved.svg)

*Of the 524 catalog entries, 38 gained a higher-level implementation and 486 retained generated C.*

Four hand-written leaves implemented processor-service behavior for MSR and HID2 reads and writes. They retained the guest CPU state and the execution charge. These cases required full-state comparisons. An ordinary C return-value test would have missed the changed control state.

Another 34 entries were adapted into host C. The recorded qualification required 256 completed cases on each of two seeds without skipped or out-of-bounds cases. The four service leaves had 4,096 full-state comparisons in their own suite.

#### What did the catalog accomplish?

The 486 generated entries were already executable. The catalog gave each one a family and an explicit implementation choice. That made the next optimization easier to find and review. Treat a new index entry as an organizational improvement until a workload demonstrates a change in cost.

Records  ·  [A08](#ref-A08) · [A12](#ref-A12) · [A27](#ref-A27)

<a id="p35"></a>

### What a green test actually covered

*Print page 035*

**A pass can mean every generated case agreed. It can also mean every case that finished agreed. The difference matters at exactly the rare inputs where a replacement tends to break.**

The audit of 5,802 selected adaptations recorded 1,485,312 cases and 1,475,954 passing cases. Of the routines, 5,601 had 256 complete passes. The other 201 had fewer under the harness’s skip and budget rules. A green status by itself could not describe that coverage.

| Observation | How to compare it |
| --- | --- |
| Return and control | Return registers, PC, LR and exception state |
| Memory | Written bytes, aliases, write counter and reservation |
| External calls | Target, order, arguments, mutable buffers and exit |
| Scheduling | Charge and the points where a routine may stop |
| Untested cases | Separate skips, harness errors and unsupported layouts |

An external routine in an isolated test can be replaced by a controlled response. Record its arguments and let it mutate memory. Run that same response against the reference and candidate. If only one implementation rereads a changed value, a constant-return mock will never expose it.

DrawMesh illustrates the scope. The harness ran 2,560 cases with zero failures, 1,280 native hits and 36 budget yields. It covered empty and 64-node lists. The exercise checked both admission and refusal. Full rendering still required a downstream test.

> **Rule for a new routine**  
> Write one case that must take the fast path, one that must refuse it, and one that must stop after it has already performed an observable action.

Records  ·  [A07](#ref-A07) · [A08](#ref-A08) · [A10](#ref-A10)

## 6. A call in both directions

<a id="p36"></a>

### One address, two callable bodies

*Print page 036*

**Set a breakpoint in a generated caller just before it transfers control to Upload. The target is known. The preferred implementation can still change.**

The final library contains a generated `func_802499EC`, a replacement `hy_802499EC` and a small direct-call function named `sagas_dct_802499EC`. A thunk is a short function that handles a calling convention or routing decision. Here it centralizes the policy for one target.

![The generated Load path can enter an adapted Upload. The adapter can call generated Invert. All use the same guest state.](figures/bridge.svg)

*The generated Load path can enter an adapted Upload. The adapter can call generated Invert. All use the same guest state.*

The generated Load caller has already set the guest LR to `0x80248EB0`. It passes that expected return to the Upload thunk. If a replacement completes, control may continue at that label. If the guest PC has another value, the caller publishes its current state and returns control to scheduling.

#### Why this is useful

Only the call boundary has to understand both forms. Upload’s C implementation can describe a matrix operation. The generated Invert implementation can retain its exact instruction sequence, with native regions where those have been qualified. The surrounding program can use both in one ordinary frame.

Records  ·  [A12](#ref-A12) · [A13](#ref-A13) · [A18](#ref-A18) · [D3](#ref-D3)

<a id="p37"></a>

### Decode the thunk word

*Print page 037*

**The zero-based replacement slot for Upload is 5,802. Its compact descriptor is `0x96AB`. Those two numbers let you recover how the direct-call path identifies a caller that may itself call guest code.**

![Bit 15 records whether the replacement makes calls. The remaining 15 bits hold the slot plus one. A zero entry can therefore mean absent.](figures/word.svg)

*Bit 15 records whether the replacement makes calls. The remaining 15 bits hold the slot plus one. A zero entry can therefore mean absent.*

**Check the encoding with integer arithmetic**

```python
slot = 5802
packed = (slot + 1) | 0x8000
assert packed == 0x96AB
assert (packed & 0x7fff) - 1 == slot
assert packed & 0x8000
```

The thunk checks a cached table version. When it is current and the cached kind and descriptor match the expected route, the hot path can call the adapter by symbol. A stale or unexpected verdict goes through the shared resolver.

The decision depends on enabled entries, generated eligibility and whether calls are allowed on the current execution stack. A table rebuild advances a version so a cached decision cannot silently outlive the table it describes.

> **A boundary case**  
> Slot zero still needs a nonzero representation. A replacement in slot zero that makes no calls encodes as one. Forgetting the plus one would turn that valid entry into an apparent miss.

Records  ·  [A13](#ref-A13) · [A18](#ref-A18)

<a id="p38"></a>

### A guest frame inside a host call

*Print page 038*

**Upload needs temporary matrices that other guest routines can address. It reserves a 208-byte frame by subtracting 208 from the incoming guest stack pointer.**

![Offsets are bytes from the new guest stack pointer. The arrays are contiguous. The last 24 bytes remain available to the frame layout.](figures/stack.svg)

*Offsets are bytes from the new guest stack pointer. The arrays are contiguous. The last 24 bytes remain available to the frame layout.*

With an incoming `r1` of `0x80104000`, the new frame begins at `0x80103F30`. The three buffers begin at `0x80103F38`, `0x80103F68` and `0x80103FA8`. Their sizes are 48, 64 and 64 bytes.

The saved stack pointer is written into guest memory. A helper receiving `a` or `b` gets a 32-bit guest address that it can load through the same accessors as any other code. The host can keep intermediate indices in local variables because the callee cannot take their addresses through this interface.

#### Look for escape before optimizing

Moving a temporary into a local host array is safe only when all observers agree. An allocator, a callback or a generated child can retain a pointer, compare it with another address or change its contents. The cost of keeping the guest frame buys those semantics.

Records  ·  [A13](#ref-A13) · [D3](#ref-D3)

<a id="p39"></a>

### Model-view mode, instruction by instruction

*Print page 039*

**At mode 1, the caller needs a position matrix followed by a normal matrix. The result of the inverse controls which values feed the second upload.**

| Step | Callee or operation | State to carry forward |
| --- | --- | --- |
| 1 | Prepare model-view input | Original 16 words and 12-word GX form |
| 2 | GXLoadPosMtxImm · 802E5CE8 | Guest pointer to the GX form, matrix ID 0 |
| 3 | Matrix / Invert · 801AB608 | Pointers to arrays a and b, integer return |
| 4 | Copy b to a on success | On failure keep the prior input in a |
| 5 | Transpose and convert | Build the normal-matrix form |
| 6 | GXLoadNrmMtxImm · 802E5D38 | Preserve the position-before-normal order |

The C wrapper can hand work to generated code through typed call helpers. The integer-return helper reads the guest result after the callee has finished. The two void helpers still have observable effects through memory and graphics.

The bridge places up to eight integer arguments in `r3` through `r10`. Up to eight floating arguments enter `f1` through `f8` and the corresponding paired lanes. If floating arguments are present, the bridge acquires the floating-point context first. That operation borrows `r3`. Loading integer arguments too early would overwrite an input.

_A source name such as Invert does not specify what must be preserved on failure. The caller’s conditional copy is evidence for that part of the interface._

Records  ·  [A13](#ref-A13) · [D3](#ref-D3) · [G1](#ref-G1)

<a id="p40"></a>

### Returning to a C caller

*Print page 040*

**Suppose Upload is running on host fiber number three. It wants to call a generated routine and resume its own C expression when the guest routine has actually returned.**

The bridge saves the caller’s guest LR. On the ordinary nested path it installs a synthetic aligned address, `0xF1000000 + 4 × 3 = 0xF100000C`. It sets the PC to the target, saves the existing downcount and gives the callee an independent slice.

![A host return and a guest return are different events. A continuation is recognized only for an allocated, parked fiber.](figures/token.svg)

*A host return and a guest return are different events. A continuation is recognized only for an allocated, parked fiber.*

If the generated callee reaches the sentinel with no exception, the bridge can return immediately. The bridge combines the caller’s charge with the callee’s, restores LR and allows the C expression to continue. Otherwise it runs the outstanding guest work toward the sentinel or parks the host stack for a later resume.

A token must be aligned, within the range of allocated fiber slots and associated with a parked slot before the general dispatcher accepts it as a continuation. A random value that looks like a token cannot select an arbitrary running stack.

> **Check the math**  
> An incoming downcount of −240 and a callee that exits at −35 combine to −275. If the caller reloads its old −240 and discards the callee’s value, every nested call makes the guest clock drift.

Records  ·  [A13](#ref-A13) · [A21](#ref-A21)

<a id="p41"></a>

### Why a direct call can be refused

*Print page 041*

**The direct path is conditional even when source and destination addresses are known at compile time. Conditions that are safe to cache and conditions that change on every call have different lifetimes.**

| Check | Where it belongs |
| --- | --- |
| Destination and table version | A cached verdict, refreshed when tables change |
| Current stack or recording hook | Each entry into the fast path |
| Direct-call nesting | Refuse at depth 48 in the measured bridge |
| Calls out of an adapted body | A separate depth-eight guard on relevant paths |
| Downcount | The direct budget is 4,096 cycles. A parking check can intervene at 1,024. |
| Exception or unmatched return PC | Exit to the appropriate recovery path |

The shift from one guard to another is deliberate. The host may need to deliver an interrupt or run another guest thread. A continuation may refer to an older stack. A recording hook may need to see an event the fastest route would omit.

At `0x8017E988` the short matched source for `Task__SwitchContext` calls another routine. The bridge lists the address as a yield point. The direct replacement fill explicitly skips yield points. The slow route is the right place to allow the scheduler to run.

> **Dynamic checks survive caching**  
> A thunk can remember the kind of target. It still has to honor a pending exception and the current cycle budget. A warm cache must never imply permission to skip those checks.

Records  ·  [A13](#ref-A13) · [A18](#ref-A18) · [A21](#ref-A21) · [D5](#ref-D5)

<a id="p42"></a>

### Parking, servicing and saving

*Print page 042*

**Most guest calls return in order. An operating-system switch can make a different guest thread runnable while a host C caller is halfway through a call.**

The bridge distinguishes free, running, parked and idle stacks. It records the adaptation depth, direct-call depth and floating-point control state at a switch. A parked stack retains its local variables. A later transfer to its live token resumes that particular stack.

The host also provides a smaller operation. When the budget runs out, the bridge can service due events, account for elapsed guest cycles, flush graphics work and return without a fiber switch. An interrupt, pause, save or quit may still force a return to the loop.

#### Why saving became possible

The early hybrid disabled save-state shortcuts because a memory image alone could not serialize suspended C stacks. The later host temporarily disables new replacements that can make calls. Generated bodies cover those addresses while the existing callers finish.

The host checks references to parked tokens in the CPU registers, thread contexts and live stack memory. Once no live continuation depends on a parked host stack, the state can be saved. Re-enable the earlier replacement policy after the drain.

> **Failure to reproduce**  
> Saving a paused picture is easy. Loading the state and reaching the next interrupt with the same RAM, display commands and input order is the stronger experiment.

Records  ·  [A13](#ref-A13) · [A21](#ref-A21) · [A24](#ref-A24)

<a id="p43"></a>

### A two-way lookup for indirect calls

*Print page 043*

**A call through a function pointer often alternates between a small number of targets. Per-site state makes the common case cheap without assuming the pointer is constant.**

![Consider targets A, B, A, B with a stable table version. Two slots can retain both decisions. A version change requires a new lookup.](figures/cache.svg)

*Consider targets A, B, A, B with a stable table version. Two slots can retain both decisions. A version change requires a new lookup.*

The earlier implementation held a single verdict. Two alternating targets displaced one another. DL3 added a second verdict for generated indirect calls. The matched-C route used its own memo of the first callee lookup, keyed by the current target and table version. These are distinct caches.

In the inherited source tree, 6,625 call expressions use `cp_icall`. Counting named `.cp_ic` objects in the linked C19B ELF gives 6,594 at 40 bytes each. The difference of 31 is spread over 27 source functions. The counts describe different representations. A symbol listing alone cannot explain the optimizer’s choice at every missing site.

A separate dispatcher cache occupies 65,536 bytes. Its entries check the full PC and a version before trusting the cached kind. The address selects an index, and the tag decides whether the entry describes this call.

Records  ·  [A13](#ref-A13) · [A18](#ref-A18) · [A20](#ref-A20) · [N12](#ref-N12) · [N13](#ref-N13)

## 7. The transformations after lifting

<a id="p44"></a>

### A compiler pipeline you can inspect

*Print page 044*

**Start with a program whose entry points can all execute. Run one transformation at a time. Keep a way to compare each transformation with its parent before training a final binary.**

![The portable GameCube chain. MMIO profiling and graphics hooks take explicit input. The final interrupt step came from work on another title.](figures/chain.svg)

*The portable GameCube chain. MMIO profiling and graphics hooks take explicit input. The final interrupt step came from work on another title.*

The order matters. Inlining can expose a caller’s register values to the next pass. Register promotion makes a group of stores recognizable. Direct GX can then specialize the group. Moving any one transformation earlier can erase the shape a later pass expects.

[Nimbus stage B · the first four source passes](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_b.py#L60-L64)

```python
inl = out / 'work-inline'
run(sys.executable, CG / 'inline.py', src / 'funcs', inl)
run(sys.executable, CG / 'regalloc.py', inl, out / 'funcs')
run(sys.executable, CG / 'loopbudget.py', out / 'funcs')
run(sys.executable, CG / 'cr0.py', out / 'funcs')
```

These are source transformations. They make knowledge of the guest machine explicit before Clang sees the program. Clang can then perform its own inlining, register allocation and optimization across files. A host compiler cannot infer all of the guest’s scheduling obligations from ordinary C pointer accesses.

Records  ·  [N2](#ref-N2) · [N3](#ref-N3) · [N4](#ref-N4) · [N8](#ref-N8) · [N9](#ref-N9) · [N10](#ref-N10) · [N11](#ref-N11) · [N12](#ref-N12) · [N13](#ref-N13) · [N14](#ref-N14)

<a id="p45"></a>

### From a branch to a guarded call

*Print page 045*

**At a known branch-and-link site the translator has the destination, fall-through address and current state. It can try the callee in place and keep a way out.**

**Equivalent control shape · teaching example**

```c
publish_dirty_registers(s);
s->lr = resume_pc;
s->pc = target;
if (try_direct(s, target, resume_pc)) {
    reload_live_registers(s);
    goto after_call;
}
return;
after_call:
    consume_guest_result(s);
```

There are two ways for this attempt to fail. The guard can refuse the callee before it starts. Or the callee can run for a while and hand back an unexpected PC. The second case may have already written RAM and charged cycles. The exit must preserve those changes.

The shape above delegates the state decision to `try_direct`. Restarting the guest callee unconditionally on a false return would repeat side effects. A dispatcher must honor the actual PC and pending exception.

#### Why the source count grew

The early transform recognized 42,089 branch-and-link sites. A later site table contains 79,838 thunk calls after further passes, alternate entries and generated variants. A call found in two bodies is two source sites. It does not imply the game suddenly executed twice as many calls.

Records  ·  [A02](#ref-A02) · [A09](#ref-A09) · [N3](#ref-N3) · [N12](#ref-N12)

<a id="p46"></a>

### When a local owns the truth

*Print page 046*

**Reloading a guest register after every instruction creates repeated work. A generated host local can hold the value until some other operation needs to observe it.**

![The three dataflow states for one register. A barrier first writes dirty values, then invalidates assumptions about what the callee left in memory.](figures/register.svg)

*The three dataflow states for one register. A barrier first writes dirty values, then invalidates assumptions about what the callee left in memory.*

Consider `r3` on two incoming edges. One predecessor has changed the local. The other has never loaded it. A store at their join would read an uninitialized local along the second edge. A reload would lose the first edge’s dirty value. The pass has to reconcile the incoming states.

#### The hard case is an early exit

A conditional write might leave the old value live. An instruction can raise an exception before the assignment completes. The generated exit must publish the value that actually belongs to that path. Some instructions therefore need a valid local even if the common path appears to overwrite it first.

The CG3 rollback records bugs involving a paired floating lane and conditional writes. A later pass treated an inlined machine-state change as a barrier and kept the PC current for exception observers. A test that always takes the write branch will miss this entire class of defects.

Records  ·  [A09](#ref-A09) · [A16](#ref-A16) · [N5](#ref-N5) · [N19](#ref-N19)

<a id="p47"></a>

### Split out one condition field

*Print page 047*

**PowerPC compare instructions update a field in the condition register. Many immediately following branches inspect that same field. Rebuilding the whole register on every comparison wastes work.**

A 32-bit condition register contains eight four-bit fields. Field zero occupies the high nibble. The pass keeps `r_CR0` separate while local, and reconstructs the word when an observer needs it.

[Nimbus CR0 pass · reconstruction expression](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/cr0.py#L9-L9)

```python
FULL = '((r_CR & 0x0FFFFFFFu) | (r_CR0 << 28))'
```

**Check that unrelated fields survive**

```python
old = 0x13579BDF
cr0 = 0x8
full = (old & 0x0FFFFFFF) | (cr0 << 28)
assert full == 0x83579BDF
assert (full & 0x0FFFFFFF) == (old & 0x0FFFFFFF)
```

Now branch on a bit of the local field. A subsequent instruction that reads the full condition register, an exception handler or a call that inspects CPU state needs the reconstructed value. A helper that replaces the whole register invalidates the split view in turn.

> **An adversarial pair**  
> Set a distinctive pattern in every field. Compare two signed values and then two unsigned values with the high bit set. Verify both the chosen branch and the low 28 bits. A correct branch can coexist with damaged unrelated state.

Records  ·  [N17](#ref-N17) · [A09](#ref-A09)

<a id="p48"></a>

### A loop can unwind the entire caller

*Print page 048*

**Direct calls can run many guest blocks on the host stack. If a deeply nested loop returns to dispatch after just 256 guest cycles, the caller sees an unexpected PC and the chain unwinds.**

The loop pass brought ordinary loop exits into line with the 4,096-cycle direct-call budget. Known yield routines retained shorter boundaries. Extending all loops blindly would also change when the host can see guest scheduling work.

[The loop pass identifies exempt files by their labels](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/loopbudget.py#L30-L36)

```python
d = sys.argv[1]
files = sorted(f for f in os.listdir(d) if f.startswith('func_') and f.endswith('.c'))
exempt = set()
for f in files:
    s = open(os.path.join(d, f)).read()
    if any(('label_%08X:' % a) in s for a in SAGAS_YIELD):
        exempt.add(f)
```

The downcount pass moved block charges into a local. Before an observer can read the state, the caller stores that local. After the observer returns, it reloads the result. Every outgoing edge must follow the rule, including the end of a C body without an explicit return statement.

The first C17 version missed those fall-through exits. A field bisection found differences from the first field. Only twelve RAM words differed, involving ticks and profiling values. Dispatch counts had also moved from 9.03 million to 8.87 million. A small timing error had changed the path.

> **Find the exit without a return**  
> Add a test that reaches the closing brace through the last loop label. Compare the charge before and after the call, then check the next scheduled event. A return-only audit will miss it.

Records  ·  [A16](#ref-A16) · [A20](#ref-A20) · [N6](#ref-N6) · [N18](#ref-N18)

<a id="p49"></a>

### Preserve the bits that never meant a number

*Print page 049*

**A game can use a floating-point load and store as a copy. To that game, a subnormal payload or a signaling NaN may be a sequence of bits that must survive unchanged.**

An early LLVM experiment lost payload bits when the host treated denormal inputs or outputs as zero. A captured caller at `0x8003140C` reproduced the corruption. A later null access was a consequence. The repair used integer representations for the transfer.

| Check | Evidence in the diagnostic record |
| --- | --- |
| Load conversions | 80,088 cases |
| Store conversions | 160,088 cases |
| Captured caller after repair | No architectural CPU or RAM differences on that case |
| Full optimized link | Stopped before completion |

The ordinary fast path can widen a finite normal single exactly. The exceptional cases need specific behavior. For a copy, moving raw words preserves a signaling payload. For arithmetic, the guest’s operation, rounding mode and exception state determine the result.

The optimized fused path also guards halfway cases before rounding to single precision. An implicit contraction or a convenient global fast-math flag can change which results need correction. The release build kept implicit contraction off and explicitly chose when to use a fused operation.

_The diagnostic module ran slowly. It was a deliberately incomplete link. Its speed is unsuitable as either the first static baseline or the final compiler result._

Records  ·  [A07](#ref-A07) · [A11](#ref-A11) · [A16](#ref-A16) · [N20](#ref-N20) · [N21](#ref-N21)

<a id="p50"></a>

### Batch only what stays adjacent

*Print page 050*

**Consecutive writes to the graphics gather pipe often form one command. If their addresses and order are proven, one reservation and a series of local writes can replace repeated general-purpose calls.**

The generator uses local constant propagation. It stops at a referenced label, an unknown operation, another memory access, a call or a floating-point guard. A branch target inside a proposed group would let control enter halfway through the combined command. Only labels with no incoming edge may disappear within a selected run.

![A call between stores is an observation point. Combining the runs across it could reorder an externally visible write.](figures/batch.svg)

*A call between stores is an observation point. Combining the runs across it could reorder an externally visible write.*

A separate failure came from compiling several generated files as one translation unit. Different inlined writers used helpers with the same name. The first definition won. Four sites lost their gather-pipe test and accounted for 9,414 of 9,498 faults on the gate replay.

The repair gave checked helpers a distinct name. The subsequent count was 81 faults. Those are observed totals. Subtracting the attributed four-site count from the old total gives 84, so the attribution alone does not predict every fault in the new run.

Records  ·  [A16](#ref-A16) · [N7](#ref-N7) · [N22](#ref-N22)

<a id="p51"></a>

### Why there are 307 batches and 467 inputs

*Print page 051*

**A batch is a compilation unit. A function is a guest entry. A linked object can contain dozens of entries or provide only a piece of runtime support.**

[Stage A · form groups using original source sizes](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_a.py#L49-L59)

```python
# unity batches (SagasTree.cmake rule, sizes of the raw files)
(out / 'unity').mkdir()
batches, cur, size = [], [], 0
for f in sorted(x for x in os.listdir(raw / 'funcs') if x.endswith('.c')):
    cur.append(f); size += (raw / 'funcs' / f).stat().st_size
    if size >= BATCH_BYTES:
        batches.append(cur); cur, size = [], 0
if cur:
    batches.append(cur)
if sorted(sum(batches, [])) != funcs:
    sys.exit('unity: the raw and transformed function lists differ')
```

The pass sorts filenames, accumulates raw file sizes, closes a group when it reaches the threshold and checks that the full list still agrees. A very large function can carry a group past the threshold. The unit is never split simply because it crossed a byte limit.

A frozen tree can contain 309 source units under its unity directory. The C19B link manifest records 307 canonical generated batch objects. It also records 160 other inputs, including support and native objects. Inspect the actual response file before interpreting a directory count.

The preparation plan has 468 jobs. The unity build filters a compatibility runtime job, leaving 467 link inputs. The release also provides a complete override list for all 9,969 addresses. That list excludes those addresses from the experimental direct-IR selection, even though a generic build option still says `direct`.

> **A reproducible build key**  
> Hash the source, effective overrides, header layout, compilation flags and files mapped by overlays. Hashing only the overlay filename leaves a stale object valid when its contents change.

Records  ·  [A12](#ref-A12) · [A15](#ref-A15) · [N3](#ref-N3)

## 8. From samples to native kernels

<a id="p52"></a>

### Choose work you can actually remove

*Print page 052*

**Imagine your profile attributes a fifth of CPU time to a rendering function. A change that removes half of a small copy inside that function will save only the copy’s share.**

Start by naming the address, then find the call chain that brought execution there. Inclusive samples identify expensive branches of the call graph. Self samples help locate the instructions currently running. A counter in a loop tells you how many times the proposed fast path would apply.

| Route and method | DrawGeometry self | Inclusive |
| --- | --- | --- |
| Fight 1 · 99 Hz, OpenGL 5× | 1.08% | 5.67% |
| Fight 2 · 99 Hz, OpenGL 5× | 1.17% | 11.87% |
| H1P Arrival · sample attribution | 4.29% | Separate profile |
| H1P fight · sample attribution | 4.64% | Separate profile |

The H1P Arrival profile contains 61,023 samples. The generated function itself accounts for 2,618. Its separate native entry helper has another 2.12% of the total. Comparing the generated symbol alone before and after moving a block into a helper can make work seem to disappear.

#### Put a ceiling on the experiment

If the avoidable work is 4% of a CPU-bound frame and a new kernel removes three quarters of that cost, the ideal reduction is 3% of the frame. If only half the calls meet the guards, the estimate halves again, assuming equal work per call. Measure which calls qualify.

Records  ·  [A06](#ref-A06) · [A14](#ref-A14) · [A30](#ref-A30)

<a id="p53"></a>

### DrawGeometry was too big to replace at once

*Print page 053*

**The original function occupies 5,232 bytes, or 1,308 PowerPC instruction slots. Its generated source exceeded a megabyte. A team could spend weeks reconstructing the entire routine before testing a single useful idea.**

The first native target was a region beginning at `0x802437FC`. It covered the prologue, a model-by-camera matrix product, a matrix copy, structure copies and a write to the global matrix. The selected path reached the call site at `0x80243ACC`.

![A successful native region rejoins the existing body. The rest of the control flow, including the call at the join, remains available.](figures/geometry.svg)

*A successful native region rejoins the existing body. The rest of the control flow, including the call at the join, remains available.*

The entry helper required the appropriate branch condition, valid ordinary RAM ranges and a stack frame disjoint from the inputs and global destination. It checked floating-point conditions, the outstanding budget and exception state. A non-finite value, a rounding tie requiring special treatment, or an unsafe layout could refuse the attempt.

Before committing stores, compute the candidate results in temporaries. A helper returning “declined” must leave the old implementation free to start from the same state. Once guest-visible writes have occurred, retrying from the region’s beginning is usually wrong.

Records  ·  [A14](#ref-A14) · [A15](#ref-A15) · [A18](#ref-A18) · [D1](#ref-D1)

<a id="p54"></a>

### Replace one bone at a time

*Print page 054*

**The next opportunity sat inside the skinned geometry loop. A routine entered at `0x80244124` and rejoined generated work at `0x80244284`. The hard part was knowing exactly which registers were live at both points.**

The patcher read the generated PC switch. Each entry stub already spelled out which locals had to be reconstructed for a particular label. The patcher used that information in opposite directions at the two ends of the native region.

**The patcher’s logic · pseudocode**

```text
enter = locals_required_at(0x80244124)
leave = locals_required_at(0x80244284)
publish(enter)
if bone_region_succeeds(state):
    reload(leave)
    jump_to(0x80244284)
continue_original_body()
```

The source transformation checked that the entry label was unique. If the generator changed shape, silently patching a similar-looking label would risk copying the wrong registers or skipping work. The correct response to a failed structural check is to inspect the new generator output.

The harness compared the saved CPU structures, guest RAM or its selected window, gather-pipe bytes, buffer position and direct-call depth. It also counted successful entry and bone hits. A run with only refusals would give perfect agreement while testing no optimized arithmetic.

> **Controlled damage**  
> The bench included altered variants that removed a tie guard or a non-finite test. A strong test needs inputs that force a disagreement when one of those checks is missing.

Records  ·  [A14](#ref-A14) · [A15](#ref-A15) · [N5](#ref-N5)

<a id="p55"></a>

### Where vectorization pays for itself

*Print page 055*

**An adapter can validate a memory span once, unpack a group of values, call a vector kernel with ordinary pointers and pack the output once. That boundary has a cost.**

![TransformPoints medians in nanoseconds for a whole call. Each pair compares the same vector count. Look at one vector before looking at 128.](figures/vectors.svg)

*TransformPoints medians in nanoseconds for a whole call. Each pair compares the same vector count. Look at one vector before looking at 128.*

| Vectors | Old transform | New transform | New relative to old |
| --- | --- | --- | --- |
| 1 | 30.63 ns | 32.77 ns | 1.070× |
| 16 | 330.39 ns | 142.27 ns | 0.431× |
| 128 | 2,509.85 ns | 988.92 ns | 0.394× |

The one-vector call lost time. At sixteen, a matrix and its guard checks could be shared across more useful arithmetic. The measured transformation accepted bounded groups and kept other shapes on the previous route.

The test record also describes 532 pre-existing differences on extreme or NaN inputs rejected by the new vector kernel. Old and new adapters agreed on those refusals. Both could still differ from the generated reference. Record that separately from the 1,088 accepted native comparisons covering 57,664 vectors.

Records  ·  [A07](#ref-A07) · [A14](#ref-A14) · [A15](#ref-A15)

<a id="p56"></a>

### Avoid a reload without hiding a write

*Print page 056*

**MultMatrix computes sixteen result words. The next operation may need those very words, rearranged for a graphics upload. Can it receive them directly?**

The handoff carries raw words plus enough information to prove the guest memory still represents the same result. Check the source address, the current write epoch, memory spans, stack overlap and runtime state. Perform the guest-visible writes anyway. A downstream observer can still inspect them.

![A temporary handoff survives only while its provenance holds. After a callback, reread guest memory.](figures/relay.svg)

*A temporary handoff survives only while its provenance holds. After a callback, reread guest memory.*

The projection path can transpose the carried result immediately. Model-view preparation may use it for the first GX packing. A graphics or inversion callback can change data before the next read. The model-view path reloads at that boundary.

| Controlled call | Earlier | With handoff |
| --- | --- | --- |
| Projection | 106.284 ns | 81.549 ns |
| Model view | 139.190 ns | 127.608 ns |
| Texture | 81.694 ns | 79.804 ns |

The timing ran twelve interleaved trials per mode, 200,000 calls per trial. It included reset work and controlled external calls. A fight replay in the same investigation diverged before the boss encounter. Its elapsed times could not establish a full-game gain.

Records  ·  [A07](#ref-A07) · [A13](#ref-A13) · [D3](#ref-D3)

<a id="p57"></a>

### The fastest way to corrupt a matrix

*Print page 057*

**A copy routine should preserve every bit. Passing an input through a floating-point register can change a signaling NaN. Taking a full snapshot can also change the answer when the ranges overlap.**

Consider an ordered copy of four words starting at word zero into the buffer starting at word one. Begin with five distinguishable words.

| After | Word 0 | Word 1 | Word 2 | Word 3 | Word 4 |
| --- | --- | --- | --- | --- | --- |
| Initial | A | B | C | D | E |
| First store | A | A | C | D | E |
| Second store | A | A | A | D | E |
| Four ordered stores | A | A | A | A | A |
| Snapshot then copy | A | A | B | C | D |

A general-purpose overlap-safe copy gives the final snapshot row. The original loop can produce the row above it. The bridge’s raw-word helper takes the block path only for disjoint spans. Partial overlap follows an ordered path.

The helper also charges logical writes and invalidates an overlapping reservation. A 64-byte transfer can be one host copy and sixteen guest-word stores for accounting purposes. The guest’s view of write activity matters to later operations.

> **Reproduce it**  
> In `bridge.c`, follow source zero and destination four. The intervals overlap by twelve bytes. The native helper declines before touching memory. Inspect the destination after the reference loop runs.

Records  ·  [A07](#ref-A07) · [A13](#ref-A13)

<a id="p58"></a>

### The work outside graphics

*Print page 058*

**Changing the scene changes the ranking. During the first recorded fight, the largest named self cost was the heap free-list search. A renderer-only investigation would never have found it.**

| Route | Named self sample | Share |
| --- | --- | --- |
| Fight 1 | FindBestFitBlock | 1.89% |
| Fight 1 | FindNodeAtPoint | 1.50% |
| Fight 1 | LineToTerrain / Test | 1.43% |
| Fight 2 | FindBestFitBlock | 1.62% |
| Fight 2 | Matrix / Invert | 1.08% |

The C16 fold included a free-list walker that accepted arbitrary list lengths, a guarded inverse-transpose kernel and a reverb path that recognized re-entry after a lazy floating-point trap. C17 added sphere and bounding-box classification, terrain lookup and local-matrix work.

Each required its own counterexample. A heap walk must preserve which block wins a tie. A spatial test needs points exactly on a boundary. An audio path that accepts the normal entry may still miss a resume PC. Test the state and the number of times the optimized path ran.

The combined C16 native experiment measured 23.5 to 22.2 billion CPU-thread instructions in the saved window. The two arms replayed to the same RAM and 704,520-draw plan. This test reported CPU events. Uncapped frame rate belonged to a separate race.

Records  ·  [A06](#ref-A06) · [A08](#ref-A08) · [A15](#ref-A15) · [A16](#ref-A16)

<a id="p59"></a>

### Organizing thousands is a different job

*Print page 059*

**Grouping related routines can expose direct C calls and make the source navigable. It also adds guards, helper code and new decisions about when state must be materialized.**

The grouped experiment began with 67 routines across five units. The larger family build combined 115 specialized routines and 5,690 more in 531 family source modules. It had 8,656 eligible direct-call sites. The later 5,910-entry revision added 226 guarded sites and rebuilt 17 existing shards.

| Arrival trial | Routes | Process CPU | Game CPU | FPS |
| --- | --- | --- | --- | --- |
| 1 | Off | 74.61% | 54.72% | 29.969 |
| 2 | On | 77.23% | 56.02% | 29.968 |
| 3 | On | 83.17% | 60.43% | 29.967 |
| 4 | Off | 77.72% | 57.03% | 29.967 |

In twenty seconds, enabled runs used roughly 3.54 million direct routes and 133,000 guarded fallbacks. Those counts show the routing change was active. CPU time in this small, capped experiment did not establish a saving.

An engineer reading a source family can nevertheless see which calls still leave the unit and which repeated operations could share a calculation. The matrix handoff came from this kind of inspection. Keep an organization change’s maintenance value separate from its timing results.

Records  ·  [A07](#ref-A07) · [A08](#ref-A08) · [A30](#ref-A30)

## 9. Memory, clocks and interruptions

<a id="p60"></a>

### The address space is part of the ABI

*Print page 060*

**A generated load and a matched pointer expression may name the same location. If the two routes disagree about byte order or aliases, they no longer share one machine.**

The Sagas host exposes 24 MiB of main RAM. The guest also has aliases for memory and addresses whose reads and writes act on devices. Distinguishing these is the responsibility of the memory path. A host pointer into a flat array cannot stand in for every guest address.

![Ordinary RAM reaches the mapped window. A known hardware operation can go directly to its helper. The miss path handles other recognized accesses.](figures/memory.svg)

*Ordinary RAM reaches the mapped window. A known hardware operation can go directly to its helper. The miss path handles other recognized accesses.*

Take the bytes `12 34 56 78` at an ordinary word address. A big-endian guest reads `0x12345678`. A native little-endian word load would produce `0x78563412` without a conversion. Even a correct numeric result can be wrong if a write fails to clear a live reservation or notify a device.

#### Give the fast path a finite domain

Validate the entire span, including the end. For a 64-byte operation in 24 MiB, the last valid starting offset is `0x017FFFC0`. Subtract the access size from the known region size before comparing an unsigned offset. Test the next byte and every mirror your host supports.

Records  ·  [A08](#ref-A08) · [A20](#ref-A20) · [A21](#ref-A21) · [N15](#ref-N15)

<a id="p61"></a>

### The cost of a path nobody took

*Print page 061*

**The I1P and L1P benchmark windows each reported zero fast-memory faults. Removing a slow edge still cut the measured text by 37.3%. How could an unused path cost that much?**

The earlier code exposed a possible transfer from a memory operation to a helper call. Even when the access almost always hit, the compiler had to preserve live values across that possible call. It had to make register-allocation and spill decisions before it knew what would happen at run time.

![Plain builds with the same parent tree. The text measurement uses GNU size, distinct from the library’s file length.](figures/fastmem.svg)

*Plain builds with the same parent tree. The text measurement uses GNU size, distinct from the library’s file length.*

The L experiment retained the ordinary load or store on the hot path. A miss transferred to a narrowly defined host handler. The helper edge inside the caller disappeared for eligible accesses. Direct calls to the eight slow memory helpers fell from 682,735 to 19,377.

Inside DrawGeometry, the measured body went from 246,509 to 198,318 bytes. Its slow-helper calls fell from 705 to 220. The team’s count of a particular stack-reload pattern fell from 3,925 to 1,965. Those are static instruction counts, useful for explaining a layout change. Chapter 13 checks the effect on a running game.

Records  ·  [A20](#ref-A20) · [A21](#ref-A21) · [N15](#ref-N15)

<a id="p62"></a>

### When the CPU faults

*Print page 062*

**Calling this mode “naked fastmem” describes the generated access. The host still has to finish a recognized miss, preserve register semantics and deliver the next guest event.**

On the x86-64-v3 path a normal word can use `movbe`, which handles the byte-order conversion. The Linux host maps guest views at a fixed displacement. A recognized miss reaches `fm_emulate`, which examines the operation, reconstructs the effective address, and invokes the appropriate width-specific memory behavior.

| Question at the miss | Why it matters |
| --- | --- |
| Is this a supported access form? | Unrelated host faults must remain visible. |
| Which guest address and width? | One device register may have width-dependent behavior. |
| Where does conversion happen? | The instruction after the fault may already swap bytes. |
| Which operation is complete? | Resume after the emulated access exactly once. |

The 16-bit load is a good counterexample. The generated pair can use a zero-extending load followed by a byte rotation. On a miss, the helper has to leave the intermediate register value expected by the rotation and advance past only the load. Performing both swaps in the wrong places silently reverses the value.

> **A portable constraint**  
> A different compiler, instruction selection or CPU target can invalidate an access decoder. Inspect emitted instructions for that build and compare against its host. The v2 fallback needs a different contract from v3.

Records  ·  [A20](#ref-A20) · [A21](#ref-A21) · [N15](#ref-N15)

<a id="p63"></a>

### Track what the GPU needs

*Print page 063*

**A draw record can arrive after the guest has written new vertex data into the same address. The question is which version of memory belonged to the draw.**

The host’s main RAM spans 6,144 pages of 4 KiB. The renderer can keep a GPU-side copy. On a supported Linux path, a write-tracking thread arms pages with write protection. A first write to an armed page reports a change. The renderer uses the resulting information to upload the pages it needs again.

![Example with eight pages. Two changed pages require 8 KiB of page payload when both are needed. The full guest RAM is 24 MiB.](figures/dirty.svg)

*Example with eight pages. Two changed pages require 8 KiB of page payload when both are needed. The full guest RAM is 24 MiB.*

The detector answers “has the page changed since it was armed?” It cannot establish on its own when a previous draw consumed the old bytes. Ordering, ownership and the point where work becomes visible to another thread still matter.

This system is separate from the larger pages used for mapping hot core code. A 2 MiB code mapping and a 4 KiB dirty-page record serve different consumers. Combining the two numbers into one page size would make the transfer accounting meaningless.

Records  ·  [A19](#ref-A19) · [A21](#ref-A21) · [A24](#ref-A24)

<a id="p64"></a>

### The guest clock can outrun a worker

*Print page 064*

**Moving audio to a spare host thread looked attractive. The experiment lost 9.3% in Arrival at 1× with a comparable clock. The guest reached its audio deadline while the worker was still computing.**

Sagas can sit in an OS idle loop while every guest thread waits. The host detects the idle condition and advances the modeled clock toward the next scheduled event. A four-millisecond audio deadline in guest time can arrive almost immediately in wall time.

![An idle skip consumes a guest-time gap without granting the host worker an equal interval to finish its work.](figures/clocks.svg)

*An idle skip consumes a guest-time gap without granting the host worker an equal interval to finish its work.*

The audio experiment recorded 41,622 waits for a running mix, totaling 3.2 seconds. Snapshot and apply costs consumed much of the possible saving. Turning off that worker left a small Arrival improvement within noise and losses elsewhere. The team reverted the combined change.

#### Where to put the next probe

Record the guest deadline, wall time at submission, wall time at completion, and the first consumer that needed the result. Then count how often the consumer actually had to wait. Moving work to another thread only helps when it can overlap with useful work before its result is needed.

Records  ·  [A20](#ref-A20) · [A21](#ref-A21)

<a id="p65"></a>

### A runtime is tested at its edges

*Print page 065*

**Arithmetic, exceptions, cache controls and paired-single operations sit underneath thousands of translated functions. A local difference can change the next event long before it reaches the screen.**

The runtime replacement retained the CPU state layout and call interface. Its comparison record includes four seeds against each of two reference implementations, 500,000 cases per seed. Those eight runs recorded exact outcomes. They exercised runtime operations under the harness’s conditions.

For a targeted test, prefill untouched registers and the second floating lane with recognizable values. Give memory operations guarded windows. Keep a log of callbacks in order. Compare exception bits, raw results, device activity and the host’s floating-point controls across a call.

#### The interrupt that never arrives

In another GameCube port, the host repeatedly observed execution with external interrupts disabled at the slice boundary. The code enabled them between observations. The later interrupt-enable step gives the host a chance to deliver a pending interrupt as execution crosses that point.

A fixed dispatch interval alone cannot guarantee that a transient enabled state is ever seen. The relevant invariant is whether a due event can become visible at the right place. This is why an apparently simple optimization to loop exits belongs in a hardware test plan.

_The runtime’s operation tests, replay comparisons, renderer checks and whole-game timing answer separate questions. Keep all four when changing an execution boundary._

Records  ·  [A10](#ref-A10) · [A11](#ref-A11) · [A21](#ref-A21) · [N14](#ref-N14) · [N15](#ref-N15)

## 10. Finding the functions that draw

<a id="p66"></a>

### Start where the bytes leave the CPU

*Print page 066*

**A game can draw through a named library routine, an inlined copy, a hand-written matrix helper or a loop that sends individual vertex components. A hook on a familiar symbol covers only the calls that reach that symbol.**

Begin at the observable operation. The GameCube graphics interface receives register commands and vertex data through a gather pipe. Identify stores whose effective addresses reach that interface. Trace backward through address formation and forward through what the bytes represent.

![Distinct source paths converge on one ordered producer. The graphics unit still sees the same logical command positions.](figures/writers.svg)

*Distinct source paths converge on one ordered producer. The graphics unit still sees the same logical command positions.*

The Sagas scans found grouped writes and single stores. They also found copies of `GXSetArray` inlined directly into DrawGeometry. The retained site list includes eleven such inlined positions in that function, alongside other calls that still reach a separate routine.

#### The two audits

A static census asks which paths could produce graphics work. A runtime census asks which paths did produce it during a replay. A rare menu, a display list or a special effect can escape an audit based on a single scene. Start with the static census and exercise it with several routes.

Records  ·  [A06](#ref-A06) · [A18](#ref-A18) · [A19](#ref-A19) · [G1](#ref-G1) · [N7](#ref-N7)

<a id="p67"></a>

### Find the command header

*Print page 067*

**The supplied Sagas graphics descriptor names a GX library range, the function that opens a draw, the precise store that completes its header and the register-relative location of the GX data pointer.**

**Sagas · four inspected descriptor fields**

```json
{
  "gx_lib": ["802DF000", "802E6200"],
  "GXBegin": "802E2CA8",
  "GXBegin_sth": "802E2D54",
  "gxdata": [13, -23240]
}
```

At `GXBegin + 0x28`, the input contains a word load into register 6 from register 13 with displacement −23,240. At `+0xAC` the instruction is a halfword store from register 30 using register 3 and displacement −32,768. That second instruction is at `0x802E2D54`. It supplies the count after the opcode byte.

The internal porting tool compares candidate routines against known instruction shapes, checks the small-data load and inspects later accesses to the same slot. The portable kit checks that the supplied descriptor fits the lifted function and that its register and displacement are valid.

[Nimbus Lifter · descriptor validation](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter/powerpc_chain.py#L41-L47)

```python
    start, stop = map(addr,array(spec['gx_lib'],'gx_lib'))
    begin, store = map(addr,(spec['GXBegin'],spec['GXBegin_sth']))
    reg, offset = array(spec['gxdata'],'gxdata')
    if (not start<=begin<store<stop or type(reg) is not int or not 0<=reg<32 or
            type(offset) is not int or not -32768<=offset<=32767 or
            not any(r.start==begin and store<r.end for r in regions)):
        raise ValueError('graphics hook does not describe a lifted function')
```

_Derive these four fields from your own target. A valid address in one game may identify an unrelated function in another._

Records  ·  [A18](#ref-A18) · [A19](#ref-A19) · [A27](#ref-A27) · [N2](#ref-N2)

<a id="p68"></a>

### Count the sites, then read their shapes

*Print page 068*

**The preserved Direct GX list has 319 data rows. Removing its 22 explanatory notes leaves 297 transformation sites spread over 90 files.**

| Entry kind | Rows | What changed |
| --- | --- | --- |
| Gather-pipe batch | 121 | A recognized group writes through the new route |
| Function scope | 90 | Enter and leave a known writer |
| Single store | 49 | Check and redirect a reachable store |
| Continuation batch | 22 | Finish bytes begun elsewhere |
| Inlined SetArray | 11 | Emit array base and stride records |
| Native matrix | 2 | Construct matrix loads directly |
| Draw header | 1 | Open a draw when the count arrives |
| Other native | 1 | Specialized code path |

The next pass’s list has 110 rows, of which 105 are static record paths in 39 files. The remaining five are two static matrix changes, an inlining directive, a flattening directive and a direct matched call. These are later edits to the existing tree. Adding 110 to 297 would count transformations as new writers.

One function may own many hooks. A scope row and ten write rows within it still describe a single function. Count sites to audit transformation coverage, functions to assign review work, and dynamic records to measure a route.

#### Reproduce the census

Group the `DGX_SITES` rows in `sites.tsv` by kind. Exclude the note row. The next experiment should ask which uncovered data flows could still send bytes into the stream.

Records  ·  [A18](#ref-A18) · [A19](#ref-A19) · [N10](#ref-N10) · [N11](#ref-N11)

<a id="p69"></a>

### Hook both versions of a routine

*Print page 069*

**A hook placed only in generated `func_802E2078` can be bypassed by its adapted counterpart. A hook placed only in the adapter misses the generated path and the copies already inside callers.**

The Sagas overlay wraps the `GXSetArray` replacement. With an attached typed stream and an active CP link, it enters a scope, runs the existing body and leaves the scope on completion. The underlying adapter still reads the attribute, base and stride from guest registers, checks its stack and charges the guest clock.

![For the worked position-array case, the base and stride become two six-byte-equivalent CP records. The guest’s own bookkeeping stays in place.](figures/array.svg)

*For the worked position-array case, the base and stride become two six-byte-equivalent CP records. The guest’s own bookkeeping stays in place.*

The adapter maps attribute 25 to 10, then subtracts nine to obtain the CP array number. It masks the base to 30 bits and selects two registers. For attribute nine, the register numbers are `0xA0` and `0xB0`. For array numbers 12 through 15 it also maintains values in the guest’s GX state.

A version that emits the two renderer records but omits those memory writes may draw the current frame correctly. A later guest read can expose the error. The hook redirects the output and preserves the rest of the routine’s transaction.

Records  ·  [A12](#ref-A12) · [A18](#ref-A18) · [A19](#ref-A19) · [G1](#ref-G1)

<a id="p70"></a>

### Know the shape or take the general route

*Print page 070*

**The first hook can execute the original stores into a small local buffer. Once the buffer is complete, the producer can interpret the command and emit a record. A later pass can remove that repeated decoding when the shape is predictable.**

Suppose a command block contains two BP writes and one single-word XF load. Its expected length is 5 + 5 + 9 = 19 bytes. Its opcode offsets are 0, 5 and 10. The first two opcodes are `0x61` and the final one is `0x10`. The XF length field must still describe one word.

**Static specialization · decision sequence**

```text
finish earlier pending bytes first
if a raw tail or an open draw can consume this block:
    use the general block path
else if opcodes and length fields agree:
    emit two BP records and one XF record
else:
    decode the actual block
```

The check reads actual values. A compile-time guess that survives most inputs can fail when a branch, a callback or an unusual material changes the command shape. A completed local buffer lets the producer choose without repeating the original guest stores.

> **The failure case**  
> Change the first opcode while keeping the block length constant. An implementation that checks only 19 bytes will still take the fast branch and assign the wrong meaning to the payload.

Records  ·  [A18](#ref-A18) · [A19](#ref-A19) · [N10](#ref-N10) · [N11](#ref-N11)

<a id="p71"></a>

### Open a draw in one place and finish it in another

*Print page 071*

**The header gives the primitive, vertex format and count. A vertex has no useful length until the producer knows what the active descriptor says the vertex contains.**

The opcode’s low three bits select a format. In the Sagas hook, the vertex descriptor words are at offsets 20 and 24 from GX data. The three attribute-table words are at 28, 60 and 92, each plus four times the format number. The dirty-state work immediately before the draw matters because those values must reflect the configuration the GPU will use.

![With a 12-byte vertex and three vertices, the logical command is 39 bytes. The record holds its own header and points to the 36-byte payload.](figures/draw.svg)

*With a 12-byte vertex and three vertices, the logical command is 39 bytes. The record holds its own header and points to the 36-byte payload.*

A direct float position contributes its components to each vertex. An indexed position contributes an index while the actual data remains in the array. The producer must handle the precise component widths and index modes before trusting the computed length.

The hook opens the command with a three-byte header and waits for the remaining bytes. A zero or unsupported vertex width leaves the draw on a general route. The integration must make that occurrence visible to testing, especially in a build whose renderer omits the raw FIFO decoder.

Records  ·  [A18](#ref-A18) · [A19](#ref-A19) · [N10](#ref-N10) · [G1](#ref-G1)

<a id="p72"></a>

### Keep a draw open across the right boundaries

*Print page 072*

**A stream can be full, a function can return, or a guest task can sleep before a command is complete. Those events have different meanings.**

A writer scope lets the producer recognize a complete command without forcing the outer function to know every byte it emitted. The Sagas implementation tracks scope depth by guest thread. A sleeping producer must not donate its nesting level to a different task.

At a boundary, drain pending work in order. The producer distinguishes bytes it left pending itself from later stores that changed the buffer’s length. A known continuation may finish an open draw. An independent command must never leap past the preceding tail.

| Event | Required behavior |
| --- | --- |
| Chunk capacity reached | Publish completed records and obtain space for the next payload |
| Header present, vertices incomplete | Keep the expected length and track remaining bytes |
| Writer scope exits | Account for any partial bytes explicitly |
| List call or unknown input | Invalidate shadow assumptions about affected state |
| A receiver cannot handle raw bytes | Expose a failing route in the coverage check |

The I1P heavy fight recorded 1,737 buffer spills and zero incomplete lifted draws. A spill describes storage management. An incomplete draw describes a producer that could not finish the expected shape. Counting every spill as a failed draw would misdiagnose a working stream.

_Next, follow the two independent positions the producer maintains. A shorter physical stream can still represent the exact same number of guest bytes._

Records  ·  [A19](#ref-A19) · [A21](#ref-A21) · [G1](#ref-G1)

## 11. One ordered graphics stream

<a id="p73"></a>

### Read the 32-byte record

*Print page 073*

**The renderer needs to know what happened and where the guest thinks it happened. Those two facts travel together.**

[Eye of Providence · public command layout](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/include/providence/gx_api.h#L48-L58)

```c
typedef struct NimbusGxCmd {
  uint16_t type, flags;
  uint32_t a, b, c, d;
  uint32_t fifo_delta; /* FIFO-equivalent bytes: this record's own, plus suppressed / NOP bytes since the last record */
  uint64_t e;          /* payload offset (32-bit words) in the chunk */
} NimbusGxCmd;
#ifdef __cplusplus
static_assert(sizeof(NimbusGxCmd) == 32, "NimbusGxCmd ABI");
#else
_Static_assert(sizeof(NimbusGxCmd) == 32, "NimbusGxCmd ABI");
#endif
```

The type tells the consumer how to interpret the fields. A CP record carries a register and a value. An XF record describes a load and refers to host-order words. A draw record refers to console-layout vertex bytes. The field `e` is an offset in 32-bit words from the beginning of that chunk’s payload area.

![Byte positions within one command record. The payload lives outside the header. The offset uses words while the logical delta uses bytes.](figures/record.svg)

*Byte positions within one command record. The payload lives outside the header. The offset uses words while the logical delta uses bytes.*

The stream also tracks a logical FIFO position. A small register command can occupy an entire record yet represent only five or six guest bytes. Conversely, a single draw can advance the logical position by thousands of bytes.

> **Three unit systems**  
> The ring has a physical capacity. The payload cursor advances in words. The guest sees an ordered count of bytes. Give those values different names in every trace.

Records  ·  [G1](#ref-G1) · [A18](#ref-A18) · [A19](#ref-A19)

<a id="p74"></a>

### The write that disappears still counts

*Print page 074*

**Write the same stride twice. If the hardware state would be unchanged, the second record can disappear. Its six guest bytes still happened.**

[Eye of Providence · CP producer](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/include/providence/gx_api.h#L134-L147)

```c
static inline __attribute__((always_inline)) void ngx_cp(NimbusGxStream* s, uint32_t r, uint32_t v) {
  r &= 0xFFu;
  if (s->dedup) {
    if (s->cp_gen[r] == s->gen && s->cp[r] == v) {
      ngx__skip(s, 6u);
      return;
    }
    s->cp[r] = v;
    s->cp_gen[r] = s->gen;
  }
  NimbusGxCmd* c = ngx__put(s, NGX_CP, 6u, 0u);
  c->a = r;
  c->b = v;
}
```

The stream maintains a value and a generation number for each CP register. Equality has meaning only when the register belongs to the current generation. An unseen display list might have changed the state, so the call invalidates the producer’s assumptions.

A skipped write advances the logical position and adds its length to a pending delta. A subsequent emitted command adds that debt to its own size, then clears the debt. The physical payload does not need six bytes of padding.

[The skipped-write path](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/include/providence/gx_api.h#L93-L97)

```c
static inline __attribute__((always_inline)) void ngx__skip(NimbusGxStream* s, uint32_t size) {
  s->delta += size;
  s->fifo_pos += size;
  s->suppressed++;
}
```

Two writes to a token register are different. The value can be identical and the second write can still signal an event. The BP producer has an explicit action set and checks the write mask before treating ordinary state as redundant.

Records  ·  [G1](#ref-G1)

<a id="p75"></a>

### Follow all 72 bytes

*Print page 075*

**The field lab sends nine operations through the public producer twice. It changes one switch between runs. The observer at the other end must see the same two token positions.**

| Operation | Own bytes | Delta with suppression | Position |
| --- | --- | --- | --- |
| CP array base | 6 | 6 | 6 |
| CP stride | 6 | 6 | 12 |
| Repeat stride | 6 | Held | 18 |
| XF, three words | 17 | 23 | 35 |
| Draw, nine vertex bytes | 12 | 12 | 47 |
| BP token 9 | 5 | 5 | 52 |
| BP token 9 again | 5 | 5 | 57 |
| Display-list call | 9 | 9 | 66 |
| CP stride after list | 6 | 6 | 72 |

The XF payload occupies three words. The draw’s nine bytes use three more words after rounding. The draw begins at payload word three. Its logical contribution remains twelve bytes, consisting of the opcode, two count bytes and nine data bytes.

The list call advances the main stream by nine bytes. Its body resides in guest RAM. The earlier stride value cannot be trusted after the list. The last CP therefore emits a record even though its value equals the one at position twelve.

> **Paper check**  
> With suppression enabled, eight 32-byte headers and six payload words occupy 280 bytes in this fixture, excluding stream metadata. Without suppression, the figure is 312. Both represent 72 guest bytes.

Records  ·  [G1](#ref-G1) · [A19](#ref-A19)

<a id="p76"></a>

### From publication to pixels

*Print page 076*

**The producer can reserve storage, fill a header and copy payload bytes before the consumer can see that work. Publication is the ownership boundary.**

![The October configuration used one ordered 32 MiB stream. RAM carries arrays and textures separately. Exact queue sizes and thread decisions are implementation choices.](figures/threads.svg)

*The October configuration used one ordered 32 MiB stream. RAM carries arrays and textures separately. Exact queue sizes and thread decisions are implementation choices.*

In the public typed host, the application opens a window with a RAM buffer, attaches a stream, establishes state and submits geometry. A display copy supplies the address to present. Publishing the stream makes completed work available to the renderer. A presentation count alone says very little about its content.

The GX consumer processes command order. A decode stage prepares vertex and texture inputs. GPU-side work and the rendering worker then issue the draw and copies. A required token or draw-complete signal still has a place in the guest’s event model.

#### A producer’s lifetime rule

A pointer into mutable guest memory can become stale between publication and consumption. A correct handoff either captures the bytes required at that point or has a verified ownership and versioning rule. Test a draw followed immediately by a write to the same array. Then repeat it with an index or texture that spans a page boundary.

Records  ·  [G1](#ref-G1) · [G2](#ref-G2) · [G3](#ref-G3) · [A19](#ref-A19) · [A21](#ref-A21)

<a id="p77"></a>

### Display lists change the arithmetic

*Print page 077*

**A program can call one recorded list thousands of times. Repeating a list call and parsing the same bytes from scratch are separate operations.**

The I1P short gate recorded 1,260,820 display-list calls. It reported 270,048 bytes of one-time list conversion, zero top-level bytes parsed, zero recurring list-replay bytes parsed and zero plain list bytes parsed. The test’s zero-FIFO result concerns repeated work in those measured paths.

| I1P replay | Typed records | Lifted draws | One-time conversion |
| --- | --- | --- | --- |
| Short gate | 15,486,688 | 29,830 | 270,048 B |
| Training route 2 | 61,279 | 1,183 | 14,912 B |
| Heavy fight | 109,043,126 | 1,138,283 | 3,030,976 B |

A converted list belongs to a particular version of its bytes and the relevant entry state. A later write can invalidate that assumption. Keep the original address, length and version information. A fall-through command from the CPU can also change the state in which the next list executes.

The standalone SDK supplies a raw FIFO client for hosts that have bytes and a typed client for hosts that know the operations. The integrated release path specialized the producer and could omit the raw window decoder. The existence of the SDK’s other client does not tell you which path a given game used.

Records  ·  [A19](#ref-A19) · [G1](#ref-G1) · [G3](#ref-G3) · [G4](#ref-G4)

<a id="p78"></a>

### What matched in the heavy fight

*Print page 078*

**Two builds can agree on every measured frame and still produce different internal planning hashes. Preserve the evidence at each layer before deciding what to investigate.**

| Heavy-fight observation | H1P | I1P |
| --- | --- | --- |
| RAM digest | 6682bfe9a1479e08 | 6682bfe9a1479e08 |
| Effective commands | 284,461,132 | 284,461,132 |
| Command digest | 8784d6c7d1e9a7d3 | 8784d6c7d1e9a7d3 |
| Planned draws | 4,203,407 | 4,203,407 |
| Plan digest | dd2a7f1a6068dff4 | 99af0a38b3838222 |
| Frames in digest | 83,704 | 83,704 |
| Frame digest | 0c15f5a09c2d24d6 | 0c15f5a09c2d24d6 |

The Direct GX test compares guest RAM and effective command digests with references, checks frames within the appropriate graphics group, and requires zero per-frame FIFO parsing. Both logs report zero malformed records and zero stream-position mismatches.

The plan hashes above differ. The preserved comparison does not establish the cause. The short gate and second training route have equal plan hashes as well as equal RAM, effective command and frame digests.

#### How to narrow a disagreement

Compare the earliest differing plan, the flags and ordering used to hash it, and the corresponding effective commands. If the framebuffer also differs, find the earliest changed pixel or tile. Preserve the original trace until a repeat on the same configuration establishes whether the difference is stable.

Records  ·  [A19](#ref-A19) · [A21](#ref-A21)

## 12. How the team chose a core

<a id="p79"></a>

### Keep a parent you can rebuild

*Print page 079*

**An optimization experiment needs a parent whose identity survives the next build. In October, the team kept source trees, response files, alternative headers, replacement tables, reports and frozen binaries side by side.**

In the first generator workspace, the build tool reused a modular core’s link inputs. It replaced the generated batches, selected a bridge and rebuilt the CPU helper object for the chosen target. The rest of the native foundation stayed in the response file. That made replacing one experimental ingredient practical.

![A branch is a testable alternative. Only a selected result becomes the base of subsequent work. Release optimization can add more artifacts to the same branch.](figures/parents.svg)

*A branch is a testable alternative. Only a selected result becomes the base of subsequent work. Release optimization can add more artifacts to the same branch.*

A directory name can describe an attempt, a source tree, a training build or the final shared library. The `p` suffix in the late plain series identifies a build without profile use. A `-gen` directory can be an instrumented training build. A BOLT output is a second file after linking.

#### Two questions for every comparison

What was held constant? What did the candidate actually execute? A compile command proves the requested flags. A module digest and a host log establish which binary ran. A replay result establishes a particular outcome. Retain all three.

Records  ·  [A08](#ref-A08) · [A09](#ref-A09) · [A12](#ref-A12) · [A15](#ref-A15)

<a id="p80"></a>

### CG3 failed. CG5 needed a second harness run.

*Print page 080*

**Register promotion exposed a paired-lane and conditional-write problem. The CG3 line was rolled back. The next steps changed the barriers and made the guest PC visible before exception observers.**

The test for CG5 attempted a comparison against the Opt5 objects over the complete set of 9,969 addresses, with 200 cases per tested function. The object comparison completed most of the work. Its build errors had to be accounted for separately.

| Result | Functions | Cases executed and passed |
| --- | --- | --- |
| Object comparison | 9,814 | 1,962,800 |
| Identical entries | 26 | No differential run needed |
| Missing object inputs | 129 | No completed test in this pass |
| Source rerun of the same 129 | 129 | 25,800 |

The rerun’s set of guest addresses exactly equals the initial build-error set. The two completed comparisons account for 1,988,600 cases. Counting 129 extra functions would inflate coverage. Counting them as initially passing would hide a failure in the test setup.

#### A path-label trap

The old object report’s destination source field names a different intermediate tree. Its destination object path identifies CG5. The source retry names the CG5 tree explicitly. Keep the actual object arguments with the report so the next engineer can reproduce its meaning.

> **A stronger regression**  
> For a compiler pass that keeps guest registers in locals, start some cases at a valid interior PC and poison uninitialized locals. Test conditional writes on both edges and enable a deliberate failure to check the comparison harness.

Records  ·  [A09](#ref-A09) · [A10](#ref-A10)

<a id="p81"></a>

### CG7, CG9 and the cost of fetching code

*Print page 081*

**A program can execute fewer arithmetic instructions and still spend more cycles waiting for the next instruction to arrive.**

CG6 extended loop budgets. CG7 included a separate condition field and memory work. The later chain combined inlining, register promotion, budgeting, condition handling, gather-pipe batching and an in-place indirect-call protocol. The generated C grew more specialized. Its hot instruction footprint mattered.

The generator notebook records CG7 at roughly 395–430% of real time and CG9 near 413% in uncapped Arrival work. Those are simulation-speed percentages. They cannot be inserted into a game-FPS column. The range itself gives a reason to insist on paired runs.

![One early CG7 experiment reported CPU-thread cycle reductions of 5% with BOLT and 7% with BOLT plus large code pages, relative to the same baseline.](figures/fetch.svg)

*One early CG7 experiment reported CPU-thread cycle reductions of 5% with BOLT and 7% with BOLT plus large code pages, relative to the same baseline.*

Inlining a leaf into a large number of callers removes a branch and lets the caller keep values live. Every copy consumes instruction space. Estimate the number of dynamic calls saved, the bytes added and which subset of those bytes will lie on an active route. Chapter 13 shows the same trade-off at almost eighty thousand call sites.

Records  ·  [A09](#ref-A09) · [A10](#ref-A10) · [A11](#ref-A11)

<a id="p82"></a>

### Why the IR experiment mattered

*Print page 082*

**During one branch of the work the team selected 3,732 candidate functions for direct PowerPC-to-LLVM lowering. It preserved the original batch boundaries and the ability to execute a C continuation.**

A mixed compiler could build a native foundation from C, lower selected guest functions into LLVM IR and let the optimizer see both before linking. The plan reserved a generated implementation for failures. It also tracked guest addresses, compiler flags, the CPU layout and the exact selection list.

| Experiment | Preserved result |
| --- | --- |
| Early hot comparison | Five passes, seven failures in one 12-function report |
| Later hot v4 | Twelve passes |
| Random mixed set | 289 passes, eleven failures out of 300 |
| C19B release selection | All 9,969 addresses prefer generated C |

A fixed hot set can go green while a broader sample still finds differences. The historical build selected generated C across the full address list for its end product. Ordinary Clang compilation still lowered those C inputs to LLVM IR. That compiler stage and a direct PowerPC-to-IR front end are different decisions.

The October 22 comparison recorded 2,834 ms for C14SB against 3,249 ms for the earlier GCC CG11 build with BOLT on the same span. It also recorded a drop in fiber swaps from about 328 million to 23 million. Several ingredients changed in this comparison. It cannot isolate the compiler alone.

Records  ·  [A09](#ref-A09) · [A11](#ref-A11) · [A12](#ref-A12)

<a id="p83"></a>

### The C16 fold

*Print page 083*

**C15B was preserved as a reference. A successor had to retain the game’s behavior, then justify the cost of replacing that reference.**

The C16 source snapshot records the DrawGeometry entry and bone work, a bridge allow-table repair, the heap free-list walker, the reverb re-entry fix and an inverse-transpose helper. The release used IR profiles, a context-sensitive pass, optimization level two and BOLT.

| Arrival · three cooled rounds | 1× mean | 5× mean |
| --- | --- | --- |
| C15B | 260.3 FPS | 174.3 FPS |
| C16 | 292.7 FPS | 174.3 FPS |
| Reference · Vulkan | 293.1 FPS | 91.1 FPS |
| Reference · OpenGL | 284.9 FPS | 91.2 FPS |

At 1× C16 gained 12.4% over the previous core in this test. At 5× the two Nimbus results were equal. The GPU was already setting the rate there. An optimization that frees CPU time can have little visible effect under that limit.

The earlier C15B figure of roughly 185 FPS at 1× came from a different host and graphics configuration. Reusing it as the denominator for this C16 experiment would attribute changes from the surrounding stack to the core.

_This race used the recorded host prefix 1c5e1cd4 and renderer r76. The next race used a different renderer. Compare within a row group before comparing across dates._

Records  ·  [A14](#ref-A14) · [A15](#ref-A15) · [A16](#ref-A16) · [A17](#ref-A17)

<a id="p84"></a>

### C17 under controlled load

*Print page 084*

**The plain C17 candidate let the team ask how much work the source changes removed before profile-guided layout entered the picture.**

![Capped, paired CPU-thread windows on the mini. Both sets are measured against the plain C16 parent. The percentages are cumulative comparisons.](figures/fold.svg)

*Capped, paired CPU-thread windows on the mini. Both sets are measured against the plain C16 parent. The percentages are cumulative comparisons.*

| Candidate against C16 plain | Cycles | Instructions | L1 instruction misses |
| --- | --- | --- | --- |
| Header and guard changes | −8.3% | −4.6% | −38.7% |
| Same changes plus native groups | −9.7% | −10.5% | −48.5% |

In the second comparison the two-run means went from 11.35 to 10.25 billion cycles and 19.6 to 17.55 billion instructions. The two added groups covered frustum, bounding-box and terrain routines, plus a sphere-local matrix calculation. Treat them as groups of changes.

A separate release comparison used profile-guided and BOLT-processed files on both sides. The recorded instruction savings were 9.2–9.8% across laptop and mini windows. Capped workload counters and uncapped speed are complementary measurements.

> **Read a paired window**  
> The ABBA order runs the reference, the candidate twice, then the reference again. A monotonic drift in clock or temperature has less opportunity to favor the second arm. Keep the individual values. Two repetitions are a small sample.

Records  ·  [A15](#ref-A15) · [A16](#ref-A16) · [A17](#ref-A17)

<a id="p85"></a>

### The race that froze C17

*Print page 085*

**The laptop’s three 1× measurements for C17 were 259, 294 and 338 FPS. A person who saw only the fastest run would tell a very different story from one who saw all three.**

| Arrival | Round 1 | Round 2 | Round 3 | Mean FPS |
| --- | --- | --- | --- | --- |
| C16 · 1× | 268 | 317 | 313 | 299.33 |
| C17 · 1× | 259 | 294 | 338 | 297.00 |
| Vulkan reference · 1× | 215.1 | 281.7 | 294.6 | 263.80 |
| C16 · 5× | 162 | 164 | 165 | 163.67 |
| C17 · 5× | 165 | 166 | 166 | 165.67 |
| Vulkan reference · 5× | 86.4 | 84.7 | 89.2 | 86.77 |

The team treated the laptop differences between C16 and C17 as noise. The mini showed a 6.1% gain in Arrival at 1× and 7.9% on the heavy 1× scene. The lower instruction and cycle costs at both machines gave C17 a practical advantage.

The freeze rule for that race rewarded exact replay behavior first, then speed, then efficiency when the speeds overlapped. C17 became the new baseline. A subsequent longer fight exposed a defect in the binary layout. Chapter 15 revisits the actual instruction target that went wrong.

_All 24 observations, including the OpenGL reference rounds, are in `race-17.tsv`. A freeze records the best-supported decision at that date. Keep the previous binary and its input set._

Records  ·  [A15](#ref-A15) · [A17](#ref-A17)

## 13. The last plain builds

<a id="p86"></a>

### Direct GX had to earn its place

*Print page 086*

**A simpler interface can move work into the wrong thread. The first preliminary C18 result on the mini went backward.**

| October 26 · heavy 1× | C17 reference | Preliminary C18 |
| --- | --- | --- |
| Uncapped game FPS, six runs | 181.7 | 174.7 |
| CPU thread, instruction count | 17.45 billion | 18.80 billion |
| L1 instruction-cache misses | 19.35 million | 18.55 million |
| Instruction TLB misses | 0.54 million | 1.015 million |

The comparison had the same RAM hash and a matching 306,095-draw plan. The preliminary C18 build executed 7.7% more instructions in the CPU-event comparison. The instruction-cache miss count fell, yet the translation lookaside buffer for instructions missed more frequently. The separate FPS comparison lost 3.9%.

The implementation continued to specialize recognized command blocks, matrix loads and repeated state. The October 27 C18B release stack eventually recorded 346 and 185 FPS for laptop Arrival at 1× and 5×. The mini recorded 202 and 110 FPS.

#### Compare the right arms

The preliminary heavy workload and later stationary Arrival workload are different. The later configuration also includes a different renderer. To isolate one compiler change, start from the same plain tree and use the same host, renderer, scene, clock conditions and window procedure.

Records  ·  [A17](#ref-A17) · [A18](#ref-A18) · [A19](#ref-A19) · [A24](#ref-A24)

<a id="p87"></a>

### When 50,000 copies cost too much

*Print page 087*

**A known target makes a direct call possible. Copying the complete decision into every caller makes the program larger at precisely the sites most likely to run.**

The G1 experiment duplicated the protocol at 50,038 sites targeting replacements. The estimate was about 340 additional bytes per site, roughly 17 MB of text. The source notes report 8–16% fewer instructions in laptop runs. Instruction-cache and translation pressure absorbed the benefit.

![H1P shared a decision by destination. The table covers 6,555 caller files. Calls to yield points retained their earlier form.](figures/thunk.svg)

*H1P shared a decision by destination. The table covers 6,555 caller files. Calls to yield points retained their earlier form.*

| Direct sites | Count | Distinct thunks |
| --- | --- | --- |
| Target has a replacement | 50,038 | 3,542 |
| Generated route | 29,800 | 2,424 |
| Total transformed | 79,838 | 5,966 |

There were also 126 sites retained at yield boundaries. Adding them recovers the earlier census of 79,964. The final linked symbol set matches every distinct thunk destination in the table.

H1P also changed the indirect miss path and the way matched callers enter other functions. The plain E1P to H1P comparison measured 238.7 to 249.1 FPS in Arrival at 1× with equal clocks, with 3.1–5.5% fewer CPU-thread instructions per frame across the windows.

Records  ·  [A13](#ref-A13) · [A18](#ref-A18) · [A20](#ref-A20) · [A30](#ref-A30) · [N12](#ref-N12)

<a id="p88"></a>

### A small removable fraction

*Print page 088*

**I1P went after overhead the profiler could still see. The size of the symbol in a profile was a poor guide to how much of that overhead could actually disappear.**

The DL3 transformation selected a conservative set of 723 generated leaves. A qualifying leaf had no calls or backward branches, at most 32 instructions, restricted memory access and no dependency on bookkeeping being removed. Only 49 matched-to-generated call sites received the lean leaf route.

The rewrite touched 459 matched source files. There were 3,111 ordinary static generated call sites and 1,509 indirect sites on the new protocol. It also added a memo for the first lookup inside the continuation path and fixed-size matrix transfers.

| H1P self samples | Arrival | Fight |
| --- | --- | --- |
| Generated DrawGeometry | 4.29% | 4.64% |
| DL2 generated-call attempt | 2.90% | 2.86% |
| Native geometry entry | 2.12% | 2.17% |
| Generated matrix inversion | 2.07% | 2.11% |

Only part of the call-attempt helper could be eliminated. Depth checks, argument preparation and return handling still had to run. The later sizing put the potential saving in the low single digits. The paired run did not establish a measurable win.

_The surviving source also contains the dispatcher alongside adapter files. Counting every file with a C-like name produces a different number from counting files actually changed by the DL3 rewrite._

Records  ·  [A13](#ref-A13) · [A18](#ref-A18) · [A20](#ref-A20) · [A30](#ref-A30) · [N13](#ref-N13)

<a id="p89"></a>

### J and K tested different theories

*Print page 089*

**J changed the way calls spend time. K changed how many individual memory operations had to justify their addresses. Both produced useful evidence about why large edits can save little work.**

The J experiment used one cumulative budget, a merged thunk protocol, wider indirect caching and reduced lookups. The candidate was deterministic against itself on the mini. Its measured CPU-thread instructions per frame rose in every laptop window.

| J against I | Instructions per frame | All-thread CPU per frame |
| --- | --- | --- |
| Arrival · 1× | +1.78% | −1.3% |
| Arrival · 5× | +0.31% | +1.2% |
| Fight · 5× | +2.58% | +4.0% |
| Fight · 1× | +1.44% | +7.8% |

One explanation was that loops now expired deeper in the call chain and unwound more often. The retained benchmark does not isolate that mechanism. It does establish the instruction increase.

K introduced 7,805 checked regions covering 78,585 accesses, plus grouped transfers. Text grew by 5.98%. The original review estimated only about 0.7–1.1% fewer instructions per frame after adjusting for duration. The hardware clock varied sharply across the test. The build did not become the parent.

> **A useful negative result**  
> Count how many guards the new region still executes, how often it falls back and how much register pressure the extra checks create. Source coverage alone cannot answer those questions.

Records  ·  [A20](#ref-A20) · [A30](#ref-A30)

<a id="p90"></a>

### L, M and N were siblings

*Print page 090*

**All three compiled from the I1 source tree. Their build manifests differ in the treatment of stores. Ordering them by timestamp alone would give the wrong ancestry.**

| Plain core | GNU size text | Distinctive policy |
| --- | --- | --- |
| I1P | 164,715,660 | Compiler-visible slow edge |
| L1P | 103,310,602 | Naked accesses, retain runtime gather check |
| M1P | 101,595,279 | Also remove dynamic gather-pipe store check |
| N1P | 102,260,514 | Preserve registers across a cold store helper |

The M experiment removed more text. A variable address that actually targeted the gather pipe could now take a fault and require the host to finish the store. The recorded M window logged 22,564,799 slow-path faults, all handled. The N log recorded zero. Their saved windows are not a simultaneous matched pair.

The L comparison gives a cleaner result. In the 5× fight the clocks were 3.12 and 3.13 GHz. Instructions per frame went from 32.96 to 32.02 million and cycles from 14.75 to 14.06 million. FPS went from 154.1 to 153.2 while the GPU stayed 98% busy.

The release uses the L memory policy. It preserves the dynamic check that avoids sending frequent gather-pipe writes through fault handling. The other two flags are absent from the final build manifest.

Records  ·  [A20](#ref-A20) · [A21](#ref-A21) · [N15](#ref-N15)

<a id="p91"></a>

### Two million hits and a slower frame

*Print page 091*

**A renderer-side geometry cache scored roughly two million hits in two seconds. The 5× Arrival rate fell from 148.8 to 76.0 FPS.**

The cache could supply geometry the renderer had already decoded. Each hit also became its own draw. An earlier group of 363 merged draws became 13,836. The cache removed computation while destroying a much more valuable form of batching.

![The recorded 5× Arrival comparison held the L1P core constant. Render-thread demand rose as GPU utilization dropped.](figures/cachecost.svg)

*The recorded 5× Arrival comparison held the L1P core constant. Render-thread demand rose as GPU utilization dropped.*

| Arrival · 5× | Earlier renderer | Geometry cache |
| --- | --- | --- |
| Game frames per second | 148.8 | 76.0 |
| GPU busy | 98% | 61% |
| GPU time per frame | 6.19 ms | 6.60 ms |
| Render-thread time in window | 8.99 s | 23.62 s |

The separate 1× fight run stopped after 5.8 seconds and is labeled partial in the data. At 5× the GPU had less work available per second even though it took slightly longer per frame. The render thread could no longer deliver work quickly enough. Treating the cache hit rate as a success metric would have selected the slower design.

> **A better cache experiment**  
> Measure merged draw count, submission time and GPU idle time together. Preserve the ordering and grouping contracts before comparing the cost of reusing geometry.

Records  ·  [A20](#ref-A20) · [A24](#ref-A24)

<a id="p92"></a>

### The freeze was a choice of ingredients

*Print page 092*

**The latest experiment was N. The release driver selected I’s source, DL3’s bridge and matched-source overrides, and L’s memory policy. A version label by itself does not recover that recipe.**

![The C19B ancestry. J and K changed the program. M and N changed compiler-visible store policy. The selected path is highlighted.](figures/freeze.svg)

*The C19B ancestry. J and K changed the program. M and N changed compiler-visible store policy. The selected path is highlighted.*

The release script checked that the generated tree existed, that the Direct GX overlay targeted the correct compile root, and that the DL3 native header was mapped. The compile root depended on the unity directory and CPU header identity. A source override could redirect one matched file while leaving the parent source intact.

#### What to freeze before profiling

Record the source ranges, replacement choices, eligibility tables, runtime header, host-facing hooks, graphics descriptor and compiler flags. Keep the input recording set and a way to run it. The compiler must see the same program structure when it consumes a profile as when it generated the counters.

The release driver left the live configuration alone during construction. An instrumented binary and its final replacement have separate identities. Chapter 14 follows the point at which training became a build input.

Records  ·  [A12](#ref-A12) · [A20](#ref-A20) · [A22](#ref-A22)

## 14. Teaching the compiler real play

<a id="p93"></a>

### Freeze behavior before collecting heat

*Print page 093*

**Profile-guided optimization, or PGO, uses evidence about which paths a program executes. It is most useful when the program under measurement is the program you intend to ship.**

C19B selected Clang 20, LLD 20, `-O2`, position-independent code and the x86-64-v3 instruction set. The compile flags disabled implicit floating-point contraction, fast math and strict alias assumptions. ThinLTO gave the linker a summary view across the separate units.

![The upper row produces execution counts. The lower row uses those counts in a new build, then collects an independent profile for layout.](figures/train.svg)

*The upper row produces execution counts. The lower row uses those counts in a new build, then collects an independent profile for layout.*

Source paths matter because they can participate in the identity of static functions. A changed branch graph can also change the control-flow hash used to associate a function with its profile. A successful compile can coexist with stale or unused information.

For a meaningful plain comparison, build both alternatives without profile use. For a release comparison, give each alternative a fresh profile collected from the same routes. Using one well-trained parent against an untrained child answers a different question.

Records  ·  [A12](#ref-A12) · [A20](#ref-A20) · [A22](#ref-A22) · [L1](#ref-L1) · [L2](#ref-L2)

<a id="p94"></a>

### A playlist with a job for each route

*Print page 094*

**A long recording of one calm scene can teach the compiler that the combat code belongs far away. The moment the player enters a fight, that mistaken lesson becomes expensive.**

The historical C19B recipe records 14 gameplay recordings plus three scripted runs for 17 compiler profiles. The scripted jobs used an Arrival state, a heavier effects route and a boot sequence. The release driver turned off the extra all-effects training pass. The scripted heavy fight stayed in the ordinary set.

| Input | Work it makes visible |
| --- | --- |
| Boot | Initialization, menus, loading and first-use paths |
| Arrival | Steady traversal and repeated geometry |
| Heavy script | Particles, debris, draw submission and allocation |
| Recorded play | Timing and input paths that a stationary loop misses |

The scripts allowed 60 seconds for Arrival, 60 for the heavy script and 150 for boot. Keep a result for each route. A watchdog firing during a replay can produce samples from a stuck program. Discard them and record the reason.

#### Why the file list became explicit

After a storage move, a glob once found only one of ten owner recordings. The later script reads a manifest, rejects missing paths, and checks whether a recording was closed. The BOLT log explicitly skips recording 13 because it was never closed. The compiler and binary profiles have different input counts.

Records  ·  [A15](#ref-A15) · [A22](#ref-A22) · [A23](#ref-A23) · [A24](#ref-A24)

<a id="p95"></a>

### What a compiler profile contains

*Print page 095*

**The instrumented module changes execution cost. Its purpose is to collect counts on the chosen route. Measure speed on the rebuilt module.**

**Field lab · instrument, merge and rebuild**

```sh
"$cc" -O2 bridge.c -o plain
check plain
"$cc" -O2 -fprofile-generate -Wl,--emit-relocs bridge.c -o train
LLVM_PROFILE_FILE="$work/counts-%m.profraw" ./train >train.ok
cmp plain.ok train.ok
"$prof" merge counts-*.profraw -o trained.profdata
"$prof" show trained.profdata
"$cc" -O2 -fprofile-use=trained.profdata -Wl,--emit-relocs \
    bridge.c -o profiled
check profiled
```

The driver sets `LLVM_PROFILE_FILE` so multiple runs can contribute raw data. The merge produces a compiler-readable profile. Inspect it before applying it. A collection directory can exist and contain no execution counts because the process never reached a clean exit.

A profile from a different build can also exist and be wrong for this link. Keep the input hashes, the compiler invocation, the exact executable used in training and the profile digest. Check mismatch diagnostics at the next compilation.

#### Inspect a real retained profile

The archived C17 IR profile reports 30,324 functions and 5,742,719 blocks under `llvm-profdata-20 show`. The number of profiled compiler functions includes work beyond the original guest entry list. Helpers, generated variants and compiler decisions affect that count.

> **Three checks**  
> Confirm that files exist, that counters are nonzero, and that expected hot functions received useful samples. Each catches a different failure.

Records  ·  [A22](#ref-A22) · [L1](#ref-L1) · [L3](#ref-L3)

<a id="p96"></a>

### What changed between C15B and C19B

*Print page 096*

**A context-sensitive profile can give two inlined copies of the same helper different weights. Collecting it costs another instrumented build and another training pass.**

An ordinary IR profile records execution information for compiler decisions. To add context-sensitive PGO, the driver consumes the initial profile and generates a second set of counters after inlining. It merges both sets before the final profile-use build.

| Core | Compiler recipe | BOLT profiles |
| --- | --- | --- |
| C15B | O3, IR plus context-sensitive PGO | Earlier release |
| C16 | O2, IR plus context-sensitive PGO | 20 |
| C17 | O2, IR PGO, machine function splitting | 18 |
| C18B | O2, IR plus context-sensitive PGO | 29 |
| C19B | O2, IR PGO, machine function splitting | 15 |

The C19B driver explicitly turned the second compiler round off. Its note cites a C16 comparison where IR alone beat the combined recipe before BOLT. The C18B release had included the additional step. The engineering history is a sequence of tested configurations, with no requirement to keep every available optimization.

A profile count measures how many inputs the driver merged. It says little about whether a particular fight, camera effect or audio path was represented. Ask what each file contains.

Records  ·  [A15](#ref-A15) · [A22](#ref-A22) · [A23](#ref-A23) · [L1](#ref-L1)

<a id="p97"></a>

### Relink the whole program

*Print page 097*

**Compiling one enormous source file could expose a great deal of information at once. It would also make a small change costly to rebuild. The Sagas build used batches and an optimized link.**

The generated function files are grouped into compilation units. The native side supplies adaptations, hand-tuned work, the call bridge, runtime and support. With ThinLTO, modules retain summaries. A combined index guides cross-module decisions, and individual back ends can import selected work.

![The recorded C19B link input list. Every generated guest address still has coverage even though the build consumes far fewer object files than functions.](figures/link.svg)

*The recorded C19B link input list. Every generated guest address still has coverage even though the build consumes far fewer object files than functions.*

One failure mode involved virtual file-system overlays. A command line could spell the same overlay path before and after a replacement changed. A cache key based only on the command and primary source would then reuse an object compiled against the previous replacement.

The builder added the mapping and the files it selected to the digest. The release manifest records an identity for each input object. All 160 retained native-side inputs in the inspected C19B folder matched their recorded hashes. The 307 generated object entries remain in the manifest.

_Compilation used the same source tree and headers for generate and use. Instrumentation, profile-use flags and source-level architecture are separate parts of a build identity._

Records  ·  [A09](#ref-A09) · [A12](#ref-A12) · [A22](#ref-A22) · [L2](#ref-L2)

<a id="p98"></a>

### Sample the linked program

*Print page 098*

**PGO tells a compiler which source and IR paths were frequent. The next profile observes actual machine instructions in the linked file, after inlining, instruction selection, register allocation and section placement.**

The Linux workflow retained relocations at link time. The team ran the pre-BOLT core on real recordings and sampled user-space cycles with recent branch histories. Each branch history describes transfers near a sample. The conversion step associates observations with the exact binary being optimized.

| Layout input | Profiles | Samples | Branch entries |
| --- | --- | --- | --- |
| C16 | 20 | 4,863,510 | 155,597,422 |
| C17 | 18 | 2,621,860 | 83,861,325 |
| C18B | 29 | 6,008,447 | 192,087,229 |
| C19B | 15 | 945,916 | 30,264,789 |

These totals come from the converter logs. Branch entries can overlap. They are sampled observations and cannot be read as the program’s total number of executed branches.

Use `perf2bolt` with the exact file whose addresses produced the samples. Combine the converted inputs with `merge-fdata` and retain the resulting profile with its input digest. Swapping in a file from another link can move addresses even when the source looks identical.

> **A second way to learn**  
> The field lab uses BOLT instrumentation so it works without access to privileged hardware performance counters. The historical counts above come from hardware sampling.

Records  ·  [A22](#ref-A22) · [A23](#ref-A23) · [L4](#ref-L4)

## 15. After the linker

<a id="p99"></a>

### The second layout of the program

*Print page 099*

**Each jump has a physical destination in the finished binary. Laying out the program a second time can put common destinations near each other, keep cold paths out of line and improve use of the instruction cache.**

C19B used ExtTSP for block ordering and CDSort for function ordering, with splitting and identical-code folding. Inside a function, heavily traveled edges can guide which block falls through into the next. Across functions, call traffic guides which bodies are placed nearby.

![A schematic change of address. Solid edges carry frequent transfers. A rarely taken block is moved into a cold section. All address-bearing references still have to work.](figures/layout.svg)

*A schematic change of address. Solid edges carry frequent transfers. A rarely taken block is moved into a cold section. All address-bearing references still have to work.*

The log reports 5,210 of 44,033 binary functions with nonempty profiles. Block reordering changed the layout of 2,539 functions. Splitting separated 7,192,805 hot bytes and 16,891,189 cold bytes in the reported set. Seventy-six functions were skipped because of cold fragments.

Different optimization passes report their own working sets. Counts of functions in the binary can include helpers, wrappers and compiler-generated fragments. A count of 5,210 profiled functions cannot be divided by 9,969 to obtain guest-code coverage.

Records  ·  [A22](#ref-A22) · [A23](#ref-A23) · [L4](#ref-L4)

<a id="p100"></a>

### The switch that landed in padding

*Print page 100*

**A longer fight exposed a crash in the frozen C17 binary. The affected routine was a matched function at guest address `0x80095318`. A table with eighteen destinations sent case six to the first byte beyond the function.**

The linker can place a cold fragment immediately after its hot parent. That address has two possible descriptions. It is both the end of the hot interval and the start of the cold one. An optimizer that moves the cold fragment must preserve the second meaning for a jump that enters it.

![The frozen C17 binary. The hot symbol begins at 0x0C6EA740 and spans 0xBB bytes. Entry six lands at 0x0C6EA7FB. The cold symbol begins elsewhere.](figures/jump.svg)

*The frozen C17 binary. The hot symbol begins at 0x0C6EA740 and spans 0xBB bytes. Entry six lands at 0x0C6EA7FB. The cold symbol begins elsewhere.*

The table uses signed displacements relative to its base. Reading zero-based entry six in the retained image gives the end of the hot function, exactly. That byte is padding. The actual cold fragment begins at `0x0E06F354`. The disassembly and the table explain the failure more precisely than a generic “BOLT crash” label.

The earlier freeze record includes successful replay evidence. A route that never selects the affected entry cannot reveal the defect. Preserve both records. The outcome changed because the later exercise reached a different path.

Records  ·  [A15](#ref-A15) · [A23](#ref-A23) · [D1](#ref-D1)

<a id="p101"></a>

### Make the failure a release check

*Print page 101*

**The repair needed two checks. Before layout, identify ambiguous targets. After layout, determine whether the relocated program still points to a real fragment.**

The project checker reads symbol ranges and loadable segments. It identifies relevant table-dispatch patterns and reconstructs destinations from signed words. An entry at the hot end that is also the start of its own cold fragment is at risk before layout. An end target with no matching fragment start lands in padding.

| Retained output | Tables inspected | At risk | Broken |
| --- | --- | --- | --- |
| Frozen C17 | 150 | 1 | 1 |
| C18B release | 331 | 4 | 0 |
| C19B release | 119 | 0 | 0 |

These figures were reproduced during preparation of this volume with the project’s full split-function scan. An incomplete or unknown dispatch pattern may fall outside its scope. A clean scan complements replay testing.

The C18 release input identified the same matched routine as at risk. The driver could skip the affected function when applying BOLT. It then rescanned the output. The C19B input’s narrower adjacency scan checked ten tables. The full output scan examined 119.

> **Check both sides**  
> An adjacent fragment start is still a valid destination. The broken condition is a target left at the end after the fragment has moved. Treating every adjacency as corruption would reject valid inputs and obscure the real failure.

Records  ·  [A23](#ref-A23) · [L4](#ref-L4)

<a id="p102"></a>

### The library that went into the installer

*Print page 102*

**Three files can represent three stages of one release. Their byte counts and whole-file digests should change for specific, explainable reasons.**

| Stage | File bytes | SHA-256 prefix |
| --- | --- | --- |
| C19B after profile-use link | 168,726,640 | 0b088df6cf75 |
| C19B after BOLT | 155,169,376 | 608f3c7621a3 |
| Alpha 1.0 hardened Linux payload | 143,705,096 | 25c1395e8d75 |

The packaging script stripped symbols and cleaned local path strings before compression. The compressed payload inside the installer has yet another digest. To compare the code that ran, inspect the package index, verify the stored bytes, decompress the component and examine the executable sections.

The two retained Linux installer variants each contain 27 payloads. The Sagas v3 payload in each has the same six executable-section names, virtual addresses, sizes and content hashes as the corresponding BOLT core. The v2 pair also agrees with its own original. A whole-file equality test would have missed both relationships.

#### A useful identity chain

Preserve separate hashes for the compiler output, post-link file, staged file and stored component. A symbolized research file is valuable after a crash. Keep enough information to show exactly which executable sections it shares with the distributed program.

Records  ·  [A12](#ref-A12) · [A23](#ref-A23) · [A25](#ref-A25)

<a id="p103"></a>

### Exactness has several coordinates

*Print page 103*

**The October 31 verification record compares the high-feature and base cores against stored RAM results. Each row belongs to a specified route. A RAM match answers one question.**

| Recording | Reference RAM digest | C19B v3 |
| --- | --- | --- |
| Gate | 5b772406f43b022b | Equal |
| Training route 2 | 732e5ca3f4d7f090 | Equal |
| Heavy fight | 6682bfe9a1479e08 | Equal |
| Flow test | 963f83f0bde62669 | Equal |

The heavy fight illustrates the limit. The comparison with the plain base core on the laptop reported different frame digests despite equal RAM. Repeated v3 runs also produced changing frame results. A separate quiet-machine comparison recorded equal frames. Preserve the platform and configuration with each observation.

The x86-64-v2 BOLT file has another issue. A feature scanner reported a possible AVX and FMA path. A stricter test for AVX2, BMI2 and MOVBE found none. Those tests look for different instruction families. The earlier finding remained unresolved in the recorded check, and the complete v2 BOLT replay matrix was unfinished.

_The surviving evidence supports a v3 RAM comparison on four routes. It does not establish every pixel of every playthrough or certify the base build for every processor._

Records  ·  [A19](#ref-A19) · [A23](#ref-A23) · [A25](#ref-A25)

<a id="p104"></a>

### When a test passed the wrong host

*Print page 104*

**The team had a passing replay test and a host that broke single-player playback with networking disabled. Both observations were reproducible. The test had launched a different executable.**

The replay script read the environment, then sourced a game configuration that overwrote the candidate host path. The previous live binary ran the check. With the intended replacement, Sagas stopped after 870 of the expected 6,912 frames in the flow test.

The underlying bug was a state-layout change. A tentative static definition in network code shifted the serialized section. Loading an earlier save put disc, expansion and audio-stream state into the wrong locations. The guest eventually reported a disc error.

![A file path requested by a test harness can be overridden later. Capture the identity of the binary that actually starts before interpreting its results.](figures/host.svg)

*A file path requested by a test harness can be overridden later. Capture the identity of the binary that actually starts before interpreting its results.*

The repair restored the state layout, added an explicit host override and checked all three GameCube titles. Sagas reached 6,912 frames with RAM digest `963f83f0bde62669` and frame digest `3410d5b05c6a2912`.

> **A release test to keep**  
> Log the resolved host, core, renderer and profile identities after configuration loading. Change one of them deliberately in a test fixture. A comparison that still reports the previous identity has detected a harness error.

Records  ·  [A21](#ref-A21) · [A25](#ref-A25)

## 16. Reading the finish line

<a id="p105"></a>

### From 57 FPS to the final core

*Print page 105*

**The October 20 hardware baseline averaged 57.04 uncapped frames per second at 1×. The two October 29 marked C19B Arrival windows reported 300.6 and 317.1 FPS. What changed across those nine days?**

![Selected Arrival measurements on the laptop. The 1× and 5× bars show observed game rates. Each row belongs to its dated stack.](figures/history.svg)

*Selected Arrival measurements on the laptop. The 1× and 5× bars show observed game rates. Each row belongs to its dated stack.*

The route acquired faster generated calls, a cheaper bridge, better floating-point and memory paths, carefully placed native work, a typed graphics producer and a trained release layout. The host and renderer evolved with the core. The October 20 baseline and October 29 results span that whole change.

The ratio between the final 1× windows and the early mean is about 5.27 to 5.56. It is a historical scale comparison across configurations. Isolating a single contribution requires a paired experiment with that one change.

_At the original game rate, the early build could already hold about 29.97 FPS in the stationary scene. The uncapped result measures headroom and also advances the simulation faster._

Records  ·  [A05](#ref-A05) · [A15](#ref-A15) · [A17](#ref-A17) · [A24](#ref-A24) · [V1](#ref-V1)

<a id="p106"></a>

### Same day, same host, mixed outcome

*Print page 106*

**The most revealing late comparison is the one C19B did not win outright. Both cores ran with host N6 and the same renderer. The first result is preserved in the architecture table.**

| Metric at 1× | Arrival C18B | C19B | Fight C18B | C19B |
| --- | --- | --- | --- | --- |
| Main instructions · M/frame | 32.38 | 29.36 | 32.49 | 29.66 |
| Main cycles · M/frame | 10.93 | 10.66 | 11.38 | 10.75 |
| All-thread CPU · ms/frame | 10.10 | 10.80 | 10.76 | 10.72 |
| GPU · ms/frame | 1.23 | 1.32 | 1.34 | 1.31 |
| Mean FPS | 326.2 | 300.6 | 302.7 | 304.1 |
| 95th percentile FPS | 348.0 | 358.9 | 353.8 | 375.9 |
| Peak FPS | 350.5 | 380.7 | 360.6 | 393.7 |

The CPU thread retired 9.3% fewer instructions per Arrival frame and 8.7% fewer in the fight. The first Arrival mean still fell about 7.8%. The fight mean changed by less than half of one percent. Other threads, clock changes and GPU work all participate in frame delivery.

The second C19B run measured 317.1 FPS for Arrival and 294.5 for the fight. The laptop’s recorded temperatures reached 88–97 °C during the comparisons. That is a reason to be cautious about frequency. It does not establish the exact cause of each difference.

> **Mean or peak?**  
> A 393.7 FPS peak is one observation within the fight run. Keep it beside the mean. A high 95th percentile of throughput describes fast windows. Inspect high frame-time percentiles to study slow frames.

Records  ·  [A20](#ref-A20) · [A24](#ref-A24)

<a id="p107"></a>

### Recover the number from the log

*Print page 107*

**The log analysis changed as the renderer matured. Before comparing two numbers, find out what the measurement tool counted as a game frame.**

The early comparison stored intervals between actual frames. For each trial, divide the number of intervals by their summed time in seconds. Average the trial rates. In the first hardware test the two uncapped 1× rates were 59.2181 and 54.8695 FPS, giving 57.0438.

The later window script splits on a named marker and reads renderer timing groups. Each group reports game frames separately from present-only work. It keeps groups until their durations reach the requested window, then divides total game frames by total elapsed group time.

**Worked reduction · durations in seconds**

```python
def window(groups, seconds=30):
    count = 0
    elapsed = 0.0
    for frames, span in groups:
        if elapsed >= seconds:
            break
        count += frames
        elapsed += span
    if elapsed < seconds:
        raise ValueError("short measurement window")
    return count / elapsed
```

The surviving second C19B log contributes 9,600 Arrival frames and 8,850 fight frames. The script reproduced 317.1 and 294.5 FPS using full group precision. Its printed durations, 30.3 and 30.1 seconds, are rounded. Dividing by those rounded values changes the last digits.

_The example above rejects a short interval explicitly. The project script also has a host-token fallback when renderer groups are insufficient. Record which path produced the number._

Records  ·  [A05](#ref-A05) · [A17](#ref-A17) · [A24](#ref-A24)

<a id="p108"></a>

### Four windows and a clock

*Print page 108*

**The later benchmark launched one process per candidate. It changed resolution and loaded a fight state inside the running process. The scene change and the clock both needed to be visible in the log.**

![The standard four-window procedure. Some later comparison runs deliberately measured only the two 1× windows.](figures/windows.svg)

*The standard four-window procedure. Some later comparison runs deliberately measured only the two 1× windows.*

Across one L experiment, the first Arrival arm ran near 3.28 GHz and the second near 3.97 GHz. The measured CPU cycles per frame were 13.58 and 13.66 million. The second process could deliver more frames per second even though its CPU thread used slightly more cycles per frame.

The simple estimate `clock / cycles per frame` gives about 242 and 291 FPS. The observed rates were 238.7 and 289.7. A CPU-limited model explains why the gain is about the same size as the frequency change. It ceases to predict the result when a different part of the system becomes limiting.

At 5× the C19B observation recorded 172 FPS with the GPU about 98% busy. That figure comes from one round. The record does not contain a paired C18B versus C19B 5× result or a successful mini matrix for the final C19B comparison.

Records  ·  [A20](#ref-A20) · [A24](#ref-A24)

<a id="p109"></a>

### What the reference races establish

*Print page 109*

**A reference is valuable when the reader can reconstruct the test. Which backend, which scene, which rate limit and which program versions were involved?**

| Date | Configuration | Nimbus 1× / 5× | Reference 1× / 5× |
| --- | --- | --- | --- |
| Oct 20 | Static C · OpenGL | 57.0 / 57.1 | 266.8 / 106.2 |
| Oct 24 | C16 release race | 292.7 / 174.3 | 293.1 / 91.1 |
| Oct 24 | C17 release race | 297.0 / 165.7 | 263.8 / 86.8 |
| Oct 27 | C18B release stack | 346 / 185 | 305 / 135 |

The first comparison used the stock 2609a reference and OpenGL. The later reference columns use 2512 Vulkan. The separate C17 race also recorded 262.9 and 86.5 FPS with OpenGL. In the C16 race, C16 nearly tied the Vulkan reference at 1×. The C17 comparison beat its reference by about 12.6% at 1× and 90.9% at 5×.

The C19B diagram carries the October 27 reference rates forward as context. The 301–317 and 172 FPS summary for C19B belongs to the later configuration. The source for the 5× rate is an uncapped game-counter observation. The 1× pair uses marked renderer windows. Do not turn those into a new same-day reference race.

#### Why keep all the rows?

The improvements in receiver-side graphics work show up especially clearly as internal resolution increases. Changing graphics APIs, packet batching, thermal conditions or the method used to count frames can also move those numbers. The individual rows let readers see which comparisons are fair.

Records  ·  [A05](#ref-A05) · [A15](#ref-A15) · [A17](#ref-A17) · [A24](#ref-A24)

<a id="p110"></a>

### What was actually frozen

*Print page 110*

**The final architecture can be stated precisely. Every one of the 9,969 covered ranges has generated code. The library also carries 5,935 replacement targets and native regions within selected generated functions.**

The game CPU runs as compiled host code behind a shared state interface. Generated and adapted callers can enter each other. The bridge retains continuation and scheduling behavior where a direct call cannot finish. Known graphics writers produce typed records. The host and renderer can change around the core.

| Identity | What it identifies |
| --- | --- |
| 0b088df6cf75 | Optimized module before binary layout |
| 608f3c7621a3 | C19B v3 after BOLT |
| 25c1395e8d75 | Stripped and path-cleaned Linux payload |
| 019ede561fa8 | Separate v2 BOLT fallback |

A single release label cannot tell you whether your binary contains the expected instruction selection, replacement table, rendering hooks and memory policy. Those are things you can inspect. A recorded replay tells you whether they cooperate on a particular route.

The bench supports 204 named attempts in the two main workspaces and 103 distinct linked identities in the separate digest register. The archive also contains earlier experiments, multiple uses of a build name, and work whose final executable is missing. No known counter records every compiler invocation from the entire project.

> **The useful definition of finished**  
> Freeze a source recipe, the binaries it produced and a procedure for revisiting the decision. The next port inherits the ability to check the result as well as the code.

Records  ·  [A12](#ref-A12) · [A22](#ref-A22) · [A24](#ref-A24) · [A25](#ref-A25) · [A26](#ref-A26)

## 17. Take the method to a new port

<a id="p111"></a>

### Start with the smallest honest boundary

*Print page 111*

**A new port needs an executable route and a checkable result before it needs a library of hand-written replacements. Start with the address where the generated program first needs the host.**

In the saved Sagas entry probe, execution started at `0x80003100`. It reached `0x8016B104` and a special-purpose register read after twelve dispatches. The repeated probe produced state digest `a036a5fbf2ab8558`. It identifies a useful integration checkpoint.

| Checkpoint | Evidence to retain |
| --- | --- |
| Input | Revision, executable digest, section and range map |
| Emission | Entry, function count, options, diagnostics and source inventory |
| Object | Compiler, flags, defined exports and unresolved host services |
| First service | PC, arguments, state digest and missing behavior |
| First picture | Command trace, draw counts, a visible reference and controls |
| First interaction | Input route, result, timing and a replayable start state |

Find the source of the requested service in your platform model. A fabricated zero can move execution beyond the first boundary and corrupt the next observation. A precise stop is often a faster path to a reliable port.

The public PSP handbook follows five projects through a similar sequence. The processor, graphics interface and host services differ. The discipline of recording the first useful observable result transfers directly.

Records  ·  [A27](#ref-A27) · [N1](#ref-N1) · [N2](#ref-N2) · [N16](#ref-N16) · [V2](#ref-V2)

<a id="p112"></a>

### Three GameCube games, three profiles

*Print page 112*

**The next two ports reused the chain without importing Sagas’s table of matched C. Their generated paths and platform hooks had to stand on their own.**

| Linux v3 release | Guest entries | Core bytes, approx. | Hash prefix |
| --- | --- | --- | --- |
| Sagas · C19B | 9,969 | 155.2 MB | 608f3c76 |
| Budokai 2 · C19R2 | 6,821 | 86.2 MB | 8108f00b |
| Budokai 1 · C19R2 | 5,207 | 79.3 MB | af5e334f |

The same broad release recipe could produce all three. Per-game knowledge still included the guest range map, OS yield points, graphics routine layout, special device access patterns and recorded test routes. The matrix helpers could be reused only after verifying the relevant instruction sequences.

#### An interrupt between observations

The Budokai 1 investigation exposed a loop that enabled interrupts and disabled them again before a normal slice boundary. The host’s external interrupt could wait forever if it inspected only the disabled state. The interrupt-enable step made the transition observable when a pending request needed attention.

The Budokai experiments also profiled device accesses and routed identified hot hardware paths directly. One early boot produced over 21 million faults in the hardware region. The later release records report zero fast-memory faults on their recorded routes.

_These are per-title observations. Zero faults on those routes supplies no blanket permission to bypass memory checks in another game._

Records  ·  [A24](#ref-A24) · [A29](#ref-A29) · [N14](#ref-N14)

<a id="p113"></a>

### Decide what belongs in the game profile

*Print page 113*

**A reusable engine can contain a mechanism for finding an idle loop. The exact instruction at which one game waits belongs to the game profile.**

Sagas pins the idle instruction at `0x8016F394` and identifies the run-queue word relative to register 13. The host can recognize an empty queue and advance time. Another executable may use a different OS revision, layout or condition. Validate the loop’s behavior before enabling the shortcut.

![Transfer the mechanism and its checks. Re-derive per-game addresses, service bindings and input routes.](figures/separation.svg)

*Transfer the mechanism and its checks. Re-derive per-game addresses, service bindings and input routes.*

| Layer | Reusable part | Program-specific evidence |
| --- | --- | --- |
| Lifter | Address discovery and lowering | Sections, ranges and explicit overrides |
| Optimizer | Dataflow and materialization | Yield set and hardware access profile |
| Graphics | Record and payload interface | GX library layout and writer sites |
| Host | Scheduling and device services | Idle loop, callbacks, input and save map |
| Release | Training and replay machinery | Scenes, expected digests and identity |

A useful review question for every literal address is how the next port would derive it. If the answer depends on the original title, put the value next to that title’s verification record.

Records  ·  [A21](#ref-A21) · [A27](#ref-A27) · [A29](#ref-A29) · [N1](#ref-N1) · [N2](#ref-N2)

<a id="p114"></a>

### Override one routine without losing callers

*Print page 114*

**A host can intercept one guest function at dispatch. A direct call may never visit that dispatch point. Both paths must agree on the installation of a replacement.**

The public kit describes `NimbusCPU.host_call` and the `sagas_dispatch_no_direct` registration for an overridden address. Register the target before running the module. If a host cannot enumerate all affected destinations, the documented broader option disables direct calls while integrating.

| Test | What to observe |
| --- | --- |
| Enter the exact address | The handler runs once and returns to the expected PC. |
| Call from a compiled direct site | The same handler remains visible. |
| Call through a pointer | The right verdict survives two alternating targets. |
| Change the policy | A previous cached choice cannot select a disabled body. |
| Stop in a child | The caller preserves the guest’s new state and resumes once. |

Give the handler an observable, reversible side effect in a test build. Count how often it is reached from each route. Compare with a run that forces all calls through the dispatcher. A test performed only by entering the function from the host can never expose a bypass in another generated caller.

> **Before enabling a shortcut**  
> Check the version mechanism in the runtime you actually linked. The historical DL3 bridge and a host built with the public kit have different integration surfaces.

Records  ·  [N1](#ref-N1) · [N12](#ref-N12) · [N13](#ref-N13) · [N15](#ref-N15) · [A13](#ref-A13)

<a id="p115"></a>

### A real producer without a game

*Print page 115*

**The Eye of Providence examples give a reader a small place to check the CPU-to-renderer boundary. No game asset is necessary to send a typed frame.**

The typed example supplies RAM, configures GX state, draws a field, a bar and a moving square, performs the display copy, then publishes and presents. The display address comes from that same copy. Read the four consecutive operations in the source.

[Eye of Providence · end of one example frame](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/examples/gx_session_host.c#L127-L131)

```c
    const float x = 80.f + (float)((f % 100) * 4);
    quad(s, x, 120, x + 80, 200, 0xf1c40fffu);                            // the gold square
    copy_to_xfb(s);
    api->publish(s);
    sagas_gx_stream_present(gx, kXfb);
```

The raw FIFO example handles a different input. It loads a packet, finds the physical display address and submits the original FIFO bytes. Compare the examples to identify where the host understands a command and where it supplies a sequence of bytes for decoding.

#### A test in two parts

First run the field lab’s GX producer check. Confirm the physical record count and logical byte positions by examining memory before publication. Then build the SDK window client and confirm that the bar stays fixed while the square moves. Each test catches a different class of failure.

Do not infer a picture from a successful submit count. A bad framebuffer address can send every command correctly and still display the wrong memory. Compare the visible result or use the documented capture path for the specific API under test.

Records  ·  [G1](#ref-G1) · [G2](#ref-G2) · [G3](#ref-G3) · [G4](#ref-G4)

<a id="p116"></a>

### Carry the idea across instruction sets

*Print page 116*

**The transferable idea is an agreement about observable state. Its exact contents depend on the architecture and the services the game actually uses.**

A handheld port may spend most of a frame waiting for its graphics processor. A different port can spend that time in a CPU-side display list interpreter, a software compositor or a game-specific decompressor. Keep the same measurement method while changing the hypothesis.

| Target | What the next engineer must identify |
| --- | --- |
| GameCube | Link-register returns, paired singles, OS switches and GX writes |
| Game Boy Advance | ARM and Thumb boundaries, interrupts, DMA and scanline-visible changes |
| PSP | Allegrex calls, service imports, GE lists and their changing memory |
| PlayStation 2 | EE and IOP responsibilities, vector work, transfers and GS state |

The Sagas recipe earned its keep because it exposed where performance came from. Reusing it means retaining a reference path, making the edges inspectable and paying for a specialization only after a profile identifies the work.

The final question to ask is concrete. If the optimization refuses an input that has never appeared in testing, which compiled path takes over, what state will it see, and how will the next engineer know the decision was correct?

_The lab starts with that question. It deliberately exercises both successful substitutions and refusals, then repeats the experiment on a profile-guided, post-link binary._

Records  ·  [N1](#ref-N1) · [V1](#ref-V1) · [V2](#ref-V2) · [A29](#ref-A29)

## 18. The field lab

<a id="p117"></a>

### Run the checks before changing anything

*Print page 117*

**This lab contains the complete source for the four exercises in this chapter. It uses the book’s data and original test programs. No game image, capture, proprietary compiler or player save is included.**

From the `field-lab` directory, use a C11 compiler, Python 3.10 or newer and an ordinary Linux shell. The layout exercise additionally needs Clang and LLVM profile tools, plus BOLT and its instrumentation runtime. The GX exercise needs the public EOP include directory.

**First checks · run from field-lab**

```sh
python3 audit.py
cc -std=c11 -O2 -Wall -Wextra bridge.c -o bridge
./bridge
./bridge --bug
```

The last invocation intentionally reports a mismatch and returns status 1. A normal run reports 7,056 cases, 4,896 fast hits, 2,160 refusals and 5,733 modeled yields.

There are 21 aligned starting positions in the 96-byte memory for each sixteen-byte source and destination and sixteen initial budget values. That gives 21 × 21 × 16 = 7,056 cases. Inspect the first refusal and the first hit before changing the program.

> **Scope of the exercise**  
> The compact state machine models a nested call and its resumption explicitly. The production bridge uses fibers, tables and an event service. The exercise makes a few of those obligations easy to break on purpose.

Records  ·  [G1](#ref-G1) · [L1](#ref-L1) · [L4](#ref-L4)

<a id="p118"></a>

### Bridge 1 · the observable state

*Print page 118*

**bridge.c · state and stores**

```c
/* Independent teaching program. All addresses index this little memory.
 * Compare a resumable reference path with an optional block replacement.
 * ./bridge --bug deliberately omits a cycle charge.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { START=0x100, COPY=0x200, ADD=0x300, RESUME=0x208,
       BACK=0x104, STOP=0x40, LIMIT=96 };
typedef struct {
    uint8_t mem[LIMIT];
    uint32_t r3, r4, pc, lr, saved_lr, writes;
    int64_t budget;
    bool reserved;
} State;
typedef struct { unsigned hits, refused, yields; } Stats;
static bool bug;

static void store_word(State *c, unsigned dst, const uint8_t word[4]) {
    memcpy(c->mem+dst, word, 4);
    c->writes++;
    if (dst/32 == 1) c->reserved = false;
}
```

The reference reserves the middle 32-byte block at startup. Word stores in that block clear the reservation. All test addresses are aligned and lie within the fixture. The store function counts logical word writes so the comparison can detect a bulk copy that forgot its accounting.

The addresses in the enum are instruction labels, independent of the data array. The test uses small numbers to make the control path easy to follow in a debugger.

Records  ·  [A13](#ref-A13)

<a id="p119"></a>

### Bridge 2 · precisely one fast case

*Print page 119*

**bridge.c · reference and candidate**

```c
static void reference(State *c) {
    /* Ordered loads matter when the destination overlaps the source. */
    for (unsigned i=0; i<4; i++) {
        uint8_t v[4];
        memcpy(v,c->mem+c->r3+4*i,4);
        store_word(c,c->r4+4*i,v);
    }
    c->budget -= 8;
}
static bool native_block(State *c) {
    uint32_t s=c->r3, d=c->r4;
    if (s>LIMIT-16 || d>LIMIT-16 || (s|d)%4) return false;
    if (s<d+16 && d<s+16) return false;
    memcpy(c->mem+d,c->mem+s,16);
    c->writes += 4;
    if (d<64 && d+16>32) c->reserved=false;
    if (!bug) c->budget -= 8;
    return true;
}
```

The reference reads and writes in program order. The candidate accepts only complete, aligned, disjoint spans. The disjointness test rejects even an equal source and destination. The reference still performs the guest writes in that case.

Each path counts four writes. The candidate’s overlap check against the reserved block is a range intersection. Set the destination to 20 and the sixteen-byte interval touches that block even though its first byte lies outside it.

> **Predict a failure**  
> Removing the reservation update should create a mismatch for a destination that intersects bytes 32 through 63. A memory-only check would miss it.

Records  ·  [A07](#ref-A07)

<a id="p120"></a>

### Bridge 3 · following the next PC

*Print page 120*

**bridge.c · three entries and two returns**

```c
/* A dispatcher, a caller and a nested callee. The reference and native
 * paths meet before the same call. The guest can stop between blocks. */
static void step(State *c, bool fast, Stats *stats) {
    switch (c->pc) {
    case START:
        c->lr=BACK; c->pc=COPY; c->budget-=1; return;
    case COPY:
        if (fast && native_block(c)) stats->hits++;
        else {
            if (fast) stats->refused++;
            reference(c);
        }
        c->saved_lr=c->lr; c->lr=RESUME;
        c->pc=ADD; return;
    case ADD: {
        const uint8_t *v=c->mem+c->r4;
        c->r3=((uint32_t)v[0]<<24) | ((uint32_t)v[1]<<16)
            | ((uint32_t)v[2]<<8) | (uint32_t)v[3];
        c->r3+=1; c->budget-=3; c->pc=c->lr; return;
    }
    case RESUME:
        c->lr=c->saved_lr; c->pc=c->lr; c->budget--; return;
    case BACK:
        c->pc=STOP; c->budget--; return;
    }
}
```

The first call sets LR to BACK. The child call inside COPY saves that address before installing RESUME. ADD reconstructs the first word in big-endian order, then returns to the inner continuation. RESUME restores the outer return.

The example deliberately allows execution to stop between these blocks. A single host call that returned the right arithmetic answer but skipped the intermediate PC would fail the comparison at that boundary.

Records  ·  [A13](#ref-A13)

<a id="p121"></a>

### Bridge 4 · compare at every boundary

*Print page 121*

**bridge.c · state checks and test sweep**

```c
static const char *diff(const State *a, const State *b) {
    if (memcmp(a->mem,b->mem,LIMIT)) return "bytes";
    if (a->r3!=b->r3 || a->r4!=b->r4) return "registers";
    if (a->pc!=b->pc || a->lr!=b->lr || a->saved_lr!=b->saved_lr)
        return "control";
    if (a->writes!=b->writes || a->reserved!=b->reserved)
        return "write accounting";
    if (a->budget!=b->budget) return "budget";
    return NULL;
}
int main(int argc, char **argv) {
    bug=argc==2 && !strcmp(argv[1],"--bug");
    Stats refs={0}, tests={0};
    unsigned cases=0;
    for (unsigned src=0; src<=LIMIT-16; src+=4)
    for (unsigned dst=0; dst<=LIMIT-16; dst+=4)
    for (int slice=1; slice<=16; slice++) {
        State a={.r3=src,.r4=dst,.pc=START,.budget=slice,.reserved=true};
        for (unsigned i=0;i<LIMIT;i++) a.mem[i]=(uint8_t)(i*37+src);
        State b=a;
        for (unsigned k=0;k<6 && a.pc!=STOP;k++) {
            if (a.budget<=0) {
                refs.yields++; a.budget+=16;
            }
            if (b.budget<=0) {
                tests.yields++; b.budget+=16;
            }
            uint32_t at=a.pc;
```

The comparison treats memory, registers, control, write effects and budget as independent observable groups. Comparing the members individually avoids interpreting C structure padding as guest state.

The loop permits six steps for a five-step path. Termination is itself an assertion. Two implementations that hang in the same place would otherwise appear to agree forever.

Records  ·  [A10](#ref-A10)

<a id="p122"></a>

### Bridge 5 · the first divergence

*Print page 122*

**bridge.c · stop at the first different observation**

```c
            step(&a,false,&refs); step(&b,true,&tests);
            const char *why=diff(&a,&b);
            if (why) {
                printf("FAIL %s after %03x src=%u dst=%u slice=%d "
                       "ref=%lld fast=%lld\n",why,at,src,dst,slice,
                       (long long)a.budget,(long long)b.budget);
                return 1;
            }
        }
        if (a.pc!=STOP || a.lr!=BACK || a.writes!=4) return 2;
        cases++;
    }
    printf("PASS cases=%u hits=%u fallback=%u yields=%u\n",
           cases,tests.hits,tests.refused,tests.yields);
    return tests.yields!=refs.yields || !tests.hits || !tests.refused;
}
```

**Expected negative control**

```text
FAIL budget after 200 src=0 dst=16 slice=1 ref=8 fast=16
```

At slice one, START spends the last unit. Both sides refill by sixteen at the next dispatch. The aligned 16-byte regions touch but do not overlap. The candidate runs. The reference spends eight units, while the deliberate defect leaves sixteen.

This failure happens with identical data. It shows why a test that hashes only RAM cannot prove the timing behavior of a mixed call. Fix the charge, repeat the sweep, then change the input to an overlapping pair and check that the fast helper refuses it.

Records  ·  [A10](#ref-A10)

<a id="p123"></a>

### GX 1 · write through the public interface

*Print page 123*

**gx_trace.c · a bounded producer chunk**

```c
/* Compile with -I/path/to/eye-of-providence/include.
 * Exercises the real inline producer. No GPU, game data or window
 * is necessary. This fixture checks accounting before rendering.
 */
#include <providence/gx_api.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static void full(NimbusGxStream *s, uint32_t words) {
    (void)s; (void)words;
    fputs("unexpected request for a new chunk\n",stderr);
    exit(2);
}
static int check(unsigned dedup) {
    NimbusGxCmd cmd[12]={0};
    uint32_t pay[16]={0};
    NimbusGxStream s={0};
    s.cmd=s.cmd_begin=cmd; s.cmd_end=cmd+12;
    s.pay=s.pay_begin=pay; s.pay_end=pay+16;
    s.gen=1; s.dedup=dedup; s.need=full;
    const uint32_t matrix[]={11,22,33};
    const uint8_t vertices[]={0,1,2,3,4,5,6,7,8};
```

The test uses the actual `NimbusGxCmd` and `NimbusGxStream` definitions. It allocates enough local header and payload storage for the sequence. The capacity callback fails loudly if that reasoning is wrong.

Generation one is important. The initial shadow arrays are all zero. A valid zero value is different from a register whose value has never been seen. The nonzero generation establishes that distinction without filling every register individually.

Records  ·  [G1](#ref-G1)

<a id="p124"></a>

### GX 2 · publish no accidental padding

*Print page 124*

**gx_trace.c · operations and proof**

```c
    ngx_cp(&s,0xA0,0x120);
    ngx_cp(&s,0xB0,12);
    ngx_cp(&s,0xB0,12);
    ngx_xf(&s,0,matrix,3);
    ngx_draw(&s,0x90,3,vertices,sizeof vertices);
    ngx_bp(&s,0x47,9);
    ngx_bp(&s,0x47,9);
    ngx_call_dl(&s,0x200,32);
    ngx_cp(&s,0xB0,12);

    uint64_t position=0;
    unsigned tokens=0;
    for (const NimbusGxCmd *c=cmd;c<s.cmd;c++) {
        position+=c->fifo_delta;
        if (c->type==NGX_XF && c->fifo_delta!=(dedup?23u:17u))
            return 1;
        if (c->type==NGX_DRAW && (c->e!=3 || c->b!=9 || c->c!=3 ||
            memcmp(pay+c->e,vertices,9))) return 1;
        if (c->type==NGX_BP && c->a==0x47) {
            if (position!=52+5*tokens) return 1;
            tokens++;
        }
    }
    printf("dedup=%u records=%" PRIu64 " skipped=%" PRIu64
           " position=%" PRIu64 " tokens=%u\n",
           dedup,s.records,s.suppressed,position,tokens);
    return position!=72 || s.fifo_pos!=72 || s.delta!=0 ||
           s.records!=9-dedup || s.suppressed!=dedup ||
           tokens!=2 || s.pay!=pay+6 || s.cmd[-1].type!=NGX_CP;
}
```

The exercise reads only fields defined by the record type. It checks the two token positions, handles the duplicate stride and verifies that the nine-byte payload starts after three XF words.

Records  ·  [G1](#ref-G1) · [G2](#ref-G2)

<a id="p125"></a>

### GX 3 · check both policies

*Print page 125*

**gx_trace.c · entry point**

```c
int main(void) {
    return check(0) || check(1);
}
```

Set `EOP` to a local Eye of Providence checkout containing the header in source G1. No renderer library is linked in this test. It exercises the static inline producer before any graphics device is involved.

**Compile the producer against the SDK**

```sh
EOP=/path/to/eye-of-providence
cc -std=c11 -O2 -Wall -Wextra -Werror \
  -I"$EOP/include" gx_trace.c -o gx_trace
./gx_trace
```

**Checked output**

```text
dedup=0 records=9 skipped=0 position=72 tokens=2
dedup=1 records=8 skipped=1 position=72 tokens=2
```

Remove the second token on a disposable copy. The final position changes and the token count falls. Restore it and remove the display-list call instead. The last stride can now be suppressed because the shadow remains valid. These negative controls exercise different obligations.

_The two C programs were compiled for this edition with Clang 20.1.8 and GCC 15.2.0 at both O0 and O2. A window and a real frame are separate integration checks._

Records  ·  [G1](#ref-G1) · [G3](#ref-G3)

<a id="p126"></a>

### Layout 1 · make the test its own control

*Print page 126*

**layout.sh · create an isolated comparison**

```sh
#!/bin/sh
# Profile the independent bridge exercise in an isolated working directory.
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cp "$here/bridge.c" "$work/"
cd "$work"
cc=${CC:-clang-20}
prof=${PROFDATA:-llvm-profdata-20}
bolt=${BOLT:-llvm-bolt}
check() {
    "./$1" >"$1.ok"
    status=0
    "./$1" --bug >"$1.bad" || status=$?
    test "$status" = 1
    grep -q '^FAIL budget after 200 ' "$1.bad"
    cmp plain.ok "$1.ok"
    cmp plain.bad "$1.bad"
    printf '%s  ' "$1"
    cat "$1.ok"
}
```

The shell driver takes a fresh temporary directory, copies the independent C program into it and checks successful output alongside a deliberately failing input. The expected exit for `--bug` is one. The script compares the diagnostic itself so an unrelated failure cannot count as detection.

The optional variables `CC`, `PROFDATA` and `BOLT` select compatible local tools. Use absolute paths when overriding them because the script changes its working directory.

Records  ·  [L1](#ref-L1) · [L3](#ref-L3) · [L4](#ref-L4)

<a id="p127"></a>

### Layout 2 · two distinct profiles

*Print page 127*

**layout.sh · the compiler and binary passes**

```sh
"$cc" -O2 bridge.c -o plain
check plain
"$cc" -O2 -fprofile-generate -Wl,--emit-relocs bridge.c -o train
LLVM_PROFILE_FILE="$work/counts-%m.profraw" ./train >train.ok
cmp plain.ok train.ok
"$prof" merge counts-*.profraw -o trained.profdata
"$prof" show trained.profdata
"$cc" -O2 -fprofile-use=trained.profdata -Wl,--emit-relocs \
    bridge.c -o profiled
check profiled
"$bolt" ./profiled -instrument \
    -instrumentation-file="$work/counts.fdata" -o instrumented
./instrumented >instrumented.ok
cmp plain.ok instrumented.ok
test -s counts.fdata
"$bolt" ./profiled -data=counts.fdata \
    -reorder-blocks=ext-tsp -reorder-functions=cdsort \
    -split-functions -o laidout
check laidout
```

Run `sh layout.sh` on x86-64 Linux. The first executable supplies the ordinary result. The training build supplies IR counters. The rebuilt executable is the input to BOLT. An instrumented copy produces the second profile. The final layout step reads the unchanged pre-instrumentation input.

The edition check used Clang and llvm-profdata 20.1.8 with Ubuntu LLVM BOLT 21.1.8. The plain, compiler-profiled and laid-out versions produced the same positive result and the same budget failure. This deliberately small run illustrates the mechanics. Timing it would say little about a 155 MB core.

Records  ·  [L1](#ref-L1) · [L3](#ref-L3) · [L4](#ref-L4)

<a id="p128"></a>

### Audit 1 · two populations

*Print page 128*

**audit.py · load the registers independently**

```python
"""Run anywhere with Python 3.10+ and the adjacent tables."""
import csv
import math
from collections import Counter, defaultdict
from pathlib import Path
from statistics import mean

HERE = Path(__file__).resolve().parent
def table(name):
    with (HERE / (name + ".tsv")).open(encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))

def require(ok, reason):
    if not ok:
        raise SystemExit("FAIL " + reason)

a = table("builds")
b = table("identities")
require(Counter(x["family"] for x in a) == {"Generator":38, "LLVM":166},
        "attempt families")
require(len(set((x["family"],x["build"]) for x in a)) == 204,
        "attempt identifiers")
require(len({x["sha256"] for x in b}) == len(b) == 103, "output IDs")
require(Counter(x["evidence"] for x in b) ==
        {"ELF + symbols":85, "Link log":18}, "output evidence")
prefixes = {x["sha256"][:12] for x in b}
require(all(not x["sha_prefix"] or x["sha_prefix"] in prefixes for x in a),
        "unknown output reference")
print("Build attempts",len(a),"  Distinct output hashes",len(b))
print("Evidence on attempts",dict(Counter(x["evidence"] for x in a)))
```

The first table names build attempts. The second indexes output hashes. Some outputs predate the generator workspace, and some post-link files have no compiler directory with the same name. The only join required here is that a digest explicitly attached to an attempt must appear in the identity register.

Records  ·  [A26](#ref-A26)

<a id="p129"></a>

### Audit 2 · intervals and sites

*Print page 129*

**audit.py · recover bytes and compute trial rates**

```python
gaps = table("gaps")
sizes = [int(r["end_exclusive"],16) - int(r["start_inclusive"],16)
         for r in gaps]
require(sizes == [int(r["bytes"]) for r in gaps], "gap sizes")
require(len(gaps)==8 and sum(sizes)==660, "gap count")
print("Mapped functions + gap ranges",9961+len(gaps))
print("Mapped bytes + gap bytes",3161132+sum(sizes))

sites = {(r["record"],r["kind"]):int(r["rows"]) for r in table("sites")}
hooks = sum(n for (name,k),n in sites.items()
            if name=="DGX_SITES" and k!="note")
calls = sum(n for (name,k),n in sites.items() if name=="C18H_SITES")
require((hooks,calls)==(297,79838), "site counts")
print("Hook entries",hooks,"  Rewritten calls",calls)

trials = defaultdict(list)
early = table("early-trials")
require(len(early)==16, "early trial count")
for r in early:
    fps = 1000*int(r["frames"])/float(r["interval_ms"])
    require(math.isclose(fps,float(r["fps"]),abs_tol=0.000002), "early fps")
    trials[r["arm"],r["scale"],r["rate"]].append(fps)
for key,values in sorted(trials.items()):
    require(len(values)==2,"paired runs")
```

Check each interval individually before summing. The site audit distinguishes annotation rows from hooks. The frame-rate calculation uses elapsed intervals in milliseconds, so it multiplies the number of frames by one thousand before division.

Records  ·  [A05](#ref-A05) · [A18](#ref-A18) · [A27](#ref-A27)

<a id="p130"></a>

### Audit 3 · preserve the experiment

*Print page 130*

**audit.py · compare the race and inspect the final records**

```python
    print("Oct 20",*key,round(mean(values),3))
race = defaultdict(list)
for r in table("race-17"):
    race[r["arm"],r["scale"]].append(float(r["game_fps"]))
for key,values in sorted(race.items()):
    require(len(values)==3,"race rounds")
    print("Oct 24",*key,round(mean(values),2))

for r in table("saved-windows"):
    if r["arm"]=="c19bb":
        print("Oct 29",r["run"],r["window"],r["mean_fps"],"fps")
layout = table("layout")
v3 = next(r for r in layout if r["core"]=="c19b-bolt")
require(int(v3["profiles"])==15 and int(v3["samples"])==945916,
        "BOLT sample inventory")
print("PASS   Table consistency only. No guest code ran.")
```

The audit can find a corrupted table or inconsistent arithmetic. It cannot independently recreate a lost benchmark. It reports the second October 29 measurement as its own run and keeps the original C19B first-run numbers in the dated case study.

#### Change one number

Copy the lab, change one row in `early-trials.tsv` and run the audit. If you change the FPS field alone, the recorded frame count and interval sum no longer reproduce it. A job that merely printed an old summary would not catch that edit.

For a stronger adaptation, add a compact data table from your own project. Keep the baseline and change on different rows. State the exact observation you can reproduce from the retained columns.

Records  ·  [A17](#ref-A17) · [A23](#ref-A23) · [A24](#ref-A24)

## 19. The build register

<a id="p131"></a>

### What counts as a build?

*Print page 131*

**204 names and 103 distinct hashes answer different questions. The first number counts work that started. The second identifies linked files, including earlier work. Never add the two.**

| Collection | Count | What survives |
| --- | --- | --- |
| Generator | 38 | 35 named binaries, one error and two partial logs |
| LLVM | 166 | Three object logs per name by the cutoff |
| Distinct outputs | 103 | 85 retained binaries and 18 other link hashes |

#### Two ways to audit the work

The first register uses the two build workspaces. Generator entries use the retained library timestamp, or the log timestamp if no library remains. LLVM entries use the earliest time among three archived compiler logs, checked against their inventory hashes. All dates are October 2026, Central time. Rebuilding under a reused name may hide earlier work.

The second register spans the earlier hybrid experiments through the October 29 BOLT output. Each retained binary exports the same 9,969 generated addresses. Duplicate file hashes count once. The 18 additional hashes come from two native unit build logs, five C16 link logs and eleven C17 link logs. Two separate LLVM probes and the later base and mobile builds fall outside this count.

> **Cutoff**  
> The final profile-use directory is in the 166. BOLT creates a distinct output after that link. The two later x86-64-v2 compiler directories from October 31 are outside the cutoff. Full hashes and timestamps are in the field lab.

Records  ·  [A26](#ref-A26) · [A12](#ref-A12)

<a id="p132"></a>

### Build attempts   /   001–017

*Print page 132*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 001 | 21 · 07:03 | v3 | — | — | ELF |
| 002 | 21 · 07:25 | pgogen | — | — | ELF |
| 003 | 21 · 08:05 | pgo | — | — | ELF |
| 004 | 21 · 08:35 | restrict | — | — | ELF |
| 005 | 21 · 10:17 | opt3plain | — | — | ELF |
| 006 | 21 · 10:45 | opt2plain | — | — | ELF |
| 007 | 21 · 11:01 | dcxgen | — | — | ELF |
| 008 | 21 · 11:56 | dcxpgo | — | — | ELF |
| 009 | 21 · 12:23 | dcx | — | — | ELF |
| 010 | 21 · 12:26 | opt4plain | — | — | ELF |
| 011 | 21 · 12:35 | opt4bplain | — | — | ELF |
| 012 | 21 · 12:41 | opt4gen | — | — | ELF |
| 013 | 21 · 12:52 | opt4 | — | — | ELF |
| 014 | 21 · 13:22 | opt4b | — | — | ELF |
| 015 | 21 · 13:47 | opt5gen | — | — | ELF |
| 016 | 21 · 14:10 | opt5 | — | — | ELF |
| 017 | 21 · 16:45 | cg2plain | — | — | error |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p133"></a>

### Build attempts   /   018–034

*Print page 133*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 018 | 21 · 16:50 | opt5plain | — | — | ELF |
| 019 | 21 · 17:02 | cg3plain | — | — | ELF |
| 020 | 21 · 17:37 | cg3gen | — | — | ELF |
| 021 | 21 · 17:59 | cg3 | — | — | ELF |
| 022 | 21 · 18:57 | cg4gen | — | — | partial log |
| 023 | 21 · 21:16 | cg5gen | — | — | ELF |
| 024 | 21 · 21:32 | cg5 | — | — | ELF |
| 025 | 21 · 21:41 | cg6 | — | — | ELF |
| 026 | 21 · 22:08 | cg7gen | — | — | ELF |
| 027 | 21 · 22:29 | cg7 | — | — | ELF |
| 028 | 21 · 23:37 | cg8gen | — | — | ELF |
| 029 | 21 · 23:41 | cg7fmplain | — | — | ELF |
| 030 | 22 · 00:02 | cg8 | — | — | ELF |
| 031 | 22 · 00:17 | cg9gen | — | — | ELF |
| 032 | 22 · 00:33 | cg9 | — | — | ELF |
| 033 | 22 · 00:53 | cg10gen | — | — | ELF |
| 034 | 22 · 01:05 | cg10 | — | — | partial log |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p134"></a>

### Build attempts   /   035–051

*Print page 134*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 035 | 22 · 01:50 | cg11gen | — | — | ELF |
| 036 | 22 · 02:06 | cg11 | — | — | ELF |
| 037 | 22 · 02:24 | llvmgen | — | — | ELF |
| 038 | 22 · 02:44 | llvm | — | — | ELF |
| 039 | 22 · 02:36 | profile-core | gen | v3 | compile |
| 040 | 22 · 03:32 | cplus-fast-gen | gen | v3 | ELF |
| 041 | 22 · 04:12 | cplus-plain | plain | v3 | compile |
| 042 | 22 · 04:18 | cplus-pgo | use | v3 | ELF |
| 043 | 22 · 06:23 | c12s-gen | gen | v3 | compile |
| 044 | 22 · 07:00 | c12s-pgo | use | v3 | compile |
| 045 | 22 · 07:12 | c14s-pgo | use | v3 | ELF |
| 046 | 22 · 09:11 | c15-check | plain | v3 | compile |
| 047 | 22 · 11:56 | c15-t1 | use | v3 | compile |
| 048 | 22 · 12:05 | c15-t3b16k | use | v3 | compile |
| 049 | 22 · 17:47 | dg-baseg | use | v3 | compile |
| 050 | 22 · 18:32 | c15-gen | gen | v3 | compile |
| 051 | 22 · 20:23 | c15-cs-prefix | csgen | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p135"></a>

### Build attempts   /   052–068

*Print page 135*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 052 | 22 · 21:55 | c15-fp | use | v3 | ELF |
| 053 | 22 · 22:13 | c15-cs | csgen | v3 | ELF |
| 054 | 22 · 23:19 | c15-o2 | use | v3 | ELF |
| 055 | 22 · 23:43 | c15-o3 | use | v3 | ELF |
| 056 | 23 · 01:27 | c15-base-failed-avx | use | v2 | compile |
| 057 | 23 · 01:31 | c15-base | use | v2 | ELF |
| 058 | 23 · 13:19 | c16x-nomem | use | v3 | compile |
| 059 | 23 · 13:41 | c16x-base | use | v3 | compile |
| 060 | 23 · 14:05 | c16x-lean | use | v3 | compile |
| 061 | 23 · 14:36 | c16x-stk | use | v3 | compile |
| 062 | 23 · 14:56 | c16x-nosplit | use | v3 | compile |
| 063 | 23 · 14:56 | c16x-all | use | v3 | compile |
| 064 | 23 · 15:24 | c16p-base | plain | v3 | compile |
| 065 | 23 · 15:54 | c16x-nocs | use | v3 | compile |
| 066 | 23 · 16:13 | rcheck-nosplit16 | use | v3 | compile |
| 067 | 23 · 16:27 | c16p-gxb | plain | v3 | compile |
| 068 | 23 · 16:38 | c16p-gxn | plain | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p136"></a>

### Build attempts   /   069–085

*Print page 136*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 069 | 23 · 16:43 | c16x-g1 | use | v3 | compile |
| 070 | 23 · 17:15 | c16x-cov | use | v3 | compile |
| 071 | 23 · 17:27 | c16p-all2 | plain | v3 | compile |
| 072 | 23 · 18:32 | c16p-stk | plain | v3 | compile |
| 073 | 23 · 18:52 | c16p-bridge | plain | v3 | compile |
| 074 | 23 · 19:06 | c16p-gp12 | plain | v3 | compile |
| 075 | 23 · 20:21 | c16p-all3 | plain | v3 | compile |
| 076 | 23 · 20:27 | c16p-gpp | plain | v3 | compile |
| 077 | 23 · 20:58 | c16p-inl | plain | v3 | compile |
| 078 | 23 · 21:38 | c16r1-gen | gen | v3 | compile |
| 079 | 23 · 21:57 | c16p-gpp2 | plain | v3 | compile |
| 080 | 23 · 22:13 | c16p-gi | plain | v3 | compile |
| 081 | 23 · 22:14 | c16p-why | plain | v3 | compile |
| 082 | 23 · 22:30 | c16r1-cs | csgen | v3 | compile |
| 083 | 23 · 22:48 | c16p-inl2 | plain | v3 | compile |
| 084 | 23 · 23:22 | c16p-dg0g | plain | v3 | compile |
| 085 | 23 · 23:33 | c16p-gk | plain | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p137"></a>

### Build attempts   /   086–102

*Print page 137*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 086 | 23 · 23:59 | c16p-dge.cg15bad | plain | v3 | compile |
| 087 | 24 · 00:02 | c16p-gm | plain | v3 | compile |
| 088 | 24 · 00:02 | c16p-gh | plain | v3 | compile |
| 089 | 24 · 00:03 | c16p-c16n-rv | plain | v3 | link hash |
| 090 | 24 · 00:16 | c16p-c16n-ix | plain | v3 | link hash |
| 091 | 24 · 00:39 | c16p-dge1 | plain | v3 | compile |
| 092 | 24 · 01:02 | c16p-c16n-heap | plain | v3 | link hash |
| 093 | 24 · 01:06 | c16p-c16n | plain | v3 | link hash |
| 094 | 24 · 01:25 | c16p-gpp2-mom | plain | v3 | compile |
| 095 | 24 · 01:46 | c16p-gmi | plain | v3 | compile |
| 096 | 24 · 01:57 | c16p-dgb1 | plain | v3 | compile |
| 097 | 24 · 02:16 | c16p-gmd | plain | v3 | compile |
| 098 | 24 · 02:33 | c16p-why3 | plain | v3 | compile |
| 099 | 24 · 02:39 | c16p-c16r | plain | v3 | link hash |
| 100 | 24 · 02:39 | c16p-gmid | plain | v3 | compile |
| 101 | 24 · 02:46 | c16p-gmb | plain | v3 | compile |
| 102 | 24 · 02:46 | c16p-whyb | plain | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p138"></a>

### Build attempts   /   103–119

*Print page 138*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 103 | 24 · 03:03 | c16p-whyx | plain | v3 | compile |
| 104 | 24 · 03:29 | c16p-gmid2 | plain | v3 | compile |
| 105 | 24 · 03:44 | c16p-gmx | plain | v3 | compile |
| 106 | 24 · 03:47 | c16p-c16f | plain | v3 | compile |
| 107 | 24 · 04:11 | c16p-fin | plain | v3 | compile |
| 108 | 24 · 04:21 | c16rel-gen | gen | v3 | compile |
| 109 | 24 · 04:59 | c17-d12 | plain | v3 | compile |
| 110 | 24 · 05:02 | c16p-c17e | plain | v3 | compile |
| 111 | 24 · 05:09 | c17-cs | plain | v3 | link hash |
| 112 | 24 · 05:14 | c17-g1 | plain | v3 | compile |
| 113 | 24 · 05:20 | c16p-c17e2 | plain | v3 | compile |
| 114 | 24 · 05:44 | c17-cp | plain | v3 | link hash |
| 115 | 24 · 05:44 | c16p-c17e3 | plain | v3 | compile |
| 116 | 24 · 05:59 | c17-zf | plain | v3 | link hash |
| 117 | 24 · 05:59 | c17-cg1 | plain | v3 | compile |
| 118 | 24 · 06:07 | c17-cg3 | plain | v3 | compile |
| 119 | 24 · 06:49 | c16rel-cs | csgen | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p139"></a>

### Build attempts   /   120–136

*Print page 139*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 120 | 24 · 07:14 | c16rel-ir | use | v3 | compile |
| 121 | 24 · 08:15 | c16rel | use | v3 | compile |
| 122 | 24 · 08:47 | c16p-c17e4 | plain | v3 | compile |
| 123 | 24 · 09:16 | c17-bca | plain | v3 | link hash |
| 124 | 24 · 09:35 | c16p-c17e5 | plain | v3 | compile |
| 125 | 24 · 10:02 | c17-cgallm | plain | v3 | gate failed |
| 126 | 24 · 10:31 | c17-l | plain | v3 | link hash |
| 127 | 24 · 10:32 | c17-cg1m | plain | v3 | linked |
| 128 | 24 · 11:10 | c17-bl | plain | v3 | link hash |
| 129 | 24 · 11:18 | c17-cg2m | plain | v3 | compile |
| 130 | 24 · 11:44 | c16p-c17e6 | plain | v3 | compile |
| 131 | 24 · 11:47 | c17-cgall2m | plain | v3 | linked |
| 132 | 24 · 12:14 | c17int-ni | plain | v3 | linked |
| 133 | 24 · 12:17 | c17-lt | plain | v3 | link hash |
| 134 | 24 · 12:24 | c16p-c17e6b | plain | v3 | compile |
| 135 | 24 · 12:36 | c17int-all2 | plain | v3 | error |
| 136 | 24 · 12:42 | c17int-all2m | plain | v3 | linked |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p140"></a>

### Build attempts   /   137–153

*Print page 140*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 137 | 24 · 13:01 | c17-qm | plain | v3 | link hash |
| 138 | 24 · 13:22 | c17-q | plain | v3 | link hash |
| 139 | 24 · 13:24 | c16ns | use | v3 | compile |
| 140 | 24 · 13:38 | c17-gm | plain | v3 | link hash |
| 141 | 24 · 13:45 | c17hyc | plain | v3 | compile |
| 142 | 24 · 13:52 | c17-bone | plain | v3 | link hash |
| 143 | 24 · 13:55 | c17rel-gen | gen | v3 | compile |
| 144 | 24 · 14:02 | c18n | plain | v3 | compile |
| 145 | 24 · 14:03 | c18am | plain | v3 | linked |
| 146 | 24 · 14:10 | c17hyc2 | plain | v3 | compile |
| 147 | 24 · 14:25 | c18tc | plain | v3 | compile |
| 148 | 24 · 14:28 | c18bm | plain | v3 | compile |
| 149 | 24 · 15:14 | c18bd | plain | v3 | linked |
| 150 | 24 · 15:21 | c18td | plain | v3 | linked |
| 151 | 24 · 15:28 | c18id | plain | v3 | linked |
| 152 | 24 · 16:43 | c17rel | use | v3 | compile |
| 153 | 24 · 18:01 | c18i-ncpu | plain | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p141"></a>

### Build attempts   /   154–170

*Print page 141*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 154 | 24 · 18:13 | c18i-ncpu2 | plain | v3 | compile |
| 155 | 24 · 19:26 | c18p1 | plain | v3 | compile |
| 156 | 24 · 23:07 | c18p2 | plain | v3 | compile |
| 157 | 25 · 00:32 | c18p3 | plain | v3 | compile |
| 158 | 25 · 02:00 | c18p4 | plain | v3 | compile |
| 159 | 25 · 07:45 | c18p4-census3 | plain | v3 | compile |
| 160 | 25 · 09:01 | c17-base | use | v2 | compile |
| 161 | 26 · 00:42 | c18s1 | plain | v3 | compile |
| 162 | 26 · 01:45 | c18d1 | plain | v3 | compile |
| 163 | 26 · 02:29 | c18d2 | plain | v3 | compile |
| 164 | 26 · 03:27 | c18d3 | plain | v3 | compile |
| 165 | 26 · 03:54 | c18d4 | plain | v3 | compile |
| 166 | 26 · 04:00 | c18d5 | plain | v3 | compile |
| 167 | 26 · 04:07 | c18d6 | plain | v3 | compile |
| 168 | 26 · 05:30 | c18d7 | plain | v3 | compile |
| 169 | 26 · 05:42 | c18d8 | plain | v3 | compile |
| 170 | 26 · 06:13 | c18d9 | plain | v3 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p142"></a>

### Build attempts   /   171–187

*Print page 142*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 171 | 26 · 06:18 | c18d10 | plain | v3 | compile |
| 172 | 26 · 06:34 | c18d11 | plain | v3 | compile |
| 173 | 26 · 06:49 | c18d12 | plain | v3 | compile |
| 174 | 26 · 07:06 | c18d13 | plain | v3 | ELF |
| 175 | 26 · 08:05 | c18d14 | plain | v3 | compile |
| 176 | 26 · 08:23 | c18rel-gen | gen | v3 | compile |
| 177 | 26 · 09:51 | c18rel | use | v3 | compile |
| 178 | 26 · 11:07 | c18rel3-gen | gen | v3 | compile |
| 179 | 26 · 12:40 | c18rel3 | use | v3 | compile |
| 180 | 26 · 12:41 | c18rel3-base | use | v2 | compile |
| 181 | 26 · 15:07 | c18rel3cs-cs | csgen | v3 | compile |
| 182 | 26 · 16:51 | c18rel3cs | use | v3 | compile |
| 183 | 27 · 04:04 | c18e1p | plain | v3 | ELF |
| 184 | 27 · 04:11 | c18e1q | plain | v3 | compile |
| 185 | 27 · 04:17 | c18d7q | plain | v3 | compile |
| 186 | 27 · 04:29 | c18rel4-gen | gen | v3 | compile |
| 187 | 27 · 04:52 | c18e1v2t | plain | v2 | compile |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p143"></a>

### Build attempts   /   188–204

*Print page 143*

_Times are local. The evidence column reports what could be verified from this record. A compile entry alone leaves the link result open._

| ID | Day · time | Name | Phase | ISA | Evidence |
| --- | --- | --- | --- | --- | --- |
| 188 | 27 · 04:57 | c18e1bv2 | plain | v2 | compile |
| 189 | 27 · 05:08 | c18e1bv2b | plain | v2 | compile |
| 190 | 27 · 05:46 | c18e1b-ptest | use | v2 | compile |
| 191 | 27 · 06:37 | c18rel4-cs | csgen | v3 | compile |
| 192 | 27 · 07:57 | c18rel4 | use | v3 | compile |
| 193 | 27 · 11:18 | c18rel4-base | use | v2 | ELF |
| 194 | 27 · 20:35 | c18f1p | plain | v3 | compile |
| 195 | 27 · 23:21 | c18g1p | plain | v3 | ELF |
| 196 | 28 · 01:49 | c18h1p | plain | v3 | ELF |
| 197 | 28 · 23:21 | c18i1p | plain | v3 | ELF |
| 198 | 29 · 00:44 | c18j1p | plain | v3 | ELF |
| 199 | 29 · 02:02 | c18k1p | plain | v3 | ELF |
| 200 | 29 · 03:14 | c18l1p | plain | v3 | ELF |
| 201 | 29 · 04:48 | c18m1p | plain | v3 | ELF |
| 202 | 29 · 05:15 | c18n1p | plain | v3 | ELF |
| 203 | 29 · 06:12 | c19b-gen | gen | v3 | compile |
| 204 | 29 · 06:45 | c19b | use | v3 | ELF |

_001–038   Generator     /     039–204   LLVM     •     gen = instrumentation, csgen = context instrumentation, use = profile use. A dash leaves the field unspecified._

_ELF = named library on disk. Link hash = digest in a link log. Linked = log confirms link. Gate failed = link completed, replay failed. Error or partial log = no credit for a completed link._

Records  ·  [A26](#ref-A26)

<a id="p144"></a>

### Linked identities   /   001–015

*Print page 144*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 001 | 20 | audit / candidate | 0a7656278704 | 100,463,896 |
| 002 | 20 | draw-prep / candidate | bd16398896f6 | 102,806,592 |
| 003 | 20 | drawmesh / candidate | da4f8c419a19 | 102,811,024 |
| 004 | 20 | family / candidate | 236388b05f92 | 102,775,496 |
| 005 | 20 | handoff / candidate | a969439bd20f | 102,813,864 |
| 006 | 20 | interval / baseline-relinked | 5c61d2210f84 | 100,446,968 |
| 007 | 20 | interval / fmv-candidate | 3c4c374cd840 | 100,447,352 |
| 008 | 20 | interval / game-rate | 0dd0fc65ded8 | 100,447,280 |
| 009 | 20 | interval / timing-test | dbf7edbd7aa5 | 100,451,688 |
| 010 | 20 | matrix-stack / candidate | 13f9a6028439 | 102,813,400 |
| 011 | 20 | matrix-unit / candidate | ec856d8529e3 | 100,499,560 |
| 012 | 20 | matrix-unit / capture-candidate | c4465be58260 | 100,504,440 |
| 013 | 20 | matrix-unit / original link | fb436f886a60 | link log |
| 014 | 20 | pacing / failed-r1 | d2216503ab6b | 95,592,960 |
| 015 | 20 | pacing / static-pacing | 5f775c588155 | 95,593,200 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p145"></a>

### Linked identities   /   016–030

*Print page 145*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 016 | 20 | renderstate / candidate | b3b898b33fe8 | 100,515,224 |
| 017 | 20 | renderstate / original link | ff1a7970c5e7 | link log |
| 018 | 20 | vectors / candidate | 5bc37cf9a4cc | 100,508,528 |
| 019 | 21 | cg3 | 0489763e0ebd | 180,866,024 |
| 020 | 21 | cg3gen | caf456f2aebc | 252,046,216 |
| 021 | 21 | cg3plain | 15f394b17209 | 179,538,392 |
| 022 | 21 | cg5 | cc0a889c1188 | 179,193,576 |
| 023 | 21 | cg5gen | f601619c30b7 | 252,509,064 |
| 024 | 21 | cg6 | 4b400b8fe428 | 179,193,576 |
| 025 | 21 | cg7 | 04187b4d4fa0 | 201,394,160 |
| 026 | 21 | cg7fmplain | fde8fb4e374d | 167,295,912 |
| 027 | 21 | cg7gen | ae35aff2fb30 | 278,669,392 |
| 028 | 21 | cg8gen | f0ffb2c93bcb | 282,302,448 |
| 029 | 21 | dcx | 486a349e0c71 | 106,071,072 |
| 030 | 21 | dcxgen | a9290d1c0c94 | 158,073,440 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p146"></a>

### Linked identities   /   031–045

*Print page 146*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 031 | 21 | dcxpgo | 46902bad4104 | 101,040,112 |
| 032 | 21 | dcxpgo-a | f956a387da1a | 100,851,624 |
| 033 | 21 | dcxpgo-b | 782680737b49 | 101,040,160 |
| 034 | 21 | opt2plain | c9db4ee5d58d | 112,960,320 |
| 035 | 21 | opt3plain | 21085f734adc | 153,689,472 |
| 036 | 21 | opt4 | eca80c0f06d9 | 93,823,064 |
| 037 | 21 | opt4b | 7140d425bb2f | 93,823,200 |
| 038 | 21 | opt4b-a | 661b556df324 | 93,823,200 |
| 039 | 21 | opt4bplain | b119a787d5ad | 96,067,568 |
| 040 | 21 | opt4gen | bfc0712e2230 | 147,337,408 |
| 041 | 21 | opt4plain | 754ce1aa8446 | 96,063,336 |
| 042 | 21 | opt5 | ffe315b2c4b0 | 103,365,416 |
| 043 | 21 | opt5gen | 0b403ece51a0 | 161,823,656 |
| 044 | 21 | opt5plain | 28b651374ff5 | 105,265,552 |
| 045 | 21 | pgo | 80ee31498afa | 97,759,536 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p147"></a>

### Linked identities   /   046–060

*Print page 147*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 046 | 21 | pgogen | f22935635909 | 154,695,128 |
| 047 | 21 | restrict | 19241c73d30e | 97,759,536 |
| 048 | 21 | v3 | 14e94938fec6 | 103,666,376 |
| 049 | 21 | modular / candidate | 623a711f761f | 103,203,528 |
| 050 | 21 | modular / parent | 77498579b306 | 102,891,136 |
| 051 | 21 | refresh / parent | af452bd94fbe | 102,811,328 |
| 052 | 21 | refresh / test-unpatched-reference | e3f76a37f990 | 100,446,968 |
| 053 | 22 | cg10gen | 5cbe5548c5a4 | 247,534,544 |
| 054 | 22 | cg11 | b75eb5aa359b | 176,600,984 |
| 055 | 22 | cg11gen | 3c6a110a02d2 | 249,124,488 |
| 056 | 22 | cg8 | a34f08144827 | 203,121,168 |
| 057 | 22 | cg9 | df6e1da6fa57 | 171,022,864 |
| 058 | 22 | cg9gen | 3ec1e9b8840b | 245,238,328 |
| 059 | 22 | llvm | 58a45bf619a6 | 317,691,928 |
| 060 | 22 | llvmgen | fb20381a17e9 | 583,227,128 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p148"></a>

### Linked identities   /   061–075

*Print page 148*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 061 | 22 | c14s-bolt | ca52e5405e87 | 191,371,200 |
| 062 | 22 | c14s-pgo | 41d9dc5a6f67 | 248,565,576 |
| 063 | 22 | c15-cs | 67bd0138ed17 | 486,103,864 |
| 064 | 22 | c15-fp | 182dcf8bba6c | 256,945,184 |
| 065 | 22 | c15-o2 | e5fbcd90f94b | 277,711,992 |
| 066 | 22 | cplus-fast-gen | ac42081aba8a | 477,325,000 |
| 067 | 22 | cplus-pgo | 3215832eaacc | 241,858,384 |
| 068 | 22 | cplus12-pgo | 28063fbb4e7c | 242,085,448 |
| 069 | 23 | c15-base | dd39144481ed | 306,752,752 |
| 070 | 23 | c15-bolt | 2a24f10b3c51 | 225,157,488 |
| 071 | 23 | c15-o3 | 631fcd23e79d | 280,357,984 |
| 072 | 24 | c16p-c16n | 1aa1ae8d999d | link log |
| 073 | 24 | c16p-c16n-heap | 5414b2f46b33 | link log |
| 074 | 24 | c16p-c16n-ix | a2a4eb5397cd | link log |
| 075 | 24 | c16p-c16n-rv | a4a965eec6ce | link log |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p149"></a>

### Linked identities   /   076–090

*Print page 149*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 076 | 24 | c16p-c16r | 39c31841989d | link log |
| 077 | 24 | c16rel-bolt | d1c67fa9875f | 233,682,208 |
| 078 | 24 | c17-bca | 989530f132c9 | link log |
| 079 | 24 | c17-bl | 9b9ea3588411 | link log |
| 080 | 24 | c17-bone | 3482cb42754b | link log |
| 081 | 24 | c17-cp | 44bfd69e3a6a | link log |
| 082 | 24 | c17-cs | d3b3899d8fd6 | link log |
| 083 | 24 | c17-gm | b04f3a22ba32 | link log |
| 084 | 24 | c17-l | 598ded15d558 | link log |
| 085 | 24 | c17-lt | 4af9518dcae2 | link log |
| 086 | 24 | c17-q | 11468c44ef46 | link log |
| 087 | 24 | c17-qm | 9d4d21e3da5b | link log |
| 088 | 24 | c17-zf | b729fba3b2d6 | link log |
| 089 | 24 | c17rel-bolt | 78539fdd7651 | 240,809,168 |
| 090 | 26 | c18d13 | 6c763375224d | 289,441,184 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

<a id="p150"></a>

### Linked identities   /   091–103

*Print page 150*

_Every row represents a distinct SHA-256. The short prefix is unique within this register. The day comes from the retained artifact or link log._

| ID | Oct | Output | SHA-256 prefix | Bytes |
| --- | --- | --- | --- | --- |
| 091 | 27 | c18e1p | 0f771cac7af2 | 289,327,688 |
| 092 | 27 | c18g1p | aa2be749245b | 344,283,600 |
| 093 | 27 | c18rel4-base | f70172976626 | 346,787,232 |
| 094 | 27 | c18rel4-bolt | 055c127a956c | 238,419,584 |
| 095 | 28 | c18h1p | a40497ac11cc | 263,085,400 |
| 096 | 28 | c18i1p | ab58f7c9b2b2 | 263,475,304 |
| 097 | 29 | c18j1p | 773a45e43361 | 262,382,560 |
| 098 | 29 | c18k1p | 7d0fa150ae96 | 274,687,048 |
| 099 | 29 | c18l1p | c2724aea718e | 159,703,752 |
| 100 | 29 | c18m1p | 4316191a5994 | 156,364,512 |
| 101 | 29 | c18n1p | acfdc84cd128 | 157,505,216 |
| 102 | 29 | c19b | 0b088df6cf75 | 168,726,640 |
| 103 | 29 | c19b-bolt | 608f3c7621a3 | 155,169,376 |

_The tables deliberately include profiles, instrumented builds and rejected experiments where the evidence exists. File size includes non-code sections. The full digest is in identities.tsv._

Records  ·  [A26](#ref-A26)

## 20. Read the implementation

<a id="p151"></a>

### The two sets at a register join

*Print page 151*

**Open the register promotion pass at the backward walk. The goal is to decide which guest values a successor needs before an item overwrites them.**

[Register promotion · live inputs](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/regalloc.py#L170-L183)

```python
    live = [0] * n
    changed = True
    while changed:
        changed = False
        for k in range(n - 1, -1, -1):
            nd, wr, bar = U[k]
            if bar:
                new = 0
            else:
                o = 0
                for s2 in succl[k]: o |= live[s2]
                new = (o & ~wr) | nd
            if new != live[k]:
                live[k] = new; changed = True
```

Give bit 0 to r3, bit 1 to r4 and bit 2 to r5. If the two successors need masks `001` and `100`, their union is `101`. Suppose this item writes r3 and reads r4. Apply line 181 to get `(101 & ~001) | 010 = 110`. The current value of r3 dies here. The current values of r4 and r5 have to reach the item.

A barrier makes the local live-input mask zero for this pass. The full architectural state still exists. The barrier protocol publishes dirty values and resets the assumptions about local copies.

> **Follow a loop**  
> Run the calculation by hand around a back edge. A successor’s needs can change after its predecessor was first visited. The outer loop repeats until the masks stop changing.

Records  ·  [N5](#ref-N5) · [A16](#ref-A16)

<a id="p152"></a>

### A dirty value on just one edge

*Print page 152*

**Liveness tells the pass what has to be available. The forward walk distinguishes registers present in locals from those whose local copies are newer than the guest state.**

[Register promotion · valid and dirty masks](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/regalloc.py#L187-L204)

```python
    merge = {k for k in range(n) if k in entries or len(predl[k]) > 1}
    V = [None] * n; D = [None] * n     # valid / dirty masks at item input
    def flow_out(k):
        nd, wr, bar = U[k]
        if bar: return 0, 0
        return V[k] | nd | wr, D[k] | wr
    for k in merge:
        V[k] = live[k]; D[k] = 0
    changed = True; rounds = 0
    while changed and rounds < 100:
        changed = False; rounds += 1
        for k in range(n):
            if k in merge:
                d = 0
                for p2 in predl[k]:
                    if V[p2] is not None: d |= flow_out(p2)[1]
                d &= V[k]
                if d != D[k]: D[k] = d; changed = True
```

At a merge, `V` starts with the live inputs. Dirty information accumulates from the incoming edges and is intersected with that valid set. Consider incoming dirty masks `010` and `100`. If only `010` is live in a local, the merged dirty mask becomes `010`.

Use this to review a conditional assignment. If one edge never executed its store, what value will be published on that edge? Check the loads inserted on entry and the flushes on exit. The two masks are only part of the transformation. The emitted code has to realize their meaning.

Records  ·  [N5](#ref-N5) · [A16](#ref-A16)

<a id="p153"></a>

### The charge at the closing brace

*Print page 153*

**These lines connect the field-bisection failure to the implementation. The pass wraps calls that can observe time and separately repairs the exit that has no explicit return.**

[Counter pass · classify possible observers](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/dcreg.py#L122-L126)

```python
def classify(name):
    if name in KW: return None
    if name in PURE or name.startswith(PURE_PREFIX): return 'pure'
    if name in WRAP or name.startswith(WRAP_PREFIX): return 'wrap'
    return 'unknown'
```

[Counter pass · emit the fall-through writeback](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/dcreg.py#L185-L191)

```python
            nb = rewrite_line(b, cnt, unknown)
            changed |= nb != b
            out.append(nb)
        # the fall-through exit: loop_X bodies (and some others) end by running off the closing brace, with no return
        # statement (C17-G bug in the first c17-cgallm: loop_8016F394's charges were lost there)
        out.append('    ctx->downcount = r_DC;   /* dcreg: end of body */')
        out.append(L[j]); cnt['bodies'] += 1; i = j + 1; changed = True
```

A helper can read CPU state without observing the clock. Marking it pure for this pass is a narrow statement about its clock effects. A dispatch, a guest call or an event service can alter the counter, so the caller must store before the call and reload afterward.

On a fall-through path the final writeback is the only place a local charge may reach the host. Remove that update from a test model and compare the PC and RAM before comparing the budget. The diagnostic in the bridge lab illustrates why the error can hide behind correct output bytes.

Records  ·  [N6](#ref-N6) · [A16](#ref-A16)

<a id="p154"></a>

### How a store address stays known

*Print page 154*

**To batch graphics stores, the pass must show that a short sequence still names the gather pipe. This is a local constant-propagation calculation over recognized code shapes.**

[Gather-pipe pass · update known register values](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/gpbatch.py#L90-L106)

```python
def propagate(code, known):
    code = code.strip().strip('{}').strip()
    old = known.copy()
    for reg in ASSIGN.findall(code):
        known.pop(reg, None)
    for pat, calc in ((LIS, lambda m: int(m[2]) << 16),
                      (LI, lambda m: int(m[2])),
                      (ADDI, lambda m: old[m[2]] + int(m[3])),
                      (ORI, lambda m: old[m[2]] | int(m[3], 0)),
                      (COPY, lambda m: old[m[2]])):
        m = pat.fullmatch(code)
        if m:
            try:
                known[m[1]] = calc(m) & 0xffffffff
            except KeyError:
                pass
            return
```

The calculation copies the incoming map before removing every register assigned by the new statement. That order matters when the same register appears on both sides. Adding an immediate to a known old value can preserve knowledge of the destination.

If an unknown source register causes a lookup failure, its destination stays absent. A stale address from the previous instruction cannot survive by accident. The final bit mask keeps arithmetic in the guest’s 32-bit address domain.

> **Stress the boundary**  
> Try an add-immediate that changes a known address, an unrecognized assignment to the same register and then a store. After the unknown assignment there is no proof that the store belongs to the same group.

Records  ·  [N7](#ref-N7) · [A18](#ref-A18)

<a id="p155"></a>

### A draw needs exactly one opening

*Print page 155*

**The portable driver requires one recognized header store. A missing hook loses the draw. Two candidate hooks leave an ambiguous opening.**

[PowerPC driver · the GX specialization steps](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter/powerpc_chain.py#L115-L124)

```python
        run('stage_c.py', b,c,config)
        run('stage_d.py', c,d)
        tree = d/'c18s'
        if gx:
            run('dgx/mk_c18d.py',tree,work/'gx')
            run('dgx/mk_c18e.py',work/'gx',work/'records')
            tree = work/'records'
            sites=(tree/'DGX_SITES.tsv').read_text().splitlines()
            if sum('\tgxbegin-lift\t' in s for s in sites)!=1:
                raise ValueError('descriptor did not identify exactly one GXBegin header store')
```

The first transform finds writers and builds the hooked tree. The second examines blocks whose command structure can be established early. The driver then reads the derived site list and counts the entries tagged `gxbegin-lift`.

This count is a structural check. It cannot prove that the descriptor points to the correct guest routine. That earlier check comes from comparing the instruction, the load of the graphics-state pointer and the command’s surrounding data flow. A later replay tests what the hooked routine actually produced.

> **A test you can design**  
> Create one bad descriptor with its store outside the target function and another with an in-range but unrelated instruction. Ask which check can reject each. The runtime comparison is still needed even after the descriptor passes the range test.

Records  ·  [N2](#ref-N2) · [N10](#ref-N10) · [N11](#ref-N11) · [A19](#ref-A19)

<a id="p156"></a>

### The header becomes an open draw

*Print page 156*

**The code generator emits this C template inside the writer. The first byte is the opcode. It already sits in the buffer when the count store reaches this block.**

[Direct GX · C template inside the generator](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18d.py#L72-L86)

```c
        {
            u32 ea = r_G3 + (u32)(s32)(-32768);
            const u16 cg_gp_value = PPC_BE16((u16)((u16)r_G30));
            memcpy(cg_gp_dst + 1u, &cg_gp_value, 2u);
        }
        {   /* Direct GX C6: the draw opens here; it leaves as one record once its vertices are in. Vertex size for
               the format the GPU will use (the opcode's low 3 bits) from __GXData (r13 - 23240): VCD lo / hi at
               20 / 24, VAT A / B / C at 28 / 60 / 92 + 4 x format - flushed to the CP by this GXBegin's dirty-state
               pass above. Guest RAM reads only. */
            const u32 ngx_gd = mem_read32(ctx, ctx->gpr[13] + (u32)(s32)(-23240));
            const u32 ngx_fm = cg_gpb[0] & 7u;
            ngx_begin(cg_gpb[0], ((u32)cg_gpb[1] << 8) | cg_gpb[2],
                      ngx_vertex_size(mem_read32(ctx, ngx_gd + 20u), mem_read32(ctx, ngx_gd + 24u),
                                      mem_read32(ctx, ngx_gd + 28u + 4u * ngx_fm), mem_read32(ctx, ngx_gd + 60u + 4u * ngx_fm),
                                      mem_read32(ctx, ngx_gd + 92u + 4u * ngx_fm)));
```

The halfword conversion puts the two count bytes into guest order. The opcode’s low three bits choose one of eight formats. With format two, the three attribute-table addresses are at offsets 36, 68 and 100 from the GX data pointer. The two descriptor offsets remain 20 and 24.

The Sagas values in this template describe the worked executable. In a new port the generator substitutes the target profile’s address and register-relative layout. A raw copy of these constants across games would silently select the wrong data.

_Follow the result to page 71. The routine has enough information to predict the total expected vertex length. The subsequent stores still have to supply those bytes._

Records  ·  [N10](#ref-N10) · [A18](#ref-A18) · [A27](#ref-A27)

<a id="p157"></a>

### Check the command shape in the buffer

*Print page 157*

**A recognized sequence has to stay recognizable when its data values change. The generator below produces the expression that decides whether a static record path can run.**

[Static GX lowering · guard and readiness expression](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18e.py#L110-L122)

```python
def guard(cmds, buf):
    g = []
    for kind, o, x in cmds:
        if kind == 'nop':
            g += [f'{buf}[{o + k}] == 0x00u' for k in range(x)]
        elif kind == 'xf':
            g += [f'{buf}[{o}] == 0x10u', f'(ngx__be32({buf} + {o + 1}u) >> 16) == {x - 1}u']
        else:
            g.append(f'{buf}[{o}] == 0x{kind:02X}u')
    return ' && '.join(g)


READY = 'sagas_gp_n == 0u && !nimbus_gx_draw_open && !nimbus_gx_draw_raw'
```

For a no-op span, every byte in the proposed span must be zero. For an XF load, the first byte must be `0x10` and the high half of the following word must equal the predicted word count minus one. The ordinary fixed-length command case checks its opcode.

The readiness expression imposes an independent rule. A correctly shaped block can still belong to the tail of a command that began earlier. If prior bytes remain or a draw is open, this specialized path has no authority to reinterpret the block as a fresh command.

> **Change a single byte**  
> For a predicted three-word XF load the encoded count is two. Change that value to one and leave the opcode untouched. The shape check must decline the specialization.

Records  ·  [N11](#ref-N11) · [A18](#ref-A18)

<a id="p158"></a>

### The generated-callee thunk

*Print page 158*

**A thunk can cache the resolution decision without caching whether the current invocation has enough budget to run. Compare the first two tests in this emitted C body.**

[DL2 · generated-destination C template](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18h.py#L88-L101)

```c
static inline __attribute__((always_inline)) int sagas_dct_gen(CPUState* ctx, u32 target, void (*fn)(CPUState*), u32 ret, sagas_dc_site_t* s) {
    if (__builtin_expect(s->ver == sagas_dc_ver && s->h == (SDC_GEN << 16), 1)) {
        if (sagas_dc_depth >= SAGAS_DC_MAX_DEPTH || ctx->downcount <= -(s64)SAGAS_DC_BUDGET) return 0;
        s64 before = ctx->downcount;
        ctx->downcount = 0;                /* the callee's loops get their own slice, as from the dispatcher */
        sagas_dc_depth++;
        if (sagas_dc_hook) sagas_dc_hook(ctx, target);
        fn(ctx);
        sagas_dc_depth--;
        ctx->downcount += before;
        return ctx->pc == ret && !ctx->exception && ctx->downcount > -(s64)SAGAS_DC_BUDGET;
    }
    return sagas_dc_try_cold(ctx, target, fn, ret, s);
}
```

An up-to-date version and a generated verdict allow the fast branch. The live depth and cycle limits still have to pass. The saved counter is restored by addition after the call. That detail matters when a nested callee consumes cycles.

A successful C return is followed by three tests. The guest must have reached the expected return address. No exception may be pending. The combined downcount must still permit continuation. Otherwise the caller has to leave its fast route with an accurate guest state.

_The optional hook before the call sees the target. A host integration must make its observers visible on the direct path as well as the dispatcher path._

Records  ·  [N12](#ref-N12) · [A13](#ref-A13)

<a id="p159"></a>

### What happens when an adapter says no

*Print page 159*

**The next fragment is the hot branch for an adapted destination. Compare its call expression with the direct call to the generated body on the previous page.**

[DL2 · matched-destination branch in the C template](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18h.py#L111-L122)

```c
            if (sagas_dc_depth >= SAGAS_DC_MAX_DEPTH || ctx->downcount <= -(s64)SAGAS_DC_BUDGET) return 0;
            if ((hyword & 0x8000u) && hy_depth >= 8) return 0;
            s64 before = ctx->downcount;
            ctx->downcount = 0;
            sagas_dc_depth++;
            ctx->pc = target;
            int ran = hyfn(ctx) || sagas_dispatch(ctx, target);
            sagas_dc_depth--;
            ctx->downcount += before;
            if (!ran) { ctx->pc = target; return 0; }
            return ctx->pc == ret && !ctx->exception && ctx->downcount > -(s64)SAGAS_DC_BUDGET;
        }
```

If `hyfn` returns true, C’s short-circuit rule skips the second operand. If it declines, the dispatcher receives the same target. The guard on bit 15 applies an extra depth check to replacements that make guest calls. A body that cannot observe nested call state can have a cheaper path.

The return value `ran` and the expression at line 121 represent two different facts. The first says some implementation took responsibility for the entry. The second asks whether the outer compiled caller may proceed in place.

> **The dangerous shortcut**  
> Do not combine these facts into a single “success” that blindly skips to the label. A callee may run, charge cycles and then change the guest’s execution destination.

Records  ·  [N12](#ref-N12) · [A13](#ref-A13)

<a id="p160"></a>

### The second cached target

*Print page 160*

**A first entry misses. The code checks whether the other slot contains the requested target under the same table version. A hit swaps the slots.**

[DL3 · replacement text for the indirect cache](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18i.py#L31-L36)

```c
      if (ic->ver == sagas_dc_ver && ic->t2 == target) {
        const u32 h2 = ic->h2; void (*f2)(CPUState*) = ic->f2;
        ic->t2 = ic->t; ic->h2 = ic->h; ic->f2 = ic->f;
        ic->t = target; ic->h = h2; ic->f = f2;
      } else {
        if (ic->ver == sagas_dc_ver) { ic->t2 = ic->t; ic->h2 = ic->h; ic->f2 = ic->f; } else ic->t2 = 0u;   /* 0: no target */
```

Keep the destination address, function pointer and policy word together. A swap that updates the address alone can jump to one routine using the other’s verdict. A table version change invalidates the second slot as well as the first.

On a cold site, walk A, B, A, B with an unchanged table. The first two calls populate the slots. Each of the next two should find its target in the second slot. Then change the version and request A again. The stale cached verdict must no longer be trusted.

The diagram on page 43 displays slot contents schematically. Here the source shows the promotion of a second-slot hit into the first position.

Records  ·  [N13](#ref-N13) · [A13](#ref-A13) · [A18](#ref-A18)

<a id="p161"></a>

### Account for bytes that have no record

*Print page 161*

**Follow the write that owns the next header. The producer asks for more space if either the command cursor is full or there are too few payload words available.**

[Eye of Providence · put and skip](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/include/providence/gx_api.h#L81-L97)

```c
static inline __attribute__((always_inline)) NimbusGxCmd* ngx__put(NimbusGxStream* s, uint32_t type, uint32_t size, uint32_t words) {
  if (s->cmd == s->cmd_end || (uint64_t)(s->pay_end - s->pay) < words) s->need(s, words);
  NimbusGxCmd* c = s->cmd++;
  c->type = (uint16_t)type;
  c->flags = 0;
  c->fifo_delta = s->delta + size;
  c->e = (uint64_t)(s->pay - s->pay_begin);
  s->delta = 0;
  s->fifo_pos += size;
  s->records++;
  return c;
}
static inline __attribute__((always_inline)) void ngx__skip(NimbusGxStream* s, uint32_t size) {
  s->delta += size;
  s->fifo_pos += size;
  s->suppressed++;
}
```

The emitted record takes the pending delta plus its own command size. The command’s payload offset is the difference of two pointers to 32-bit words. The logical position increases by the new command size only.

If the implementation also added the full delta to the position at line 89, it would count the suppressed command twice. In the lab trace that mistake turns 72 into 78. An incorrect first token position exposes the error before a frame reaches the screen.

_This is the public producer implementation used by the field lab. Logging, suppression policy and the receiver’s configuration belong to the particular host under test._

Records  ·  [G1](#ref-G1) · [A19](#ref-A19)

<a id="p162"></a>

### Catch a regression hidden by the mean

*Print page 162*

**Kintoun evaluates search improvements on the same target rows. Before calculating an average, it checks whether any previously exact solution was lost.**

[Engine Lab · membership and regression checks](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/engine_lab.py#L923-L937)

```python
        if live_rep.get("rows_hash") != cand_rep.get("rows_hash"):
            reasons.append("rows_hash mismatch between live and candidate arms")

        n = int(cand_rep.get("functions", 0))
        if n < min_functions:
            reasons.append(f"unseen sample size {n} < required min_functions ({min_functions})")

        lost_unseen = sorted(set(live_rep.get("exact_names") or []) - set(cand_rep.get("exact_names") or []))
        if lost_unseen:
            reasons.append(f"lost exact match(es) on unseen set: {lost_unseen}")

        if solved_live and solved_cand:
            lost_solved = sorted(set(solved_live.get("exact_names") or []) - set(solved_cand.get("exact_names") or []))
            if lost_solved:
                reasons.append(f"lost exact match(es) on already-solved guard set: {lost_solved}")
```

Suppose an older search verifies A, B and C. A candidate verifies B, C, D and E. The total increases by one, but A is in the set difference. This code records the loss. Comparing only the two totals would promote the regression.

There is a parallel with native replacement work. A faster result on a common route does not make a previously working control case disposable. Keep the control, preserve a compact reproducer and inspect the first difference before changing the baseline.

_The following source notes identify the engineering records and pinned public code behind the walkthroughs. Select a listing title in the PDF or reader to open the corresponding lines._

Records  ·  [K4](#ref-K4) · [A03](#ref-A03) · [A28](#ref-A28)

<a id="p163"></a>

### The build on one page

*Print page 163*

![Read the two upper columns as parallel sources of executable work. The lower half is the selected C19B release route. The public Nimbus Lifter exercise begins on page 12.](figures/buildmap.svg)

*Read the two upper columns as parallel sources of executable work. The lower half is the selected C19B release route. The public Nimbus Lifter exercise begins on page 12.*

Records  ·  [A12](#ref-A12) · [A13](#ref-A13) · [A18](#ref-A18) · [A22](#ref-A22) · [A23](#ref-A23) · [A25](#ref-A25)

<a id="p164"></a>

### Runtime on one page

*Print page 164*

![The call bridge and graphics stream solve different problems. Guest state crosses the call boundary. Typed commands and separately owned data cross the thread boundary.](figures/runmap.svg)

*The call bridge and graphics stream solve different problems. Guest state crosses the call boundary. Typed commands and separately owned data cross the thread boundary.*

Records  ·  [A13](#ref-A13) · [A19](#ref-A19) · [A21](#ref-A21) · [A24](#ref-A24) · [G1](#ref-G1)

<a id="p165"></a>

### Desk reference · the machine

*Print page 165*

**These terms describe what must be preserved when a program runs on hardware different from the machine it targeted.**

| Term | Meaning in this volume |
| --- | --- |
| Guest and host | The guest is the program’s expected machine. The host is the physical system executing the port. |
| DOL | A GameCube executable format. A section maps a range of file bytes to guest memory. |
| PC | Program counter. The guest instruction address at which execution continues. |
| GPR | General-purpose register. Integer arguments in the adapters start at r3. |
| FPR and PS1 | Floating-point register and the paired second lane. A single scalar result need not define both lanes. |
| LR and CTR | Link register and count register. Both can participate in indirect control transfers. |
| CR and CR0 | Condition register and its first four-bit field. The first field occupies bits 31 through 28 in the numerical representation. |
| MSR | Machine state register. Its bits govern facilities such as floating-point availability and interrupt enable. |
| FPSCR | Floating-point status and control register. Includes rounding behavior and operation flags. |
| MMIO | Memory-mapped I/O. A load or store accesses a device and can have side effects. |
| Reservation | Guest state associated with a conditional store. A conflicting write can invalidate it. |

_Page 38 shows a complete guest stack frame. Page 40 shows how the bridge uses LR for a synthetic return._

Records  ·  [A12](#ref-A12) · [A13](#ref-A13) · [A21](#ref-A21) · [N15](#ref-N15)

<a id="p166"></a>

### Desk reference · the toolchain

*Print page 166*

**Follow these terms from the program’s original instructions to the code that ships.**

| Term | Meaning in this volume |
| --- | --- |
| Static lift | Translate instructions before running the program. A generated body retains the guest operations and exits. |
| ABI | Application binary interface. The agreement about arguments, results, preserved values and data layout. |
| Adapter | A callable body that converts between the guest’s representation and work expressed in host C. |
| Thunk | A small function that centralizes a call or routing decision. |
| Fiber | A resumable execution context with its own host stack. Several can share one OS thread. |
| IR | Intermediate representation. A compiler can optimize it before selecting target instructions. |
| ELF | Executable and Linkable Format. The volume examines relocatable objects and shared libraries. |
| ThinLTO | A link-time optimization mode using module summaries, selective imports and parallel back ends. |
| PGO | Profile-guided optimization. Execution information informs a subsequent compiler build. |
| LBR | Last branch records. Samples of recent branch history used to help recover binary execution paths. |
| BOLT | LLVM’s post-link binary optimizer. Here it reorganizes a supported linked image using a separate profile. |

_For a reproducible sequence using the lab programs, start on page 117. For the historical compiler and layout profiles, see pages 93–99._

Records  ·  [A09](#ref-A09) · [A12](#ref-A12) · [A13](#ref-A13) · [L1](#ref-L1) · [L2](#ref-L2) · [L3](#ref-L3) · [L4](#ref-L4)

<a id="p167"></a>

### Desk reference · the graphics stream

*Print page 167*

**The CPU can finish constructing a command before the renderer executes it. A record expresses an operation. The position, data dependencies and publication point determine when it takes effect.**

| Term | Meaning in this volume |
| --- | --- |
| GX | The GameCube graphics interface. Many guest routines ultimately write commands through the gather pipe. |
| FIFO | First in, first out. A byte-ordered command path whose logical positions still matter on the typed route. |
| BP | The graphics register command family that includes pixel-state changes, tokens and draw completion. |
| CP | Command processor. Its registers include vertex description, attribute formats and array bases and strides. |
| XF | Transform unit. Matrix loads are a common example of an XF operation. |
| VCD and VAT | Vertex descriptor and vertex attribute table. Together they identify what is carried per vertex and how to read it. |
| Display list | A command block addressed in guest memory. A call to a list has its own logical size. |
| EFB and XFB | Embedded frame buffer and external frame buffer. A display copy writes the image used for presentation. |
| Token | A synchronization value visible to the guest. It has a different role from the call bridge’s synthetic return token. |
| Frame digest | A hash over captured image data under a defined test. Its value depends on the capture method and graphics configuration. |

_The GX exercise uses two identical token writes. Both must remain observable when redundant state writes are suppressed._

Records  ·  [A18](#ref-A18) · [A19](#ref-A19) · [A21](#ref-A21) · [G1](#ref-G1) · [G3](#ref-G3)

## 21. Source notes

<a id="p168"></a>

### Project records   /   A01–A05

*Print page 168*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A01"></a>

**A01 · October 21 development archive**  
Reconstruction, compiler tests, naming, match queue and dated function status. Compare the database with the list of addresses.

<a id="ref-A02"></a>

**A02 · October 19–20 engineering board**  
First fight and timing, rows 33–43. Quarantine, 116 and 170. Dispatch experiments, 284, 290, 297, 321 and 324.

<a id="ref-A03"></a>

**A03 · Search and holdout records**  
Engine experiments, training sets, shared findings and candidate promotions from the October 21 archive.

<a id="ref-A04"></a>

**A04 · First playable configurations**  
Dated port template, first fight at native rate, capture and timing fixes. Distinguish these configurations from the later uncapped runs.

<a id="ref-A05"></a>

**A05 · October 20 paired benchmark**  
Two trials per setting. The data supplement preserves 16 rows derived from 36,561 frame intervals. See early-trials.tsv.

<a id="p169"></a>

### Project records   /   A06–A10

*Print page 169*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A06"></a>

**A06 · Arrival and fight profiles**  
October 20. CPU samples, inclusive paths and leaf costs. Two recorded fights have separate inputs and sampling windows.

<a id="ref-A07"></a>

**A07 · Native family experiments**  
Grouped C, matrix transactions, render-state changes, routing and negative tests. The comparisons carry different scopes.

<a id="ref-A08"></a>

**A08 · Adapter intake and qualification**  
October 21. The 5,835 and 5,910 builds, processor leaves, the world table and the catalog of 524 exceptional entries.

<a id="ref-A09"></a>

**A09 · Code generator notebooks**  
October 21–22. Parent relink, pass order, pure boot, call overhead, CG3 rollback and the C14SB comparison.

<a id="ref-A10"></a>

**A10 · Difference-test results**  
The complete CG5 function list and its precise retry set, followed by sample suites for later passes. Build errors are separate outcomes.

<a id="p170"></a>

### Project records   /   A11–A15

*Print page 170*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A11"></a>

**A11 · Instruction lowering and float transfers**  
October 20 diagnostic probe, DAZ and FTZ checks, and the later mixed IR run. Neither the probe nor an IR selection count measures final game speed.

<a id="ref-A12"></a>

**A12 · LLVM plan and C19B link manifest**  
October 22 snapshot and October 29 build. Address overrides, adapter table, compiler options, link inputs, 307 generated and 160 native records.

<a id="ref-A13"></a>

**A13 · The two-way call bridge**  
DL3 bridge, dispatch and leaf table, the actual upload adapter and its calls into generated code. See functions.tsv for indices.

<a id="ref-A14"></a>

**A14 · DrawGeometry, entry and bone work**  
C15 profile, the guarded entry block, the bone pass, and the harness that compares architectural state and stores.

<a id="ref-A15"></a>

**A15 · C16 and C17 frozen source**  
Read-only snapshots and freeze records. Both compressed archives were checked against the recorded SHA-256 values.

<a id="p171"></a>

### Project records   /   A16–A20

*Print page 171*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A16"></a>

**A16 · The C17 experiments**  
Header transforms, register writeback, field bisection, guarded stores and the independent native variants. Includes negative trials.

<a id="ref-A17"></a>

**A17 · The release races**  
October 24 interleaved race and preliminary October 26 mini results. See race-17.tsv for all 24 observations in the first race.

<a id="ref-A18"></a>

**A18 · Typed command and call-site maps**  
Tables inherited in the C18K tree. The parent is C18I. All 5,966 distinct thunk targets also resolve in the C19B symbol table. See sites.tsv.

<a id="ref-A19"></a>

**A19 · Direct GX checks**  
The H1P and I1P replays cover the short gate, second training route and heavy fight. Includes FIFO accounting and display-list conversion.

<a id="ref-A20"></a>

**A20 · The last plain builds**  
October 28–29 handoffs include the J, K, L and geometry trials. M and N have separate manifests and logs. Compare saved-windows.tsv.

<a id="p172"></a>

### Project records   /   A21–A25

*Print page 172*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A21"></a>

**A21 · Runtime and host**  
Module lookup, event service, switch points, save safety, memory access, dirty pages and the October 30 host rollback.

<a id="ref-A22"></a>

**A22 · Release training recipe**  
The C19B driver reuses the C16 pipeline. Check profile mode, split flag, recordings, and the settings for both training passes.

<a id="ref-A23"></a>

**A23 · BOLT layout and table integrity**  
Sample logs, hot and cold sections, and a fresh read-only check of the C17, C18B and C19B binaries. See layout.tsv.

<a id="ref-A24"></a>

**A24 · C19B architecture and windows**  
October 29 comparison table. The October 27 reference uses a different stack. The surviving C19B log covers the second 1× run.

<a id="ref-A25"></a>

**A25 · Replay and release identity**  
October 31 verification, v2 limitations, and both local Alpha 1.0 Linux packages. Executable sections compared after unpacking.

<a id="p173"></a>

### Project records   /   A26–A30

*Print page 173*

_The archival entries describe dated project evidence. The field lab carries the shareable measurements. Original input images, private logs, game code and binaries remain outside this edition._

<a id="ref-A26"></a>

**A26 · Build register**  
Generator attempts, LLVM compiler records, binary digests and linker reports. Scope and evidence levels are defined in the register.

<a id="ref-A27"></a>

**A27 · Nimbus Lifter on Sagas**  
December range, bind and entry records. The input matches the October executable digest. A translation or entry probe does not prove play.

<a id="ref-A28"></a>

**A28 · Matching tools and lineage**  
TKVX at 97ed315, Kintoun at ab3105e and the tagged releases through 0.8. The early comparison normalizes names and omits documentation strings.

<a id="ref-A29"></a>

**A29 · Reuse across ports**  
Budokai release configuration and the GameCube chain. This evidence belongs to each game and platform separately.

<a id="ref-A30"></a>

**A30 · Timed profiles and diagnostics**  
H1P function samples, the legacy compiler experiment, early names, and the native-module trial before a stable release.

<a id="p174"></a>

### Public sources   /   N1–N7

*Print page 174*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-N1"></a>

**N1 · [Nimbus Lifter · Kit 07](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/README.md)**  
Nimbus-Lifter / README.md

<a id="ref-N2"></a>

**N2 · [PowerPC pipeline driver](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter/powerpc_chain.py)**  
Nimbus-Lifter / tools/nimbus-lifter/powerpc_chain.py

<a id="ref-N3"></a>

**N3 · [Stage A · calls and source batches](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_a.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/stage_a.py

<a id="ref-N4"></a>

**N4 · [Stage B · pass order](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_b.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/stage_b.py

<a id="ref-N5"></a>

**N5 · [Register promotion](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/regalloc.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/regalloc.py

<a id="ref-N6"></a>

**N6 · [Counter promotion](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/dcreg.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/dcreg.py

<a id="ref-N7"></a>

**N7 · [Gather-pipe batching](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/gpbatch.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/gpbatch.py

<a id="p175"></a>

### Public sources   /   N8–N14

*Print page 175*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-N8"></a>

**N8 · [Stage C · stack stores and writers](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_c.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/stage_c.py

<a id="ref-N9"></a>

**N9 · [Stage D · C17 and C18 passes](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_d.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/stage_d.py

<a id="ref-N10"></a>

**N10 · [Direct GX · writer hooks](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18d.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/dgx/mk_c18d.py

<a id="ref-N11"></a>

**N11 · [Direct GX · static records](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18e.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/dgx/mk_c18e.py

<a id="ref-N12"></a>

**N12 · [Per-target thunks](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18h.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/dgx/mk_c18h.py

<a id="ref-N13"></a>

**N13 · [Indirect call policy](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/dgx/mk_c18i.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/dgx/mk_c18i.py

<a id="ref-N14"></a>

**N14 · [Interrupt visibility](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/stage_ee.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/stage_ee.py

<a id="p176"></a>

### Public sources   /   N15–N21

*Print page 176*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-N15"></a>

**N15 · [Runtime state and memory](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/runtime/nimbus-cpu-r2/include/nimbus_cpu.h)**  
Nimbus-Lifter / runtime/nimbus-cpu-r2/include/nimbus_cpu.h

<a id="ref-N16"></a>

**N16 · [The packaged pass inventory](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/PASS-SOURCES.json)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/PASS-SOURCES.json

<a id="ref-N17"></a>

**N17 · [Condition register reconstruction](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/cr0.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/cr0.py

<a id="ref-N18"></a>

**N18 · [Loop budgets](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/loopbudget.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/loopbudget.py

<a id="ref-N19"></a>

**N19 · [Leaf inlining](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/inline.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/inline.py

<a id="ref-N20"></a>

**N20 · [Floating-point paths](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/fpfast.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/fpfast.py

<a id="ref-N21"></a>

**N21 · [Single-precision conversions](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/f32bits.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/f32bits.py

<a id="p177"></a>

### Public sources   /   N22–D6

*Print page 177*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-N22"></a>

**N22 · [Inlined store guards](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/adb48c039193a2c6a28f7df4abcf53e9278c8f44/tools/nimbus-lifter-gc/chain/cg/inlguard.py)**  
Nimbus-Lifter / tools/nimbus-lifter-gc/chain/cg/inlguard.py

<a id="ref-D1"></a>

**D1 · [Sagas address book](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/progress/functions.tsv)**  
dbzsagas-decomp / progress/functions.tsv

<a id="ref-D2"></a>

**D2 · [Compiler archaeology](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/docs/COMPILER.md)**  
dbzsagas-decomp / docs/COMPILER.md

<a id="ref-D3"></a>

**D3 · [MatrixStack / Upload](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/MatrixStack/Upload.c)**  
dbzsagas-decomp / src/MatrixStack/Upload.c

<a id="ref-D4"></a>

**D4 · [World database loader](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/Game/LoadCurrentWorldDatabase.c)**  
dbzsagas-decomp / src/Game/LoadCurrentWorldDatabase.c

<a id="ref-D5"></a>

**D5 · [Task / SwitchContext](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/src/Task/SwitchContext.c)**  
dbzsagas-decomp / src/Task/SwitchContext.c

<a id="ref-D6"></a>

**D6 · [Public tree verification](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/tools/verify.py)**  
dbzsagas-decomp / tools/verify.py

<a id="p178"></a>

### Public sources   /   D7–K6

*Print page 178*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-D7"></a>

**D7 · [Matching progress by class](https://github.com/thebabyhippo303/dbzsagas-decomp/blob/d40cc214503704764ec1889335f4ad4ec3f33573/progress/SUMMARY.md)**  
dbzsagas-decomp / progress/SUMMARY.md

<a id="ref-K1"></a>

**K1 · [Kintoun verifier](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/verify.py)**  
kintoun / src/kintoun/verify.py

<a id="ref-K2"></a>

**K2 · [PowerPC object placement](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/arch/ppc_elf.py)**  
kintoun / src/kintoun/arch/ppc_elf.py

<a id="ref-K3"></a>

**K3 · [Kintoun search runner](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/search/runner.py)**  
kintoun / src/kintoun/search/runner.py

<a id="ref-K4"></a>

**K4 · [Engine Lab](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/src/kintoun/engine_lab.py)**  
kintoun / src/kintoun/engine_lab.py

<a id="ref-K5"></a>

**K5 · [Matching benchmarks](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/docs/BENCHMARKS.md)**  
kintoun / docs/BENCHMARKS.md

<a id="ref-K6"></a>

**K6 · [Kintoun release history](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/CHANGELOG.md)**  
kintoun / CHANGELOG.md

<a id="p179"></a>

### Public sources   /   K7–V1

*Print page 179*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-K7"></a>

**K7 · [Sagas project configuration](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/examples/dbzsagas-decomp/kintoun.toml)**  
kintoun / examples/dbzsagas-decomp/kintoun.toml

<a id="ref-K8"></a>

**K8 · [Queue and search workflows](https://github.com/thebabyhippo303/kintoun/blob/19b88bc28bb1dfee9aeb9bde86f5e33e7fc8203e/docs/WORKFLOWS.md)**  
kintoun / docs/WORKFLOWS.md

<a id="ref-G1"></a>

**G1 · [Eye of Providence · GX API](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/include/providence/gx_api.h)**  
eye-of-providence / include/providence/gx_api.h

<a id="ref-G2"></a>

**G2 · [The typed GX host](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/examples/gx_session_host.c)**  
eye-of-providence / examples/gx_session_host.c

<a id="ref-G3"></a>

**G3 · [Window session contract](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/docs/gx-session.md)**  
eye-of-providence / docs/gx-session.md

<a id="ref-G4"></a>

**G4 · [The raw FIFO host](https://github.com/thebabyhippo303/eye-of-providence/blob/cc2084939dd30b744c3b27dc8c1876ebd26f7693/examples/gx_fifo_host.c)**  
eye-of-providence / examples/gx_fifo_host.c

<a id="ref-V1"></a>

**V1 · [Recomp Survival Guide](https://nimbusrecomp.org/textbook/)**  
Earlier four-console overview.

<a id="p180"></a>

### Public sources   /   V2–L4

*Print page 180*

_Select a source below to open the referenced document. Repository links use a fixed revision. The Markdown edition preserves their full URLs._

<a id="ref-V2"></a>

**V2 · [The PSP Porting Handbook](https://nimbusrecomp.org/psp-handbook/)**  
Five ports as working examples.

<a id="ref-L1"></a>

**L1 · [Clang · profile options](https://clang.llvm.org/docs/UsersManual.html)**  
Instrumentation and context-sensitive profiles.

<a id="ref-L2"></a>

**L2 · [Clang · ThinLTO](https://clang.llvm.org/docs/ThinLTO.html)**  
The summary index and parallel back ends.

<a id="ref-L3"></a>

**L3 · [LLVM · profile data](https://llvm.org/docs/CommandGuide/llvm-profdata.html)**  
Merge profiles and inspect counters.

<a id="ref-L4"></a>

**L4 · [LLVM · BOLT 20](https://github.com/llvm/llvm-project/blob/release/20.x/bolt/README.md)**  
Sampling, conversion and binary layout.

<a id="p181"></a>

### Edition and reuse

*Print page 181*

**TNRP Declassified   /   Volume 03**

The Nimbus Recompilation Project · Animorph Allocations Lab. This volume documents the Sagas PowerPC core, first-party tool development, the October 2026 experiments and the November release. The worked tool path uses the December Nimbus Lifter kit.

#### Reading the evidence

A numbers identify internal engineering records. N, D, K and G point to pinned public sources. L identifies LLVM documentation. V identifies the other books. New C and Python examples are identified as field-lab programs. Any other illustrative code is labeled.

Project records and the code of the published tools have different scopes. Follow each referenced repository’s license and the compiler vendor’s terms. The book does not include game images, proprietary compiler packages, saved games or the historical core libraries.

#### The companion files

The printable book, offline HTML reader and agent-readable Markdown use the same chapter text. The downloadable field lab contains the two C programs, a Python data audit, measurements and registers. No network connection is needed to read the volume. Opening an external source link requires a connection.

> **For the next investigation**  
> Start from a call you can identify and an outcome you can measure. Preserve the input, the source path, the executable identity and the first place two executions disagree.
