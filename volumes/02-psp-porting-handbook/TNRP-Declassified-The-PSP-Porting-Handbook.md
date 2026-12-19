# TNRP Declassified · The PSP Porting Handbook

*The Nimbus Recompilation Project · Volume 02 · December 2026 · First English edition*

[Illustrated PDF](TNRP-Declassified-The-PSP-Porting-Handbook.pdf) · [Page-turning reader](index.html) · [Field lab](field-lab/README.md)

## In other hands

Could someone else take a static recompilation textbook, a lifter and a renderer, pick a different game and make it respond on Linux?

That was the question behind these five timed projects. The tools had already been used inside The Nimbus Recompilation Project. The next test was to put them in other hands. Different agents took on a new disc and a visible goal. The available references grew as each project left working code behind.

Each project left more than a running program. It left a host, a launcher and a history of decisions that another developer could inspect. A later project could start with working code for a hard problem and spend its time on the next one.

The Survival Guide explains the engineering. This handbook follows the next step through five public repositories. Choose a scene, build a reference and follow the first place your experience differs. The field lab supplies the inputs behind twelve of the published pictures.

## How to use this book

**Use the source links**  Each example points to a frozen GitHub revision. In the PDF, select a source label at the foot of the page. In the reader, open the listing or select the linked file. The Markdown edition preserves the full addresses.

**Keep the two kinds of code separate**  A listing headed by a port abbreviation and a filename comes directly from that revision. Other commands and worked examples were written for this handbook. A plus sign in the PDF margin marks a wrapped line.

**Read the figures**  The game and launcher images come from the public projects. They document particular scenes. A clean counter, a screenshot and a player completing an objective answer different questions.

**Use your own files**  Keep the original game and personal saves outside the build. Use an isolated test folder for experiments. No disc, key, executable, translated game code or savedata is supplied with this book.

**Check the edition**  The chapters describe the revisions listed in the source index. A repository's current branch may change. Use the listed revision to reproduce an example, then compare it with newer work.

## Contents

**Part I · The handoff**

