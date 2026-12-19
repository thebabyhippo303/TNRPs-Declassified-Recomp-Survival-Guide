# Hybrid Core Architecture · Field lab

This is the exercise set from TNRP Declassified, Volume 03. Use a writable copy of this directory. The datasets contain derived measurements and identifiers. They contain no game bytes or personal save data.

## 1 · Check the evidence tables

Use Python 3.10 or newer. No packages are required.

```sh
python3 audit.py
```

A successful run ends with `PASS   Table consistency only. No guest code ran.` The program recomputes rates using interval totals, groups the October 24 trials and verifies relations between the two registers. It cannot recreate the original game runs.

## 2 · Find the first incorrect state transition

Use a C11 compiler.

```sh
cc -std=c11 -O2 -Wall -Wextra -Werror bridge.c -o bridge
./bridge
```

Expected output is `PASS cases=7056 hits=4896 fallback=2160 yields=5733`. Run the next command separately. Exit status 1 is intentional.

```sh
./bridge --bug
```

The missing charge produces `FAIL budget after 200 src=0 dst=16 slice=1 ref=8 fast=16`. The fixture is an original reduced model. The larger production bridge and its fibers are documented in chapter 6.

## 3 · Check the real GX producer

Get the [pinned Eye of Providence checkout](https://github.com/thebabyhippo303/eye-of-providence/tree/cc2084939dd30b744c3b27dc8c1876ebd26f7693). Point the include path at the directory containing `providence/gx_api.h`. The test exercises the public C header and requires no renderer library.

```sh
EOP=/path/to/eye-of-providence
cc -std=c11 -O2 -Wall -Wextra -Werror \
  -I"$EOP/include" gx_trace.c -o gx_trace
./gx_trace
```

```text
dedup=0 records=9 skipped=0 position=72 tokens=2
dedup=1 records=8 skipped=1 position=72 tokens=2
```

## 4 · Run the profile and layout passes

On x86-64 Linux, install a compatible Clang toolchain with its profiling runtime, llvm-profdata and LLVM BOLT including its instrumentation library. The shell script builds only the small bridge program in a fresh temporary directory. It removes that directory on exit.

```sh
sh layout.sh
```

The default names are `clang-20`, `llvm-profdata-20` and `llvm-bolt`. Override them with `CC`, `PROFDATA` and `BOLT`. A pass requires the plain, compiler-profiled and binary-optimized programs to agree on both the nominal and intentionally incorrect paths. The instrumented version sees the nominal workload. BOLT’s informational counters can vary by version. The test uses instrumentation. The historical C19B binary used hardware branch sampling.

## Tables

| File | How to interpret it |
|---|---|
| `builds.tsv` | 204 named attempts in two main workspaces. The timestamps are local Central times in October 2026. Earlier generator times use a retained module or the surviving log. LLVM times use the first of three preserved native-side compilation records. |
| `identities.tsv` | 103 unique output SHA-256 values from the defined Sagas investigation, through the v3 BOLT link. Eighty-five are binaries with the 9,969 exported guest entries. Eighteen are additional original link hashes. The readable output labels are abbreviated. |
| `gaps.tsv` | Eight ranges. Interpret the addresses as hexadecimal. Include the first byte and exclude the end. |
| `functions.tsv` | Selected original addresses, later public names, byte counts and status, with their zero-based slot if present. A dash leaves the generated path and any internal native work available. |
| `sites.tsv` | The inherited C18 site maps. The 22 note rows do not add transformation sites. A source file can appear in several groups. |
| `early-trials.tsv` | Sixteen 30-second trials after warm-up. The interval column sums the frame times in milliseconds. CPU utilization of 100% corresponds to one logical CPU. |
| `race-17.tsv` | All 24 observations of the three-round C16/C17 and reference comparison. A round ID groups observations. |
| `saved-windows.tsv` | Renderer groups recomputed from surviving logs. Run IDs identify different start times. Compare arms only for compatible experiments. Reported durations are rounded. Filter out the explicitly marked partial 5.8-second GEO v2 fight window for full-window comparisons. |
| `layout.tsv` | BOLT profile file counts, samples and branch entries from converter logs. Summed branch entries can overlap. File bytes include more than code. |

### Evidence labels in the attempt register

- **ELF** means an output file was retained under the named directory.
- **link hash** means the archived linker result contains a full digest.
- **linked** means a stage log explicitly records completion.
- **compile** means the object records were found. The row by itself leaves final linking open.
- **gate failed** records a completed link that subsequently failed a replay check.
- **error** and **partial log** identify a documented error or an interrupted record.

A build may have more than one kind of evidence. A retained library does not imply correctness. A compilation-only row does not mean the link failed. The identity and attempt registers overlap. Do not add their counts.

## Reuse and provenance

The C and Python exercises and the shell procedure were written for this volume. The linked engine, toolchain and game-specific projects retain their own licensing and attribution. See the source notes in the book for the exact public revisions and the scope of each historical record.