- [1. Start with a scene](#ch-1)
- [2. Take the kit off the shelf](#ch-2)

**Part II · Five working examples**

- [3. Ultimate Ninja Impact](#ch-3)
- [4. Ben 10](#ch-4)
- [5. Ratatouille](#ch-5)
- [6. Wonder Adventure](#ch-6)
- [7. OutRun 2006](#ch-7)

**Part III · Your own build**

- [8. Replay the evidence](#ch-8)
- [9. Start your own port](#ch-9)

<a id="ch-1"></a>

## 1. Start with a scene

### 1.01  The first useful picture

**Two ports can report zero graphics errors. One shows a race. The other can spend the entire run drawing a perfectly valid save prompt.**

![OutRun 2006 / waterfront](images/out/waterfront.png)

![Ben 10 / catacombs](images/ben/catacombs.png)

*Just Drive in OutRun 2006 and the opening of The Catacombs in Ben 10. Each frame came from a native Linux host.*

Picture a car crossing the start line. The speedometer climbs. The camera moves. Traffic appears ahead. A few seconds later, the word “Slipstream” lights up. You can now ask which button accelerated the car, which draw updated the speedometer and why the sky is black.

That is a useful first picture. It gives the next person something specific to reproduce, something to keep working and something to fix.

#### Your first porting decision

Choose one short piece of play that an independent reader can recognize and repeat. Give it a start state, a sequence of inputs, a visible result and a stopping point. Use the closest host in this book to get there. Then replace one assumption at a time.

> **A small assignment**  
> Write a sentence that starts with “From an empty save folder, press…” and ends with what changes on screen. If it ends with “the app runs,” make the test more specific.

**Source**  [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23) · [BEN / README.md  L114-120](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L114-L120)

### 1.02  Five different starting points

**Choose the example that solves the problem in front of you. A game in the same genre can have a very different executable, controller or movie path.**

| Start here | Borrow the pattern for | Check first |
| --- | --- | --- |
| Ultimate Ninja Impact | A small host, priority scheduling, input edges and graphics lists | Does the guest see two taps as two presses? |
| Ben 10 | Adapting that host to another import table and memory layout | Can a profile work when persistence fails? |
| Ratatouille | Timeouts, a mixer, movies and frames copied to video memory | Can a picture change with no new draw list? |
| Wonder Adventure | Disc checks, input recording, Practice and a bounded frame queue | Can a second run reproduce the same landing? |
| OutRun 2006 | A relocatable executable, a missed entry and a layout-specific texture fix | Did discovery discard a real section? |

#### How to use this handbook

Pick a row. Read that game's build page and try its example before copying anything. Follow the source links in the footer to the exact revision. Each lab has a visible checkpoint and a way to interpret failure. The last chapter takes a new port through the decisions you made along the way.

> **What you need**  
> A Linux x86-64 development environment and your own game files for any port you run. You can study all five sets of source, diagrams and screenshots without a disc.

**Source**  [UNI / README.md](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md) · [BEN / README.md](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md) · [RAT / README.md](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md) · [HXH / README.md](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md) · [OUT / README.md](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md)

### 1.03  Follow one frame

**A button press and a picture are separated by several pieces of software. A useful bug report identifies the last piece that did the right thing.**

Input sample → Guest code → System call → Draw list → Picture

**Read the pad**  The host samples a key or controller button. Guest software asks a PSP service for the pad state. If the bit arrives between polls, the player may see no response.

**Execute a guest function**  The lifter has already translated PSP instructions into C. A compiled function updates registers and guest memory. A call into a system service crosses into the host.

**Schedule the work**  A thread can sleep while a file, timer or display event is pending. The host decides when the guest runs again. A stalled clock can look like broken rendering.

**Submit and present**  The graphics engine reads commands and data from guest memory. The host passes a packet to Eye of Providence. A window can show the last picture repeatedly. A movie may write video memory without a new list.

> **Try this diagnosis**  
> A button is visible in the host log. The game ignores it. Check the sample returned to guest code and the next thread wake before editing a shader.

**Source**  [UNI / host/ge.c  L213-263](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L213-L263) · [UNI / host/machine.c  L284-378](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L284-L378) · [UNI / host/hle.c  L1048-1070](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L1048-L1070) · [RAT / host/ge.c  L603-650](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L603-L650)

### 1.04  Where the kit ends

**The useful handoff is a source directory. The host knows when to wake a sleeping thread, where to read a file and how to put pixels in a window.**

Disc image → Executable → C source → Object file → Linux host

| Component | The contract you can inspect |
| --- | --- |
| Nimbus Lifter Kit 07 | Consumes executable code and optional layout information. Produces a tree under `lift/source` that includes code, CPU support and a build recipe. |
| C compiler | Compiles that tree to `lifted.o`. Preserve the executable whose addresses and contents correspond to the translated functions. |
| Hashi | Supplies PSP disc and memory-stick I/O to the hosts here. It does not decide how a particular game names its savedata slots. |
| Eye of Providence | Accepts graphics work produced from the guest's GE lists and memory. Its successful submission count cannot certify the picture. |
| The port | Loads the executable, sets up guest memory, implements services, drives input and sound, and connects the game to the renderer and the window. |

#### Look for three separate artifacts

The executable provides bytes for the guest address space. The compiled object provides native code. The disc supplies the files the game opens later. Losing any one can produce a different failure while the other two still look correct.

**Source**  [UNI / scripts/make_core.sh  L68-76](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/make_core.sh#L68-L76) · [UNI / scripts/build_host.sh](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/build_host.sh) · [UNI / scripts/run.sh  L10-20](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/run.sh#L10-L20) · [UNI / PROVENANCE.md  L20-35](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/PROVENANCE.md#L20-L35)

### 1.05  How the ports taught each other

**Open the histories in both directions. Late changes to an earlier project sometimes contain the best version of a technique developed elsewhere.**

**Ultimate Ninja Impact to Ben 10**  Both hosts use the same name for their Linux executable. Compare the import tables and the fixed-pool calls before assuming the two programs are interchangeable.

**Ben 10 and UNI to Ratatouille**  The earlier scheduler gave the next author a working starting point. Timed waits in the new loader exposed cases that the first ports did not need.

**Ratatouille to Wonder Adventure**  The GTK launcher became the starting point for a disc-aware launcher with separate Practice saves and repeatable inputs.

**Wonder Adventure to OutRun**  OutRun inherited a host and a launcher. Its executable and texture layout still needed their own treatment.

**Back to Ratatouille**  Later commits brought in movie work from OutRun and input work from OutRun and Wonder Adventure. Reuse continued after the first playable revision.

> **A practical rule**  
> Record the source revision you borrowed, the interface you kept, the first change you made and a test that would catch a broken assumption. That note is often worth more to the next developer than a list of features.

**Source**  [BEN / PROVENANCE.md](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/PROVENANCE.md) · [RAT / PROVENANCE.md](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/PROVENANCE.md) · [HXH / PROVENANCE.md](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/PROVENANCE.md) · [OUT / PROVENANCE.md](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/PROVENANCE.md)

<a id="ch-2"></a>

## 2. Take the kit off the shelf

### 2.01  Can it work in other hands?

**Publish a textbook, a compiler and a renderer. Then hand them to someone who has never brought up this game. What can they make run, and what can the next developer reuse?**

Five PSP projects put that question to work. The first developer started a host. The next had source they could run, read and change. Later developers could choose among working implementations. Each left a public starting point. This book hands those starting points to you.

| Template | Developer credit | Milestone in the project record |
| --- | --- | --- |
| Ultimate Ninja Impact | DeepSeek | Initial push at 2 h 36 min 49 s. Public renderer update at 200 min. |
| Ben 10 | DeepSeek | First push at 51 min, reusing the earlier host. |
| Ratatouille | Ember 1.1 | First playable push at about 56 min. Movie, input and audio work continued. |
| Wonder Adventure | Astra 6.3 | Forest at 17 min. Repeatable combat route at 111 min. |
| OutRun 2006 | Sonnet 5.5 | Title at 30 min. A later gallery shows Stage 1. |

The two DeepSeek projects share a recorded USD 6.73 total. Their READMEs apportion it by time. UNI gets 200 of 251 minutes, or USD 5.36. The remaining 51 minutes give Ben 10 an estimate of USD 1.37. Time shares determine these estimates.

> **Read the clocks literally**  
> A first push, a title screen and a battle are different milestones. Someone starting with a host has different work ahead of them. Use the times to find the change that made the next step possible.

**Source**  [UNI / README.md  L118-135](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L118-L135) · [BEN / README.md  L122-126](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L122-L126) · [RAT / README.md  L150-168](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L150-L168) · [HXH / README.md  L119-148](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L119-L148) · [OUT / README.md  L81-91](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L81-L91)

### 2.02  Start with a clean checkout

**Decide which revision will be your reference. Keep the game and your original saves outside it. One clean checkout is much easier to explain than a folder containing three attempts.**

Use the source index at the back to pick a project. This example starts with Ultimate Ninja Impact. Use the local directory names uni, ben, rat, hx and out for the projects in index order. Run the commands in Bash from a new directory with room for the build. Each game chapter uses its own checkout.

**Clone the edition used here**

```bash
owner=https://github.com/thebabyhippo303
git clone "$owner/UNI-PSP-RECOMP-DEEPSEEK1217.git" uni
cd uni
git switch --detach d6352f82107cbd6380ff92b16af9f1977e1d9429
git status --short
```

#### Before you build

The five projects target Linux on x86-64. Start with Git, Bash, Python 3, Clang and the host development headers. The build scripts also use CMake, Make, Ninja and archive tools. For a window you need X11 or XWayland and working Vulkan drivers. The GTK launchers need Python bindings. Check each README for the exact library list.

Use a matching edition of a game you own. Set `DISC` to the absolute path of your image. Unset an old `ISO` variable before switching games. Some wrappers prefer its value over the first argument.

**Inspect your local inputs**

```bash
unset ISO
DISC="/path/to/your/game.iso"
test -r "$DISC" && sha256sum "$DISC"
git rev-parse HEAD
```

**Source**  [UNI / README.md  L16-52](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L16-L52) · [UNI / scripts/run.sh  L4-14](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/run.sh#L4-L14) · [HXH / README.md  L21-40](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L21-L40) · [RAT / README.md  L23-46](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L23-L46)

### 2.03  Make a verified Kit 07

**Host setup can fail before a game has even been opened. Start with a reproducible installation of the tool that emits the C.**

Wonder Adventure ships a useful standalone preparation helper. The public write-up gained a first-use note after the original package manifest was created. This helper knows that specific revision. It checks the public document, stages the expected version in a separate directory and retains the full public README as a second file.

**In a new workspace, beside the five checkouts**

```bash
owner=https://github.com/thebabyhippo303
git clone "$owner/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3.git" hx
git -C hx switch --detach 4881e0261c6a77a202b6637d93f64db2b349929a
mkdir -p kit-stage
NIMBUS_LIFTER=$(python3 hx/scripts/prepare_kit.py "$PWD/kit-stage")
export NIMBUS_LIFTER
"$NIMBUS_LIFTER/nimbus-lift" --verify
wc -l "$NIMBUS_LIFTER/SHA256SUMS"
```

The helper fetches the pinned public Kit 07 when given an empty staging folder. In the editorial check the verifier succeeded against all **215** manifest entries. Every file on the list has to match. The count alone cannot establish that.

> **If the check stops**  
> Keep the failing file and expected digest. First check the selected revision. A different edit deserves a fresh diagnosis. Replacing the expected hash with the observed hash would erase the evidence you need.

**Source**  [HXH / scripts/prepare_kit.py  L11-26](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/prepare_kit.py#L11-L26) · [HXH / scripts/prepare_kit.py  L38-78](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/prepare_kit.py#L38-L78) · [HXH / scripts/setup.sh  L55-72](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/setup.sh#L55-L72)

### 2.04  Select the renderer deliberately

**Each template already carries a build recipe. The right question is which headers, decoder and shared library that recipe expects together.**

| Project | Starting renderer path |
| --- | --- |
| UNI and Ben 10 | Public v0.1.0 source or the compatible release layout. The host builds against GE sources as well as the library. |
| Ratatouille | Its own build script starts from v0.1.0. Check the local decoder selection in its host build. |
| Wonder Adventure | The tagged astra-6.3.1 path includes the frame queue. Its build script also handles a compatible earlier API 3 install. |
| OutRun | Dedicated astra-6.3 checkout. Its build applies the port's PSP texture layout correction to the renderer tree. |

For a new UNI checkout, run the renderer build from the repository root with its own destination. It may fetch and compile substantial dependencies. A prepared compatible tree can be selected instead.

**UNI renderer in a private project directory**

```bash
export EOP_DIR="$PWD/tools/eye-of-providence"
export JOBS=4
scripts/build_eop.sh
```

Hashi provides the host's disc and memory-stick I/O. The setup scripts check for the corresponding static libraries. The final executable also needs the selected renderer library when you start it.

> **Keep the branches separate**  
> Use an independent renderer directory for OutRun. Its script writes a decoder into that checkout. Pointing it at an unrelated build makes the next comparison hard to interpret.

**Source**  [UNI / scripts/build_eop.sh](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/build_eop.sh) · [RAT / scripts/build_host.sh](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/build_host.sh) · [HXH / scripts/build_host.sh](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/build_host.sh) · [OUT / scripts/build_eop.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_eop.sh) · [BEN / scripts/setup.sh](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/scripts/setup.sh)

### 2.05  Name the executable you lifted

**Five discs expose three routes to executable code. The filename alone will not tell you whether relocation or further preparation is needed.**

| Disc | The input the port prepares | What to inspect |
| --- | --- | --- |
| UNI / ULUS10582 | An ELF from the title's executable | The runtime reads the relocated image and also uses two prepared install archives. |
| Ben 10 / ULUS10542 | An ELF through the same preparation path | This title needs neither of UNI's install archives. |
| Ratatouille / ULUS10247 | Plain ELF in BOOT.BIN | The build checks its signature and passes it directly to the lifter. |
| HXH / NPJH50624 | Verified fixed-address ELF | The builder accepts an existing matching image or prepares one locally. |
| OutRun / ULUS10064 | Plain relocatable PRX in BOOT.BIN | The kit places it at the address expected by the host before translation. |

#### Preparation and play

For UNI and Ben 10, PPSSPP runs externally during local input preparation. The Wonder Adventure builder can use it for the same purpose. Ratatouille documents a separate development comparison. OutRun used reference pictures. During native execution these hosts call their compiled game object.

> **A useful inventory**  
> For each title, record the disc ID, source revision, prepared executable digest and load address. A guest program counter becomes meaningful only in the context of the loaded image.

**Source**  [UNI / scripts/make_core.sh](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/make_core.sh) · [BEN / scripts/make_core.sh](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/scripts/make_core.sh) · [RAT / scripts/make_core.sh  L21-41](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/make_core.sh#L21-L41) · [HXH / scripts/make_core.sh  L25-46](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/make_core.sh#L25-L46) · [OUT / scripts/make_core.sh  L26-33](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/make_core.sh#L26-L33)

### 2.06  Build once, launch twice

**First run the wrapper from a terminal. Then open the same installation from the launcher. These two runs expose different mistakes.**

[UNI / scripts/build_all.sh  L4-8](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/build_all.sh#L4-L8)

```bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
"$ROOT/scripts/setup.sh"
"$ROOT/scripts/make_core.sh" "$@"
"$ROOT/scripts/build_host.sh"
```

In a prepared UNI project, use the trusted kit and renderer directories selected earlier. The setup stage obtains its dependencies. Read it before running it. On a new machine allow for downloads, the executable preparation step and native compilation.

**From the UNI checkout**

```bash
scripts/build_all.sh "$DISC"
test -s lift/source/lifted.o
test -x build/nimbus_impact_host
(cd lift/source && sha256sum --check --quiet --strict SOURCE-SHA256SUMS)
scripts/run.sh "$DISC" --scale 2
```

Close the window before opening the launcher. Use **Choose ISO** to select the same image. Check the displayed edition, the chosen scale and the first interactive screen. If the terminal starts and the launcher fails, check the stored image path and the working directory first.

**Launch the GTK front end**

```bash
scripts/launcher.sh
```

> **Keep this distinction**  
> A compiled object answers a build question. A launcher screenshot answers a user-interface question. A recorded response to a button answers a gameplay question. Collect all three when you hand over a port.

**Source**  [UNI / scripts/build_all.sh  L4-8](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/build_all.sh#L4-L8) · [UNI / scripts/run.sh  L4-20](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/run.sh#L4-L20) · [UNI / launcher/launcher.py  L95-118](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/launcher/launcher.py#L95-L118) · [UNI / launcher/launcher.py  L415-432](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/launcher/launcher.py#L415-L432)

### 2.07  What a second developer receives

**The first build is an opportunity to make the next one shorter. The easiest way to see what transfers is to compare two actual source trees.**

From the directory containing your checkouts, compare a function table, a host and a launcher. The first two templates use the same executable name. Look beyond it.

**Compare the two hosts locally**

```bash
diff -u uni/host/host.h ben/host/host.h | less
diff -u uni/host/hle.c ben/host/hle.c | less
cmp uni/host/ge.c ben/host/ge.c
```

`diff` returns status 1 for ordinary differences. `cmp` is quiet when the files match. Trace each difference to a call made by the new title. Which changes alter the way the host responds, and which merely alter the name on a label?

#### Leave a useful handoff

**Start state**  Record the exact source revision, platform, dependencies, disc revision and whether the memory stick was blank.

**Action**  Give a short route, including confirmations that dismiss a dialog. Say whether you drove it live or replayed recorded inputs.

**Result**  Keep a frame from the run, a counter report and one sentence describing what still fails. Another developer should know which behavior to preserve before changing code.

> **Lab 01**  
> Pick one line in the two import tables where an identical service has a different local enum value. Decide whether the number alone is a safe identifier. Chapter 4 shows the answer.

**Source**  [UNI / host/hle_table.h  L1-11](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L1-L11) · [BEN / host/hle_table.h  L1-11](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L1-L11) · [UNI / host/ge.c](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c) · [BEN / host/ge.c](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/ge.c)

### 2.08  Set up the other workspaces

**The source index freezes the exact snapshots. A separate directory for each experiment keeps changes to one renderer or install path from leaking into another.**

The two earlier examples created `uni` and `hx`. Start beside those directories and add the three remaining checkouts. The short revisions below point to the same commits as the full hashes in the source index.

**Complete the reference set**

```bash
owner=https://github.com/thebabyhippo303
git clone "$owner/Ben10-UA-DSF1217.git" ben
git -C ben switch --detach 254a0c1
git clone "$owner/Ratatouille-PSP-Recomp-Ember1.1.git" rat
git -C rat switch --detach 2121b15
git clone "$owner/Outrun-06-PSP-RECOMP-SONNET5.5.git" out
git -C out switch --detach c882a3b
```

#### For Ben 10 and Ratatouille

Use the verified `NIMBUS_LIFTER` path from the earlier setup. From the chosen checkout set `DISC` to the corresponding extracted ISO. A separate renderer path under that project makes it explicit which source tree is in use.

**From ben or rat**

```bash
unset ISO WORK TOOLS_DIR
export EOP_DIR="$PWD/tools/eye-of-providence"
scripts/build_eop.sh
scripts/build_all.sh "$DISC"
scripts/run.sh "$DISC" --scale 2
```

The first command that builds the renderer may take substantial time. A prepared matching checkout is also supported. Ratatouille needs sound and movie development libraries. Read its setup script before accepting its package fallback. Keep a matching library and header set.

**Source**  [BEN / README.md  L16-52](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L16-L52) · [BEN / scripts/build_eop.sh](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/scripts/build_eop.sh) · [RAT / README.md  L27-50](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L27-L50) · [RAT / scripts/setup.sh  L61-79](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/setup.sh#L61-L79)

### 2.09  Keep each renderer with its host

**The two later templates can select a more specific renderer for you. A leftover environment variable can silently defeat that choice.**

For either of the following examples start in a clean pinned checkout, with a verified Kit 07 in `NIMBUS_LIFTER` and your own matching image in `DISC`. The commands clear the alternative paths only inside a subshell. The per-project setup then selects its own renderer.

**Wonder Adventure or OutRun, in its own directory**

```bash
(
  unset ISO WORK TOOLS_DIR EOP_DIR EOP_LIBRARY
  unset HASHI_LIB NIMBUS_LIFTER_PATCHED
  scripts/build_all.sh "$DISC" &&
  scripts/launcher.sh "$DISC"
)
```

| Check | Wonder Adventure | OutRun 2006 |
| --- | --- | --- |
| Disc ID | NPJH-50624 | ULUS-10064 |
| Prepared ELF | `work/NPJH50624.elf` | `work/ULUS10064.elf` |
| Host | `build/hxh_host` | `build/outrun_host` |
| First route to try | Running jump | Just Drive |

The Wonder Adventure helper can stage the pinned public kit on its own. Set a verified kit explicitly for OutRun so its separate local patch starts from a known source. Both build scripts expect their dependencies and allow network access during setup.

> **Switching projects later**  
> Check the selected executable, the actual library loaded by the process and the disc ID in the host log. An old path can be valid on disk and still select the wrong build for the scene you want to test.

**Source**  [HXH / scripts/build_all.sh](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/build_all.sh) · [HXH / scripts/setup.sh  L55-77](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/setup.sh#L55-L77) · [OUT / scripts/build_all.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_all.sh) · [OUT / scripts/setup.sh  L28-60](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/setup.sh#L28-L60) · [OUT / scripts/build_eop.sh  L18-37](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_eop.sh#L18-L37)

<a id="ch-3"></a>

## 3. Ultimate Ninja Impact

### 3.01  One button, end to end

**The first tester received the toolkit and a target. The practical question was how to make a Linux program respond to the same two taps that the player would give a PSP.**

![Ultimate Ninja Impact / ultimate road](images/uni/ultimate-road.png)

![Ultimate Ninja Impact / mission start](images/uni/mission-start.png)

*The Ultimate Road map and the opening of A Test of Strength. The next input will exercise a different part of the game.*

The compiled program understands PSP instructions. It still expects to start a thread, read files, wait for display events and poll the controller. In Ultimate Ninja Impact, four C files do most of the work of giving it those services.

| Read this file | Follow this decision |
| --- | --- |
| `host/main.c` | Which object, executable and memory stick start this run? |
| `host/machine.c` | Which guest thread runs next and how far does time move? |
| `host/hle.c` | Which service receives a call and what does it write back? |
| `host/ge.c` | When does a key become a button, and when does a field become a picture? |

> **First checkpoint**  
> Follow Cross from the keyboard to the PSP pad sample. Then trace the return trip from the game's draw list to a screenshot. Keep those two paths separate when a character fails to move.

**Source**  [UNI / README.md  L90-136](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L90-L136) · [UNI / PROVENANCE.md  L5-20](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/PROVENANCE.md#L5-L20)

### 3.02  Bind code to its data

**A host that loads the correct library can still put the wrong data under the translated code. Inspect both sides of the handoff.**

[UNI / host/machine.c  L68-73](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L68-L73)

```c
int machine_load_program(HostMachine* m) {
  m->mod = nimbus_psp_get_module();
  if (!m->mod) return -1;
  m->prog = m->mod->program();
  return m->prog ? 0 : -1;
}
```

`nimbus_psp_get_module` returns a descriptor linked into the host. The host asks it for the program. Later it uses the entry address and global pointer to initialize the boot thread. This is the code side of the contract.

[UNI / scripts/run.sh  L13-20](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/run.sh#L13-L20)

```bash
exec "$BIN" \
  --elf "$ROOT/lift/media/relocated.elf" \
  --iso "$ISO" \
  --memstick "$WORK/memstick" \
  --decrypted "$WORK/decrypted" \
  --log "$WORK/run.log" \
  --timeout 7200 \
  "$@"
```

The run script supplies the other side. The ELF is the executable image. The ISO provides disc reads. The memory stick holds writable state. The additional directory in this particular host contains locally prepared install files.

#### Read a load like a map

The loader walks program headers. For a loadable segment it zeroes the in-memory range, then copies the bytes present in the file. If 0x180 bytes of file occupy 0x200 bytes of memory, the final 0x80 bytes begin as zero. Copying only the file without clearing that tail leaves old data visible to the program.

> **Before reusing the loader**  
> Check file ranges, segment sizes, arithmetic overflow and destination bounds in your new input path. The later hosts contain additional checks worth comparing.

**Source**  [UNI / host/machine.c  L68-73](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L68-L73) · [UNI / scripts/run.sh  L13-20](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/run.sh#L13-L20) · [UNI / host/machine.c  L75-103](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L75-L103) · [UNI / host/main.c  L101-122](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/main.c#L101-L122) · [RAT / host/machine.c  L79-116](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L79-L116)

### 3.03  Find the first service call

**High-level emulation, or HLE, is the host's implementation of a service the guest asks its system to provide. Trace one result before trying to fill a whole table.**

[UNI / host/hle.c  L450-457](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L450-L457)

```c
int hle_call(NimbusPspCtx* c, uint32_t nid) {
  HostMachine* m = hm(c);
  const HleImport* imp = NULL;
  uint32_t stub = c->pc;
  for (int i = 0; i < kHleImportCount; i++) if (kHleImports[i].stub == stub) { imp = &kHleImports[i]; break; }
  if (!imp) for (int i = 0; i < kHleImportCount; i++) if (kHleImports[i].nid == nid) { imp = &kHleImports[i]; break; }
  if (!imp) { machine_log(m, "[hle] unknown nid %08x at pc %08x\n", nid, stub); c->r[2] = 0; return NIMBUS_PSP_RUN; }
  HleId id = imp->id;
```

The incoming program counter points at an import stub. The table lookup tries that address first. It then tries the numeric identifier, or NID. The selected row contains a library name, a function name and an ID local to this build.

#### Three observations to keep together

**At entry**  Record the guest program counter, the import name, arguments and calling thread. Does the caller pass a pointer to an output buffer?

**At return**  Inspect the result register and the buffer. A successful integer return without the requested bytes can send a caller down the wrong branch.

**At the next event**  Does another thread now have work to do? A return may unblock a wait, deliver a callback or make a frame visible.

> **Read the fallback closely**  
> This revision logs an unknown identifier, writes zero to the result register and resumes execution. For a new port, mark that call unresolved. Seeing the next menu cannot establish that the service worked.

**Source**  [UNI / host/hle.c  L450-457](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L450-L457) · [UNI / host/hle_table.h  L251-258](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L251-L258) · [UNI / host/hle.c  L458-466](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L458-L466)

### 3.04  Predict the next thread

**Suppose two threads are ready. Both have priority 32. A third thread at priority 20 wakes. Which one runs, and what happens when it blocks again?**

[UNI / host/machine.c  L353-360](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L353-L360)

```c
    wake_check(m);
    int alive = 0, pick = -1, best_prio = 0x7fffffff;
    for (int k = 0; k < HOST_MAX_THREADS; k++) {
      int i = (g_cursor + k) % HOST_MAX_THREADS;
      HostThread* t = &m->th[i];
      if (t->used && t->status != TH_DEAD) alive = 1;
      if (t->used && t->status == TH_READY && t->priority < best_prio) { best_prio = t->priority; pick = i; }
    }
```

The scan starts at a rotating cursor. The first ready thread with a strictly lower numerical priority replaces the current selection. Equal numbers leave the earlier choice intact. After choosing a thread the scheduler moves the cursor to the following slot.

The newly ready priority-20 thread wins. Once it blocks, the first ready priority-32 thread encountered from the new cursor wins. This explains a common puzzle. Two identical priority values can still give a repeatable order.

Ready → Select → Run slice → Block → Wake

#### When nothing is ready

If at least one thread is alive, the host finds the next timed event. That may be an audio wait, a delay, a timed semaphore or the next display boundary. It advances the virtual clock and checks again. If no thread is alive, scheduling ends.

> **Lab 02**  
> Sketch three slots with priorities 32, 20 and 32. Start at slot zero. Mark slot one blocked after its first turn. The next pick is slot two when both peers remain ready.

**Source**  [UNI / host/machine.c  L353-360](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L353-L360) · [UNI / host/machine.c  L334-342](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L334-L342) · [UNI / host/machine.c  L361-379](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L361-L379)

### 3.05  Give waiting code a clock

**A PSP thread can wait for a display boundary while the Linux process is still busy. A useful trace records both time scales.**

[UNI / host/hle.c  L1072-1078](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L1072-L1078)

```c
  case H_sceDisplayWaitVblankStart:
  case H_sceDisplayWaitVblankStartCB: {
    if (id == H_sceDisplayWaitVblankStartCB) run_pending_callbacks(m);
    uint64_t f0 = m->fields;
    while (m->fields == f0 && !m->stop) block_thread(m, W_VBLANK, 0, 0, 0, 0);
    RET(0);
  }
```

The display call remembers the current field. The caller sleeps until that field changes or the machine stops. The callback-capable entry also runs pending callbacks. Waking the thread without moving the field simply sends it around the loop again.

[UNI / host/machine.c  L262-266](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L262-L266)

```c
static void process_vblanks(HostMachine* m, uint64_t target_us) {
  while (m->next_vblank_us <= target_us) {
    m->now_us = m->next_vblank_us;
    m->fields++;
    ge_vblank(m);
```

After the graphics step, the host wakes vertical-blank waiters and moves its next deadline forward by 16,667 microseconds. This is a convention of this host. In the windowed path wall-clock pacing is another operation.

| If the log shows | Inspect next |
| --- | --- |
| Same guest PC, same field and time | Whether the running slice returns control to the scheduler |
| New fields, same blocked thread | Its wait object, deadline and wake predicate |
| New fields, identical picture | Whether a new list or a new framebuffer reached presentation |

> **Keep the last lines**  
> The watchdog records fields, virtual microseconds, thread states and guest program counters. Compare two entries before guessing where a freeze began.

**Source**  [UNI / host/hle.c  L1072-1078](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L1072-L1078) · [UNI / host/machine.c  L262-266](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L262-L266) · [UNI / host/machine.c  L267-282](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L267-L282) · [UNI / host/machine.c  L382-416](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L382-L416)

### 3.06  Two taps are four edges

**Jump once. Then press Cross twice quickly. The guest needs to see the release between those taps to recognize a dash.**

![Ultimate Ninja Impact / jump](images/uni/jump.png)

![Ultimate Ninja Impact / ninja dash](images/uni/ninja-dash.png)

*A jump and a dash have different prompts and different motion. Keep both as regression cases.*

The window path maps Z and Space to Cross. A key-down sets the bit and records its time. If the user releases too quickly, the host schedules a release at the 35 millisecond mark. A later input pump clears it. Another press can cancel the pending release.

[UNI / host/ge.c  L247-255](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L247-L255)

```c
    if (!(m->pad_buttons & bit)) return;
    if (now - g_press_at[idx] >= 35) {
      m->pad_buttons &= ~bit;
      g_rel_pending[idx] = 0;
    } else {
      g_rel_pending[idx] = 1;
      g_rel_at[idx] = g_press_at[idx] + 35;
      g_rel_n++;
    }
```

A minimum hold lets a short tap survive a guest poll. Too much hold can turn two presses into one. Log the samples the game actually received. For a two-tap test look for down, up, down and up again. Presses that overlap the hold window can still merge.

> **Why test it twice**  
> An input route supplies field-indexed button masks. The keyboard uses wall time. A successful scripted dash tests the game's response. Try the same gesture in the window to exercise the tap filter.

**Source**  [UNI / host/ge.c  L247-255](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L247-L255) · [UNI / host/ge.c  L259-269](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L259-L269) · [UNI / host/ge.c  L405-412](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L405-L412) · [UNI / host/hle.c  L1052-1063](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle.c#L1052-L1063)

### 3.07  From a list to a window

**Sealing a frame, submitting it and reading back a picture are three separate events. Give each a counter.**

[UNI / host/ge.c  L450-461](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L450-L461)

```c
  if (g->fb_valid) {
    nge_dec_display(g->dec, g->fb_addr & 0x0FFFFFFFu, g->fb_stride, g->fb_psm, m->fields);
  }
  size_t bytes = 0;
  void* frame = nge_dec_seal(g->dec, 0, m->fields, g->frame_seq++, &bytes);
  if (!frame) return;
  int ok = 0;
  if (g->eop) {
    ok = eop_submit(g->eop, frame, bytes);
    if (ok) {
      g->submitted++;
      if (eop_wait(g->eop, 500)) {
```

A guest display list contains commands for the PSP Graphics Engine, shortened to GE. The host supplies memory access to a decoder. At the display boundary it supplies the active framebuffer description, asks for a sealed packet and hands the packet to Eye of Providence.

Submission can succeed before any pixels are ready. Here the host waits, asks the renderer for the dimensions and allocates a buffer if those dimensions changed. A second read fills the buffer. The window code then fits the picture to the window.

#### Diagnose a black rectangle

**No packet**  Check the framebuffer address, stride, format and the list that should have been submitted.

**Packet accepted, no readback**  Check completion, reported dimensions and the result of the second read.

**Good saved picture, bad window**  Inspect scaling, channel order and window presentation. The captured pixels have already narrowed the search.

> **Lab 03**  
> Use F2 with a fixed window size. Compare the internal dimensions with the window dimensions. At 2× the internal target is 960 × 544. Enlarging the window alone cannot establish a higher internal resolution.

**Source**  [UNI / host/ge.c  L450-461](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L450-L461) · [UNI / host/ge.c  L462-493](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L462-L493) · [UNI / host/ge.c  L365-391](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L365-L391) · [UNI / README.md  L75-81](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L75-L81)

### 3.08  Run the first lesson

**From the Ultimate Road map, clear the conversation, use the scroll and open the chest. Follow the new path down to the red mission marker.**

![Ultimate Ninja Impact / launcher](images/uni/launcher.png)

*The GTK launcher for Ultimate Ninja Impact. ISO selection, build state, render scale and window size have separate controls.*

Choose **A Test of Strength**. In the first movement lesson, use Cross for the jump, press it again during a jump for the second stage, then double tap quickly for Ninja Dash. Look for the exercise stamp and the change in the prompt. The published screen sequence ends in training.

> **Field lab**  
> The companion includes separate recordings for the jump and the dash. One stops at field 22,201 and the other at 22,907. Keep the recordings paired with their own image numbers. Chapter 8 gives the command.

> **What remains open**  
> The timed host has silent audio, minimal savedata and incomplete mission transitions. Use the input and scheduling patterns with those limits in mind.

**Source**  [UNI / README.md  L12-27](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L12-L27) · [UNI / README.md  L129-136](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L129-L136) · [UNI / launcher/launcher.py  L415-432](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/launcher/launcher.py#L415-L432)

<a id="ch-4"></a>

## 4. Ben 10

### 4.01  What changed in 51 minutes?

**The quickest way to see the value of a second port is to put the two projects on either side of a diff.**

![Ben 10 / catacombs](images/ben/catacombs.png)

![Ben 10 / transformation](images/ben/transformation.png)

*The Catacombs. Ben enters the room in human form. An Omnitrix selection changes his model and the available actions.*

DeepSeek had the Ultimate Ninja Impact host when it began Cosmic Destruction. The Ben 10 README records a first push at 51 minutes. That milestone included a Linux host, launcher and build scripts. Earlier work on the common host was already available.

#### Inspect the reuse yourself

**Run beside the two pinned repositories**

```bash
git diff --no-index --numstat -- uni/host ben/host
diff -u uni/host/ge.c ben/host/ge.c
```

The entire change in `ge.c` is the title passed to `XStoreName`. The window, packet submission and rendering path carry over. The host service file tells a different story. Across these two revisions, `hle.c` gained 252 lines and lost five.

> **How to read that result**  
> The two repositories capture development snapshots. A line count locates the work. It cannot measure effort or quality. Start at the new service calls and ask which behavior forced each change.

**Source**  [UNI / host/ge.c  L151-155](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L151-L155) · [BEN / host/ge.c  L151-155](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/ge.c#L151-L155) · [BEN / PROVENANCE.md  L5-18](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/PROVENANCE.md#L5-L18) · [BEN / README.md  L114-126](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L114-L126)

### 4.02  An import has three identities

**The service name and NID survive the change of title. The address of its stub and the host's local enum number change.**

[UNI / host/hle_table.h  L254](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L254)

```c
  { 0x08b7560cu, 0x109f50bcu, "IoFileMgrForUser", "sceIoOpen", H_sceIoOpen },
```

[BEN / host/hle_table.h  L464](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L464)

```c
  { 0x08bc7360u, 0x109f50bcu, "IoFileMgrForUser", "sceIoOpen", H_sceIoOpen },
```

| Field | Ultimate Ninja Impact | Ben 10 |
| --- | --- | --- |
| Library | IoFileMgrForUser | IoFileMgrForUser |
| Function | sceIoOpen | sceIoOpen |
| NID | `0x109f50bc` | `0x109f50bc` |
| Guest stub | `0x08b7560c` | `0x08bc7360` |
| Local enum | 16 | 17 |

These are the two rows to compare for Lab 01. The host looks up an import at a guest address and dispatches a local handler. Carry the meaning of `sceIoOpen` across ports. Derive each lookup row from the new executable.

#### A second check

`H_sceCtrlReadBufferPositive` moves from 90 to 91. A copied enum number can select a valid but unrelated service. Trace the first call after regenerating a table. Confirm its library, NID, argument interpretation and result.

> **Lab 04**  
> Look up `sceKernelCreateFpl` in the Ben 10 table. Find the stub address, then follow its symbolic ID into the host. What data will the guest expect back?

**Source**  [UNI / host/hle_table.h  L254](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L254) · [BEN / host/hle_table.h  L464](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L464) · [UNI / host/hle_table.h  L19-19](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L19-L19) · [BEN / host/hle_table.h  L19-19](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L19-L19) · [BEN / host/hle_table.h  L526](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L526)

### 4.03  Protect the end of the image

**A program can load, enter its first thread and crash later because a heap allocation has quietly overwritten its data.**

[BEN / host/machine.c  L97-101](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/machine.c#L97-L101)

```c
    uint8_t* dst = m->fastmem + (vaddr & 0x3FFFFFFFu);
    memset(dst, 0, memsz);
    if (filesz) memcpy(dst, d + off, filesz);
    { uint32_t end = ((vaddr & 0x3FFFFFFFu) + memsz + 0xfffu) & ~0xfffu; if (end > m->heap_next) m->heap_next = end; }
    machine_log(m, "  LOAD v=%08x off=%x filesz=%x memsz=%x\n", vaddr, off, filesz, memsz);
```

The new line in the Ben 10 loader updates the heap cursor. Compute the end of the segment using its memory size, align that address up to a page and take the maximum over the segments. The extra zero-filled bytes at the end belong to the program too.

#### Work it out on paper

Imagine a segment loaded at `0x08810000`. Its file contains `0x1530` bytes. Its memory size is `0x29c0`. The bytes in the file end at `0x08811530`. The live segment runs through the byte before `0x088129c0`. The next page starts at `0x08813000`.

| Candidate start | Result |
| --- | --- |
| `0x08812000` | Still inside the zero-initialized tail |
| `0x08813000` | Past this segment, subject to the other segments and reserved ranges |

The allocation function also aligns its cursor before placing another block. That is a separate requirement from the initial heap floor. Check the loaded ranges, heap and descending stack together.

> **Try a counterexample**  
> Give a later program header a lower address. A cursor set unconditionally to the last header's end can move backward. Taking the maximum preserves the higher end.

**Source**  [BEN / host/machine.c  L97-101](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/machine.c#L97-L101) · [BEN / host/machine.c  L142-162](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/machine.c#L142-L162) · [UNI / host/machine.c  L92-102](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L92-L102)

### 4.04  A pool is a promise

**Creating a fixed-size pool returns an object ID. Allocating from it must place a usable guest address in the caller's output slot.**

[BEN / host/hle.c  L1482-1491](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1482-L1491)

```c
  case H_sceKernelTryAllocateFpl: {
    for (int i = 0; i < 32; i++) if (h_fpl[i].used && h_fpl[i].uid == (int)A0) {
      if (h_fpl[i].next >= h_fpl[i].blocks) RET(0x800201BC);
      uint32_t addr = h_fpl[i].base + h_fpl[i].next * h_fpl[i].block;
      h_fpl[i].next++;
      if (A1) wr32(m, A1, addr);
      RET(0);
    }
    RET(KERR_NOTFOUND);
  }
```

Look up the pool by its UID. If no block remains, the handler returns an error before advancing the index. On success it writes a guest pointer, advances the pool and returns zero. The written address is the result that the game needs to use.

#### Trace a small pool

For an illustrative pool at `0x09000000` with a requested size of 100 bytes, the create handler rounds the stride up to 128. With two blocks the first two successful addresses are `0x09000000` and `0x09000080`. A third attempt takes the exhaustion branch.

> **Limit of the example**  
> These are the semantics visible in this implementation. The shown path advances a cursor. Before reusing it for a title that frees individual blocks, trace its release, reuse and blocking behavior.

> **Answer to Lab 04**  
> The imported stub is `0x08bc7218`. Follow the create call to an object ID, then observe a later allocation writing the address through the second argument.

**Source**  [BEN / host/hle.c  L1482-1491](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1482-L1491) · [BEN / host/hle_table.h  L526](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L526) · [BEN / host/hle.c  L1463-1479](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1463-L1479)

### 4.05  Keep the result after exit

**A thread can finish before the thread that created it asks how it ended. Reclaiming the execution slot must not erase the answer too early.**

[BEN / host/hle.c  L42-45](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L42-L45)

```c
void hle_record_exit(int uid, uint32_t code) {
  for (int i = 0; i < h_exited_n; i++) if (h_exited[i].uid == uid) { h_exited[i].code = code; return; }
  if (h_exited_n < 256) { h_exited[h_exited_n].uid = uid; h_exited[h_exited_n].code = code; h_exited_n++; }
}
```

The host records an exit code under the thread UID. The later query first checks live thread slots. For a dormant thread it returns the stored exit code. For a still-running thread it returns the appropriate status error. If the slot is gone it searches the saved exit records.

[BEN / host/hle.c  L1502-1510](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1502-L1510)

```c
  case H_sceKernelGetThreadExitStatus: {
    /* int sceKernelGetThreadExitStatus(SceUID thid): returns the exit status directly */
    for (int i = 0; i < HOST_MAX_THREADS; i++) if (m->th[i].used && m->th[i].uid == (int)A0) {
      if (m->th[i].status == TH_DEAD) RET(m->th[i].exit_code);
      RET(0x800201A4); /* thread is not dormant */
    }
    for (int i = 0; i < h_exited_n; i++) if (h_exited[i].uid == (int)A0) RET(h_exited[i].code);
    RET(KERR_NOTFOUND);
  }
```

#### Exercise both paths

Create a trace with a worker that returns a distinctive nonzero value. Query once before it exits, once immediately after exit, then once after the slot has been reused. Pair each query with the UID. An address or array index by itself loses the identity you are trying to test.

> **Scope before reuse**  
> The retained table here has 256 entries. A longer-running title that creates many transient workers needs its own lifetime and capacity checks.

**Source**  [BEN / host/hle.c  L42-45](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L42-L45) · [BEN / host/hle.c  L1502-1510](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1502-L1510) · [BEN / host/machine.c  L220-226](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/machine.c#L220-L226) · [BEN / host/hle.c  L37-41](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L37-L41)

### 4.06  Separate the profile from the save

**A player can type a name, start a mission and transform even when the next process cannot load that profile.**

![Ben 10 / heavy strike](images/ben/heavy-strike.png)

![Ben 10 / shell attack](images/ben/shell-attack.png)

*Two alien forms striking in the same corridor. Compare the silhouette, distance travelled and active slot on the selection wheel.*

The recorded path through this build uses **Continue without saving** after the save failure. Create a temporary profile, confirm a name and choose **New Game**. Follow the mission prompts into The Catacombs. Use a direction on the D-pad to select a form.

| Observation | What it establishes |
| --- | --- |
| Name appears in the profile menu | The current process holds the name. |
| A form change updates the model | Input reached the mission and the game responded. |
| A fresh process reads a known slot | Only this additional test can establish persistence for that slot. |

The template implements savedata utility states. A host can advance through those states and still fail to persist a valid file. Keep the warning in a separate test so the failure remains reproducible.

> **Field lab**  
> Use the Ben 10 route in the companion to reproduce the four gallery images from a blank memory stick. Inspect the save error separately. The in-memory route is useful precisely because it lets other work continue.

**Source**  [BEN / README.md  L114-120](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L114-L120) · [BEN / host/hle.c  L1256-1282](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1256-L1282) · [BEN / host/ge.c  L405-412](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/ge.c#L405-L412)

### 4.07  Make the launcher tell the truth

**In Ben 10, “Install data” reads “Not required.” One word in a readiness check can otherwise leave a perfectly usable build stuck behind its Play button.**

![Ben 10 / launcher](images/ben/launcher.png)

*The actual GTK launcher. The port checks the ISO, translated object, executable and renderer separately.*

UNI needs two local install files. Ben 10's disc does not use those archives. Compare the readiness checks and the conditional path in the build script. Both launchers still inspect the existence of the executable and translated object.

The renderer line in this launcher checks a particular release layout. A host linked against a different supported layout may already load its library. When the label and the terminal disagree, compare the path being tested with the path the host actually uses.

> **Reuse the form, check the predicates**  
> List every field in your own launcher. For each one write down the user action that repairs a missing input. Remove conditions belonging exclusively to the donor game.

**Source**  [UNI / launcher/launcher.py  L105-118](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/launcher/launcher.py#L105-L118) · [BEN / launcher/launcher.py  L105-118](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/launcher/launcher.py#L105-L118) · [BEN / launcher/launcher.py  L415-432](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/launcher/launcher.py#L415-L432) · [BEN / scripts/make_core.sh  L77-83](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/scripts/make_core.sh#L77-L83)

<a id="ch-5"></a>

## 5. Ratatouille

### 5.01  The picture changed twice

**A movie frame can change without a graphics list. A graphics list can arrive without a visible change. Ratatouille makes you follow the producer of each picture.**

![Ratatouille / movie disney](images/rat/movie-disney.png)

![Ratatouille / title](images/rat/title.png)

*The opening movie and the title screen use different paths to reach the same window.*

Ember started from the UNI and Ben 10 hosts. The first playable push reached 3D movement in roughly 56 minutes with silent audio. The subsequent work is a particularly useful reading exercise because the project brought back movie and controller code from two later templates.

#### Begin with the easiest input

The USA disc has a plain ELF at `PSP_GAME/SYSDIR/BOOT.BIN`. The build checks its ELF signature and gives it directly to Kit 07. The development notes describe a separate executable cross-check. The ordinary lift needs no external dump for this game.

[RAT / scripts/make_core.sh  L36](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/make_core.sh#L36)

```bash
  "$LIFTER/nimbus-lift" --target psp --input "$WORK/ULUS10247_BOOT.BIN" --out "$ROOT/lift"
```

> **Your target**  
> Open a new game, move Remy and see the camera follow. Keep a movie frame from earlier in the same boot. If the menu works and the movie stays blank, start on the next four pages.

**Source**  [RAT / scripts/make_core.sh  L36](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/make_core.sh#L36) · [RAT / README.md  L121-130](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L121-L130) · [RAT / README.md  L150-168](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L150-L168) · [RAT / PROVENANCE.md  L33-43](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/PROVENANCE.md#L33-L43)

### 5.02  Two kinds of frozen time

**A missing timeout and an endlessly refilled CPU slice can produce the same frozen display. They leave different traces.**

| Look for | Timed wait lost | Slice refilled too early |
| --- | --- | --- |
| Thread state | The loader remains blocked after its deadline | One runnable thread keeps executing |
| Clock | Other events can still move time | The virtual clock stops progressing normally |
| Repair | Include the due time in both event selection and the wake predicate | Return through normal budget expiry at the call boundary |
| Counterexample | An event arrives before the deadline | The function returns with budget remaining |

#### Follow the missed deadline

A guest can wait until a condition becomes true **or** until a timer expires. If the host checks only the condition, a timed wait can become permanent. Inspect both `wake_check` and `next_event_us`. Selecting the correct next time is only useful if the blocked thread becomes eligible there.

[RAT / host/machine.c  L337-342](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L337-L342)

```c
      case W_THREADEND: {
        int alive = 0;
        for (int s = 0; s < HOST_MAX_THREADS; s++) if (m->th[s].used && m->th[s].uid == (int)t->wait_obj && m->th[s].status != TH_DEAD) { alive = 1; break; }
        if (!alive) wake = 1;
        if (!wake && t->wait_until_us && m->now_us >= t->wait_until_us) wake = 1;
        break;
```

> **Lab 05**  
> Set the current guest time to 10,000 microseconds on paper. One worker waits for another thread until 12,000. Vblank comes at 16,667. If nothing signals earlier, select 12,000 and retest the blocked worker. Repeat with no deadline. What changed?

**Source**  [RAT / host/machine.c  L337-342](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L337-L342) · [RAT / host/machine.c  L310-333](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L310-L333) · [RAT / host/machine.c  L367-375](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L367-L375) · [RAT / README.md  L123-128](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L123-L128)

### 5.03  Return the slice

**A loop can give a native dispatcher control thousands of times without once allowing the next guest thread to run.**

In the first host the dispatcher checks its budget at the top of the loop. The Ratatouille bring-up found a second case. A short function can use the last of its allotted work and return. Simply replenishing the budget on the next iteration gives the same guest thread another turn.

[RAT / host/machine.c  L243-248](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L243-L248)

```c
    // Slice exhausted at a function-return boundary: go through the normal
    // expiry path (vblank advance + scheduler swap) instead of silently
    // refilling here. Silent refill starves every other thread and freezes
    // virtual time when a thread spins through repeated small calls
    // (ULUS10247 main thread does exactly this while polling SAS voices).
    if (c->budget <= 0) nimbus_psp_budget_expired(c);
```

[RAT / host/machine.c  L440-449](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L440-L449)

```c
void nimbus_psp_budget_expired(NimbusPspCtx* c) {
  HostMachine* m = (HostMachine*)c->m;
  c->budget = SLICE_BUDGET;
  if (m->stop) { c->budget = 0; return; }
  watchdog_dump(m);
  process_vblanks(m, m->now_us + 1000);
  if (m->stop) { c->budget = 0; return; }
  machine_swap_to_sched(m);
  if (m->stop) c->budget = 0; else c->budget = SLICE_BUDGET;
}
```

In this implementation expiry samples the watchdog, processes 1,000 microseconds of virtual time and yields to the scheduler. Returning to this thread later gives it a new slice. The important observation is the point at which another worker can run.

> **Recheck the symptom**  
> Log the polling thread's PC, another worker's state and the guest clock. If the PC changes but the clock does not, inspect the return path. If time moves and the worker stays blocked past its deadline, inspect the wake condition.

**Source**  [RAT / host/machine.c  L243-248](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L243-L248) · [RAT / host/machine.c  L440-449](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L440-L449) · [UNI / host/machine.c  L210-231](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L210-L231) · [RAT / README.md  L122-127](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L122-L127)

### 5.04  A successful return can be wrong

**A memory service returns success. The game crashes on the next access. Two output pointers tell you more than the return code.**

[RAT / host/hle.c  L1291-1296](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1291-L1296)

```c
  case H_sceKernelVolatileMemTryLock: {
    /* (type, *paddr, *psize) like PPSSPP KernelVolatileMemLock */
    if (A1) wr32(m, A1, 0x08400000u);
    if (A2) wr32(m, A2, 0x00400000u);
    RET(0);
  }
```

Here the first argument identifies the request. The second points to the address slot. The third points to the size slot. The host writes the start of a region through one pointer and the length through the other.

| Slot | Expected value in this port | Meaning |
| --- | --- | --- |
| `A1` points to | `0x08400000` | Beginning of the volatile region |
| `A2` points to | `0x00400000` | Four MiB of addressable space |

The two values are both plausible nonzero integers. Exchange them and the guest starts using the length as a pointer. A test that checks only the return value misses the whole failure.

#### A useful small test

Set each output word to a different marker before the call. Keep one word on either side unchanged. Inspect both returned values and all four guard words. Then follow the first guest load from the returned address.

> **Reuse this habit**  
> For every service with output pointers, record the before and after bytes as well as the return register. Apply the same discipline to audio buffer lengths and save operations.

**Source**  [RAT / host/hle.c  L1291-1296](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1291-L1296) · [RAT / README.md  L122-128](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L122-L128) · [RAT / host/hle.c  L1297-1302](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1297-L1302)

### 5.05  The missing movie

**The game can decide to skip an entire feature based on the answer to an early sizing call.**

The Ratatouille notes trace the skipped movie to a four MiB sizing response. The port now answers with 64 KiB for the movie work area. Keep that allocation separate from the packet ring, which grows with the number of packets.

[RAT / host/mpeg.c  L47-48](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/mpeg.c#L47-L48)

```c
uint32_t mpeg_query_mem_size(void) { return 0x10000u; }
uint32_t mpeg_ring_query_mem_size(uint32_t packets) { return packets * (104u + PKT); }
```

Ring callback → Packet stream → Decode → Guest buffer → Display

The guest supplies sectors through its callback. The host assembles elementary streams and feeds complete units to the decoders. A compressed picture may cross a sector boundary. Preserve partial data across calls. The decoded pixels go back to a guest buffer, where the program controls the copy into video memory.

#### Observe the copy

[RAT / host/hle.c  L1784-1788](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1784-L1788)

```c
    if (n && (dst & 0x3FFFFFFFu) >= 0x04000000u && (dst & 0x3FFFFFFFu) < 0x04200000u) {
      m->vram_fb_dirty = 1;
      m->vram_fb_addr = dst & 0x3FFFFFFFu;
      m->vram_fb_size = n;
    }
```

The copy handler records a dirty range. This is the clue the presentation path needs. It can tell that a guest write touched a displayed page even on a field with no new 3D drawing.

> **Checkpoint**  
> A created movie context proves that initialization ran. Inspect a raw video frame as well. If the movie is still absent, follow the destination address through the next display flip.

**Source**  [RAT / host/mpeg.c  L47-48](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/mpeg.c#L47-L48) · [RAT / host/hle.c  L1784-1788](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1784-L1788) · [RAT / host/hle.c  L1543](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1543) · [RAT / README.md  L128](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L128) · [RAT / host/ge.c  L615-628](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L615-L628)

### 5.06  Decide which pixels to show

**Start with the address of the active framebuffer. Use its physical row stride to find the covered memory interval.**

[RAT / host/ge.c  L615-624](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L615-L624)

```c
    int overlap = 0;
    if (g->fb_valid && m->vram_fb_dirty) {
      int bpp = (g->fb_psm & 3) == 3 ? 4 : 2;
      uint32_t fb_base = g->fb_addr & 0x3FFFFFFFu;
      uint32_t stride_px = g->fb_stride >= 480 ? g->fb_stride : 512;
      uint32_t fb_end = fb_base + stride_px * 272u * (uint32_t)bpp;
      uint32_t d_end = m->vram_fb_addr + m->vram_fb_size;
      overlap = m->vram_fb_addr < fb_end && fb_base < d_end;
    }
    if (overlap && (flipped || !drew) && present_vram_raw(m)) {
```

A 480-pixel-wide image can have a stride of 512 pixels. With 272 rows and four bytes per pixel, the strided footprint is 557,056 bytes. The visible rows contain 522,240 bytes. Each successive row starts 2,048 bytes after the preceding one, even though only 1,920 bytes are visible.

Two half-open ranges overlap when each starts before the other ends. A write starting exactly at the framebuffer end is outside it. The code checks this before selecting the raw framebuffer on a flip or a field with no new draw list.

#### What the next field does

If the guest has supplied movie pixels, present them. If a quiet field has no new picture, the host can present its previous result again. A fresh 3D list still needs the ordinary renderer. Counting window updates alone merges all three cases.

> **A telltale image**  
> If the picture drifts sideways by the same amount every row, compare the visible width with the stride before changing color conversion or shaders.

**Source**  [RAT / host/ge.c  L615-624](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L615-L624) · [RAT / host/ge.c  L530-569](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L530-L569) · [RAT / host/ge.c  L625-666](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/ge.c#L625-L666)

### 5.07  The sound thread is also a clock

**If the host accepts every buffer immediately, the guest can run its audio loop much faster than the device consumes samples.**

[RAT / host/audio.c  L241-247](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/audio.c#L241-L247)

```c
int audio_capture_nb(HostMachine* m, int ch, uint32_t guestBuf, int volL, int volR) {
  audio_ensure(m);
  if (ch < 0 || ch >= AUDIO_CHANNELS_MAX || !guestBuf) return (int)0x8026000Bu;
  if (audio_ch_busy_until(m, ch)) return (int)0x8026000Bu; /* SCE_ERROR_AUDIO_CHANNEL_BUSY */
  audio_capture(m, ch, guestBuf, 1, volL, volR);
  return audio_ch_samples(m, ch);
}
```

On this path a busy channel returns a status the game knows how to handle. The blocking call can wait until the previous buffer is due. The wait participates in the same virtual scheduler as the loader and display.

#### Inside the mixer

A voice has source samples, a pitch, a playback position, an envelope and volumes. The mixer uses a fractional position to select or interpolate a sample. It steps the envelope and accumulates the left, right and effect contributions before writing the output.

[RAT / host/sas.c  L294-303](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/sas.c#L294-L303)

```c
      frac += (uint32_t)pitch;
      int envVal = env_height(&v->env);
      if (envVal < 0) envVal = 0;
      env_step(&v->env);
      envVal = (envVal + (1 << 14)) >> 15;
      sample = (sample * envVal + (1 << 14)) >> 15;
      mix[i * 2] += (sample * v->volumeLeft) >> 12;
      mix[i * 2 + 1] += (sample * v->volumeRight) >> 12;
      send[i * 2] += (sample * v->effectLeft) >> 12;
      send[i * 2 + 1] += (sample * v->effectRight) >> 12;
```

> **Test a quiet channel**  
> Put a known sound on one channel. Record when the next write reports busy and when a blocking write resumes. A zero sample can mean silence, mute, a missing decoder or a voice whose envelope has already ended.

**Source**  [RAT / host/audio.c  L241-247](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/audio.c#L241-L247) · [RAT / host/sas.c  L294-303](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/sas.c#L294-L303) · [RAT / host/hle.c  L1400-1418](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L1400-L1418) · [RAT / host/sas.c  L261-321](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/sas.c#L261-L321)

### 5.08  Keep music, dialogue and effects separate

**A working title tune says very little about the voice bank the program will open several rooms later.**

![Ratatouille / gameplay apartment](images/rat/gameplay-apartment.png)

![Ratatouille / gameplay room2](images/rat/gameplay-room2.png)

*The first apartment and a later room. The visible change of position is useful evidence even with the audio device muted.*

Ratatouille mixes sound-effect voices and plays streamed music. The public record describes another experiment that tested the music, movie audio and samples from voice banks. The sampled voice banks exposed a decoder feature gap even though the music and movie paths succeeded.

| Test | What to keep |
| --- | --- |
| Sound effect | Trigger, active voice, count of samples mixed and a short level trace |
| Music | Start point, loop or seek boundary and duration of output |
| Movie | Picture count, audio packet count and a timing relationship |
| Dialogue | The specific bank, scene and evidence that the game requested it |

> **Reading the result**  
> The reported play route reached the kitchen threshold without loading those voice banks. That leaves a later dialogue question open. Give it a dedicated test that records when the dialogue bank is opened.

**Source**  [RAT / README.md  L128-130](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L128-L130) · [RAT / README.md  L163-168](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L163-L168) · [RAT / PROVENANCE.md  L10-22](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/PROVENANCE.md#L10-L22)

### 5.09  Repeat a room from a blank stick

**The public smoke test packs the important parts of its route into five lines of input.**

[RAT / tests/replay.py  L21-25](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py#L21-L25)

```python
900 CROSS 11
1500 CROSS 11
2100 CROSS 11
2600 CROSS 11
3000 0x0 500 128 40
```

The first column is the display field. The second contains buttons. The third is the hold length. The final line supplies no digital buttons. It holds the analog axes at 128 and 40 for 500 fields. The neutral center is 128 on each axis.

**From the Ratatouille checkout after building**

```bash
python3 tests/replay.py "$DISC"
```

The script creates a temporary test directory, enables movie checks and asks for images at 600, 1200 and 3400 by default. It looks for the requested field count, zero refused submissions, clean graphics counters, a movie creation marker and raw video presentation.

When it finds a slot, the script starts a second process with the same test stick and checks a load-operation marker. In our rerun, that marker passed while the picture at field 3,500 showed the title menu. Verify the restored room and inventory separately.

> **A profile and a checkpoint**  
> A 181-byte profile can exist after New Game. The port's notes keep the full story-slot write and resume round trip open. Record the room, inventory or objective you expect to see after a true resume.

**Source**  [RAT / tests/replay.py  L21-25](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py#L21-L25) · [RAT / tests/replay.py  L29-75](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py#L29-L75) · [RAT / README.md  L130](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L130) · [RAT / host/hle.c  L193-219](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/hle.c#L193-L219)

<a id="ch-6"></a>

## 6. Wonder Adventure

### 6.01  Pass the controller back

**The most revealing point in a replay is the instant it stops. The player should be able to aim, cast and swing using the state the game just built.**

![Wonder Adventure / running jump](images/hx/running-jump.png)

![Wonder Adventure / rod target](images/hx/rod-target.png)

*The running jump at field 8,290 and the rod lock at 9,820. The host can replay the approach and leave the cast to the player.*

The Japanese release of Hunter × Hunter: Wonder Adventure supplies a compact set of tests. A jump depends on timing. A fishing rod depends on analog aim. A fight exercises targeting, animation and damage. A weighted plate gives you a visible result after several minutes of progress.

#### Choose a checkpoint that can fail

“Made it to the forest” is a useful milestone. “The targeting ring turned pink before the cast” is a better regression check. A single image can tell you if the player arrived with the camera looking the wrong way.

**For the player**  Choose **Practice**, then **Fishing rod**. Equip the rod with Down. Press S to aim. Use I, J, K and L to move the reticle. Press S when the ring turns pink.

**For the developer**  Keep the frame just before the cast as well as the result. An image after the landing can hide a targeting error earlier in the sequence.

**Source**  [HXH / tools/routes.py  L21-36](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L21-L36) · [HXH / tools/routes.py  L95-105](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L95-L105) · [HXH / README.md  L75-86](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L75-L86)

### 6.02  Know which disc you opened

**A familiar filename is a poor way to identify an executable. A failed input check is often easier to repair than an unexplained crash at a familiar address.**

The import path handles a plain ISO or a ZIP containing a single ISO. The script checks the expected layout, UMD identifier, executable digest and file extents. It can read cover art directly from the selected disc for the launcher.

ZIP or ISO → Disc checks → Verified ELF → Source tree

#### Separate two checks

The encrypted file on the disc and the executable loaded by the host are different artifacts. The first check establishes the expected release. The second checks the prepared executable before passing its bytes to the lifter.

**Validate the prepared build and launch**

```bash
scripts/build_all.sh "$DISC"
test -s work/NPJH50624.elf
test -s lift/source/lifted.o
scripts/launcher.sh "$DISC"
```

For a prepared, matching executable, the build also accepts `HXH_ELF`. Without one, the setup path arranges a local preparation step. Check which branch ran before documenting which tools your reader will need.

> **Porting exercise**  
> Suppose two disc revisions use the same printed title. Write the first three checks you would make before reusing an input map. Include the executable digest and where its segments land.

**Source**  [HXH / scripts/check_disc.py  L27-89](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/check_disc.py#L27-L89) · [HXH / scripts/check_disc.py  L93-126](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/check_disc.py#L93-L126) · [HXH / scripts/make_core.sh  L25-58](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/make_core.sh#L25-L58) · [HXH / scripts/setup.sh  L29-53](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/setup.sh#L29-L53)

### 6.03  A small change to the graphics path

**Title and menu graphics can work while the first 3D area fails. The display-list control flow used during gameplay is a separate test.**

[HXH / host/ge.c  L554-560](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L554-L560)

```c
  opt.max_cmds_per_run = 1u << 20;
  opt.max_blob_bytes = 96u << 20;
  g->dec = nge_dec_create(&g->mem, &opt);
  if (!g->dec) { machine_fatal(m, "nge_dec_create failed"); return; }
  /* Live execution needs the GE call/return offset stack and SIGNAL semantics. */
  nge_dec_live_lists(g->dec);
  g->pool = nge_frame_pool_create(2);
```

The port selects live list handling. The comment names two details that matter when a game builds and executes lists in memory. A call has to return with the right offset state, and a signal can change what happens next. A prearranged set of commands can miss those transitions.

#### Debug in order

**Memory**  Check that the command address and the memory visible through the decoder callback refer to the same guest bytes.

**Control flow**  Record the last call target, saved return location and offset. Check the first command after returning. Compare the relevant signals with the game's next action.

**Packet**  After the decoder reaches the intended end, inspect the submission and readback. Keep the failing field, its predecessor and the first good field after the fix.

The public history records the title at ten minutes and the forest at seventeen. The two checkpoints exercise different paths. Keep them both when changing list handling.

> **Lab 06**  
> Find `nge_dec_live_lists` in this host and the decoder initialization in UNI. Identify the setting you would test if only nested gameplay lists fail.

**Source**  [HXH / host/ge.c  L554-560](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L554-L560) · [HXH / README.md  L119-129](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L119-L129) · [HXH / host/ge.c  L129-154](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L129-L154) · [UNI / host/ge.c  L413-436](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L413-L436)

### 6.04  Write down the player's actions

**A recording smaller than a screenshot can reproduce a trip through a level, provided both runs begin in the same state.**

[HXH / tools/routes.py  L3-6](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L3-L6)

```python
TITLE = ["150-160:CIRCLE", "1450-1460:START"]
NEW = TITLE + ["1600-1610:UP", "1730-1740:CIRCLE", "1930-1940:CIRCLE",
               "2190-2200:LEFT", "2300-2315:CIRCLE"]
CONTINUE = TITLE + ["1700-1710:CIRCLE", "2050-2060:CIRCLE", "2300-2310:CIRCLE"]
```

These are inline route intervals. Each pair includes both ends. A press from 150 through 160 lasts eleven fields. The host also reads a text format that stores the starting field followed by the button state and the length. A leading plus on the first number measures from the previous event's start.

**The same two title events as a text file**

```text
150 CIRCLE 11
+1300 START 11
```

An analog sample can include two more numbers. With no buttons, `0x0 12 128 40` after a start field holds the stick above center for twelve fields. The neutral value on each axis is 128.

**Record with a fresh stick, then replay with another**

```bash
run=$(mktemp -d)
scripts/run.sh "$DISC" --memstick "$run/one" \
  --record-input "$run/path.input" --log "$run/one.log"
scripts/run.sh "$DISC" --memstick "$run/two" \
  --input "$run/path.input" --log "$run/two.log"
```

> **Start fairly**  
> Choose New Game on the first run. A route beginning on Continue expects a matching save. Keep the initial memory stick as part of the experiment.

**Source**  [HXH / tools/routes.py  L3-6](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L3-L6) · [HXH / host/input.c  L87-127](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/input.c#L87-L127) · [HXH / host/input.c  L132-160](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/input.c#L132-L160) · [HXH / README.md  L86-90](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L86-L90)

### 6.05  Give a save a second life

**A save indicator tells you the game tried. The next process has to prove what was stored.**

New Game → Save A → Overwrite B → Reopen → Compare

The test starts from a separate memory stick. Its first slot must contain 17,408 bytes and the expected nickname. The second run changes the nickname. The test compares the retained backup with the complete first file, then opens Continue in another process and checks the loaded size and the slot again.

[HXH / tests/replay.py  L64-73](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L64-L73)

```python
    run(iso, out, "story", route, fields, shots, "--nickname", "アストラ")
    slot = out / "test/memstick/SAVEDATA/NPJH50624DAT0/DATA.BIN"
    initial = slot.read_bytes()
    if len(initial) != 17408 or "アストラ".encode("utf-16le") not in initial:
        raise SystemExit("Unexpected save size or missing nickname")
    run(iso, out, "overwrite", NEW, 2720, [2530], "--nickname", "Astra")
    if slot.with_suffix(".BIN.bak").read_bytes() != initial:
        raise SystemExit("Previous slot did not survive the overwrite")
    before = slot.read_bytes()
    if len(before) != 17408 or "Astra".encode("utf-16le") not in before:
```

#### Why keep the previous bytes?

A second save the same length as the first can still contain the wrong profile. A backup can exist and still point at the wrong generation. The nickname distinguishes old from new. A byte comparison establishes which one survived.

> **Filesystem assumption**  
> The backup test needs hard links. Choose a test location that supports them. If a check fails, preserve the temporary folder printed by the script. Keep personal saves outside the experiment.

**Source**  [HXH / tests/replay.py  L64-73](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L64-L73) · [HXH / tests/replay.py  L74-79](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L74-L79) · [HXH / host/hle.c  L184-216](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/hle.c#L184-L216) · [HXH / README.md  L70-78](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L70-L78)

### 6.06  Hand a lesson back to the player

**Practice reconstructs a scene by running the original inputs, with a separate save root and less drawing during the approach.**

[HXH / tools/routes.py  L108-117](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L108-L117)

```python
def until(route, stop):
    events = []
    for event in route:
        interval, buttons = event.split(":")
        start, end = map(int, interval.split("-"))
        if start < stop:
            events.append(f"{start}-{min(stop-1, end)}:{buttons}")
    # Reserve the final field even if the last action ended early.
    events.append(f"{stop-1}:0x0")
    return ";".join(events)
```

This small helper stops each interval before the first live field. The last neutral event reserves the boundary even when the last useful button was released much earlier. That matters when the host decides the next sample belongs to the player.

| Handoff | Field | First independent action |
| --- | --- | --- |
| Running jump | 8,150 | Align with the ledge and jump. |
| Fishing rod | 9,570 | Equip the rod and seek the pink lock. |
| First fight | 15,100 | Lock on before attacking. |
| After the fight | 19,040 | Walk through the open gate toward the crate. |

The host continues CPU execution and memory transfers during the approach. It resumes drawing shortly before control changes hands. The public run reported all eight 1× handoff images equal to the fully drawn references. At 2× the post-fight start fell from 98.2 seconds to 46.6 seconds on the test laptop.

> **Lab 07**  
> Run `python3 tests/practice.py "$DISC" --lesson 3`. Check the saved frame and the reported handoff. Then actually aim the rod from Practice. The second test catches a controller that stays locked to the replay.

**Source**  [HXH / tools/routes.py  L108-117](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L108-L117) · [HXH / tests/practice.py  L26-65](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/practice.py#L26-L65) · [HXH / tools/routes.py  L95-105](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L95-L105) · [HXH / README.md  L142-148](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L142-L148)

### 6.07  Overlap work without losing a frame

**A queued renderer creates an easy mistake. Ask for field 8,290 and the most recent completed picture may still belong to 8,289.**

[HXH / host/ge.c  L751-760](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L751-L760)

```c
  int has_source = g->valid_picture || (g->queue.outstanding && g->queue.job.visible);
  if (has_source && !m->force_refresh && !flipped && repeat) {
    g->display_repeats++;
    nge_frame_pool_release(g->pool,frame);
    collect_frame(m,0);
  } else {
    collect_frame(m,1);
    if (m->stop) { nge_frame_pool_release(g->pool,frame); return; }
    start_frame(m,frame,bytes);
  }
```

A repeat is eligible for reuse only when a valid picture exists or a visible job is pending, a forced refresh is off and the display did not flip. Otherwise the host finishes the outstanding work before handing the next packet to the queue.

[HXH / host/ge.c  L761-766](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L761-L766)

```c
  // A screenshot or stats boundary must include the requested field.
  int exact = (m->max_frames && (uint64_t)m->max_frames == m->fields) ||
      (m->stats_from && (m->stats_from == m->fields ||
        (g->stats_ns && m->fields - g->stats_fields >= 300)));
  for (int k=0; k<m->shot_n; ++k) exact |= m->shot_frames[k] == m->fields;
  if (exact) collect_frame(m,1);
```

The second check is the important one for a book made from real gameplay. A requested screenshot, final frame or measurement boundary needs the result for that point in the run. The host collects it before exporting the image.

> **Test the boundary**  
> Capture the moment the rod locks, then the swing. Compare a synchronous run with a queued run using the same input and resolution. A one-field lag can disappear if you compare only a still menu.

**Source**  [HXH / host/ge.c  L751-760](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L751-L760) · [HXH / host/ge.c  L761-766](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L761-L766) · [HXH / host/ge.c  L79-123](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L79-L123) · [HXH / README.md  L102-117](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L102-L117)

### 6.08  Count new pictures

**The game can present at about 60 fields per second and draw around 30 new pictures per second. State which rate you measured.**

The combat benchmark uses fields 15,121 through 19,020. That gives 3,900 display fields, thirteen consecutive windows of 300 fields and 1,950 fields containing new game draws. The recorded window was 1280 × 720. The 4× internal target was 1920 × 1088.

| Recorded host path | Mean draw FPS | Slowest 300 fields |
| --- | --- | --- |
| 1× synchronous | 29.93 | 29.41 |
| 4× synchronous | 26.32 | 22.18 |
| 4× queue prototype | 29.75 | 28.98 |
| 4× shared queue | 29.96 | 29.65 |

**Same route on the two presentation paths**

```bash
python3 tests/benchmark.py "$DISC" --combat --scale 4 --sync-video
python3 tests/benchmark.py "$DISC" --combat --scale 4
```

Compute mean draw FPS as total drawing fields divided by total elapsed seconds. The test checks contiguous intervals, actual readback dimensions, expected draw count and renderer errors. The published numbers came from the test laptop. Your hardware and driver may differ.

> **Reading the change**  
> The difference between 26.32 and 29.96 is 3.64 new pictures per second. The slowest window gained 7.47. Compare that window's images as carefully as the mean.

**Source**  [HXH / tests/benchmark.py  L24-49](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/benchmark.py#L24-L49) · [HXH / tests/benchmark.py  L50-74](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/benchmark.py#L50-L74) · [HXH / README.md  L106-117](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L106-L117)

### 6.09  The gate and the crate

**A battle ends. A gate drops. A crate moves. Each transition leaves a better test than a screenshot of the room after everything is over.**

![Wonder Adventure / first battle](images/hx/first-battle.png)

![Wonder Adventure / weighted switch](images/hx/weighted-switch.png)

*A strike during the first encounter and the crate reaching the weighted switch. Both came from the Linux port at 2× resolution.*

**Recreate the route from a new test save**

```bash
python3 tests/replay.py "$DISC" --crate
```

| Field | What to inspect |
| --- | --- |
| 15,380 | The first enemy and the attack effect |
| 18,690 | The gate beginning to open after the second encounter |
| 18,960 | The combat confirmation |
| 20,900 | The crate on the weighted plate |
| 21,160 | The new branch exposed as the stone lowers |

The longer route goes through both battles. The script checks counters, capture presence, overwrite, backup and Continue. It leaves the visual judgment to you. If the attack appears but the gate never opens, narrow the comparison to the interval between them.

**Source**  [HXH / tests/replay.py  L43-79](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L43-L79) · [HXH / tools/routes.py  L76-92](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L76-L92) · [HXH / README.md  L78-84](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L78-L84)

<a id="ch-7"></a>

## 7. OutRun 2006

### 7.01  Get a car onto the road

**A logo, a title screen, a working menu and a moving car exercise different parts of the port. Each makes a useful test when you know what it establishes.**

![OutRun 2006 / countdown](images/out/countdown.png)

![OutRun 2006 / start line](images/out/start-line.png)

*The Just Drive countdown and the start signal, from the public OutRun 2006 host at 2× internal resolution.*

The US disc has a plain relocatable executable. The port uses the kit's relocator, supplies a small discovery profile, corrects a texture layout and hands semaphore units to specific waiters. These changes solve different failures. Work through them in order.

| Symptom | First question |
| --- | --- |
| Branch into an unknown region | Was the destination classified as executable after relocation? |
| Logo contains recognizable shapes but wrong colors | Where do the compressed block's indices and color endpoints begin? |
| One worker runs while another waits | Who received the last semaphore grant? |
| Save warning before the menu | Can you reach a race on an isolated no-save route? |

> **A precise finish line**  
> For this chapter, start Just Drive and accelerate into traffic. The screenshots establish part of Stage 1. The gallery records a black sky and overbright areas. A whole race and a save reload are separate tests.

**Source**  [OUT / README.md  L5-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L5-L23) · [OUT / PROVENANCE.md  L3-13](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/PROVENANCE.md#L3-L13)

### 7.02  A filename is a hint

**The supplied archive can carry a ZIP extension while holding a 7z stream. The input checker looks at its first bytes.**

[OUT / scripts/check_disc.py  L108-115](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/check_disc.py#L108-L115)

```python
def archive_kind(path):
    with path.open("rb") as f:
        head = f.read(6)
    if head == SEVENZ_MAGIC:
        return "7z"
    if head[:4] in ZIP_MAGIC:
        return "zip"
    return None
```

The checker lists the container, expects a single ISO and stages a known destination. If a different disc is already there, the checker stops. An extracted ISO gives you an unambiguous path for a second build.

#### From the disc to the guest address

OutRun's `BOOT.BIN` is a relocatable PSP module, often called a PRX. The loader needs the addresses that the translated functions expect. The builder extracts the boot image and asks the kit to relocate it to `0x08804000`, then verifies the result against the expected image digest.

[OUT / scripts/make_core.sh  L26-31](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/make_core.sh#L26-L31)

```bash
  # BOOT.BIN is a plain relocatable PRX. The kit's own relocator places it at the fixed base 0x08804000.
  echo 'Relocating BOOT.BIN with the Nimbus Lifter kit'
  python3 -IB scripts/check_disc.py "$ISO" --extract-boot "$WORK/ULUS10064_BOOT.BIN" >/dev/null
  python3 -I "$LIFTER/tools/nimbus-lifter-psp/prx_reloc.py" "$WORK/ULUS10064_BOOT.BIN" "$stage/ULUS10064.elf" >/dev/null
  check_elf "$stage/ULUS10064.elf" || { echo 'Unsupported executable revision. Expected the US ULUS-10064 release.' >&2; exit 1; }
  mv -f -- "$stage/ULUS10064.elf" "$ELF"
```

> **Keep the addresses together**  
> A missing entry observed after relocation is a guest virtual address. File offsets describe positions in the container. Record the section mapping before attempting to compare them.

**Source**  [OUT / scripts/check_disc.py  L108-115](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/check_disc.py#L108-L115) · [OUT / scripts/make_core.sh  L26-31](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/make_core.sh#L26-L31) · [OUT / scripts/check_disc.py  L146-175](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/check_disc.py#L146-L175) · [OUT / PROVENANCE.md  L7-21](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/PROVENANCE.md#L7-L21)

### 7.03  Find the piece discovery dropped

**The runtime requests an entry at `0x08a019e0`. Adding an entry point alone is useless if the containing section has already been excluded.**

The port's patch records a specific failure. Import stubs occupy a range with a piece of real executable code inside it. A broad range check classified that piece along with the stubs. The corrected filter also checks the section name for the `.sceStub` prefix.

Stub section → Real code → Stub section

[OUT / lifter/profile.json](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/lifter/profile.json)

```json
{
  "schema": 1,
  "target": "psp",
  "id": "ULUS10064",
  "options": {
    "reg_cache": true,
    "vfpu_inline": true,
    "seeds": ["seeds.tsv"]
  }
}
```

The profile lists a seed table. The table identifies the actual entry in the main executable. One change keeps the section visible. The other supplies a starting point inside it. Neither step requires the generic compiler to recognize a game by name.

> **Reuse the method**  
> When a new port stops, pair the destination with the caller's return address. Check that the bytes are code in the active image. Inspect the section filters. Only then decide whether an extra seed is appropriate. Leave unrelated addresses out.

**Source**  [OUT / lifter/profile.json](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/lifter/profile.json) · [OUT / lifter/seeds.tsv  L1-2](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/lifter/seeds.tsv#L1-L2) · [OUT / lifter/kit07-code-inside-stub-range.patch  L4-13](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/lifter/kit07-code-inside-stub-range.patch#L4-L13) · [OUT / tools/seeds_from_log.py  L14-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/tools/seeds_from_log.py#L14-L23)

### 7.04  Keep the patch with the port

**A narrow source change is easier to reason about when the original kit is still available for comparison.**

The OutRun checkout contains the patch, profile and seed record. Its build prepares a separate copy of the selected kit in `work/kit`. The patch is applied there. The original tool remains available for other ports. The adjusted manifest describes that copy.

[OUT / scripts/relift.sh  L5-9](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/relift.sh#L5-L9)

```bash
LIFTER="${NIMBUS_LIFTER_PATCHED:-$ROOT/work/kit}"
scripts/patch_kit.sh
rm -rf lift.new
"$LIFTER/nimbus-lift" --profile lifter/profile.json --input work/ULUS10064.elf --out lift.new --units 64 2>&1 | tail -3
(cd lift.new/source && sha256sum --check --quiet --strict SOURCE-SHA256SUMS && make -s -j"${JOBS:-$(nproc)}" CC="${CC:-clang-20}")
```

Look at the order. Build a candidate source tree, verify the emitted source, compile it, then promote the completed tree. A stale patched directory can also survive a change to the checkout. Inspect the `.patched` shortcut in the helper before drawing conclusions from a rebuild.

| Translation record | Functions | Instructions |
| --- | --- | --- |
| First lift in the public chronology | 7,865 | 541,182 |
| Later local lift used for the gallery | 7,866 | 541,244 |
| Difference | +1 | +62 |

The second row comes from the local `lift/result.json`. The difference gives you a location to investigate. The counts alone do not establish which instructions appeared or why. Compare the actual entry list and section decisions before assigning a cause.

> **Lab 08**  
> Read the three inputs included in the port-specific part of the reuse key. Change a seed on paper. Which path needs a new translation, and which renderer build can stay?

**Source**  [OUT / scripts/relift.sh  L5-9](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/relift.sh#L5-L9) · [OUT / README.md  L85-91](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L85-L91) · [OUT / scripts/patch_kit.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/patch_kit.sh) · [OUT / scripts/make_core.sh  L34-42](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/make_core.sh#L34-L42)

### 7.05  Eight bytes can break a logo

**The color block is only eight bytes. Reading the right eight bytes in the wrong order still gives you a rectangle full of plausible pixels.**

| PSP color block | Contents |
| --- | --- |
| Bytes 0 to 3 | Four rows of 2-bit selectors, four texels per row |
| Bytes 4 and 5 | First 5:6:5 endpoint |
| Bytes 6 and 7 | Second 5:6:5 endpoint |

[OUT / host/eop/tex_decode.c  L77-78](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c#L77-L78)

```c
  uint16_t c0, c1; memcpy(&c0, b + 4, 2); memcpy(&c1, b + 6, 2);
  uint32_t p0 = dxt_rgb565(c0), p1 = dxt_rgb565(c1), pal[4]; pal[0] = p0; pal[1] = p1;
```

[OUT / host/eop/tex_decode.c  L87-88](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c#L87-L88)

```c
  uint32_t bits; memcpy(&bits, b, 4);
  for (int i = 0; i < 16; i++) out[i] = pal[(bits >> (2 * i)) & 3];
```

#### Work through one row

Take a first byte of `0xe4`. In binary that is `11100100`. Read two bits at a time from the low end. The first row selects palette entries 0, 1, 2 and 3 in order. Hold the two endpoints fixed and replace the first byte with zero. The first four texels must now select entry zero.

A decoder expecting the endpoints at the beginning would change a color when you intended to change a row of selectors. This miniature test isolates byte layout before the graphics driver ever sees a triangle.

> **Check both consumers**  
> This host and its renderer compile texture code. The renderer helper compares the port's decoder against the private renderer checkout and replaces the destination if needed. Verify both builds before evaluating the logo.

**Source**  [OUT / host/eop/tex_decode.c  L77-78](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c#L77-L78) · [OUT / host/eop/tex_decode.c  L87-88](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c#L87-L88) · [OUT / host/eop/tex_decode.c  L68-89](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c#L68-L89) · [OUT / scripts/build_eop.sh  L21-37](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_eop.sh#L21-L37) · [OUT / scripts/build_host.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_host.sh)

### 7.06  Reserve a wakeup

**Imagine two waiting threads and one available unit. When the first waiter wakes, the unit must still belong to it.**

A semaphore represents a count of available units. The OutRun handler has a fast path for an available count with no earlier waiter. If a request blocks, it records the amount needed and a sequence number. The grant path deducts the units and marks a specific thread ready.

[OUT / host/hle.c  L899-905](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L899-L905)

```c
    if (s->count >= need && !sema_has_waiters(m, uid)) { s->count -= need; RET(0); }
    m->current->sema_granted = 0;
    m->current->wait_seq = ++g_sema_seq;
    block_thread(m, W_SEMA, uid, (uint32_t)need, 0, tmo ? start + tmo : 0);
    if (m->stop) RET(0);
    if (m->current->sema_granted) { m->current->sema_granted = 0; RET(0); }
    RET(KERR_TIMEOUT);
```

[OUT / host/hle.c  L76](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L76)

```c
    s->count -= (int)head->wait_bits; head->sema_granted = 1; head->status = TH_READY; head->wait_kind = W_NONE;
```

Consider a signal that supplies one unit to waiter A. If A merely becomes runnable, a new caller B might take that same unit before A gets a turn. The grant bit makes A's success explicit. The polling path also respects queued waiters.

> **Lab 09**  
> Start with a count of zero. A requests one. A signal adds one and grants it to A. B immediately polls for one. Expected result for this case is a failed poll by B, a successful return by A and a final count of zero.

> **Watch the timeout channel too**  
> The scheduler still handles an expired deadline. On resumption the wait path distinguishes the recorded grant from a timeout. A wakeup alone cannot tell you which happened.

**Source**  [OUT / host/hle.c  L899-905](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L899-L905) · [OUT / host/hle.c  L76](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L76) · [OUT / host/hle.c  L57-82](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L57-L82) · [OUT / host/hle.c  L907-915](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L907-L915) · [OUT / host/machine.c  L313-320](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/machine.c#L313-L320)

### 7.07  The route through the save prompt

**During the gallery run, confirming the highlighted retry option simply returned to the same warning. A single change of direction let the next test begin.**

![OutRun 2006 / waterfront](images/out/waterfront.png)

![OutRun 2006 / slipstream](images/out/slipstream.png)

*The car accelerates around the waterfront. Farther along, traffic and the slipstream cue are visible. The black sky is present in the captured output.*

Use an isolated memory stick. If the warning appears, choose **Continue without saving**. Create a license, leave the default name in place, move down to **Done** and select **Just Drive**. Hold Cross to accelerate. On this host, Z and Space map to Cross.

| Field in the gallery run | Expected scene |
| --- | --- |
| 3,800 | Countdown above the car |
| 3,940 | Start signal and timer |
| 4,400 | The speedometer shows 171 km/h |
| 5,400 | Slipstream and the passing challenge |

The ordinary boot smoke test stops at 3,000 fields by default. A successful run of that test can finish before any of these pictures exists. Use the longer route in the field lab for this comparison.

> **Preserve the warning**  
> Continuing without saving is a valid way to study a race. Keep a separate issue for the save path. Never delete a player's existing data as part of reproducing this route.

**Source**  [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23) · [OUT / tests/replay.py  L15-39](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/tests/replay.py#L15-L39) · [OUT / tools/routes.py](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/tools/routes.py) · [OUT / host/input.c  L55-76](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/input.c#L55-L76)

<a id="ch-8"></a>

## 8. Replay the evidence

### 8.01  Your turn at the controls

**Each screenshot in this lab answers a question. Can another person use the same published host, give the same input and recognize the same result?**

The companion directory `field-lab` holds four text recordings and an index of twelve landmarks. Run them from the matching built repository. For the other two ports, use the replay programs included in their source trees. Each creates a fresh test save.

| Route or program | Fields to request | Inspect |
| --- | --- | --- |
| `uni-jump.route` | 22,201 | The single jump at 20,791 |
| `uni-dash.route` | 22,907 | Open chest, mission start and Ninja Dash |
| `ben-catacombs.route` | 7,547 | Ben and three alien forms |
| `outrun-stage1.route` | 6,201 | Countdown, acceleration and slipstream |
| Ratatouille replay | 3,600 by default | Movie, title sequence and a room |
| HXH replay with `--crate` | 21,570 for the story | Combat, a gate and the weighted switch |

Set `LAB` to the absolute path of the companion directory and `DISC` to your matching ISO. Use Bash. Reopen the individual host's README if a path differs. The examples assume the standard layout under a clean checkout.

> **Keep the two UNI runs separate**  
> They use different action timings. The jump frame and the successful dash frame are from different runs. Do not combine their frame numbers into one expected sequence.

**Source**  [UNI / host/main.c  L58-83](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/main.c#L58-L83) · [BEN / host/main.c  L58-83](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/main.c#L58-L83) · [OUT / host/input.c  L55-76](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/input.c#L55-L76) · [RAT / tests/replay.py  L29-54](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py#L29-L54) · [HXH / tests/replay.py  L48-64](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L48-L64)

### 8.02  Read the whole OutRun route

**Fourteen short entries carry a fresh run through the save warning, the license screen, the main menu and the first turns.**

**One entry per line here for reading**

```text
600-610:START
1200-1210:START
1800-1810:START
2400-2410:START
2600-2607:DOWN
2700-2707:CROSS
2900-2907:CROSS
3060-3067:DOWN
3130-3137:DOWN
3200-3207:DOWN
3270-3277:DOWN
3390-3397:CROSS
3550-3557:CROSS
3880-6350:CROSS
```

The `.route` file joins these entries with semicolons so that the whole string is one command argument. The last press starts before the start signal and extends beyond the requested stop. The host exits at field 6,201 while Cross is still held.

#### Reproduce a failure on purpose

On a second isolated test stick, try a copy of the route without the Down press at 2,600. If the same warning appears, the highlighted action will differ. Compare the menu at 2,690 before looking for the car. A button can change the meaning of every later input.

> **Keep it reversible**  
> Use only the separate test folder printed for this run. If a dialog offers to delete existing data, stop. The published route uses the option to continue without saving.

**Source**  [OUT / host/input.c  L55-76](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/input.c#L55-L76) · [OUT / host/input.c  L130-152](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/input.c#L130-L152) · [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23)

### 8.03  Reproduce four pictures

**The host accepts an input route and a separate list of fields to capture. Ask for the exact four fields printed in the gallery.**

**OutRun checkout, after build**

```bash
unset ISO
run=$(mktemp -d)
printf '%s\n' "$run"
route=$(cat "$LAB/outrun-stage1.route")
OUTRUN_AUDIO_DEVICE=null scripts/run.sh "$DISC" --headless --no-hud \
  --scale 2 --frames 6201 --route "$route" \
  --memstick "$run/stick" --log "$run/run.log" \
  --shots 3800,3940,4400,5400 --shot-dir "$run/shots"
tail -n 4 "$run/run.log"
```

`--no-hud` hides the host's performance display. The game's own timer, speedometer and prompts stay visible. The audio device in this command is a null sink. This run cannot tell you whether the speakers sound correct.

**Compare a file with the published gallery**

```bash
sha256sum "$run/shots/frame_005400.png"
sha256sum docs/screenshots/slipstream.png
```

A matching hash establishes the same PNG bytes. A mismatch can come from encoding, the renderer, a changed initial condition or an earlier gameplay divergence. Compare the visible output and the first field that differs. Keep the error in its original category until you know more.

> **Lab 10**  
> Open the four files. Locate the first one that shows the car moving. Which evidence comes from the speedometer, and which comes from the position on the road?

**Source**  [OUT / scripts/run.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/run.sh) · [OUT / host/main.c](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/main.c) · [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23)

### 8.04  Preserve the two taps

**A recording is executable documentation. Treat changes to the host's input limits with the same care as changes to a file format.**

[UNI / host/main.c  L35-41](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/main.c#L35-L41)

```c
    unsigned long long a = 0, b = 0;
    if (sscanf(item, "%llu-%llu", &a, &b) != 2) { b = a = strtoull(item, NULL, 10); }
    if (m->route_n < 128) {
      m->route[m->route_n].start = a; m->route[m->route_n].end = b;
      m->route[m->route_n].mask = button_mask(colon + 1);
      m->route_n++;
    }
```

The pinned UNI parser accepts up to 128 entries. The dash recording fills all 128. Prepending a pause by inserting a new event can leave the final input outside the accepted set. Shift the existing times instead, or deliberately shorten the route and document the change.

**Inspect a route before running it**

```bash
route=$(cat "$LAB/uni-dash.route")
printf '%s\n' "$route" | tr ';' '\n' | wc -l
printf '%s\n' "$route" | tr ';' '\n' | tail -n 12
```

The host turns each interval into a button mask. A single button can be held over several fields, and simultaneous intervals combine. The full commands for both UNI routes and the Ben 10 route are in `field-lab/README.md`. Use their matching run lengths.

> **Before filing a graphics issue**  
> Read the first input that differs. A missing press can leave the game waiting on a screen that the renderer is drawing correctly. In a recording, an extra event can be every bit as disruptive as a missing one.

**Source**  [UNI / host/main.c  L35-41](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/main.c#L35-L41) · [UNI / host/host.h  L124-137](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/host.h#L124-L137) · [UNI / host/ge.c  L405-412](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/ge.c#L405-L412) · [BEN / host/main.c  L25-43](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/main.c#L25-L43)

### 8.05  Check the built-in routes

**Start with a test the project already runs. Inspect what it actually asserts before adding a new one.**

**Ratatouille checkout**

```bash
python3 tests/replay.py "$DISC"
```

The default run uses an input file. It asks for three pictures, checks the terminal counters and searches for evidence that movie creation and raw framebuffer presentation happened. If a slot exists the script also takes a second pass through loading.

**Wonder Adventure checkout**

```bash
python3 tests/replay.py "$DISC" --crate
python3 tests/practice.py "$DISC" --lesson 3
```

These programs answer different questions. The first exercises progression, save replacement and reopening. The second builds a full reference and compares the picture at a Practice handoff. Neither watches the player regain control. Try the rod cast yourself after the handoff.

#### A useful discrepancy

If the Practice image matches but the rod does not respond, you have eliminated a broad class of rendering failures. Inspect the first field after the reserved neutral event, the input sampler and any focus pause. Keep the saved image so another change cannot silently break the part that already worked.

> **Lab 11**  
> Write two sentences for a bug report. The first names the last reproducible success. The second describes the first visible failure and the action immediately before it.

**Source**  [RAT / tests/replay.py  L35-75](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py#L35-L75) · [HXH / tests/replay.py  L43-79](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py#L43-L79) · [HXH / tests/practice.py  L22-65](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/practice.py#L22-L65) · [HXH / tools/routes.py  L95-117](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L95-L117)

### 8.06  Read a run without fooling yourself

**Treat a successful exit as the beginning of the inspection. The host, the game and the display can each have a different answer.**

| Evidence | Question to ask |
| --- | --- |
| Requested fields | Did the machine run to the intended stop, or did it time out earlier? |
| Submitted and refused | Did the renderer accept the packets it received? |
| Unsupported, memory and list errors | Did the decoder report a problem while following guest commands? |
| Saved images | Is the expected screen visible at the chosen point? Does the next action work? |
| Fresh launch | Does a new process recover the correct progress? |
| Timed run | Was the same scene paced at the same internal scale and window size? |

#### Two outcomes from one example

At the first save warning in OutRun, repeatedly confirming Retry can produce a long run with changing fields and no progress. A recorded Down press changes the menu choice. The same host then reaches the road. The zero-error counter was meaningful in both cases. It was answering a narrower question.

At the road the sky is black. That image is useful precisely because the defect is visible. File the visual issue separately from the evidence that acceleration, traffic and the passing challenge ran.

> **Hand off the folder, selectively**  
> Share the source revision, options, minimal inputs and appropriate captures. Review logs before sharing. They can contain local paths, machine details and game-derived data.

**Source**  [OUT / tests/replay.py  L26-40](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/tests/replay.py#L26-L40) · [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23) · [HXH / tests/benchmark.py  L50-74](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/benchmark.py#L50-L74) · [UNI / host/machine.c  L345-353](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L345-L353)

<a id="ch-9"></a>

## 9. Start your own port

### 9.01  Give the next person a head start

**You have a disc, the released tools and five examples. The first decision is what to take from each one. Write that decision down before changing the host.**

![Wonder Adventure / launcher](images/hx/launcher.png)

*A launcher is part of the handoff. A new player can choose the disc, build the core, change settings and start Practice without knowing the shell environment used by the author.*

Use one repository as your working base. Identify its first useful input route. Preserve that route in a separate checkout while you adapt the host. The other four projects are references for specific problems.

**Need a small loop?**  Start with UNI's scheduler and packet submission path.

**Need a stronger test?**  Start with the two-process save test in Wonder Adventure or Ratatouille's paired movie and room checks.

**Need a corrected assumption?**  Compare OutRun's section filter with the execution layout of your input, or inspect how Ben 10 protects the heap from loaded segments.

**Source**  [UNI / host/machine.c](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c) · [BEN / host/machine.c](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/machine.c) · [OUT / lifter/profile.json](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/lifter/profile.json) · [RAT / tests/replay.py](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py) · [HXH / tests/replay.py](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py)

### 9.02  A brief another person can use

**Write down the deliverable, the material available at the start and the first action a player must be able to perform.**

The following is a new exercise for this book. Give it to a human developer or a coding agent. Fill the brackets using your own project. A reader should be able to start with the brief and finish by handing control to someone else.

**A reusable port brief**

```text
Target [disc edition and region] on [machine and operating system].
Start from [template URL and revision].
The first visible goal is [scene and player action].
The player supplies [local inputs].
Reuse [approved components] and credit each source.
Keep the original disc and saves untouched.
Mark the first successful build, boot and input separately.
Capture the game before and after the player action.
Return the launch command, one short input route,
the observed result and the first unverified transition.
```

#### Decide what to time

Record a start event and a finish event. “The build linked,” “the title appeared,” “a player completed a fight” and “an independent user reopened a save” are useful milestones with very different costs. Record the time of the first public push separately.

> **When the brief changes**  
> If someone supplies an extra reference or a working host halfway through, add that fact to the run notes. It tells the next person which work can be skipped.

**Source**  [UNI / README.md  L118-136](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md#L118-L136) · [BEN / README.md  L114-129](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md#L114-L129) · [RAT / README.md  L150-168](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md#L150-L168) · [HXH / README.md  L119-148](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md#L119-L148) · [OUT / README.md  L83-91](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L83-L91)

### 9.03  Draw the line around a change

**A local input fact, a reusable renderer feature and a game-specific host behavior belong in different places. The tests tell you where the line falls.**

| Observation | First home for the change | Regression check |
| --- | --- | --- |
| An address is missing from one image | That port's discovery data | Guest reaches the destination with the expected caller |
| Two sections share a questionable range | Narrow classification rule plus a local fixture | Genuine stubs stay excluded and real code remains visible |
| A movie bypasses the GE | Framebuffer tracking in the host | Movie plays, quiet field repeats, normal drawings return |
| The player needs an exact screenshot with queued frames | Queue consumer and screenshot boundary | Same field from synchronous and queued runs |
| A helper is useful across ports | Shared implementation with a defined interface | At least two consumers reproduce their old behavior |

#### A concrete example of reuse

Compare the two PSP texture decoder files. At the revisions here the files are byte-identical. Then read each host build to see how the selected source is compiled. An identical file on disk is only half of the evidence.

**From the directory containing the checkouts**

```bash
cmp out/host/eop/tex_decode.c rat/host/eop/tex_decode.c
grep -n 'tex_decode.c' out/scripts/build_host.sh rat/scripts/build_host.sh
```

**Source**  [OUT / host/eop/tex_decode.c](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/eop/tex_decode.c) · [OUT / scripts/build_host.sh  L66-79](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/build_host.sh#L66-L79) · [RAT / scripts/build_host.sh  L57-70](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/build_host.sh#L57-L70) · [HXH / host/ge.c  L751-766](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L751-L766)

### 9.04  A result worth handing over

**A second person should be able to repeat one useful action before they have to ask the author a question.**

**Freeze one baseline**  Record the five ingredients that matter most for your run. Keep the disc edition, source revision, tool revisions, initial save state and rendering settings together.

**Describe what you supplied**  Separate the user's game files from the host source, build tools, previously adapted code and development references. Put the relevant attribution beside the feature that uses it.

**Keep the smallest useful recording**  Include how to reach the scene, a frame just before a meaningful input, another frame just after it and the expected change in state.

**Make the first failure useful**  Provide the earliest field or event that differed. Include the last service, waiter, draw submission or file operation you checked. Keep a route that still works beside it.

**Let another person take over**  Have them choose the image, launch the build and perform the action. If they need an undocumented environment variable, fix the documentation while the question is fresh.

> **The point of the five templates**  
> A working port lets someone play one title. A well-explained port can save another developer from building its scheduler, renderer integration or input system again. The test of the handoff is what that next person can do with it.

**Source**  [UNI / PROVENANCE.md](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/PROVENANCE.md) · [BEN / PROVENANCE.md](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/PROVENANCE.md) · [RAT / PROVENANCE.md](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/PROVENANCE.md) · [HXH / PROVENANCE.md](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/PROVENANCE.md) · [OUT / PROVENANCE.md](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/PROVENANCE.md)

### 9.05  Compare the five lift records

**The table reports the selected source translations for the local build records used in this edition. Work from the matching disc before comparing your totals.**

| Project | Functions | Instructions | Direct calls |
| --- | --- | --- | --- |
| Ultimate Ninja Impact | 14,033 | 1,097,148 | 82,582 |
| Ben 10 | 23,031 | 1,079,071 | 77,343 |
| Ratatouille | 13,811 | 825,726 | 45,943 |
| Wonder Adventure | 11,743 | 610,912 | 28,224 |
| OutRun 2006 | 7,866 | 541,244 | 36,590 |

A function is a discovered boundary. Instructions count translated sites. Direct calls describe emitted call sites. None of these numbers counts frames, executed instructions or percentage of a game completed. Compare Ben 10 with UNI. Which has more discovered functions? Which has more translated instructions?

**Run from a built checkout**

```python
from pathlib import Path
import json

record = json.loads(Path("lift/result.json").read_text())
print(record["kit_manifest_sha256"])
for metric in ("functions", "instructions", "direct_calls"):
    print(metric, record["metrics"][metric])
```

> **A reproducible difference**  
> Four rows use the same recorded Kit 07 manifest. The OutRun row uses its port-local patched copy. The earlier published OutRun count is on the discovery page. Keep the record for the object you actually linked.

**Source**  [UNI / scripts/make_core.sh](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/scripts/make_core.sh) · [BEN / scripts/make_core.sh](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/scripts/make_core.sh) · [RAT / scripts/make_core.sh](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/scripts/make_core.sh) · [HXH / scripts/make_core.sh](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/scripts/make_core.sh) · [OUT / scripts/relift.sh](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/relift.sh)

### 9.06  Field notes for a new title

**Copy this worksheet once for each branch you try. Keep one question per run and fill the last two lines before switching tasks.**

**Run card**

```text
Title, region and disc ID
Source revision and changes since the last working run
Prepared image digest and segment layout
Lifter and renderer revisions
Template and files reused
Machine, driver, window and internal resolution
Build command
Launcher or run command
Initial save state and controller mapping
First input and stop condition
Expected visible result
Observed result and first differing field
Next action, with the reason for it
```

#### When to stop collecting evidence

If the issue is one missed key press, a short record of four pad samples can settle it. If the question concerns a frame queue, compare completed pictures across a known transition. If the question concerns a save, close the program and reopen it. Pick the least expensive observation that answers the actual question.

> **Final exercise**  
> Choose one of the five projects and hand this completed card to someone who did not build it. Watch where they hesitate. Their first unanswered question is the next improvement to your template.

**Source**  [UNI / README.md](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/README.md) · [BEN / README.md](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/README.md) · [RAT / README.md](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/README.md) · [HXH / README.md](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/README.md) · [OUT / README.md](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md)

### 9.07  Lab notes for the first five checks

**A useful answer explains what would have gone wrong under the other interpretation. Work these out against the pinned code before reading on.**

**01 / Local service IDs**  `sceIoOpen` keeps the same NID while the two hosts assign 16 and 17. Its guest stub also moves. A copied index can dispatch another operation. Build the row from the new executable.

**02 / Thread choice**  The ready thread numbered 20 by priority wins first. After it blocks, the rotating scan begins after its slot. In the three-slot example the next eligible worker is slot two. If that slot is blocked, the scan wraps to slot zero.

**03 / Resolution**  A 960 × 544 internal target contains 522,240 pixels. A 1920 × 1088 target contains 2,088,960. A fixed window can display either. The renderer dimensions tell you which test you ran.

**04 / Fixed pools**  Find the matching UID before interpreting its block size. Read both the return register and the address written through the output pointer. On the third attempt in the two-block example the exhaustion check runs before the index advances.

**05 / Timeouts**  With a 12,000 microsecond deadline before the next vblank, advance to that deadline and test the waiter. With no deadline and no other events, advance to the next display boundary. Event selection and the wake condition must agree.

> **Try one reversal**  
> Make the priority-20 worker block before the scan starts. Write the first pick again. Repeating the same exercise with different initial state exposes assumptions hidden in a memorized answer.

**Source**  [UNI / host/machine.c  L345-378](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/machine.c#L345-L378) · [BEN / host/hle.c  L1463-1491](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle.c#L1463-L1491) · [RAT / host/machine.c  L310-374](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/host/machine.c#L310-L374) · [UNI / host/hle_table.h  L254](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/host/hle_table.h#L254) · [BEN / host/hle_table.h  L464](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/host/hle_table.h#L464)

### 9.08  Lab notes for the last six checks

**For each case, name a visible result and an independent piece of evidence. A single counter is rarely sufficient.**

**06 / Live lists**  Compare the live-list setting and the command offset stack around a nested call. A repeatable failure after a return, with a correct title, points to list control flow worth checking. Follow the first bad address.

**07 / Practice**  A matching image at field 9,570 confirms the visual handoff. Taking control, equipping the rod and turning the ring pink establish that input reached the game after the replay released it.

**08 / Relift**  The port-specific digest incorporates the profile, seeds and the patch. A changed seed invalidates the translation reuse decision. A change to discovery alone leaves the texture decoder unchanged.

**09 / Semaphore**  With one unit granted to A, B must see none available. A should observe its recorded grant, clear it and return successfully. Subtracting again on return would charge the same unit twice.

**10 / Motion**  The starting grid is stationary at the countdown. At field 3,940 the start cue is on screen and the gauge reads 5 km/h. At 4,400 the car is on the waterfront. The changing road and speedometer corroborate one another.

**11 / A useful report**  “The target is pink at 9,820. The cast at 9,840 does not start the swing and the character stays on the ledge.” This example gives the next person a small interval to inspect. It describes a hypothetical failure.

> **Final check**  
> Could a reader take your notes, find the right revision, repeat the last success and see the first failure without access to your development machine?

**Source**  [HXH / host/ge.c  L554-560](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/host/ge.c#L554-L560) · [HXH / tools/routes.py  L28-36](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tools/routes.py#L28-L36) · [OUT / scripts/make_core.sh  L34-42](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/scripts/make_core.sh#L34-L42) · [OUT / host/hle.c  L889-914](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/host/hle.c#L889-L914) · [OUT / README.md  L7-23](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/README.md#L7-L23)

## Source index

The following revisions are the source for this edition. Each link opens the exact commit.

**Naruto Shippuden: Ultimate Ninja Impact**  ULUS10582 · DeepSeek  
[thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217 at d6352f82107cbd6380ff92b16af9f1977e1d9429](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/tree/d6352f82107cbd6380ff92b16af9f1977e1d9429) · [Provenance](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/blob/d6352f82107cbd6380ff92b16af9f1977e1d9429/LICENSE)

![Ultimate Ninja Impact / launcher](images/uni/launcher.png)

*A tap, a thread and a picture*

**Ben 10: Ultimate Alien - Cosmic Destruction**  ULUS10542 · DeepSeek  
[thebabyhippo303/Ben10-UA-DSF1217 at 254a0c16f5e4429fc147fd628ad45deee9a8ece7](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/tree/254a0c16f5e4429fc147fd628ad45deee9a8ece7) · [Provenance](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/blob/254a0c16f5e4429fc147fd628ad45deee9a8ece7/LICENSE)

![Ben 10 / launcher](images/ben/launcher.png)

*A second set of system calls*

**Disney-Pixar Ratatouille**  ULUS10247 · Ember 1.1  
[thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1 at 2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/tree/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6) · [Provenance](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/LICENSE)

![Ratatouille / launcher](images/rat/launcher.png)

*Movie frames and timed waits*

**Hunter × Hunter: Wonder Adventure**  NPJH50624 · Astra 6.3  
[thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3 at 4881e0261c6a77a202b6637d93f64db2b349929a](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/tree/4881e0261c6a77a202b6637d93f64db2b349929a) · [Provenance](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/LICENSE)

![Wonder Adventure / launcher](images/hx/launcher.png)

*Repeatable moves and saves*

**OutRun 2006: Coast 2 Coast**  ULUS10064 · Sonnet 5.5  
[thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5 at c882a3b8cf205b5d217680972368c636de024ba7](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/tree/c882a3b8cf205b5d217680972368c636de024ba7) · [Provenance](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/blob/c882a3b8cf205b5d217680972368c636de024ba7/LICENSE)

![OutRun 2006 / launcher](images/out/launcher.png)

*A reachable race*

## Lab record

For this handbook we built all five Linux hosts from the source revisions in the index with previously prepared local game objects and dependencies. The route checks used separate save directories. This exercises host assembly and play from prepared inputs. It does not time a new install or a full translation.

All twelve gallery PNG comparisons matched byte for byte. The recordings are input data consumed by the published programs.

Wonder Adventure reached 21,570 story fields on the crate route, and passed the backup and reload checks. Ratatouille finished the default smoke test and its second pass. Its load image showed the title menu. Check story progress independently.

Timing, device and milestone claims are attributed to their project records. The five function-count rows come from the corresponding local lift reports. The laboratory file checks compare the published gallery PNGs with the captured results on the test machine.

## Credits and reuse

This book studies the engineering of public port templates. Source excerpts retain their project attribution and license terms. Refer to the license, notices and provenance in each linked revision. Game images document the running software. The underlying games, characters and marks belong to their respective rights holders.

The Nimbus Recompilation Project. Five projects with contributions credited in their histories to DeepSeek, Ember 1.1, Astra 6.3, Sonnet 5.5 and their collaborators. The web edition adapts the existing TNRP Survival Guide reader.

[TNRP’s Declassified Recomp Survival Guide](https://nimbusrecomp.org/textbook/) · [Public templates](https://nimbusrecomp.org/#templates)
