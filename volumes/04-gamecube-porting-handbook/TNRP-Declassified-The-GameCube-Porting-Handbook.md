# TNRP Declassified · The GameCube Porting Handbook

*The Nimbus Recompilation Project · Volume 04 · December 2026 · First English edition*

## Ten discs, one stack

Could the same public tools take ten different GameCube discs to play on Linux, one after another, each port starting from the last?

That was the question behind these ten projects. The first one began with a disc, the public Nimbus Lifter, the public Eye of Providence renderer and an empty GPL-3.0 repository. Each later project copied the newest host it could find and pointed it at a new disc. What changed from one to the next is the subject of this book.

Every project left a host, a launcher, a lift profile and a dated record of what stopped it and how each stop was closed. A later project could start from working code for a hard problem: a microcode, a module that moves, a movie written by the CPU. Fixes also flowed back. Several of the most useful changes in the first port were found by the second.

The Survival Guide explains the engineering. Volume 03 explains the GameCube core work behind these ports. This handbook follows ten public repositories from disc to first play. Choose a scene, build a reference and follow the first place your experience differs.

## How to use this book

**Use the source links**  Each example points to a frozen GitHub revision. The Markdown edition preserves the full addresses. Select a source label at the foot of a section to open the exact lines.

**Keep the two kinds of code separate**  A listing headed by a port abbreviation and a filename comes directly from that revision. Other commands and worked examples were written for this handbook.

**Read the figures**  The game and launcher images come from the public projects. They document particular scenes. A clean counter, a screenshot and a player completing an objective answer different questions.

**Use your own files**  Keep the original game and personal saves outside the build. Use an isolated test folder for experiments. No disc, key, executable, translated game code or save data is supplied with this book.

**Check the edition**  The chapters describe the revisions listed in the source index. A repository's current branch may change. Use the listed revision to reproduce an example, then compare it with newer work.

## Contents

**Part I · The handoff**

- [1. Start with a scene](#ch-1)
- [2. Take the kit off the shelf](#ch-2)

**Part II · Ten working examples**

- [3. Beyblade VForce](#ch-3)
- [4. Super Mario Sunshine](#ch-4)
- [5. Yu-Gi-Oh! The Falsebound Kingdom](#ch-5)
- [6. Harvest Moon: A Wonderful Life](#ch-6)
- [7. Power Rangers: Dino Thunder](#ch-7)
- [8. BIONICLE Heroes](#ch-8)
- [9. Battalion Wars](#ch-9)
- [10. Finding Nemo](#ch-10)
- [11. Cars](#ch-11)
- [12. Darkened Skye](#ch-12)

**Part III · Your own build**

- [13. Replay the evidence](#ch-13)
- [14. Start your own port](#ch-14)

<a id="ch-1"></a>

## 1. Start with a scene

### 1.01  The first useful picture

**A port can boot, run for minutes and report no stop while the screen stays black. Another can show a battle. Only the second gives the next person something to reproduce.**

![Beyblade VForce / collision](images/bey/battle.png)

![Finding Nemo / reef](images/fn/reef.png)

*A collision in a Beyblade stadium, and Nemo in the reef on the first level of Finding Nemo. Each frame came from a native Linux host.*

Picture a top spinning in a stadium. The HP bars fall on each hit. The opponent's Bit-Beast fires. A few seconds later the round ends in a Sleep Out. You can now ask which button launched the top, which draw changed the HP bar, and why the round froze the first time it was tried.

That is a useful first picture. It gives the next person something specific to reproduce, something to keep working and something to fix.

#### Your first porting decision

Choose one short piece of play that an independent reader can recognise and repeat. Give it a start state, a sequence of inputs, a visible result and a stopping point. Use the closest host in this book to get there. Then replace one assumption at a time.

> **A small assignment**  
> Write a sentence that starts with "From an empty card, press…" and ends with what changes on screen. If it ends with "the game boots", make the test more specific.

**Source**  [BEY / README.md  L16-29](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L16-L29) · [FN / README.md  L21-47](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/README.md#L21-L47)

### 1.02  Ten different starting points

**Choose the example that solves the problem in front of you. Two games from the same year can need very different hosts.**

| Start here | Borrow the pattern for | Check first |
| --- | --- | --- |
| Beyblade VForce | A fresh host, vector stubs, the IPL font, REL modules in one core, AX and MusyX frames | Does the loader let the DOL's own bytes win? |
| Super Mario Sunshine | A microcode told by its bytes, JAudio mixing, ARAM direction and size, depth peeks | Which microcode does your game upload? |
| Falsebound Kingdom | A timed bring-up, battle modules lifted per slot | Where does each module run in this battle? |
| Harvest Moon | A module that imports another, a module that moves, text drawn from TMEM | What does the game draw from memory it has reused? |
| Dino Thunder | Fingerprint-only microcodes, FIFO breakpoints, CPU-written movies | What does the game wait on before its first picture? |
| BIONICLE Heroes | A known stop, display lists into RAM, a draw-done after a token | Which status bits does an interrupt handler clear? |
| Battalion Wars | Display lists first written here, save states that refuse a wrong run | Does a stop print the history that explains it? |
| Finding Nemo | A disc's own ELF proved and used, the idle loop by name | Is the second executable the same build? |
| Cars | An SDK of many dates, the rows past a display copy | What does the game keep below its picture? |
| Darkened Skye | The oldest SDK, a GX proof that fails, a tool improved in place | What does your strongest check say, exactly? |

#### How to use this handbook

Pick a row. Read that game's chapter and try its first checkpoint before copying anything. Follow the source links to the exact revision. Each lab has a visible result and a way to read a failure. The last chapter takes a new port through the decisions you will have made along the way.

> **What you need**  
> A Linux x86-64 machine with a Vulkan driver, and your own disc for any port you run. You can study all ten sets of source, records and screenshots without a disc.

**Source**  [BEY / README.md](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md) · [SMS / README.md](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md) · [FBK / README.md](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/README.md) · [HM / README.md](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/README.md) · [DT / README.md](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md) · [BH / README.md](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/README.md) · [BW / README.md](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/README.md) · [FN / README.md](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/README.md) · [CARS / README.md](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/README.md) · [DSK / README.md](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/README.md)

### 1.03  Follow one frame

**A button press and a picture are separated by several pieces of software. A useful bug report names the last piece that did the right thing.**

Pad sample → Lifted code → Device registers and interrupts → Typed GX records → Picture

**Read the pad**  The renderer's window turns keys and controllers into a GameCube pad. The host answers the SDK's SI poll with that pad every field. If the answer lands in the wrong register, the game sees nothing.

**Run the lifted code**  The lifter has translated the game's PowerPC code to C ahead of time. Compiled functions update registers and guest memory. An access to a device register crosses into the host.

**Answer the hardware**  The host models the Flipper's devices: video timing, the disc, the memory card, the DSP and its mail, the FIFO registers. An interrupt that fires late, or a status bit nobody models, can stop a game cold with no error at all.

**Submit and present**  The lifted GX library emits typed records straight into the renderer's stream. There are no FIFO bytes. A display copy names the frame to show. A movie may write the frame from the CPU with no draw at all.

> **Try this diagnosis**  
> The game runs, the log shows video fields, and the window is black. Check whether the game draws through GX or writes its frames from the CPU before you change anything in the host.

**Source**  [BEY / host/gc_host.cpp  L2531-2560](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2531-L2560) · [DT / README.md  L252-272](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L252-L272) · [BEY / docs/PORTING.md  L50-58](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/PORTING.md#L50-L58)

### 1.04  Where the kit ends

**The useful handoff is a source directory and a host. The host knows which device answers an address, when an interrupt fires and where a frame goes.**

Disc image → `main.dol` and REL modules → C source → Native core → Linux host

| Component | The contract you can inspect |
| --- | --- |
| Nimbus Lifter | Takes the disc, a DOL or a REL, and a profile. Produces C source and one native core. Refuses any reached instruction it cannot translate, unless the profile names it as a known stop. |
| C compiler | Compiles that source into the native core. The lift record states the optimisation level, and the scripts refuse a core lifted at another. |
| Hashi `gc-dev` | Supplies the memory-card format, its checksums and flash ID, the SRAM defaults and the DTK decoder, under MIT. |
| Eye of Providence | Opens one GX window session, takes typed records, and owns the pad, audio output and the in-game menu. Its draw count cannot certify the picture. |
| The port | Loads the disc, models the hardware, runs the DSP's work, drives timing, and connects the game to the renderer. |

#### Look for three separate artifacts

The disc provides the DOL, the REL modules and the files the game opens later. The lift provides native code for each image. The host provides everything the code expects around it. Losing any one can produce a different failure while the other two still look correct.

**Source**  [LIFT / README.md  L49-62](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/README.md#L49-L62) · [BEY / README.md  L370-381](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L370-L381) · [BEY / PROVENANCE.md  L55-67](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md#L55-L67)

### 1.05  How the ports taught each other

**Open the histories in both directions. Several of the best fixes in an early port were found by a later one.**

**Beyblade to Super Mario Sunshine**  Sunshine started from Beyblade's host. It found that ARAM transfers ran backwards and that two FIFO registers had their halves swapped. Both fixes went back to Beyblade the same morning.

**Sunshine to Harvest Moon to Falsebound Kingdom**  Each copied the newest host. Harvest Moon fixed the disc check for a maker code that is not digits. Falsebound Kingdom added battle modules lifted per slot.

**Falsebound Kingdom to Dino Thunder, then two at once**  Dino Thunder made microcodes fingerprint-only and added FIFO breakpoints. Battalion Wars and BIONICLE Heroes started from it within minutes of each other and traded fixes: display lists and save states one way, the draw-done order the other.

**Into the tools**  Beyblade's REL work became the lifter's `images` option. The known stops met in four ports became `known_stops`. Darkened Skye's GX proof gained an opt-in mode for a reference that differs. The renderer gained a texture cache sized from memory for Beyblade, a depth-snapshot export and a lighting fix for Sunshine, TMEM preloads for Harvest Moon, and CPU-written frames for Dino Thunder, Finding Nemo and Cars.

> **A practical rule**  
> Record the revision you borrowed, the interface you kept, the first change you made and a test that would catch a broken assumption. That note is often worth more to the next developer than a list of features.

**Source**  [SMS / PROVENANCE.md  L87-93](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/PROVENANCE.md#L87-L93) · [BEY / README.md  L345-368](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L345-L368) · [DT / README.md  L272-282](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L272-L282) · [BW / README.md  L178-182](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/README.md#L178-L182) · [LIFT / README.md  L61-62](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/README.md#L61-L62)

<a id="ch-2"></a>

## 2. Take the kit off the shelf

### 2.01  Can it work in other hands?

**A port is only handed over when someone else can build it from the repository and their own disc, with nothing from the author's machine.**

![Beyblade VForce / launcher](images/bey/launcher.png)

*The launcher with disc, renderer, host and game ready. Each of its rows is checked from files in the work folder.*

Every port in this book has the same entry points: `scripts/setup.sh` once, then `scripts/launcher.sh` or `scripts/run.sh`. Setup checks the tools, gets the renderer, builds the host, checks the disc and lifts the game. All of it writes into `../work` next to the checkout. The repository holds source, scripts and documents only.

| Read this file | Follow this decision |
| --- | --- |
| `scripts/setup.sh` | What is checked, built and lifted, and in which order? |
| `scripts/build_eop.sh` | Which renderer release, and how is it checked? |
| `scripts/make_core.sh` | Which lifter commit, and what makes a lift acceptable? |
| `scripts/gate.sh` | Which rules must never regress? |

**Source**  [BEY / README.md  L54-76](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L54-L76) · [BEY / scripts/setup.sh  L1-50](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/setup.sh#L1-L50)

### 2.02  Start with a clean checkout

**Setup refuses to start on missing tools, and it refuses to keep a lift that is not what the scripts build today.**

[BEY / scripts/setup.sh  L37-46](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/setup.sh#L37-L46)

```bash
  if ls "$WORK"/ppc/native/*.so >/dev/null 2>&1; then
    # an existing lift is kept only when it is what make_core.sh builds today
    OPT="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1])).get("optimization", "?"))' "$WORK/ppc/result.json" 2>/dev/null || echo "?")"
    if [ "$OPT" != "${BEY_OPT:-O2}" ]; then
      echo "setup: $WORK/ppc was lifted at -$OPT; this version builds -${BEY_OPT:-O2} (much faster)." >&2
      echo "setup: remove $WORK/ppc and run setup again to re-lift (a few minutes)." >&2
      exit 1
    fi
    echo "setup: core already lifted in $WORK (-$OPT)"
  else "$ROOT/scripts/make_core.sh" "$DISC"; fi
```

An existing core is kept only when its lift record says it was compiled at the optimisation level the scripts now ask for. Otherwise setup stops and says what to remove. It never deletes the old lift on its own. The same rule shows in the launcher, which reports a core lifted at another level as present but not used.

> **Lab 01**  
> Clone one port into an empty folder and run `scripts/setup.sh` with your disc. Write down every file it creates outside the checkout. Then run `git status` and confirm the checkout is unchanged.

**Source**  [BEY / scripts/setup.sh  L13-24](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/setup.sh#L13-L24) · [BEY / scripts/setup.sh  L33-50](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/setup.sh#L33-L50)

### 2.03  A pinned and verified lifter

**The lift script pins one lifter commit and runs the lifter's own verification before lifting anything.**

[BEY / scripts/make_core.sh  L26-40](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/make_core.sh#L26-L40)

```bash
KIT_COMMIT=709d190520b044e1b854244da6dfda9199e1de8b
REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="${BEY_WORK:-$(dirname "$REPO_ROOT")/work}"
DISC="${1:?usage: make_core.sh /path/to/game.iso}"

LIFTER="${NIMBUS_LIFTER:-$WORK/Nimbus-Lifter-kit07}"
if [ ! -x "$LIFTER/nimbus-lift" ]; then
  mkdir -p "$WORK"
  git clone https://github.com/thebabyhippo303/Nimbus-Lifter.git "$LIFTER"
fi
if [ -z "${NIMBUS_LIFTER:-}" ] && [ "$(git -C "$LIFTER" rev-parse HEAD)" != "$KIT_COMMIT" ]; then
  git -C "$LIFTER" fetch -q origin
  git -C "$LIFTER" checkout -q "$KIT_COMMIT"
fi
"$LIFTER/nimbus-lift" --verify >/dev/null
```

The script clones the public lifter, checks out the pinned commit, and runs `--verify`, which checks every kit file against the lifter's own checksum manifest. A modified kit fails here, before a single function is lifted. The ports later in this book pin a newer commit of the same lifter, which carries the options earlier ports had needed as patches.

**Source**  [BEY / scripts/make_core.sh  L1-60](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/make_core.sh#L1-L60) · [LIFT / README.md  L7-20](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/README.md#L7-L20)

### 2.04  Select the renderer deliberately

**Setup downloads one renderer release and checks its SHA-256. A source build of the same tag is an explicit choice.**

[BEY / scripts/build_eop.sh  L15-18](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/build_eop.sh#L15-L18)

```bash
EOP_VERSION=0.1.5
EOP_TAG_COMMIT=2da143065a5fe389615094eb97d5617a9cc1cfd5
EOP_TARBALL=eye-of-providence-$EOP_VERSION-linux-x86_64.tar.gz
EOP_TARBALL_SHA256=25e930fcaac0cd09dd18a405098b247207b020d68d529d4ffcfffe65cc8c3f8c
```

The release, its tag commit and its tarball checksum are pinned together. A checksum mismatch stops the download. `EOP_FROM_SOURCE=1` clones the renderer and builds that same tag commit. `EOP_DIR` uses an existing built checkout, read-only: nothing is fetched or built inside it.

> **Lab 02**  
> Write down the renderer version your port's launcher reports. Compare it with the version `build_eop.sh` pins and with the library the running host was given. All three should name the same release.

**Source**  [BEY / scripts/build_eop.sh  L1-57](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/build_eop.sh#L1-L57) · [BEY / README.md  L345-368](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L345-L368)

### 2.05  Name the disc you lifted

**The port was built from one revision of one disc. The disc check says so before anything else runs.**

[BEY / scripts/beydisc.py  L86-100](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/beydisc.py#L86-L100)

```python
def check(disc):
    """(ok, message) for the disc the port was built from."""
    try:
        gid = game_id(disc)
    except OSError as e:
        return False, f"cannot read {disc}: {e}"
    if gid != GAME_ID:
        return False, f"game ID {gid!r} is not {GAME_ID} (Beyblade VForce: Super Tournament Battle, USA)"
    try:
        digest = dol_sha256(disc)
    except (OSError, struct.error) as e:
        return False, f"cannot read main.dol: {e}"
    if digest != DOL_SHA256:
        return False, f"{GAME_ID}, but main.dol differs (SHA-256 {digest[:16]}...): another revision is not supported"
    return True, f"{GAME_ID}, main.dol verified"
```

The check reads the game ID and the SHA-256 of `main.dol`. Another revision of the same game gets a plain refusal, not a guess. The disc and its unpacked files stay in the work folder.

**Source**  [BEY / scripts/beydisc.py  L86-100](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/beydisc.py#L86-L100) · [BEY / README.md  L31-37](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L31-L37)

### 2.06  Keep game data out of the tree

**The ignore file and the source gate keep the repository free of anything made from the disc.**

[BEY / .gitignore  L1-14](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/.gitignore#L1-L14)

```
# Game data and everything generated from it stay out of the tree.
*.iso
*.gcm
*.dol
*.nkit.iso
*.zip
*.7z
ugc-*.so
work/
ppc/
saves/
*.raw
core
core.*
```

Disc images, DOLs, archives, card images and the work folders are ignored. The gate then checks the tracked files themselves: no emulator names in the host, the host's refusal to run without the renderer still present, no game data tracked, and both licence files in place.

[BEY / scripts/gate.sh  L11-17](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/gate.sh#L11-L17)

```bash
check_absent 'dolphin|ppsspp|pcsx2|mgba|melonds'
# The host must refuse to run without EoP.
grep -q -- '--eop is required' host/gc_host.cpp || { echo "gate: EoP-required check missing in host" >&2; fail=1; }
# No game inputs or generated artefacts tracked in the tree.
if git ls-files | grep -qiE '\.(iso|gcm|dol|raw)$|19B532\.so'; then echo "gate: game data in tree" >&2; fail=1; fi
[ -s LICENSE ] || { echo "gate: LICENSE missing" >&2; fail=1; }
[ -f third_party/hashi/LICENSE-MIT.txt ] || { echo "gate: Hashi MIT notice missing" >&2; fail=1; }
```

> **What the gate does not prove**  
> A passing gate says the tree breaks none of these rules. It says nothing about whether the game runs. Run it before every commit, and play the game before every claim.

**Source**  [BEY / .gitignore  L1-20](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/.gitignore#L1-L20) · [BEY / scripts/gate.sh  L1-19](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/gate.sh#L1-L19)

<a id="ch-3"></a>

## 3. Beyblade VForce

### 3.01  A disc, a lifter and an empty repository

**The first port in this book started from four things: a disc image, the public lifter, the public renderer and an empty GPL-3.0 repository. Everything between them had to be written.**

![Beyblade VForce / title](images/bey/title.png)

![Beyblade VForce / BBA hall](images/bey/hall.png)

*The title screen and the BBA hall, both from the native port in the Eye of Providence window. The hall is the first scene in which the player walks freely.*

The lift was the quick part. Kit 07 read the disc, found `main.dol`, discovered 2,345 functions and compiled them into a native module. No reached instruction was unsupported. Nothing ran yet. The lifted code expects a GameCube around it: memory at fixed addresses, the Flipper's device registers, interrupts that arrive on time, a disc drive, a memory card and an audio DSP that answers. The host supplies all of that. The game's SDK is compiled into the game, so the gap list is short to name: hardware, the system-call handler at `0xC00`, and the DSP's microcode.

| Read this file | Follow this decision |
| --- | --- |
| `host/gc_disc.cpp` | What does RAM hold when the game's first instruction runs? |
| `host/gc_host.cpp` | Which device answers an address, and when does its interrupt fire? |
| `host/gc_ax.cpp` | Who does the audio DSP's work each frame? |
| `lift/` | What must the lifter be told that the disc does not say? |

> **First checkpoint**  
> Read the four rules at the top of `docs/PORTING.md`. Each section of this chapter is one of them kept under pressure: lifted code only, one renderer, no invented success, no game data in the tree.

**Source**  [BEY / README.md  L5-14](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L5-L14) · [BEY / docs/PORTING.md  L1-31](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/PORTING.md#L1-L31) · [BEY / PROVENANCE.md  L17-41](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md#L17-L41)

### 3.02  Load the DOL so its own bytes win

**The first deep stop was a jump to address zero. The game had called through a function pointer that the file says is set.**

The stop came right after a read from the boot ROM. The return address led to `lwz r12,-32496(r13); blrl`, a call through a slot in the small-data area. In the DOL file that slot holds `0x8004eabc`. At run time it held zero. The loader had copied the sections and then cleared the header's bss range. On this title that range overlaps the small-data section, so the clear wiped data the game needs.

[BEY / host/gc_disc.cpp  L162-177](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L162-L177)

```cpp
bool Disc::load_dol_into(uint8_t* ram, std::string& error) const {
    const uint8_t* dol = image_.data() + (is_disc_ ? dol_offset_ : 0);
    // Clear the header bss first, then copy sections: on this title the
    // header bss range overlaps the small-data section, whose file
    // contents the game's own _start runtime expects to copy/clear by
    // linker symbol. Section bytes must win.
    if (bss_length_) {
        const uint32_t off = ram_offset(bss_address_);
        if (off + bss_length_ > kRamSize) {
            error = "DOL bss lies outside guest RAM";
            return false;
        }
        std::memset(ram + off, 0, bss_length_);
    }
    for (const Section& s : sections_)
        std::memcpy(ram + ram_offset(s.load_address), dol + s.file_offset, s.length);
```

The fix is an order, not a special case. Clear first, copy second, and the file's bytes win wherever the two overlap. The game's own `_start` then clears and copies its symbol ranges as it expects to.

#### The boot block the apploader leaves

The next symptom looked unrelated: a heap clear ran past the end of RAM. The heap's top came out wrong because the word at `0x80000034`, the arena top, was zero. On hardware the apploader writes a block of boot facts before it jumps to the game. The host now writes the same block, one documented field at a time.

[BEY / host/gc_disc.cpp  L210-217](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L210-L217)

```cpp
    wr32be(ram + 0x20, 0x0D15EA5Eu); // booted through the boot ROM
    wr32be(ram + 0x24, 1);           // boot-info version
    wr32be(ram + 0x28, ram_size);    // physical memory size
    wr32be(ram + 0x2C, 0x10000006u); // console type: development hardware (OSReport goes out over the UART)
    wr32be(ram + 0x30, 0);           // ArenaLo: 0 = the SDK uses the end of the DOL
    wr32be(ram + 0x34, fst_addr);    // ArenaHi
    wr32be(ram + 0x38, fst_addr);    // FST location
    wr32be(ram + 0x3C, fst_max);     // FST maximum length
```

A first attempt wrote the whole disc header and FST fields at once, changed nothing, and was reverted. The version that stayed came from reading what the SDK takes from each address. With it, the OS reports 24 MB of memory and an arena ending just below the FST.

> **Lab 03**  
> List your DOL's bss range and every section range, and mark any overlap. Predict which bytes a clear-after-copy loader would destroy. Then check one of them in a RAM dump taken at the first loud stop.

**Source**  [BEY / host/gc_disc.cpp  L162-187](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L162-L187) · [BEY / host/gc_disc.cpp  L189-223](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L189-L223) · [BEY / docs/STATUS.md  L123-125](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L123-L125)

### 3.03  Run the stubs and nothing else

**Exceptions on a GameCube jump to short stubs in low memory. The host has to run those stubs without becoming an interpreter.**

[BEY / host/gc_host.cpp  L2155-2165](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2155-L2165)

```cpp
bool host_call_hook(NimbusCPU* cpu, u32 address) {
    Machine& m = *g_machine;
    // Only the low-memory exception/syscall vector stubs (physical
    // 0x00000500 etc., aliased at guest 0x80000500) are host handled.
    // Everything else belongs to a lifted function; returning false
    // lets the dispatcher run it.
    const u32 vec0 = address >= kRamBase ? address - kRamBase : address;
    u32 stub_limit = 0x1000;
    if (m.module && m.module->code_count && m.module->code)
        stub_limit = (m.module->code[0].begin >= kRamBase) ? (m.module->code[0].begin - kRamBase) : 0x1000;
    if (vec0 >= stub_limit) return false;
```

The lifted code asks the host about an address only when it reaches one. The host claims the words below the first lifted function and nothing else. Every other address belongs to a lifted function, and returning false lets the dispatcher run it.

The hook the lifted code calls for an instruction it could not translate is named `instruction_fallback`, and it falls back to nothing: it is a loud stop. The stubs save registers into an OS context and branch to a lifted handler. The runner decodes the forms the SDK stubs use and stops on any other word, naming the word and its address. System calls get a narrower rule still.

[BEY / host/gc_host.cpp  L2495-2512](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2495-L2512)

```cpp
int sc_hle_handler(NimbusCPU* cpu, u32 cia) {
    Machine& m = *g_machine;
    if (cpu->msr & 0x40u) return 0; // MSR[IP]: vectors live at 0xFFF00000, not handled here
    const uint8_t* h = m.ram + 0xC00;
    static const u32 bare[1] = {0x4C000064u};
    static const u32 sdk7[7] = {0x7D30FAA6u, 0x612A0008u, 0x7D50FBA6u, 0x4C00012Cu,
                                0x7C0004ACu, 0x7D30FBA6u, 0x4C000064u};
    const u32* pat = nullptr;
    int n = 0;
    if (rd32be(h) == bare[0]) {
        pat = bare; n = 1;
    } else {
        bool match = true;
        for (int i = 0; i < 7; ++i)
            if (rd32be(h + 4 * i) != sdk7[i]) match = false;
        if (match) { pat = sdk7; n = 7; }
    }
    if (!pat) return 0;
```

The handler at `0xC00` runs in place only when RAM holds one of two exact patterns: a bare `rfi`, or the SDK's seven-word sync handler. Anything else returns 0, and the exception path stops loudly.

#### A decoder is a second copy of the instruction set

The runner had bugs of its own, and each one looked like a guest bug. `addi` had its destination and base fields swapped, so `li r3,4` wrote `r0`. `lis` with `RA` zero used the stale value of `r0` instead of zero. One word read as `mcrfs` was really `or`. The symptoms were a garbage stack pointer and a branch to `0x28060000`. The causes were found by tracing the `0x500` stub one instruction at a time and comparing the stub in RAM with the template in the DOL.

> **Keep the runner small**  
> List the stub words your game actually executes before you write a case for any of them. Every case is code that can be wrong in the same way a whole interpreter can.

**Source**  [BEY / host/gc_host.cpp  L2138-2165](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2138-L2165) · [BEY / host/gc_host.cpp  L2486-2528](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2486-L2528) · [BEY / docs/PORTING.md  L109-115](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/PORTING.md#L109-L115)

### 3.04  Decode the device map before you trace the game

**A wait loop that never ends usually waits for a device. Check that the device's registers are reachable before you study the loop.**

The game spun at `0x8003b6b8`, waiting for a bit that its EXI interrupt handler sets. The PI cause register showed only the video interrupt. EXI never fired because the host never reached EXI. The 32-bit write path for EXI, DI and SI was dead code, and under it the page mask `addr & 0xFFF000` folded SI at `0x6400`, EXI at `0x6800` and AI at `0x6C00` into the DVD block at `0x6000`. Those cases could never match.

[BEY / host/gc_host.cpp  L102-106](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L102-L106)

```cpp
// Flipper block decode: blocks below the DVD window are 4 KiB apart;
// inside 0x6000..0x6FFF the DVD/SI/EXI/AI blocks are 1 KiB apart.
u32 flipper_block(u32 addr) {
    return addr < 0x6000 ? (addr & 0xF000u) : (addr & 0xFFC00u);
}
```

Below `0x6000` the device blocks are 4 KiB apart. Inside `0x6000..0x6FFF` they are 1 KiB apart. One helper now decides the block for every access path, and each block's offsets are measured from its own base.

#### Model the register the handler reads

Later the game sat in the SDK's `SelectThread` with no thread runnable. Video interrupts were delivered, yet PI's video bit never cleared. The guest handler learns what happened, and acknowledges it, through the VI's own four interrupt registers at `0xCC002030..3C`. The host set the PI bit but did not model those registers, so the handler found nothing to clear. A half-line beam model with the four compare registers moved the game past `SelectThread`.

[BEY / host/gc_host.cpp  L2604-2611](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2604-L2611)

```cpp
                const u32 vct = 1 + m.vi_half_line / 2;
                const u32 hlw = vi_reg32(m, 0x04) & 0x3FFu;
                for (int i = 0; i < 4; ++i) {
                    const u32 off = 0x30 + 4 * i;
                    const u32 r = vi_reg32(m, off);
                    const u32 half = (r & 0x7FFu) > hlw ? 1u : 0u;
                    if (((r >> 16) & 0x7FFu) == vct && (m.vi_half_line & 1u) == half) vi_set_reg32(m, off, r | 0x80000000u);
                }
```

The same registers caused a quieter fault a day later. The game rendered a picture every field, and only every other one reached the screen. The second display interrupt of each frame fired on half-line 524, still in the even field, so both of a frame's buffer swaps landed in one field. Firing it on the half its horizontal count selects put every picture on screen.

> **Before you chase a spin**  
> Write down the address the loop polls, the device block it belongs to and the handler that should change it. Log one access to that block. If the log stays empty, the bug is in your decode.

**Source**  [BEY / host/gc_host.cpp  L102-106](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L102-L106) · [BEY / host/gc_host.cpp  L2595-2613](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2595-L2613) · [BEY / docs/STATUS.md  L130-130](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L130-L130)

### 3.05  Draws as typed records, never FIFO bytes

**The renderer takes GX work as typed records from the game's own GX call sites. The lifter has to be told where those sites are.**

The first build appended bytes to the gather pipe, and the renderer soon rejected one: an XF command longer than sixteen words. The answer was not to repair the byte path. The port moved to Direct GX. The lifted GX library emits XF, BP and CP records and draws straight into the renderer's stream, and a raw gather-pipe write that reaches the host is a loud stop.

[BEY / lift/dgx.json  L1-13](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/lift/dgx.json#L1-L13)

```json
{
 "gx_lib": [
  "8003D094",
  "80045550"
 ],
 "GXBegin": "80040BF0",
 "GXBegin_sth": "80040CC0",
 "gxdata": [
  2,
  -32768
 ],
 "GXBegin_count_reg": 31
}
```

Four facts describe the game's GX library to the lifter: its address range, the `GXBegin` function, the store that writes the draw header, and the small-data slot that holds `__GXData`. They were found in the code, not from names. A search for `lis r3,0xCC01` followed by a byte store and `sth rN,-32768(r3)` found `GXBegin` at `0x80040BF0`, with the header store at `0x80040CC0`.

The lifter's hook assumed the vertex count sits in `r30`, as it does in the game the hook was first written for. This game keeps it in `r31`. `GXBegin_count_reg` turns that difference into a fact in the profile instead of a patch to the lifter.

> **What this proves, and what is still owed**  
> `docs/STATUS.md` counts zero FIFO bytes in a typed run. The Direct GX note in `docs/PORTING.md` names a further release step: a renderer built with its FIFO decoder compiled out, and a gate on zero FIFO bytes. That step is not recorded as done at this revision.

**Source**  [BEY / lift/dgx.json  L1-13](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/lift/dgx.json#L1-L13) · [BEY / docs/STATUS.md  L115-122](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L115-L122) · [BEY / docs/PORTING.md  L117-128](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/PORTING.md#L117-L128)

### 3.06  A font the console would have had

**The boot reached an infinite loop after a call returned 0. The call was the SDK's font loader, and it was reading the boot ROM.**

`OSInitFont` reads 0x3000 bytes from boot ROM address `0x1FCF00` and requires a `Yay0` header. The host returned zeros for every ROM read, and the game stops itself in a loop when the font fails.

[BEY / host/gc_host.cpp  L899-910](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L899-L910)

```cpp
    if (addr < 0x200000 && !write) {
        const u32 off = addr + m.ipl_cursor++;
        if (addr >= 0x1FCF00 && addr < 0x1FCF00 + 0x3000 && off >= 0x1FCF00 && off < 0x1FCF00 + 0x3000) {
            const u8 b = m.ipl_font[off - 0x1FCF00];
            if (BENV("BEY_TRACE_FONT") && (m.ipl_cursor <= 16 || (m.ipl_cursor & 0xFF) == 1))
                std::fprintf(stderr, "[font] block=%06x cur=%u b=%02x\n", addr, m.ipl_cursor - 1, b);
            return b;
        }
        if (addr >= 0x1AFF00 && addr < 0x1FCF00)
            m.loud_stop("IPL ROM SJIS font read (this host reports an ANSI console)", addr);
        return 0; // rest of IPL ROM (boot code) is not provided
    }
```

Two decisions sit in these lines. The ANSI font region is served from a container the host carries. `scripts/make_ipl_font.py` renders DejaVu Sans glyphs into the Yay0 and OSFont layout that this game's own `OSInitFont`, `ReadFont` and `Decode` read. Nintendo's font is not used or shipped. And the Shift-JIS font region is a loud stop: this host reports an ANSI console, and a read there means the game believes otherwise.

An earlier step had put a font with no glyphs in that region. It passed the header check, and it was a made-up answer. It was replaced by the generated font, with the DejaVu licence notice beside it.

> **Lab 04**  
> Find every read your game makes from the boot ROM. For each one, write down the address range, what the SDK checks, and whether your host answers with real data, a loud stop or zeros. Zeros need a reason written next to them.

**Source**  [BEY / host/gc_host.cpp  L845-853](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L845-L853) · [BEY / host/gc_host.cpp  L899-910](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L899-L910) · [BEY / scripts/make_ipl_font.py  L4-15](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/make_ipl_font.py#L4-L15)

### 3.07  Code that arrives while the game runs

**The disc holds more code than `main.dol`. A loud stop at an address with no lifted function was the game's first module load.**

The game links two REL modules at run time, both at `0x8040BC40`: `menu.rel` for the hall and the menus, and `battle.rel` for the fight. It unloads one before it loads the other. Before any lift, the linked module was read back out of RAM and compared with the lifter's own link of the same file for the same base and BSS. All 315,444 bytes matched, so the lift would see exactly the code the game runs.

[BEY / lift/lift-profile.json  L1-12](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/lift/lift-profile.json#L1-L12)

```json
{
  "schema": 1,
  "target": "gc",
  "id": "GBTE70",
  "options": {
    "gx_profile": "dgx.json",
    "images": [
      {"member": "menu.rel", "profile": "rel-menu-profile.json", "prefix": "rel5_"},
      {"member": "battle.rel", "profile": "rel-battle-profile.json", "prefix": "rel4_"}
    ]
  }
}
```

At first each module was lifted on its own and built into its own native file, three cores in all. The lifter then gained an `images` option, taught by this game. One lift takes `main.dol` and both modules from the disc by name, lifts each for its run-time base and BSS, and links them into one `.so` with prefixed symbols, so two images at one address can live side by side.

[BEY / host/gc_host.cpp  L3026-3039](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L3026-L3039)

```cpp
size_t core_for_pc(Machine& m, u32 pc) {
    if (pc < 0x80000000u || (pc & 0x3FFFFFFFu) < 0x3000u) return 0; // vectors, real-mode aliases: main core
    for (const auto& r : m.disc.text_ranges())
        if (pc >= r.first && pc < r.second) return 0;
    u32 mod = rd32be(m.ram + 0x30C8);
    for (int guard = 0; mod >= 0x80000000u && mod < 0x81800000u && guard < 64; ++guard) {
        const uint8_t* h = m.ram + (mod & 0x01FFFFFFu);
        const u32 id = rd32be(h), count = rd32be(h + 0x0C), table = rd32be(h + 0x10);
        if (table >= 0x80000000u && table + 8 * count <= 0x81800000u) {
            const uint8_t* s = m.ram + (table & 0x01FFFFFFu);
            bool here = false;
            for (u32 i = 0; i < count; ++i) {
                const u32 off = rd32be(s + 8 * i), size = rd32be(s + 8 * i + 4);
                if (size && (off & 1) && pc >= (off & ~1u) && pc < (off & ~1u) + size) here = true;
```

The host picks the image by asking the SDK's own module list at `0x800030C8` which module covers the program counter. A module linked at another base, or with a BSS the core was not lifted for, is a loud stop. So is a module with no core.

> **Prove the bytes before the lift**  
> A REL lifted for the wrong base runs the wrong code without an error. Dump the linked module from RAM once and compare it with your linker's output before you spend a lift on it.

**Source**  [BEY / lift/lift-profile.json  L1-12](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/lift/lift-profile.json#L1-L12) · [BEY / host/gc_host.cpp  L3023-3067](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L3023-L3067) · [BEY / docs/PORTING.md  L33-48](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/PORTING.md#L33-L48) · [BEY / scripts/make_core.sh  L10-23](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/scripts/make_core.sh#L10-L23)

### 3.08  Round two waits for a sound

**The first fight froze at the start of round 2. The game was waiting for a voice to finish, and no voice had ever played.**

![Beyblade VForce / collision](images/bey/battle.png)

![Beyblade VForce / Bit-Beast](images/bey/go-bit-beast.png)

*A collision in the stadium, then the player's Bit-Beast on B. Both come from the first live fight after the audio fix.*

The host's stand-in for the audio DSP answered its mail and ran no voices. The game's sound library, MusyX, builds its own command lists for the standard AX microcode, and it waits for a voice's state to say the voice has stopped. That state never changed.

[BEY / host/gc_ax.cpp  L354-378](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_ax.cpp#L354-L378)

```cpp
    while (budget--) {
        const u32 cmd_at = at;
        const u32 cmd = word();
        if (bad) break;
        switch (cmd) {
        case 0x00: // SETUP: a studio's frame starts (its depop block)
            addr32();
            std::memset(main_, 0, sizeof main_);
            std::memset(aux_a_, 0, sizeof aux_a_);
            std::memset(aux_b_, 0, sizeof aux_b_);
            break;
        case 0x01: { // DL_AND_VOL_MIX: another studio's L, R, S into this one
            const u32 a = addr32();
            const s32 vol = word(), vol_a = word(), vol_b = word();
            const u8* q = bus_ptr(a, "studio input");
            if (!q) return false;
            mix_in(q, vol, vol_a, vol_b);
            break;
        }
        case 0x02: // PB_ADDR: head of a chained voice list
            pb_head_ = addr32();
            break;
        case 0x03: // PROCESS
            if (!process_voices(ram, ram_size, aram, aram_size, error)) return false;
            break;
```

The host now does the microcode's frame work. It walks the list, decodes each voice from ARAM (DSP-ADPCM, PCM16 or PCM8), resamples it, applies the envelope and mixes it into the main and aux buses. It writes each voice's state, address and ADPCM history back, and fills the AI-DMA buffer. The size of a voice's parameter block, 0xEC bytes for this SDK, was read from the game's own debug symbols. The command meanings came from the CPU side of the public SDK reconstruction and from the public MusyX runtime, which is CC0. No DSP or emulator code is used.

[BEY / host/gc_ax.cpp  L434-440](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_ax.cpp#L434-L440)

```cpp
        case 0x0F:
            return true;
        default:
            std::snprintf(hexbuf, sizeof hexbuf, "AX: command %04x at %08x (list %08x) not handled", cmd, cmd_at, list);
            error = hexbuf;
            return false;
        }
```

A list command the host does not know is a loud stop that gives its address and the list's. That is how the first MusyX-only command showed itself, a few seconds into a run.

> **Not yet heard**  
> `docs/STATUS.md` says plainly that this output has not been listened to, and that the surround fold, the compressor and the resampler are approximations. A fight that runs to its result proves that voices end on time. It does not prove that they sound right.

**Source**  [BEY / host/gc_ax.cpp  L354-378](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_ax.cpp#L354-L378) · [BEY / host/gc_ax.cpp  L434-440](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_ax.cpp#L434-L440) · [BEY / PROVENANCE.md  L76-83](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md#L76-L83) · [BEY / docs/STATUS.md  L166-175](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L166-L175) · [BEY / docs/STATUS.md  L236-238](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L236-L238)

### 3.09  The card that never finished

**The memory card read as damaged. A trace of card commands showed one erase, and then nothing.**

![Beyblade VForce / Sleep Out](images/bey/sleep-out.png)

*A round ends in a Sleep Out. Fights ran to results like this one before the card worked; the save needed its own fix.*

The SDK erased a block of the card's file table and waited for the card to say it had finished. A card says so on its interrupt line, once the game has enabled card interrupts with command `81 01`. The host never raised it, so the table was never rewritten.

[BEY / host/gc_host.cpp  L2621-2631](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2621-L2631)

```cpp
        case EV_MC_DONE:
            m.mc_status |= 0x01;
            m.mc_status &= ~0x80u;
            m.mc_irq_set = true;
            // The card signals the finished erase/program on its interrupt
            // line (enabled by command 81 01): EXIINT on channel 0, which
            // the SDK waits for before the next page.
            if (m.mc_irq_switch & 1) m.exi_csr[0] |= 0x2;
            exi_update_irq(m);
            card_flush(m);
            break;
```

With the interrupt raised after each erase and page program, the game created its save on an empty card. Every SDK check of the card's ID, directories and block maps passed, and the next boot read the save back. Each test began from a newly formatted card in its own folder.

The launch deserves a line of its own, because it cost several rounds. Pressing A during the countdown, or after the bar has emptied, is a missed launch. Pressing it while the INDICATOR bar fills gold during "Let it…" lands it. The timing was found by recording the launch screen and measuring when the bar filled, not by pressing faster.

> **Lab 05**  
> Start your port on an empty card in an empty save folder. Let the game save, quit, and start it again. Write down whether it read the save, and what you have not shown. Here, continuing a saved player was not reached.

**Source**  [BEY / host/gc_host.cpp  L2621-2631](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L2621-L2631) · [BEY / docs/STATUS.md  L219-232](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L219-L232) · [BEY / README.md  L110-118](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L110-L118)

<a id="ch-4"></a>

## 4. Super Mario Sunshine

### 4.01  The same host, a much larger game

**The second port began from the first one's host, scripts and launcher. The question was how much of a working GameCube port carries over to a game five times its size.**

![Super Mario Sunshine / plane](images/sms/plane.png)

![Super Mario Sunshine / airstrip](images/sms/airstrip-control.png)

*The opening film in the plane, then Mario under control on Delfino Airstrip with the HUD showing Shines, coins and lives. Both come from a run started from the launcher.*

The intake answered the first questions from the disc. One `main.dol`, no REL modules, 21 THP movies and JAudio sound. The lift found 13,141 functions, against Beyblade's 2,345. The graphics carried over almost unchanged. A word-for-word comparison proved this game's `GXBegin` identical to Beyblade's apart from call targets and the `__GXData` slot: the same 2002 SDK build, with the vertex count again in `r31`. The sound did not carry over at all. There were no AX strings in the DOL. The DSP runs Nintendo EAD's own microcode, so the host's AX and MusyX work from the first port does not apply.

| Read this file | Follow this decision |
| --- | --- |
| `lift/dgx.json` | Which GX facts were proved, and which draw stays outside the typed path? |
| `host/gc_host.cpp` | Which microcode is running, and what does each register half hold? |
| `docs/JAUDIO-DSP.md` | What does the game's DSP program do with a voice? |
| `docs/STATUS.md` | What was seen, what was ruled out, and what is still open? |

> **First checkpoint**  
> Before you reuse a host, list what the new disc contains that the old one did not. Here that list had one line, a different sound microcode, and that line became most of the work.

**Source**  [SMS / README.md  L6-18](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L6-L18) · [SMS / docs/STATUS.md  L3-22](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L3-L22) · [SMS / PROVENANCE.md  L34-36](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/PROVENANCE.md#L34-L36)

### 4.02  A draw the typed path must leave alone

**The first boot played the intro film. The next stop came from a draw the lifter had wrapped wrongly.**

[SMS / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/lift/dgx.json#L1-L16)

```json
{
 "gx_lib": [
  "8035A5C4",
  "80363B70"
 ],
 "GXBegin": "8035DF88",
 "GXBegin_sth": "8035E058",
 "gxdata": [
  13,
  -29432
 ],
 "GXBegin_count_reg": 31,
 "gx_scope_skip": [
  "803625E4"
 ]
}
```

The lifter puts each GX drawing function inside a Direct GX scope, so its records go out typed. `GXDrawCubeFace` was cut in the middle of a draw by that wrapper. The lifter gained `gx_scope_skip`, a list of entries that stay outside the scopes, and its GX profiling tool now proposes such entries itself. The profile names one address. Everything else in it was proved against the first port.

> **Read the profile as evidence**  
> Each line in a Direct GX profile is a claim about the game's code. Write down how each one was found. Here, four came from a proof against a known build and one came from a loud stop.

**Source**  [SMS / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/lift/dgx.json#L1-L16) · [SMS / docs/STATUS.md  L86-89](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L86-L89) · [SMS / docs/STATUS.md  L15-20](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L15-L20)

### 4.03  Tell the microcode by its bytes

**The game uploads its own DSP program at boot. The host has to know which program it is before it can answer it.**

[SMS / host/gc_host.cpp  L1233-1243](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1233-L1243)

```cpp
                // The uploaded microcode, by its fingerprint: JAudio (Super Mario
                // Sunshine's jdsp[], 7,392 bytes) or AX (everything else so far).
                u64 h = 0xcbf29ce484222325ull;
                const u32 a = m.rom_ucode_addr & 0x01FFFFFFu, n = m.rom_ucode_len;
                if (u64(a) + n <= kRamSize)
                    for (u32 i = 0; i < n; ++i) h = (h ^ m.ram[a + i]) * 0x100000001b3ull;
                const bool jaudio = n == 0x1CE0 && h == 0x598CD1528550A1E3ull;
                std::fprintf(stderr, "sms-gc: DSP microcode %08x+%x fnv %016llx: %s\n", a, n, (unsigned long long)h,
                             jaudio ? "JAudio" : "AX");
                dsp_set_ucode(m, jaudio ? 4 : 3);
                return;
```

The boot ROM's upload tells the host where the microcode sits and how long it is. The host hashes those bytes. A length of 0x1CE0 and one exact hash mean JAudio, Sunshine's 7,392-byte `jdsp[]`. Anything else is treated as AX, as every earlier game was. The answer decides which protocol the host speaks from then on.

This is a choice the host makes from data, not from the game's name. A second game with the same microcode would get the same handler. A game with a third microcode would reach AX, and AX's own checks would stop it loudly.

> **Lab 06**  
> Find where your game uploads its DSP program. Record the address, the length and a hash of the bytes. Then search for the same hash in another game's notes before you write a single mail handler.

**Source**  [SMS / host/gc_host.cpp  L1226-1245](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1226-L1245) · [SMS / docs/STATUS.md  L107-112](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L107-L112)

### 4.04  A handshake first, then a mixer

**The game waits on the DSP many times a second. A silent game that keeps running needed only the handshake. Sound needed the program's real work.**

[SMS / host/gc_host.cpp  L1272-1288](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1272-L1288)

```cpp
    else if (m.ucode == 4) { // JAudio: a command is a word count (0 = two words, "release halt"), then the words
        Machine::JAudio& j = m.jaudio;
        if (j.need == 0 && (mail & 0xFFFF0000u) == 0xCDD10000u) {
            // __DSPHandler's answers to DSP_FRAME_END / YIELD / DONE: CONTINUE
            // (0xCDD10003) goes on; NEW_UCODE (0xCDD10001) would switch tasks.
            if (mail != 0xCDD10003u) m.loud_stop("JAudio: task switch requested (not implemented)", mail);
            return;
        }
        if (j.need == 0) {
            if (mail > 64) m.loud_stop("JAudio: command word count out of range", mail);
            j.halt_cmd = mail == 0;
            j.need = mail ? mail : 2;
            j.cmd.clear();
            return;
        }
        j.cmd.push_back(mail);
        if (--j.need) return;
```

A JAudio command is a word count followed by the words. A count of zero means two words and a "release halt", the request to render the next sub-frame of the current sync frame. The host checks the count. It accepts only the mails it understands, and stops loudly on a task switch it has not implemented.

The work came in two steps. The first was bookkeeping: the host tracked each voice's position, loop, end and stop, and marked a voice done. That alone let the game release its voices, because the game reads very little back.

[SMS / docs/JAUDIO-DSP.md  L101-104](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/JAUDIO-DSP.md#L101-L104)

```
## What the CPU reads back (JASDSPChannel.cpp)
- enabled, done (isFinish), updateCount and stopRequested (the last two written by the CPU). The microcode's
  essential result for the game's logic is **done**: set when a stopped voice's send volumes have halved to 0, and
  when a non-looping sample ends. Without it voices are never released.
```

The second step was the mixer itself: decode, resample, filter, send to the buses with their volume ramps, then the output stage. The CC0 decompilation describes only the CPU side. What the DSP program does with a voice had to be read from the 7,392 bytes of microcode. A DSP disassembler, `gcdsptool`, did that reading. It was run as a tool only: no microcode and none of the tool's code enter the port. The behaviour is written down in the port's own words in `docs/JAUDIO-DSP.md`. The first recording with the mixer in place had audible voices.

> **Not yet complete**  
> The README lists what the sound still lacks: reverb, oscillator voices and send delays. Audio has not been compared with a real GameCube.

**Source**  [SMS / host/gc_host.cpp  L1272-1300](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1272-L1300) · [SMS / docs/JAUDIO-DSP.md  L7-22](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/JAUDIO-DSP.md#L7-L22) · [SMS / docs/JAUDIO-DSP.md  L101-104](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/JAUDIO-DSP.md#L101-L104) · [SMS / PROVENANCE.md  L109-114](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/PROVENANCE.md#L109-L114) · [SMS / README.md  L146-159](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L146-L159)

### 4.05  Read the direction from the bit the SDK writes

**The game could not get past its intro film. Every upload to ARAM had run backwards and wiped the game's own buffer in main RAM.**

[SMS / host/gc_host.cpp  L2084-2099](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L2084-L2099)

```cpp
        case 0x02A: {
            m.ar_cnt = (m.ar_cnt & 0xFFFF0000u) | (v & 0xFFE0);
            // Bit 31 is the direction, as ARStartDMA writes it (type << 15 in
            // the high half): 0 = ARAM_DIR_MRAM_TO_ARAM, 1 = ARAM_DIR_ARAM_TO_MRAM.
            const u32 count = m.ar_cnt & 0x7FFFFFFFu;
            const bool to_aram = (m.ar_cnt & 0x80000000u) == 0;
            uint8_t* main_ptr = m.ram_ptr(m.ar_mm, count);
            // ARAM addresses past the 16 MiB on the board go to the expansion port, where nothing is plugged in: writes
            // are dropped and reads give zeros (as the reference). Wrapping them into ARAM made the SDK's size probe
            // (__ARChecksize) find a 4 MiB expansion: the game then believed in 20 MiB of ARAM.
            const u32 a = m.ar_ar & 0x03FFFFE0u;
            if (main_ptr && a >= m.aram.size()) {
                if (!to_aram) std::memset(main_ptr, 0, count);
            } else if (main_ptr && a + count <= m.aram.size()) {
                if (to_aram) std::memcpy(m.aram.data() + a, main_ptr, count);
                else std::memcpy(main_ptr, m.aram.data() + a, count);
```

`ARStartDMA` writes the transfer type into the top bit of the count. Zero means main RAM to ARAM, and one means ARAM to main RAM. The host had read the direction from the wrong bit, so uploads ran backwards. The first port had the same bug and never showed it. That port got the fix the same morning, and its recorded route stopped replaying, so it had to be recorded again.

#### The memory that is not there

A later comparison with a reference found a second ARAM fault. The SDK's size probe writes past the 16 MiB on the board. The host wrapped those addresses back into ARAM, so the probe found a 4 MiB expansion and the game believed it had 20 MiB. Addresses past the board now reach an empty expansion port: writes are dropped and reads return zeros. A one-word check of the size the game recorded confirmed 16 MiB.

> **Ask the game what it believes**  
> After a boot, read the sizes the SDK stored for RAM and ARAM and compare them with the hardware. A wrong belief can sit quietly for hours before it breaks something.

**Source**  [SMS / host/gc_host.cpp  L2084-2107](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L2084-L2107) · [SMS / docs/STATUS.md  L135-141](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L135-L141)

### 4.06  Halves of a 32-bit register

**The draw-sync thread exited and the OS deadlocked. Two FIFO registers were read with their halves swapped.**

[SMS / host/gc_host.cpp  L1895-1908](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1895-L1908)

```cpp
    case 0x3000: // PI (32-bit cause/mask: high half at the base address)
        if (off == 0x00) return u16(m.pi_cause >> 16);
        if (off == 0x02) return u16(m.pi_cause & 0xFFFF);
        if (off == 0x04) return u16(m.pi_mask >> 16);
        if (off == 0x06) return u16(m.pi_mask & 0xFFFF);
        // FIFO base / end / write pointer: 32-bit registers, high half at the
        // lower address like the cause and mask (GXGetFifoPtrs reads the write
        // pointer as one word and makes it cached: OSPhysicalToCached).
        if (off == 0x0C) return u16(m.cp_base >> 16);
        if (off == 0x0E) return u16(m.cp_base & 0xFFFF);
        if (off == 0x10) return u16(m.cp_end >> 16);
        if (off == 0x12) return u16(m.cp_end & 0xFFFF);
        if (off == 0x14) return u16(m.cp_wptr >> 16);
        if (off == 0x16) return u16(m.cp_wptr & 0xFFFF);
```

The PI's FIFO base, end and write pointer are 32-bit registers seen as two 16-bit halves. The high half sits at the lower address, as it does for the cause and mask registers right above them. `GXGetFifoPtrs` reads the write pointer as one word and turns it into a cached address. With the halves reversed it got a pointer to nowhere, and the thread that waits on it gave up.

The first port carried the same code. It took the same fix.

> **Check every split register once**  
> List every 32-bit device register your host serves as halves. For each one, write down which half is at the lower address, and where you read that.

**Source**  [SMS / host/gc_host.cpp  L1895-1909](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L1895-L1909) · [SMS / docs/STATUS.md  L86-89](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L86-L89)

### 4.07  Peeks the renderer can answer

**Sunshine decides its sun glare by reading the depth buffer under the sun. The host had answered every such read with zero.**

[SMS / host/gc_host.cpp  L2372-2389](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L2372-L2389)

```cpp
    if ((addr & 0xFF000000u) == 0xC8000000u) {
        // EFB peek through the EFB window. Depth (GXPeekZ, bit 22): Eye of
        // Providence's latest depth snapshot (one frame old) when it has one
        // (0.1.3+); Super Mario Sunshine's TSunModel reads the depth under the
        // sun this way for its glare. The answer comes from the renderer, so
        // it is not deterministic: SMS_EFB_PEEK=0 answers 0 as the Nimbus host
        // does (exact replays). Colour (GXPeekARGB) and no snapshot yet: 0.
        static const bool peek_on = !(BENV("SMS_EFB_PEEK") && !std::strcmp(BENV("SMS_EFB_PEEK"), "0"));
        unsigned z = 0;
        if (peek_on && (addr & 0x400000u) && m.eop.efb_peek_z((addr >> 2) & 0x3FFu, (addr >> 12) & 0x3FFu, z)) {
            ++m.efb_peeks_served;
            return z & 0xFFFFFFu;
        }
        if (m.efb_peeks++ < 3)
            std::fprintf(stderr, "sms-gc: EFB peek %08x (x %u y %u %s) answered 0 (no EFB read-back yet)\n", addr,
                         (addr >> 2) & 0x3FFu, (addr >> 12) & 0x3FFu, (addr & 0x400000u) ? "Z" : "colour");
        return 0;
    }
```

A CPU read through the EFB window with bit 22 set is a depth peek (`GXPeekZ`). The renderer keeps a depth snapshot, one frame old. Its 0.1.3 release added one export so a host can read that snapshot. The host now answers depth peeks from it. Colour peeks, and any peek before the first snapshot, still return zero.

The answer comes from the renderer's timing, so it is not deterministic. `SMS_EFB_PEEK=0` returns to the old answer for runs that must replay exactly. With the snapshot the title screen showed its light rays. The glare itself has not been checked in play.

> **Lab 07**  
> Make one run with peeks answered from the renderer and one with peeks answered zero, on the same recorded input. Note the first field at which the two runs differ. That field marks where the game's logic depends on the picture.

**Source**  [SMS / host/gc_host.cpp  L2372-2389](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/host/gc_host.cpp#L2372-L2389) · [SMS / README.md  L195-203](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L195-L203)

### 4.08  Black blocks and a white sea

**Two faults on the file-select screen looked alike. One was a single bad value in the renderer's lighting. The other is still open at this revision.**

![Super Mario Sunshine / file select](images/sms/file-select-blocks.png)

*File select after the lighting fix: "New" over the lit A, B and C blocks, Mario on the beach and the sea behind him, still mostly white.*

The black squares were the 3D file blocks. Their colour channel uses lights 0 and 1, and light 1 is unused, so its spot attenuation came out as 0/0. The NaN survived a multiply by the light's zero colour, and the integer conversion turned the lit colour black. The renderer now treats a NaN attenuation as 0, as the hardware does. The search took many steps, and each step ruled out one thing: the textures, texture coordinates, normals, fog, mipmaps, the shadow passes and constant destination alpha.

The white sea went the other way. It was traced to one draw, the foam layer of the beach model. The material on the disc matches what the renderer receives, and by the GX formulas that layer is white. So the difference lies in something the game does at run time. The next check is a frame-by-frame comparison with a reference. The record says so plainly instead of guessing a fix.

#### A streak that was not a bug

On the airstrip, pink and orange streaks crossed the runway after the ARAM fix. They looked like a regression. A reference run of the same arrival scene drew the same streaks, and so did the previous renderer release. They are Shadow Mario's paint. Nothing was changed.

> **Before you fix a picture**  
> Get the same scene from a reference first. A fault that the reference also shows is the game. A fault that only you show is yours, and the reference frame tells you where to look.

**Source**  [SMS / docs/STATUS.md  L121-133](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L121-L133) · [SMS / docs/STATUS.md  L135-141](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L135-L141) · [SMS / docs/STATUS.md  L170-200](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/docs/STATUS.md#L170-L200) · [SMS / README.md  L146-152](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L146-L152)

<a id="ch-5"></a>

## 5. Yu-Gi-Oh! The Falsebound Kingdom

### 5.01  A timed bring-up from a working host

**This port was run against a clock, from the moment the disc was unpacked to the first battle won. It started from the host of the Harvest Moon port in chapter 6, which was then the newest one.**

![Yu-Gi-Oh! The Falsebound Kingdom / War Campaign](images/fbk/war-campaign.png)

![Yu-Gi-Oh! The Falsebound Kingdom / first battle](images/fbk/battle-start.png)

*The War Campaign map, then the first battle: Yugi's three monsters against the wolf in the forest arena.*

The first battle was won 43 minutes after the start. Most of that time went to work the earlier ports had already done once. The host, the scripts and the launcher came across from the Harvest Moon port. The graphics profile was proved against Super Mario Sunshine's `GXBegin`, from the same 2002 SDK. The sound microcode was recognised as AX, so the first port's AX work applied as it stood. The core lifted and compiled in four minutes, and the first boot played the opening movie and reached the title on the first try.

| Read this file | Follow this decision |
| --- | --- |
| `docs/STATUS.md` | What happened at each minute of the clock? |
| `host/gc_disc.cpp` | Where does this disc's apploader put the top of the arena? |
| `lift/rel-slots.tsv` | Which battle modules has the game been seen to link, and where? |
| `scripts/rel_modules.py` | How does each pair become an image in the one core? |

> **First checkpoint**  
> Read the timeline in `docs/STATUS.md` from the first line to the first battle won. Mark each step that reused an earlier port's tool or file. The unmarked steps are the work this game asked for.

**Source**  [FBK / docs/STATUS.md  L3-37](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L3-L37) · [FBK / README.md  L18-30](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/README.md#L18-L30)

### 5.02  Name the SDK before you lift it

**A game without a symbol map still has a known SDK inside it. The functions were named by matching their code against two games that were already named.**

[FBK / lift/dgx.json  L1-9](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/lift/dgx.json#L1-L9)

```json
{
 "symbols": "symbols.named.txt",
 "GXBegin": "8004D468",
 "GXBegin_sth": "8004D538",
 "GXBegin_count_reg": 31,
 "gxdata": [
  13,
  -32616
 ],
```

Function discovery split `main.dol` into 2,732 functions. A signature tool then named 776 of them by code signature, call graph and similarity to Super Mario Sunshine and Harvest Moon. The names are what made the next step quick. The GX profiling tool found `GXBegin` at `0x8004D468` by name, then proved it word for word against Sunshine's. The header store is `sth r31` again, and `__GXData` sits at `r13-32616`.

The profile records the symbols file it used by name only, with no path on any machine. A later commit removed exactly such a path from this file.

> **Lab 08**  
> Run your game's DOL through the same naming step with the two nearest named games as references. Count how many SDK functions get names. Then check three names by hand against the SDK source before you rely on any of them.

**Source**  [FBK / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/lift/dgx.json#L1-L16) · [FBK / docs/STATUS.md  L7-11](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L7-L11)

### 5.03  The arena the apploader leaves

**The boot block from the earlier ports put the top of the arena in one place. The question was whether this disc's apploader agrees.**

[FBK / host/gc_disc.cpp  L205-213](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/host/gc_disc.cpp#L205-L213)

```cpp
        // The FST at the top of RAM (room for the stated maximum, 32-byte
        // aligned), bi2 (the 0x2000 bytes at disc 0x440) just below it, ArenaHi
        // 12 bytes lower than the FST's rule gives, as Harvest Moon's apploader
        // (Sep 16 2003) leaves them. This disc's apploader (Apr 10 2002) gives
        // the same value here: its FST maximum 0x1130 puts both rules at
        // 0x817feec0, what the game reports on the reference ("Arena :
        // 0x80295c80 - 0x817feec0").
        fst_addr = (0x80000000u + ram_size - fst_max) & ~31u;
        arena_hi = (0x80000000u + ram_size - 12u - fst_max) & ~31u;
```

Two apploaders give two rules. Harvest Moon's apploader, from 2003, leaves the arena top 12 bytes lower than the FST rule gives. This disc's apploader, from April 2002, uses the FST rule. For this disc's FST maximum of 0x1130 both rules land on `0x817feec0`. That is also the value the game itself prints at boot in a reference run.

So the comment does not claim the rule is right in general. It claims both rules agree for this disc and names the number they were checked against.

> **Check the boot report first**  
> Boot the game once in a reference and copy the arena line the OS prints. Compare it with your host's value before the first long run. A wrong arena top can move every heap the game builds.

**Source**  [FBK / host/gc_disc.cpp  L190-235](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/host/gc_disc.cpp#L190-L235) · [FBK / docs/STATUS.md  L12-15](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L12-L15)

### 5.04  The first attack stops the host

**The first battle started, and the first attack stopped the host. The stop named a module, an address and the fact that no core was lifted for it.**

![Yu-Gi-Oh! The Falsebound Kingdom / Needle Sprinkler](images/fbk/needle-sprinkler.png)

*Kuriboh's Needle Sprinkler hits the wolf. This is the attack that first stopped the host, here running from a lifted module.*

The stop said that REL module 99, linked at `0x8036DC80`, had no lifted core. The disc said there were no REL modules: `main.dol` is the only program the game boots. The battle-effect code is packed instead inside two archives, `effect/b_module.mrg` with 183 modules and `effect/z_module.mrg`, one plain SDK REL per 32 KiB slot.

The first answer was to lift all 183 modules. It missed the real shape of the problem. A battle links one module per fighter, each into its own 32 KiB slot of the heap, so the address a module runs at depends on the slot it lands in. A RAM dump taken at the stop showed five modules linked at once. The address is a property of the run, not of the module.

> **Read the dump before the second lift**  
> When a stop names a module, dump RAM at that stop and read the OS module list. It tells you how many modules are linked at once and at which addresses. That is usually a different question from which modules exist.

**Source**  [FBK / docs/STATUS.md  L24-32](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L24-L32) · [FBK / scripts/rel_modules.py  L3-12](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/scripts/rel_modules.py#L3-L12)

### 5.05  Lift the pairs the game was seen to use

**The answer that worked lifts each module for the slot it was seen in, and stops on any pair nobody has seen.**

[FBK / lift/rel-slots.tsv  L1-7](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/lift/rel-slots.tsv#L1-L7)

```
# Battle-effect REL modules the game links, by the address it links them at (read from guest RAM at the
# host stop that named them): module, base, archive.
181	0x8035DC80	effect/b_module.mrg
205	0x80365C80	effect/b_module.mrg
99	0x8036DC80	effect/b_module.mrg
12	0x80375C80	effect/z_module.mrg
95	0x8037DC80	effect/b_module.mrg
```

Each line is one (module, address) pair, read from guest RAM at the stop that named it. Four modules come from one archive and one from the other.

[FBK / scripts/rel_modules.py  L56-67](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/scripts/rel_modules.py#L56-L67)

```python
    rel = work / "rel" / f"m{mid:03d}.rel"
    rel.write_bytes(data)
    bss = (base + len(data) + 31) & ~31 if bss_size else 0
    opts = {"rel_base": "0x%08X" % base, "gx_profile": "dgx-rel.json"}
    if bss:
        opts["rel_bss"] = "0x%08X" % bss
    tag = f"m{mid:03d}a{base:08x}"   # the lifter: lowercase letters and digits, then _
    prof = f"rel-{tag}-profile.json"
    json.dump({"schema": 1, "target": "gc", "id": "F%05X" % (((mid & 0xFF) << 12) | ((base >> 15) & 0xFFF)),
               "options": opts}, open(work / prof, "w"), indent=1)
    images.append({"file": str(rel), "profile": prof, "prefix": tag + "_"})
    lines.append(f"{mid}:0x{base:08X}:0x{bss:08X}:{tag}_")
```

For each pair the script writes the module's bytes, works out its BSS just past the file, rounded to 32 bytes, and writes a lift profile for that base. It adds an image to the main lift and a line the host reads as `ID:BASE:BSS:PREFIX`. The prefix follows the lifter's rule, lowercase letters and digits ending in `_`. The first prefix broke that rule and the lifter refused it.

With these five images in the core, every attack in the first battle ran from lifted code: Needle Sprinkler, Shadow Claw, Faerie Blade Slash and the wolf's own attack.

> **What is still open**  
> Other battles will link other modules, or these at other slots. The host stops and names each new pair, and it goes into the table. Lifting every module at every slot would be complete, and `docs/STATUS.md` says why that was not done yet: the lifter takes the images one at a time.

**Source**  [FBK / lift/rel-slots.tsv  L1-7](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/lift/rel-slots.tsv#L1-L7) · [FBK / scripts/rel_modules.py  L49-72](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/scripts/rel_modules.py#L49-L72) · [FBK / docs/STATUS.md  L62-67](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L62-L67)

### 5.06  Won, then won again the way a player starts it

**The first win came from a run started straight from the host on a development renderer. It counted for the clock and proved nothing about the path a player takes.**

![Yu-Gi-Oh! The Falsebound Kingdom / victory](images/fbk/victory.png)

![Yu-Gi-Oh! The Falsebound Kingdom / launcher](images/fbk/launcher.png)

*The battle won, with experience for Yugi and his three monsters. Below it, the launcher with disc, renderer release, host and game ready.*

The same battle was then won from the launcher's PLAY button, first on the development renderer and then on the renderer release that setup downloads. It was won once more on the next release when that came out. Each run loaded the save made before the battle, marched the team, beat the wolf and returned to the field map without a loud stop.

The launcher run also found what the clock had hidden. The launcher's controls and tip were still Super Mario Sunshine's. Its About link pointed at the Harvest Moon repository. The smoke test used Sunshine's idle-loop address, and the gate checked for Beyblade's core name. Each one is a line copied from another port that nobody had read again.

> **Lab 09**  
> After you copy a host, search the whole tree for the previous game's ID, title and addresses. List every hit. Each one is either a fact about the new game you still have to find, or a line to delete.

**Source**  [FBK / docs/STATUS.md  L33-60](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L33-L60) · [FBK / README.md  L80-93](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/README.md#L80-L93)

<a id="ch-6"></a>

## 6. Harvest Moon: A Wonderful Life

### 6.01  A farm on a host that already ran two games

**This port started from the Super Mario Sunshine host. The disc brought two things the earlier games did not have together: code modules that load and move while the game runs, and a font the game never reads from RAM.**

![Harvest Moon: A Wonderful Life / first morning](images/hm/first-morning.png)

![Harvest Moon: A Wonderful Life / farm](images/hm/farm-morning.png)

*Free control on the first morning in the farmhouse, then the farm outside it. Both come from the native port.*

The intake read a newer SDK, from 2003, and found three REL modules on the disc: `wlp0`, `wlp1` and `wlp2`. Their headers say how they depend on each other. `wlp2` imports only from the main program. The other two import from `wlp2`, so `wlp2` is a shared base loaded together with one of them. The DSP program is AX, so the sound path came across unchanged. The lift produced 12,191 functions.

The game reached its title, then the farm, then free control on day one. The diary writes the memory card, Continue loads it back, and the same card image loads in a reference. Sleeping through the night into the next morning works too.

| Read this file | Follow this decision |
| --- | --- |
| `host/gc_disc.cpp` | Is this file a disc, and where does its apploader put the arena? |
| `lift/lift-profile.json` | Which module is lifted for which address? |
| `lift/rel-wlp1-profile.json` | How does a module import from one that is not linked yet? |
| `host/gc_host.cpp` | Which lifted copy runs when a module has moved? |

> **First checkpoint**  
> Read the REL headers on your disc before the first boot. Write down which module imports from which. That order tells you which address you will be guessing first.

**Source**  [HM / docs/STATUS.md  L3-31](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L3-L31) · [HM / docs/STATUS.md  L35-48](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L35-L48)

### 6.02  Read the disc by its magic word

**The first stop said the DOL had no sections and no entry point. The host had taken the whole disc for a bare DOL.**

[HM / host/gc_disc.cpp  L45-54](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L54)

```cpp
    // A GameCube disc carries the disc magic word at 0x1C (its six-byte id
    // ends in the maker code, which is not always digits: Natsume's is "E9").
    // Anything else is treated as a bare DOL (games are usually lifted from
    // the disc, but a DOL alone is enough to boot the CPU side).
    const uint8_t* b = image_.data();
    const bool looks_disc = size >= 0x440 && be32(b + 0x1C) == 0xC2339F3Du && be32(b + 0x420) != 0 &&
                            be32(b + 0x420) < size;
    if (looks_disc) {
        is_disc_ = true;
        return parse_disc_header(error);
```

The inherited check asked for a six-character ID whose last two characters are digits. Those two characters are the maker code, and Natsume's is `E9`. The test failed, the disc was read as a DOL, and the DOL parser found nothing it could use. Every GameCube disc carries the same magic word at `0x1C`. The check now reads that word instead.

The fix went back to the Sunshine host as well. A check that only happened to pass for earlier games is a check the next game will fail.

> **Lab 10**  
> List every test your host uses to decide what a file is. For each one, write down which field of the format it reads and whether that field is defined by the format or only common in the games you have seen.

**Source**  [HM / host/gc_disc.cpp  L45-56](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L56) · [HM / docs/STATUS.md  L39-41](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L39-L41)

### 6.03  A module that imports from one not yet linked

**Within 25 ms of boot the game linked `wlp1`. The lifter could not resolve its calls into `wlp2`, which would not be linked for minutes.**

[HM / lift/rel-wlp1-profile.json  L1-16](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/rel-wlp1-profile.json#L1-L16)

```json
{
 "schema": 1,
 "target": "gc",
 "id": "GYWR02",
 "options": {
  "rel_base": "0x8035CFA0",
  "rel_bss": "0x803C6C40",
  "gx_profile": "dgx-rel.json",
  "rel_imports": [
   {
    "file": "wlp2.rel",
    "base": "0x803CB740"
   }
  ]
 }
}
```

`wlp1` was lifted for the base and BSS read from guest RAM at the stop. Its imports from `wlp2` needed an address too, so the profile gives one: the first 32-byte boundary after `wlp1`'s BSS. It is marked provisional, and the host names the real address if the game links `wlp2` anywhere else.

The guess held up because the rule behind it held up. When `wlp2` did link, at the scene slot, its BSS sat at the address predicted from the module's base plus its file size rounded to 32 bytes. That prediction was written down before the run that confirmed it.

> **A guess is allowed if it can fail loudly**  
> Write a provisional address only where the host will stop and name the real one. Record the rule you used to make the guess, so the confirming run tests the rule, not just the number.

**Source**  [HM / lift/rel-wlp1-profile.json  L1-16](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/rel-wlp1-profile.json#L1-L16) · [HM / docs/STATUS.md  L45-48](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L45-L48) · [HM / docs/STATUS.md  L108-112](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L108-L112)

### 6.04  A module that moves

**About 340 guest seconds in, after the puppy scene, the game unloaded `wlp1` and linked it again at another address.**

[HM / lift/lift-profile.json  L7-23](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/lift-profile.json#L7-L23)

```json
    "images": [
      {
        "member": "wlp1.rel",
        "profile": "rel-wlp1-profile.json",
        "prefix": "rel2_"
      },
      {
        "member": "wlp1.rel",
        "profile": "rel-wlp1b-profile.json",
        "prefix": "rel2b_"
      },
      {
        "member": "wlp2.rel",
        "profile": "rel-wlp2b-profile.json",
        "prefix": "rel3b_"
      }
    ]
```

The game places the module wherever its heap has room. One lift for one address could not serve it. The profile now lifts `wlp1` twice, once for each address the game was seen to use, under two prefixes, and lifts `wlp2` for the scene slot.

[HM / host/gc_host.cpp  L3395-3413](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_host.cpp#L3395-L3413)

```cpp
            if (here) {
                // A module the game links at more than one address (Harvest Moon's wlp1 moves with the heap) has one
                // lifted core per address: the one lifted for where it is linked now runs.
                const Core* other = nullptr;
                for (size_t k = 1; k < m.cores.size(); ++k) {
                    const Core& c = m.cores[k];
                    if (c.rel_id != id) continue;
                    if (c.rel_base == mod && (!c.rel_bss || has_section_at(c.rel_bss))) return k;
                    other = &c;
                }
                if (other) {
                    char buf[200];
                    std::snprintf(buf, sizeof buf, "REL module %u is linked at %08x, its core was lifted for %08x (bss %08x)",
                                  id, mod, other->rel_base, other->rel_bss);
                    m.loud_stop(buf, pc);
                }
                char buf[120];
                std::snprintf(buf, sizeof buf, "REL module %u (linked at %08x) has no lifted core", id, mod);
                m.loud_stop(buf, pc);
```

The host runs the copy lifted for where the module is linked now. A module seen at an address no copy was lifted for is a loud stop that names both addresses. A recorded route of 140 input changes from boot to the move checks every new core by replay, and it ran through the move to the frame limit.

> **Watch for a third address**  
> `docs/STATUS.md` says what to do if the game keeps finding new places: make the module's placement deterministic instead of lifting more copies. Count the addresses you have seen before choosing either way.

**Source**  [HM / lift/lift-profile.json  L1-25](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/lift-profile.json#L1-L25) · [HM / host/gc_host.cpp  L3395-3413](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_host.cpp#L3395-L3413) · [HM / docs/STATUS.md  L82-92](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L82-L92)

### 6.05  Text drawn from memory the game had reused

**The title menu was garbled and the dialog text drew as black boxes. The font was intact in RAM at field 900 and gone by field 1,100.**

![Harvest Moon: A Wonderful Life / dialog](images/hm/takakura-dialog.png)

*Takakura's dialogue after the fix. The same box drew black squares before it.*

The search went step by step. A renderer probe found the font: one I4 atlas, 1008 by 648, one quad per glyph. A RAM dump showed the atlas intact at fields 300 and 900. Between 900 and 1,100 the game read other files into that memory. The font file itself never arrived by a disc read, and ARAM did not put it there either. Decoding, palettes, deferral and GPU decode were ruled out one at a time.

The answer was in the hardware, not the host. The game preloads the font into texture memory, TMEM, at boot and then reuses its RAM before the title. From then on it draws text from TMEM. A reference showed the same reuse of that RAM, so the game was behaving correctly. The renderer did not model TMEM preloads and read the texture from RAM at draw time. The renderer now keeps the bytes of each preload, and a later change models TMEM for the pieces the game streams into it during play.

[HM / docs/STATUS.md  L96-104](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L96-L104)

```
- The font (`font.tpl` image 0, I4 1008x648) is preloaded into TMEM at boot
  (`GXPreLoadEntireTexture`) and its RAM reused before the title screen; the
  game draws text from TMEM. Confirmed against the reference: guest RAM at the
  moment the font archive is mounted (frame 1013) shows the same reuse there.
- Eye of Providence did not model TMEM preloads and read the texture from RAM
  at draw time: garbled menus, black boxes. Fixed in Eye of Providence
  `8d5b4ef` (a preloaded map reads the bytes of its load). Text now reads
  correctly (`docs/screenshots/takakura-dialog.png`). Needs an Eye of
  Providence build with that commit (0.1.3 does not have it).
```

The title's pink patch turned out to be the same stale memory. It went away with the same fix.

> **When the bytes are gone, ask where else they live**  
> If data vanishes from RAM but the game still uses it, list the other memories it could be in: TMEM, ARAM, the locked cache, the EFB. Then check whether a reference reuses that RAM too before you call it corruption.

**Source**  [HM / docs/STATUS.md  L59-72](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L59-L72) · [HM / docs/STATUS.md  L94-107](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L94-L107) · [HM / docs/STATUS.md  L121-124](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L121-L124)

### 6.06  The arena twelve bytes lower

**The boot block copied from the earlier ports put the arena top at the FST. This disc's apploader leaves it twelve bytes lower.**

[HM / host/gc_disc.cpp  L205-212](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L205-L212)

```cpp
        // As this disc's apploader (built Sep 16 2003) leaves them, read from the
        // reference's low memory: the FST at the top of RAM (room for the stated
        // maximum, 32-byte aligned), bi2 (the 0x2000 bytes at disc 0x440) just
        // below it, and ArenaHi 12 bytes lower than the FST's own rule gives
        // (the game reports "Arena : ... - 0x817f47a0"). Apploaders differ:
        // Super Mario Sunshine's (2002) ends the arena at the FST.
        fst_addr = (0x80000000u + ram_size - fst_max) & ~31u;
        arena_hi = (0x80000000u + ram_size - 12u - fst_max) & ~31u;
```

The value was read from the reference's low memory, and the game's own boot report confirms it. Applying the same rule to Super Mario Sunshine broke its match with its reference, so that change was reverted there. Sunshine's 2002 apploader ends the arena at the FST.

The record draws the general lesson itself. Each host reproduces one apploader's result. The robust fix for every host in this family is to run the disc's own apploader at boot, as the hardware does, and read the result.

> **Lab 11**  
> Find the apploader's build date on your disc. Compare your host's boot block with the low memory of a reference boot, word by word, before the first long run. Write down every word that differs and why.

**Source**  [HM / host/gc_disc.cpp  L190-234](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L190-L234) · [HM / docs/STATUS.md  L226-236](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L226-L236)

### 6.07  A fix that broke another scene

**A renderer change fixed one scene on the farm and filled a village field with coloured garbage at dusk. It was found by playing on, and held out of the release.**

![Harvest Moon: A Wonderful Life / see-through fade](images/hm/see-through-fade.png)

![Harvest Moon: A Wonderful Life / village field](images/hm/village-field-garbage.png)

*The building fades finely and the player shows through it. Below, the village field at dusk with the same renderer change: blocks of coloured garbage.*

When a building stands between the camera and the player, the game fades it with a screen-door dissolve. Small masks are projected onto the screen with a scale register set by hand. The renderer ignored a hand-set coordinate scale outside indirect texturing and stretched the mask across the screen in 40-pixel blocks. The change that honoured the scale fixed the fade.

Later, by the log house in the village, the fenced field filled with garbage from about 7 PM. The previous renderer release drew the old blocky fade there and no garbage. With only the new change reverted, the garbage went away. A probe at that spot found exactly one draw the new rule changed: a 320 by 224 copy sampled through a texture coordinate whose scale register still said 512 by 512. The release that followed shipped the two TMEM fixes and the lighting fix from Sunshine, and left this change out.

> **Bisect before you explain**  
> When a picture breaks after several changes, take them out one at a time on the same save at the same spot. Name the change that causes it first. Only then probe for why.

**Source**  [HM / docs/STATUS.md  L139-150](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L139-L150) · [HM / docs/STATUS.md  L172-216](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L172-L216) · [HM / docs/STATUS.md  L255-261](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L255-L261)

<a id="ch-7"></a>

## 7. Power Rangers: Dino Thunder

### 7.01  A newer SDK, a bigger engine

**This port took the Falsebound Kingdom host and pointed it at a game built on a late-2003 SDK, RenderWare and Havok. The first picture came 41 minutes after the clock started.**

![Power Rangers: Dino Thunder / intro](images/dt/intro.png)

![Power Rangers: Dino Thunder / Reefside](images/dt/reefside.png)

*The intro movie, decoded by the game's own Bink player, then the Tyranno Zord in Reefside at night on Mission 1.*

The intake was quick, because most of its steps were now routine. The disc has no REL modules, so the battle-module step from Falsebound Kingdom was removed. Function discovery found 10,998 functions and the lift 11,297. The signature tool named 716 SDK functions against Harvest Moon, Super Mario Sunshine and Falsebound Kingdom. `GXBegin` was proved word for word against Harvest Moon's, from the same 2003 SDK. The boot block needed no change: the host's rule already gave the arena top that a reference reports for this disc.

Three stops came after that. Each one is a section of this chapter.

| Read this file | Follow this decision |
| --- | --- |
| `host/gc_host.cpp` | Which microcodes are accepted, and how does a FIFO breakpoint fire with no FIFO? |
| `host/gc_ax.cpp` | What does the host do with a parameter-block field it does not apply? |
| `README.md` | What did the renderer have to learn to show these movies? |
| `docs/STATUS.md` | Where did play stop? |

> **First checkpoint**  
> Count the steps in the timeline that took under five minutes. Then read the three that took longer. That ratio is what four earlier ports buy you.

**Source**  [DT / docs/STATUS.md  L3-33](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L3-L33) · [DT / README.md  L229-248](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L229-L248)

### 7.02  Accept a microcode only by its fingerprint

**The first boot stopped on the DSP microcode. It was an AX the host had not seen, and the old rule would have accepted it without a check.**

[DT / host/gc_host.cpp  L1408-1418](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1408-L1418)

```cpp
                u64 h = 0xcbf29ce484222325ull;
                const u32 a = m.rom_ucode_addr & 0x01FFFFFFu, n = m.rom_ucode_len;
                if (u64(a) + n <= kRamSize)
                    for (u32 i = 0; i < n; ++i) h = (h ^ m.ram[a + i]) * 0x100000001b3ull;
                const bool jaudio = n == 0x1CE0 && h == 0x598CD1528550A1E3ull;
                const bool ax = (n == 0x1F20 && h == 0x78B0D72937588197ull) || (n == 0x19E0 && h == 0x22F550C4A656EDE8ull) ||
                                (n == 0x1EC0 && h == 0xDF45D3DC67675988ull) ||
                                (n == 0x1F00 && h == 0x7708BDFA41638A48ull);  // AX library Apr 5 2004 (checked in Battalion Wars)
                std::fprintf(stderr, "dt-gc: DSP microcode %08x+%x fnv %016llx: %s\n", a, n, (unsigned long long)h,
                             jaudio ? "JAudio" : ax ? "AX" : "unrecognised");
                if (!jaudio && !ax) m.loud_stop("unrecognised DSP microcode (its fnv above): no handler", n);
```

Before this port, any microcode that was not JAudio was taken for AX. That was a guess with a default. Now the host accepts a microcode only when its length and hash match one whose command protocol has been checked, and stops loudly on any other, naming its fingerprint. This game's AX, 0x1EC0 bytes from a December 2003 library, was checked and added to the list.

The protocol check found one real difference. This SDK's voice parameter blocks are 0xF4 bytes, not 0xEC, and they add a low-pass block.

[DT / host/gc_ax.cpp  L39-42](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_ax.cpp#L39-L42)

```cpp
    // Later SDKs (Power Rangers: Dino Thunder's AX, Dec 2003) add a low-pass block here: on, yn1, a0, b0. Older
    // layouts have padding (zero) in its place. This frame does not apply the filter, so a voice that turns it on
    // is a loud stop, never a silent difference.
    PB_LPF_ON = 0xBA,
```

The host's frame reads the blocks at the same offsets as before. It does not apply the new filter, so a voice that turns it on stops the run. A sound that plays without its filter would be a silent difference. A stop names the voice.

**Source**  [DT / host/gc_host.cpp  L1397-1421](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1397-L1421) · [DT / host/gc_ax.cpp  L249-255](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_ax.cpp#L249-L255) · [DT / docs/STATUS.md  L29-35](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L29-L35)

### 7.03  Frames paced by FIFO breakpoints

**After the microcode the game waited forever on its loading card. There were no video fields and no new log lines.**

The main thread waited in an unnamed function under `main`. Reading it showed how the game paces its ring of frames. It sets a GP FIFO breakpoint with `GXEnableBreakPt`. When the GPU reaches that point in the FIFO, a callback frees a frame and wakes the drawing thread. The host had no FIFO bytes at all, because every draw goes out as typed records. So the breakpoint could never be reached.

[DT / host/gc_host.cpp  L2010-2021](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L2010-L2021)

```cpp
bool cp_at_breakpoint(const Machine& m) { return m.bp_active && gx_pos(m) >= m.bp_offset; }
u32 cp_bp_addr(const Machine& m) { return ((u32(m.mmio[0x3E / 2]) << 16) | m.mmio[0x3C / 2]) & 0x3FFFFFE0u; }
// The read pointer: the write pointer, or the breakpoint while the stream has not reached it.
u32 cp_read_ptr(const Machine& m) { return m.bp_active && !cp_at_breakpoint(m) ? cp_bp_addr(m) : cp_write_ptr(m); }
void cp_update_irq(Machine& m) { m.pi_set(Machine::PI_CP, cp_at_breakpoint(m) && (m.mmio[0x02 / 2] & 0x20)); }
void cp_update_breakpoint(Machine& m) {
    m.bp_active = (m.mmio[0x02 / 2] & 0x2) != 0;
    if (m.bp_active) {
        const u32 size = fifo_size(m), bp = cp_bp_addr(m), w = cp_write_ptr(m) & 0x3FFFFFE0u;
        const u32 dist = (w >= bp ? w - bp : w + size - bp) % size;
        const u64 pos = gx_pos(m);
        m.bp_offset = pos >= dist ? pos - dist : 0;
```

The host now keeps the FIFO write and read pointers in step with the typed stream. It maps a breakpoint to a position in that stream by its distance behind the write pointer. When the stream passes that position, CP status reports the breakpoint and the CP interrupt fires if the game has enabled it.

The trace also showed the CP register map was wrong. Offsets 0x3C and 0x3E had been taken for the FIFO base. They are the breakpoint. The base is at 0x20 and the end at 0x24.

> **No bytes is not no FIFO**  
> A typed stream removes the FIFO's bytes, not its registers. List every FIFO register your game reads and give each one a value derived from the stream. A game can wait on a pointer as easily as on an interrupt.

**Source**  [DT / host/gc_host.cpp  L1999-2025](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1999-L2025) · [DT / host/gc_host.cpp  L2255-2270](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L2255-L2270) · [DT / docs/STATUS.md  L36-42](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L36-L42)

### 7.04  Movies the GPU never drew

**With the breakpoints in place the intro movies ran with sound, and the screen stayed black.**

The game's Bink player decodes each movie frame straight into the XFB from the CPU, as it does on the console. No GX draw is involved. The renderer showed only pictures the GPU had made, so a CPU-written frame had nothing to show it.

[DT / README.md  L260-269](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L260-L269)

```
- [`49ef132`](https://github.com/thebabyhippo303/eye-of-providence/commit/49ef132):
  a display copy remembers the guest RAM it covers; when the CPU has written
  a picture there since, that picture is shown, uploaded in time for the
  same frame.
- [`1824c61`](https://github.com/thebabyhippo303/eye-of-providence/commit/1824c61):
  only the copy's own rows count (Cars uses the rows past its copy for other
  data and flashed green frames).
- [`2da1430`](https://github.com/thebabyhippo303/eye-of-providence/commit/2da1430):
  memory still zero is shown black, not green. This game's Bink player draws
  its first frame from the top down, and two half-drawn frames had flashed
```

The renderer change came in three steps, and the second and third were found by other games and by this one. A display copy remembers the guest RAM it covers, and a picture the CPU has written there since is shown, uploaded in time for the same frame. Then only the copy's own rows count, because Cars used the rows past its copy for other data and flashed green frames. Then memory that is still zero shows black, not green, because this game's player draws its first frame from the top down. The three went out together in one renderer release.

> **Check the black frames too**  
> When you test a movie path, count the frames, not just the ones that look right. A frame-by-frame check found two mostly green frames out of several thousand here before that release.

**Source**  [DT / README.md  L252-272](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L252-L272) · [DT / docs/STATUS.md  L43-47](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L43-L47)

### 7.05  Two games on one core

**Two ports running side by side each pinned their CPU thread to the fastest core. Both chose the same one, and each ran at half speed.**

[DT / host/gc_host.cpp  L3722-3725](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L3722-L3725)

```cpp
// Each game holds its physical core with a lock file in /dev/shm for its whole
// life (the kernel lets go when the process ends), so a second game started
// beside it takes the next fastest free core: two games pinned to one core ran
// at half speed each (laptop, cpus 1-4 all 4.8 GHz, every game chose cpu 1).
```

The thread-placement code from the first port picks the fastest core with its sibling free. It did that well for one game. With two games it picked the same core twice. Each game now holds its core with a lock file for its whole life, and the kernel releases the lock when the process ends. A second game started beside it takes the next fastest free core.

This is a host fix for a test setup, not for players. It matters as soon as two ports are compared on one machine.

> **Lab 12**  
> Start two ports at once on one machine. Read which core each CPU thread is on. Then stop the first and start a third, and check that the third takes the freed core.

**Source**  [DT / host/gc_host.cpp  L3718-3730](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L3718-L3730) · [DT / docs/STATUS.md  L57-59](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L57-L59)

### 7.06  Mission 1, and where play stopped

**The port reached Mission 1 and the Tyranno Zord under control. A fight was not reached, and the record says so.**

![Power Rangers: Dino Thunder / Power Cells](images/dt/power-cells.png)

![Power Rangers: Dino Thunder / power up](images/dt/power-up.png)

*The goal, "Grab all of the Power Cells", then a Power Cell taken: "Great! Tyranno's power levels have increased."*

From the Main Menu the game showed Mission 1's prompt and briefing, then put the Zord under control in Reefside. Power Cells were taken in a second run. Neither run was saved. A later run on the renderer release resumed the adventure from the memory card and drove the Zord through Reefside toward the Red Mission Beacon. Tar slowed it, and the game said "Your Zord can't jump while in tar". A power pylon was knocked down. Play stopped there, before the first fight.

The host was then brought up to the newer version that later ports had developed: save states, and a draw-done held behind a pending GPU token. That was checked in the attract demo, with a state saved and loaded back.

> **Write where play stopped**  
> End every play record with the last thing you saw and the next thing the game asks for. Here that is the tar, the beacon still ahead, and a fight that was not reached.

**Source**  [DT / README.md  L155-161](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L155-L161) · [DT / docs/STATUS.md  L48-56](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L48-L56) · [DT / docs/STATUS.md  L71-72](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L71-L72)

<a id="ch-8"></a>

## 8. BIONICLE Heroes

### 8.01  A 2004 SDK on a 2003 host

**This port started from the Dino Thunder host. The SDK on the disc was built in April and May 2004, the newest in the book so far.**

![BIONICLE Heroes / Zone Select](images/bh/zone-select.png)

![BIONICLE Heroes / Piraka Bluff](images/bh/piraka-bluff.png)

*The hub's Zone Select hall with Vezok's Coastline open, then Toa Kongu in control on Piraka Bluff.*

The disc has no REL modules, an AX sound library, 725 DSP-ADPCM sounds and four movies the game decodes itself. Its `GXBegin` and its matrix loads were proved word for word against Dino Thunder's, though this GX library was built a few months later. The host came across with the per-core lock from the previous chapter.

The lift itself stopped before any boot. That stop, and two that followed in the first minutes of play, are this chapter.

| Read this file | Follow this decision |
| --- | --- |
| `lift/lift-profile.json` | Which reachable word may the lift refuse to translate, and how? |
| `host/gc_host.cpp` | Where do display-list bytes go, and when is a draw-done raised? |
| `docs/STATUS.md` | What was played, and from which save state? |
| `README.md` | Which keys save and load a state? |

> **First checkpoint**  
> Before the first boot, read the lift report from end to end. A lift that stops tells you something about the game's code that no boot would show you.

**Source**  [BH / docs/STATUS.md  L3-20](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L3-L20) · [BH / README.md  L167-192](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/README.md#L167-L192)

### 8.02  A word the linker stripped

**The strict lift stopped on a reachable word of zeros. It sits right after a function's return, and a `bl` calls it.**

[BH / lift/lift-profile.json  L1-11](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/lift/lift-profile.json#L1-L11)

```json
{
  "schema": 1,
  "target": "gc",
  "id": "GVHE4F",
  "options": {
    "gx_profile": "dgx.json",
    "known_stops": [
      "8022299C:00000000"
    ]
  }
}
```

The word at `0x8022299C` is the start of a callee the linker removed. On a GameCube, executing it raises an illegal-instruction exception. The lifter refuses any reached instruction it cannot translate, which is the right default. Here the game has a path that would fault on hardware too.

The profile names that one word and its expected value. The lift checks the word, ends that path with a trap, and stays strict everywhere else. If the word on the disc is not zero, the lift refuses again. The option was first carried as a patch to a private copy of the pinned kit, following an earlier port that had met the same case. It later went into the public lifter, and the patch was dropped.

> **Name the exception, not the rule**  
> When a strict tool refuses, find the smallest fact that makes the case safe and write that fact down, here one address and one expected word. Never turn the check off for the file.

**Source**  [BH / lift/lift-profile.json  L1-11](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/lift/lift-profile.json#L1-L11) · [BH / docs/STATUS.md  L21-29](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L21-L29) · [BH / docs/STATUS.md  L69-69](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L69-L69)

### 8.03  Display lists written to guest RAM

**The game records display lists at run time. The path for them had been written minutes earlier for Battalion Wars, in chapter 9, and it came across unchanged.**

[BH / host/gc_host.cpp  L1718-1730](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/host/gc_host.cpp#L1718-L1730)

```cpp
// The CP link is off (a display list is recording): the bytes go into guest RAM at the PI FIFO write pointer,
// in 32-byte bursts that wrap from the FIFO's end to its base, as the console's processor interface does.
void gp_record(Machine& m, u64 value, u8 size) {
    for (int i = int(size) - 1; i >= 0; --i) {
        const u32 a = (m.pi_wptr + m.pi_burst) & 0x01FFFFFFu;
        if (a >= kRamSize) m.loud_stop("display-list byte outside guest RAM", m.pi_wptr + m.pi_burst);
        m.ram[a] = u8(value >> (8 * i));
        ++m.dl_bytes;
        if (++m.pi_burst == 32u) {
            m.pi_burst = 0;
            m.pi_wptr = m.pi_wptr == m.pi_end ? m.pi_base : m.pi_wptr + 32u;
        }
    }
```

While a list records, the gather pipe must not feed the GPU at all. `GXBeginDisplayList` turns the CP link off and points the CPU's FIFO at the list's buffer. On the console the gather pipe's bytes then go to RAM, not to the GPU. The host does the same: bytes go into guest RAM at the PI write pointer, in 32-byte bursts that wrap from the FIFO's end to its base. While the link is on, the core's typed records go to the renderer as before.

The host now keeps the PI FIFO apart from the CP's. While they are linked, both describe the same FIFO and the CP's model answers. While a list records, the PI's does. Any gather-pipe byte outside these two cases has no path and is a loud stop.

**Source**  [BH / host/gc_host.cpp  L710-716](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/host/gc_host.cpp#L710-L716) · [BH / host/gc_host.cpp  L1714-1730](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/host/gc_host.cpp#L1714-L1730)

### 8.04  A finish cleared before it was seen

**Past GX init the game waited forever in `GXWaitDrawDone`. Both the draw-done and a token had been raised, in the same slice.**

[BH / host/gc_host.cpp  L1757-1773](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/host/gc_host.cpp#L1757-L1773)

```cpp
void det_sync(Machine& m) {
    EopSession& e = m.eop;
    if (m.fin_after_token && !(m.pe_ctrl & 0x4)) { // the token is acknowledged: now the draw-done
        m.fin_after_token = false;
        m.pe_ctrl |= 0x8;
        pe_update_irq(m);
    }
    if (e.fin_req == m.det_fin_raised && e.host_tokens.empty()) return;
    m.gpu_wait_s += e.wait_executed();
    for (; !e.host_tokens.empty(); e.host_tokens.pop_front()) {
        m.pe_token = u16(e.host_tokens.front().value);
        if (e.host_tokens.front().irq) m.pe_ctrl |= 0x4;
    }
    if (e.fin_req != m.det_fin_raised) {
        m.det_fin_raised = e.fin_req;
        if (m.pe_ctrl & 0x4) m.fin_after_token = true; // as the GPU would: the finish comes after the token's handler
        else m.pe_ctrl |= 0x8;
```

The token's handler writes the PE control register back exactly as it read it. That write also acknowledged the draw-done status raised beside it, so the finish handler never ran. On the GPU the finish comes after the token's handler. The host now does the same: a draw-done that meets a pending token waits until the game has acknowledged the token, and only then raises its status.

The first picture followed, the health and safety screen. This change went into the host line the later ports started from.

> **Lab 13**  
> Trace every write your game makes to an interrupt status register for one frame. For each write, note which bits it clears on purpose and which it clears only because they were set when it read the register.

**Source**  [BH / host/gc_host.cpp  L1752-1775](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/host/gc_host.cpp#L1752-L1775) · [BH / docs/STATUS.md  L37-42](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L37-L42)

### 8.05  Save states from the next port's host

**Reaching a fight from boot took many minutes of menus. Save states, written for the Battalion Wars host, came across with the same code.**

![BIONICLE Heroes / save states](images/bh/save-states.png)

*The F1 menu's Save and Load, beside the F5 and F7 keys in the window.*

F5 saves a state and F7 loads the newest. The F1 menu has Save and Load, and `--load-state FILE` starts a run from a file. The proof in this game was short and complete: save in the hub courtyard, walk into the temple corridor, load, and see the courtyard drawn correctly again. States were then made in the hub, at the zone, at the portal and at the start of the level.

A state belongs to one lifted core. The host refuses a state made with another lift of the game.

**Source**  [BH / docs/STATUS.md  L31-36](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L31-L36) · [BH / README.md  L143-157](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/README.md#L143-L157)

### 8.06  The first fight on Piraka Bluff

**From the level-start state, Toa Kongu fought the first enemies with his laser and shot open the blue containers.**

![BIONICLE Heroes / first enemy](images/bh/first-enemy.png)

*Toa Kongu's laser takes out the first enemy on Piraka Bluff.*

The menus had already worked from a fresh boot: the intros, the title, a new game, the memory-card file and the first save, the autosave notice, then Toa Jaller in the hub. The fight came from the portal to Piraka Bluff, after the level's opening scene. The counter rose as enemies fell and containers opened, with health still full.

A second fight was played live from the level-start state and recorded. Kongu fought to his last heart and fell, and the game switched to the next Toa. Every replay from the same state matched the live run picture for picture. The timing figures taken from those runs are marked as not clean in the repository, because the machine was busy with other work, and they are to be measured again.

> **Lab 14**  
> Record one fight from a save state with your host's pad recorder. Replay it twice. Compare the two runs picture by picture before you take any timing from them.

**Source**  [BH / docs/STATUS.md  L43-56](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L43-L56) · [BH / docs/STATUS.md  L57-62](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L57-L62) · [BH / docs/STATUS.md  L70-70](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L70-L70)

<a id="ch-9"></a>

## 9. Battalion Wars

### 9.01  Two bring-ups from one host at once

**Battalion Wars and BIONICLE Heroes were started from the Dino Thunder host within minutes of each other. Several fixes were written here first and carried across.**

![Battalion Wars / title](images/bw/title.png)

![Battalion Wars / briefing](images/bw/briefing.png)

*The title screen, then the first mission's briefing.*

The disc has no REL modules and 3,323 files. The lift found 13,748 functions, the largest executable in the book after Super Mario Sunshine. The usual function-discovery tool was not used on it: its relocation pass asked for 103 GB at once and was stopped by a memory cap. The boundaries were found another way, and the SDK was named by code signature against the earlier ports.

Display lists recorded at run time, the newer AX microcode and save states were all written for this port first. The draw-done order went the other way: it was found in BIONICLE Heroes and came across later.

| Read this file | Follow this decision |
| --- | --- |
| `lift/dgx.json` | Which register holds the vertex count in this `GXBegin`? |
| `host/gc_host.cpp` | What happens to gather-pipe stores while the CP link is off? |
| `docs/STATUS.md` | What did each stop say, and what was played? |
| `README.md` | How is a save state made and refused? |

> **First checkpoint**  
> When two ports share a host and run at once, keep one list of host changes with the port that found each. Read this chapter's list against chapter 8's before you copy either host.

**Source**  [BW / docs/STATUS.md  L3-15](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L3-L15) · [BW / docs/STATUS.md  L75-78](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L75-L78)

### 9.02  A 2004 library with an older register

**The profile was proved against Dino Thunder's `GXBegin`, though this disc's SDK is from April and May 2004. The vertex count is in `r30` here.**

[BW / lift/dgx.json  L1-9](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/lift/dgx.json#L1-L9)

```json
{
 "symbols": "symbols.named.txt",
 "GXBegin": "80163548",
 "GXBegin_sth": "801635F4",
 "GXBegin_count_reg": 30,
 "gxdata": [
  13,
  -13176
 ],
```

The three 2002 games before it keep the count in `r31`, and their profiles say so. Harvest Moon, Dino Thunder and BIONICLE Heroes keep it in `r30`, the lifter's default, so their profiles leave the key out. This profile writes `r30` explicitly. Either way the register is a fact proved from the game's code by the word-for-word comparison, not one read off the SDK date.

The lift then stopped on a reachable zero word at `0x801447C0`, after a function's return, on an exit path beside `PPCHalt`. It is the same case as chapter 8, and it got the same answer: one known stop naming the address and the expected word.

> **Lab 15**  
> For each port's `lift/dgx.json` in this book, write down the SDK date and the count register. Note how often the register changes between neighbouring dates. Then decide whether you would ever guess it.

**Source**  [BW / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/lift/dgx.json#L1-L16) · [BW / docs/STATUS.md  L16-29](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L16-L29)

### 9.03  An incomplete draw at a command boundary

**The first boot stopped after eight fields. The host had found the start of a draw with no end, at a command boundary.**

[BW / host/gc_host.cpp  L1696-1703](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L1696-L1703)

```cpp
        // An incomplete draw at a command boundary: with no FIFO path it
        // cannot go on. Loud stop (never a silent fallback).
        for (unsigned i = 0; i < 16; ++i) {
            const LiftLog& l = g_lift_log[(g_lift_pos + i) % 16];
            if (l.open) std::fprintf(stderr, "[lift] mode=%d open=%u acc=%u n=%u pc=%08x head=%02x%02x%02x%02x\n", l.mode,
                                     l.open, l.acc, l.n, l.pc, l.head[0], l.head[1], l.head[2], l.head[3]);
        }
        m.loud_stop("incomplete Direct GX draw at a command boundary", open);
```

The stop prints the last open draws before it gives up, and those showed what was happening. The game records display lists while it runs. The SDK's `GXBeginDisplayList` and `GXEndDisplayList` are linked apart from the rest of the GX library. Recording turns the CP link off, points the CPU FIFO at a buffer, and writes a draw of 36 vertices with one 8-bit index per attribute. The host had no recording path, so it took those writes for a live draw that never closed.

[BW / host/gc_host.cpp  L2235-2243](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L2235-L2243)

```cpp
// CP_CTRL bit 4 (GPLinkEnable): on, the gather pipe feeds the GP (the core's typed records); off, a display list
// is recording into the CPU FIFO (the core's stores come here, and go into RAM).
void set_gp_link(Machine& m, bool on) {
    if (on == m.gp_linked) return;
    if (!on && m.gx_draw_open && *m.gx_draw_open) m.loud_stop("CP link turned off inside an open draw", *m.gx_draw_open);
    m.gp_linked = on;
    for (Core& c : m.cores)
        if (c.gp_direct) *c.gp_direct = on ? 1 : 0;
    if (!on) ++m.dl_lists;
```

The fix follows the console. While the link is off, the core's gather-pipe stores reach the host and go into guest RAM at the PI FIFO write pointer, in 32-byte bursts. The PI FIFO is kept apart from the CP's, so `GXEndDisplayList` reads the list's true size. Playback is the renderer's typed display-list call. Turning the link off inside an open draw is a loud stop of its own.

> **A stop that prints its history**  
> When a stop can only be explained by what came before it, make the host print a short ring of the last events at the stop. Here sixteen lift records were enough to see a draw that started in a buffer, not in the GPU.

**Source**  [BW / host/gc_host.cpp  L1695-1704](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L1695-L1704) · [BW / host/gc_host.cpp  L2235-2248](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L2235-L2248) · [BW / docs/STATUS.md  L30-41](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L30-L41)

### 9.04  A microcode accepted by its fingerprint

**Seventy-one seconds in, the sound microcode stopped the run. It was a 0x1F00-byte AX from a library of 5 April 2004.**

The host accepts a microcode only by its fingerprint, the rule from chapter 7. This one was new, so the stop named it. Before adding it, its parameter blocks were dumped. They are 0xF4 bytes, like Dino Thunder's. The pointers, the ITD buffer and the update data sit where the frame reads them, and nothing past the low-pass block at +0xBA is read. So the frame's offsets hold.

The record also says what this check did not cover. Every voice in the dump was idle, so a playing voice's format, loop and pitch fields were not seen.

> **Say what your sample saw**  
> A dump proves the fields it caught in use. List the fields that were zero or idle in every sample, and keep them on the open list until a run shows them set.

**Source**  [BW / docs/STATUS.md  L42-48](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L42-L48)

### 9.05  Save states that refuse the wrong run

**Reaching a mission took minutes of menus each time. Save states were added here first and checked in a menu, then in a 3D scene.**

![Battalion Wars / save states](images/bw/save-states.png)

*Save and Load in the F1 menu, with F5 and F7 in the window.*

A state holds the machine, about 42 MB. The first test saved on the health and safety screen, moved on to the Nintendo logo and loaded: the screen came back and the game went on from it. The 3D test saved in the first mission's opening scene, ran on, loaded, and the same scene came back drawn correctly. After a load the memory card check still passes.

[BW / host/gc_host.cpp  L3548-3552](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L3548-L3552)

```cpp
    const char* why = !io.ok || std::memcmp(magic, kStateMagic, 8) ? "not a Battalion Wars state"
                      : version != kStateVersion                     ? "made by another state version"
                      : std::memcmp(game, m.module->game, 6)         ? "made for another game"
                      : fp != state_core_fingerprint(m)              ? "made with another lift of the game (states belong to one core)"
                                                                     : nullptr;
```

A state names its magic, its version, the game and a fingerprint of the lifted core. A load that matches none of the four is refused with the reason. When the draw-done order from chapter 8 came across, the held draw-done became part of a state, the version went to 2, and version 1 states are refused.

**Source**  [BW / host/gc_host.cpp  L3540-3556](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L3540-L3556) · [BW / docs/STATUS.md  L64-78](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L64-L78)

### 9.06  Combat Patrol and the first fight

**The first mission was played live with the keyboard: the training camp, the target range, then the patrol and its first targets.**

![Battalion Wars / trench](images/bw/trench.png)

![Battalion Wars / listening post destroyed](images/bw/post-destroyed.png)

*Past the trenches on the patrol, then a Tundran listening post destroyed with lock-on fire.*

The opening scene played in 3D, then control came at the game's 30 FPS in the training camp. The jump over the obstacles worked, and the target range was cleared with lock-on fire, L to lock and A to fire. The game's own controls screen confirmed the mapping. Past the camp, on the patrol, the two Tundran listening posts were destroyed. That was the first fight.

> **Lab 16**  
> Read your game's own controls screen before you play the first mission, and write its table next to your host's key map. Check one action from each row in play.

**Source**  [BW / docs/STATUS.md  L49-62](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/docs/STATUS.md#L49-L62) · [BW / README.md  L18-44](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/README.md#L18-L44)

<a id="ch-10"></a>

## 10. Finding Nemo

### 10.01  A disc that brought its own names

**The Finding Nemo disc carries an unstripped ELF next to `main.dol`. If it is the same build, every function in the game has its real name.**

![Finding Nemo / Going To School](images/fn/going-to-school.png)

![Finding Nemo / rings of bubbles](images/fn/rings-of-bubbles.png)

*The first level, Going To School, then Nemo swimming through a ring of bubbles with Marlin ahead.*

The port started from the BIONICLE Heroes host. The disc has no REL modules, an SDK from April 2003, the AX microcode already accepted for Dino Thunder, and 60 movies in HVQM4 that the game decodes itself. The file `/GCNemo.elf` holds a symbol table of 5,587 functions. Whether those names could be used depended on one question: is this ELF the build in `main.dol`?

| Read this file | Follow this decision |
| --- | --- |
| `docs/STATUS.md` | How was the ELF proved to be this build, after a wrong first answer? |
| `lift/lift-profile.json` | Which reachable word does the lift end at, and why is that safe? |
| `scripts/run.sh` | Where does the idle loop's address come from? |
| `host/gc_host.cpp` | How does the host check that address before it uses it? |

> **First checkpoint**  
> List every executable-looking file on your disc, not only `main.dol`. An ELF, a map file or a second DOL can save you hours, once you have shown it matches.

**Source**  [FN / docs/STATUS.md  L12-19](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L12-L19) · [FN / README.md  L21-47](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/README.md#L21-L47)

### 10.02  Prove the ELF is this build

**The first comparison said the ELF was a different build. It was wrong, and the next entry in the record says so.**

[FN / docs/STATUS.md  L27-32](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L27-L32)

```
- 00:41 correction: the 00:40 comparison read the ELF's program segments
  wrongly. `dtk elf2dol GCNemo.elf` gives a DOL whose code and data sections
  are byte-identical to `main.dol` (all 48 differing bytes are in the DOL
  header's section table, which dtk lays out with two extra small
  sections). So the ELF is this build: `dtk elf config` gives its
  `symbols.txt` with 5,587 functions, valid for `main.dol` by address.
```

The first comparison read the ELF's program segments wrongly. Converting the ELF to a DOL with the same tool that splits DOLs, and comparing section by section, gave the right answer. Every code and data byte matches. The only bytes that differ are in the DOL header's section table, which the converter lays out with two extra small sections. So the ELF's names are valid for `main.dol` by address.

The correction was written as a new entry, with its time, directly after the wrong one. The wrong entry was not erased. A reader can see both, and see why the second one replaced the first.

> **Lab 17**  
> If your disc has a second executable, convert it to the same format as `main.dol` and compare section by section. Write down how many bytes differ and where they sit. Do not use its names until every differing byte is explained.

**Source**  [FN / docs/STATUS.md  L21-32](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L21-L32)

### 10.03  The game's own `_exit`, named as a known stop

**The first lift stopped on a zero word at `0x8006F1C4`. This time the game's own symbols said what it was.**

[FN / lift/lift-profile.json  L1-11](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/lift/lift-profile.json#L1-L11)

```json
{
  "schema": 1,
  "target": "gc",
  "id": "GNEE78",
  "options": {
    "gx_profile": "dgx.json",
    "known_stops": [
      "8006F1C4:00000000"
    ]
  }
}
```

The symbol table names the address `_exit`, an eight-byte stub: a zero word, then `blr`. It is reached only by `bl` from `exit`. On a GameCube that word raises an illegal-instruction exception, which is how the program ends. It is the same kind of case as in chapters 8 and 9, and the profile takes the same one-line answer.

The symbols also showed `gcc2_compiled.` labels. This game was built with GCC. The lift did not need to know that. It is worth recording, because a different compiler can mean different code patterns for the next port that meets this engine.

**Source**  [FN / docs/STATUS.md  L38-45](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L38-L45) · [FN / lift/lift-profile.json  L1-11](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/lift/lift-profile.json#L1-L11)

### 10.04  The idle loop by name, checked by its words

**The idle-loop skip needs one address and one offset. Here both came from the game's own symbols, and the host still checks them.**

[FN / scripts/run.sh  L54-56](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/scripts/run.sh#L54-L56)

```bash
# --idle: the SDK idle loop in SelectThread (lwz r0,-25304(r13); cmplwi r0,0; beq itself), named by the game's own
# symbols (GCNemo.elf on its disc); the host checks these words against the DOL before using them.
IDLE=(--idle 0x80077D40:-25304)
```

`SelectThread`'s self-loop sits at `0x80077D40`. It loads the run queue from `r13-25304`, compares it with zero and branches to itself. The run script passes that as `--idle`.

[FN / host/gc_host.cpp  L4072-4077](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/host/gc_host.cpp#L4072-L4077)

```cpp
        const u32 w0 = rd32be(q), w1 = rd32be(q + 4), w2 = rd32be(q + 8);
        const u32 rd = (w0 >> 21) & 31;
        if (w0 != (0x80000000u | (rd << 21) | (13u << 16) | (u32(sda) & 0xFFFFu)) || // lwz rD,SDA(r13)
            w1 != (0x28000000u | (rd << 16)) ||                                        // cmplwi rD,0
            w2 != 0x4182FFF8u)                                                          // beq ADDR
            die("--idle: the code at that address is not the SDK idle loop (lwz rD,SDA(r13); cmplwi rD,0; beq)");
```

Before it uses the address, the host reads the three words there from the loaded DOL and checks each one against the exact instructions it expects. A wrong address or offset ends the run before the first instruction executes. A name is a good source for an address. It is not a proof that the code at that address is the code you expect.

> **Check a fact where it is used**  
> When a tool hands your host an address, make the host check the bytes at that address before acting on it. The check costs three reads at start-up.

**Source**  [FN / scripts/run.sh  L54-56](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/scripts/run.sh#L54-L56) · [FN / host/gc_host.cpp  L4065-4081](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/host/gc_host.cpp#L4065-L4081) · [FN / docs/STATUS.md  L51-54](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L51-L54)

### 10.05  A save found on the second start

**The first boot asked to create save data and wrote it. The second start did not ask again.**

![Finding Nemo / memory card](images/fn/memory-card.png)

![Finding Nemo / Pixar logo](images/fn/pixar-movie.png)

*The game's first-start prompt to create save data, then the Pixar logo movie, played through the game's own HVQM4 decoder.*

The first boot ran with no stop. The first picture was the game's own prompt: no save data on the memory card, create it? Creating it wrote the card. On the second start there was no prompt, because the game found the data it had written. That is the round trip a save has to make: written by one run and found by the next, here with no player action between them.

The movies were the gap. After the copyright screen the window stayed black while the game ran at full speed. Its HVQM4 decoder writes each frame into the XFB from the CPU, the same case as Dino Thunder's Bink movies in chapter 7. On a renderer build with the change from that chapter, the logo movies played. The change was then released, and setup now downloads that release.

**Source**  [FN / docs/STATUS.md  L55-71](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L55-L71) · [FN / docs/STATUS.md  L108-108](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L108-L108)

### 10.06  Going To School

**From the main menu a new game opened the first level. The controls were learned by playing, and the route was recorded.**

![Finding Nemo / reef](images/fn/reef.png)

![Finding Nemo / ring burst](images/fn/ring-burst.png)

*Nemo in the reef under the stick, then a ring of bubbles bursting into green bubbles as he passes.*

The logo movies, the main menu in 3D, New Game, then Going To School: its film clip, the in-engine scene, then control. The stick steers: up climbs, down dives, left and right turn. A swims forward, and A held makes Nemo rise, over the rock ledge and through the white ring above it. The level was not finished in that session.

A route was recorded live from an empty card: the card save, the movies, the menu, the level and about two minutes of swimming. Every replay of it from an empty card matched the live run picture for picture. A save state at the level's start went straight into the level when loaded. The timing figures taken from these replays are marked in the repository as not clean, and are to be measured again.

> **Lab 18**  
> Write down your game's controls as you learn them in play, one line per control, with the screen where you learned it. Then compare that list with the game's own manual or controls screen.

**Source**  [FN / docs/STATUS.md  L72-90](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L72-L90) · [FN / docs/STATUS.md  L91-95](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L91-L95) · [FN / docs/STATUS.md  L105-107](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L105-L107)

<a id="ch-11"></a>

## 11. Cars

### 11.01  The largest disc, and its own ELF

**Cars came with 24,012 files and an unstripped ELF. The port started from the Finding Nemo host and followed the same path, with stronger proof at each step.**

![Cars / title](images/cars/title.png)

![Cars / desert](images/cars/race-desert.png)

*The title on the Radiator Springs billboard, then the first race driven into the desert.*

The disc has no REL modules, five Bink movies and the AX microcode already accepted for Dino Thunder and Finding Nemo. Its ELF names 13,396 functions. The lift found 13,674 and ran with no stop, so no known stop was needed. The first boot ran with no stop either. The one fault this game showed was in the renderer, and it came from rows of memory the game uses for something else.

| Read this file | Follow this decision |
| --- | --- |
| `docs/STATUS.md` | Which SDK library is from which date, and how was the ELF proved? |
| `lift/dgx.json` | What did the GX proof check, and what did it leave open? |
| `scripts/run.sh` | Which of two similar loops is the idle loop? |
| `README.md` | What was driven, and where did play stop? |

> **First checkpoint**  
> Read the timeline up to the first lift and count the entries that say "not lifted, built or run". Each one records the state of the work at that moment, not a plan.

**Source**  [CARS / docs/STATUS.md  L12-19](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L12-L19) · [CARS / docs/STATUS.md  L55-65](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L55-L65)

### 11.02  An SDK of many dates

**The intake dated each SDK library separately. They span nineteen months.**

[CARS / docs/STATUS.md  L15-17](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L15-L17)

```
  entry `0x80003154`; no REL modules. SDK builds: GX and OS Nov 10 2004; DVD
  Feb 12 2004; AX Dec 2 2003; AR and ARQ Nov 26 2003; PAD Aug 6 2003; VI, AI,
  DSP, EXI, SI and CARD Apr 17 2003. Data: 5 Bink movies (`.bik`, 71.7 MB),
```

GX and OS were built in November 2004, DVD in February 2004, AX in December 2003, PAD in August 2003, and several others in April 2003. A game links the libraries its developers had at the time, and they are not one release. Each date points to a different set of earlier ports: the AX matches Dino Thunder's microcode, while the GX library is newer than any GX in this book so far.

> **Lab 19**  
> List the build date of every SDK library in your DOL. For each library that matters to your host, find the earlier port whose library is closest in date, and read that port's handling first.

**Source**  [CARS / docs/STATUS.md  L12-19](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L12-L19)

### 11.03  A whole-file match

**Converting the ELF to a DOL gave a file whose SHA-256 equals `main.dol`'s, header included.**

[CARS / docs/STATUS.md  L23-25](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L23-L25)

```
- 00:54 `dtk elf2dol CarsGCN.elf` gives a DOL whose SHA-256 equals
  `main.dol`'s (the whole file, header included, 4,031,520 bytes): the ELF is
  this build, and its names are valid for `main.dol` by address.
```

In chapter 10 the proof needed a section-by-section comparison and an explanation of 48 header bytes. Here the whole converted file matches byte for byte, so the ELF is this build and its names hold by address. The GX profile used those names. `GXBegin` was proved word for word against Dino Thunder's, with exactly one header store and one `__GXData` slot found, and the count in `r30`.

> **What the proof did not cover**  
> The record says plainly that in this mode the GX tool does not check the layout of `__GXData`'s vertex descriptor and attribute tables. It names the first lift and boot as the check. Write down what each of your proofs leaves out, and which later step covers it.

**Source**  [CARS / docs/STATUS.md  L20-27](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L20-L27) · [CARS / docs/STATUS.md  L32-42](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L32-L42) · [CARS / lift/dgx.json](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/lift/dgx.json)

### 11.04  Two loops that look alike

**`SelectThread` holds two load, compare and branch sequences. Only one of them is the idle loop.**

[CARS / scripts/run.sh  L54-56](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/scripts/run.sh#L54-L56)

```bash
# --idle: the SDK idle loop in SelectThread (lwz r0,-28592(r13); cmplwi r0,0; beq itself), named by the game's own
# symbols (CarsGCN.elf on its disc); the host checks these words against the DOL before using them.
IDLE=(--idle 0x8030D268:-28592)
```

The game's own symbols place `SelectThread` at `0x8030D11C`. Inside it, at `0x8030D268`, the load from `r13-28592`, the compare with zero and the branch go back to the load itself. That is the idle loop. A second sequence of the same shape at `0x8030D278` branches back to an earlier call, not to itself, so it is not the idle loop. The host's check from chapter 10 would accept either sequence's first two words, but only the true idle loop has the self-branch it requires as the third.

> **Read the branch target**  
> When a pattern search finds two candidates, read where each one branches. A loop that waits branches to its own first word.

**Source**  [CARS / docs/STATUS.md  L48-54](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L48-L54) · [CARS / scripts/run.sh  L54-56](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/scripts/run.sh#L54-L56)

### 11.05  Green frames from rows past the copy

**The logo movies flashed single green frames. The renderer was checking more rows of memory than the game's display copy covers.**

![Cars / Pixar logo](images/cars/pixar-movie.png)

*The Pixar logo movie, written into the XFB by the game's own Bink decoder.*

The renderer change from chapter 7 shows a frame the CPU wrote into the XFB. To tell whether the CPU had written a frame, it hashed 480 rows. This game's display copies are 448 rows, and the game writes other data into the 32 rows after them. Those writes changed the hash, so the renderer took the rows for a new frame. The fix counts only the copy's own rows.

The flashes were first seen with the game window open. The cause was found with the game running off screen, with the renderer's XFB trace on. The release that carried this fix also carried Dino Thunder's black-for-zero fix. Before the race was played on it, 24 frames were sampled first, and none was green.

> **Lab 20**  
> For your game's display copy, write down its height and the height your renderer reads. If they differ, find what the game keeps in the rows between them.

**Source**  [CARS / docs/STATUS.md  L67-68](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L67-L68)

### 11.06  The first race

**From the main menu, Story Mode opened the Grand Prix scene and then the first race. It was driven live: A for gas, the stick to steer.**

![Cars / off track](images/cars/off-track.png)

*An off-track moment, with the game's countdown and arrow back to the road.*

McQueen started fifth of five, ran from 20 to 101 mph through Radiator Springs and into the desert, went off track once, and came back after the game's own reset. Save states were made at the start line and mid-race. The state files had kept Finding Nemo's file extension from the copy and were renamed. Loading the mid-race state went straight back into the race with gas and steering working.

A later run from that state finished lap 1. The machine slowed the game in that stretch, so play stopped there, with a state saved on lap 2. The race is not finished at this revision. The timing figures in the repository are marked as not clean.

> **Rename on copy**  
> After a host copy, search for the previous game's short name in file names and extensions as well as in the text. This one was found only when a state was saved.

**Source**  [CARS / docs/STATUS.md  L69-72](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L69-L72) · [CARS / docs/STATUS.md  L74-74](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L74-L74) · [CARS / README.md  L21-45](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/README.md#L21-L45)

<a id="ch-12"></a>

## 12. Darkened Skye

### 12.01  The oldest SDK in the book

**Darkened Skye's DOL carries an OS kernel built in December 2001. Every earlier port in this book is newer, and the tools built on those ports said so one by one.**

![Darkened Skye / main menu](images/dsk/main-menu.png)

![Darkened Skye / forest](images/dsk/forest.png)

*The main menu, then Skye on the forest path with the HUD: health and magic orbs and the menu icons.*

The disc has no REL modules, no ELF and no map. The intake tool found no SDK library strings and no AX library in the DOL. The strings that remained gave the date: "Dolphin OS $Revision: 49 $", a kernel built on 17 December 2001, and a DSP init from the same day. The oldest earlier ports, Yu-Gi-Oh! and Super Mario Sunshine, date from June 2002, revision 54.

The port started from the Finding Nemo host. Three tools met this disc, and each one had to be answered differently.

| Read this file | Follow this decision |
| --- | --- |
| `docs/STATUS.md` | Which tools failed on this disc, and what replaced each one? |
| `lift/dgx.json` | Which difference from the reference is named, and what else was proved? |
| `lift/lift-profile.json` | Which reachable word does the lift end at? |
| `README.md` | What was played, and what is still open? |

> **First checkpoint**  
> Search the DOL for "Revision" and "built" before anything else. The kernel's revision and date tell you which earlier ports share code with yours, and which do not.

**Source**  [DSK / docs/STATUS.md  L11-21](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L11-L21)

### 12.02  Find the functions another way

**The usual function splitter stopped on this DOL. Another discovery pass found the functions, all unnamed.**

[DSK / docs/STATUS.md  L22-30](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L22-L30)

```
- 01:19 `dtk 1.9.1 dol split` on `main.dol`: "Failed to finalize functions"
  at `800EBAB0`. `recomp discover --dol main.dol --symbols-out` finds 4,215
  functions (1,278,400 text bytes), all unnamed.
- 01:21 `sig_name.py` with Super Mario Sunshine, Yu-Gi-Oh! The Falsebound
  Kingdom and Harvest Moon as references: 592 by signature, 66 by call graph,
  75 by anchored similarity = 733 named; 3,482 unnamed; 1 conflicting, left
  unnamed. Named: `OSInit` `800F63BC`, `SelectThread` `800FDC0C` (0x200 bytes),
  `GXInit` `801253A4`, `__GXSetVAT` `8012870C`, `GXBegin` `801299E4` (0xDC
  bytes), `GXSetGPMetric` `8012FA44`.
```

The splitter failed to finalize functions at one address. The recompiler's own discovery pass found 4,215 functions and 1,278,400 bytes of text. The signature tool then named 733 of them against Super Mario Sunshine, Falsebound Kingdom and Harvest Moon, by signature, call graph and anchored similarity, and left one conflicting match unnamed rather than pick one. `GXBegin` was among the names.

**Source**  [DSK / docs/STATUS.md  L22-30](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L22-L30)

### 12.03  A proof that fails against every reference

**The GX proof compared this `GXBegin` with the `GXBegin` of four named games. It failed against all four, and no descriptor was written.**

[DSK / docs/STATUS.md  L31-42](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L31-L42)

```
- 01:22 Direct GX descriptor attempted with `dgx_game.py` and `--ref-gxbegin`
  against the `GXBegin` of four named games: Super Mario Sunshine (`8035DF88`,
  Jun 2002) and Yu-Gi-Oh! (`8004D468`, Jun 2002): "GXBegin: differs from the
  reference at +30, +94, +98, +9C, +A0, +A4, +A8, +AC"; Harvest Moon
  (`801CE2CC`, Jul 2003) and Dino Thunder (`8013EB10`, Nov 2003): "differs
  at +10, +14, +18, +1C, +20, +24, +28, +2C". No descriptor was written.
  Compared by eye with Super Mario Sunshine's: the same prologue and the same
  dirty-flag test ladder on the word at `r13-30976` offset `0x4F4`, ending in
  `stb` of the opcode and `sth r31,-32768(r3)` of the count (here at
  `80129AA0`), with one dirty-flag test fewer. That is a reading, not a proof,
  and it says nothing yet about the layout of `__GXData`'s vertex tables on a
  2001 SDK.
```

Against the 2002 games the difference sat at one place. Against the 2003 games it sat at another. By eye the function looked like Super Mario Sunshine's with one dirty-flag test fewer, and the record says that is a reading, not a proof. It also says the reading tells nothing yet about the layout of `__GXData`'s vertex tables on a 2001 SDK. So the lift did not start.

> **A failed proof is a result**  
> When your strongest check fails, write down exactly where and against what. Do not start the next step on a reading by eye, even a good one.

**Source**  [DSK / docs/STATUS.md  L31-42](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L31-L42)

### 12.04  Improve the tool in place

**The decision was to give the GX tool an explicit, opt-in mode for a reference that differs, make it name the difference exactly, and refuse anything else.**

[LIFT / tools/nimbus-lifter-gc/chain/dgx/dgx_game.py  L39-43](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/tools/nimbus-lifter-gc/chain/dgx/dgx_game.py#L39-L43)

```python
ap.add_argument('--ref-drop', action='append', default=[], metavar='OFF:W,W,..',
                help='with --ref-gxbegin: the reference GXBegin has these words at byte offset OFF (hex, relative to the reference\'s\n'
                     'GXBegin) that the game\'s lacks, and nothing else differs. Each word is checked against the reference (small-data\n'
                     'offsets and call targets masked), the words are removed from the reference, its intra-function conditional\n'
                     'branches are re-based over the gap, and the rest must equal the game\'s GXBegin (same masks). Repeatable.')
```

`--ref-drop` names words the reference has and the game lacks, at one offset. Each dropped word is checked against the reference with call targets and small-data offsets masked. The reference's conditional branches are re-based over the gap, and the rest must still match word for word. Two more options prove the layout: `--layout-check` compares a named layout function with the reference's, and `--layout-read` reads from the game's own code which `__GXData` offset feeds which command-processor register.

The new options change nothing when they are not used. To show that, the tool was rerun against the references of the earlier ports: 28 runs with a reference `GXBegin` and 30 in the default mode. Output and exit status were byte-identical to the previous version, and the existing descriptors of four ports came out the same. Negative runs were checked too, and they refuse: no drop, a wrong dropped word, a wrong offset, a wrong setter.

> **Lab 21**  
> Before you change a shared tool, save its output on every input you have. After the change, run it again on all of them without the new option and compare byte for byte. Then try inputs that must fail.

**Source**  [LIFT / tools/nimbus-lifter-gc/chain/dgx/dgx_game.py  L39-53](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/tools/nimbus-lifter-gc/chain/dgx/dgx_game.py#L39-L53) · [LIFT / tools/nimbus-lifter-gc/chain/dgx/dgx_game.py  L116-124](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/tools/nimbus-lifter-gc/chain/dgx/dgx_game.py#L116-L124) · [DSK / docs/STATUS.md  L47-66](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L47-L66)

### 12.05  The descriptor, with its difference named

**The descriptor records the five words the reference has and this game lacks, and three layout checks.**

[DSK / lift/dgx.json  L1-27](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/lift/dgx.json#L1-L27)

```json
{
 "symbols": "symbols.named.txt",
 "gxbegin_ref_delta": [
  {
   "reference_offset": "90",
   "reference_words": [
    "806D8D08",
    "800304F4",
    "540006F9",
    "41820008",
    "4BFFE6D9"
   ]
  }
 ],
 "GXBegin": "801299E4",
 "GXBegin_sth": "80129AA0",
 "GXBegin_count_reg": 31,
 "gxdata": [
  13,
  -30976
 ],
 "natives": "skipped (the Sagas matrix-load natives; not used by the Nimbus Lifter)",
 "layout_checked": [
  "__GXSetVAT",
  "__GXXfVtxSpecs",
  "__GXSetVCD@80127C5C: CP 0x50 <- __GXData+20, CP 0x60 <- __GXData+24"
 ],
```

`GXBegin` equals Super Mario Sunshine's except for the five words at its `+0x90`. The header store is at `0x80129AA0`, the count in `r31`. Two layout functions match Sunshine's word for word. The vertex-descriptor setter's code differs, so it was read from the game's own code instead: CP `0x50` from `__GXData+20` and CP `0x60` from `+24`. Falsebound Kingdom's `GXBegin` gives the same result as Sunshine's.

The first lift then stopped at once on a zero word at `0x800F4D50`. It is the first word of an eight-byte stub that the C runtime's `exit` calls after the registered exit handlers. It is the `_exit` case from chapters 8 to 10, and it took the same one-line known stop. The second lift compiled with no further stop: 4,215 functions, one core.

**Source**  [DSK / lift/dgx.json  L1-32](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/lift/dgx.json#L1-L32) · [DSK / docs/STATUS.md  L67-74](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L67-L74) · [DSK / docs/STATUS.md  L78-99](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L78-L99) · [DSK / lift/lift-profile.json](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/lift/lift-profile.json)

### 12.06  Into the forest

**The first boot ran with no stop. The intro movie played, then the main menu, then New Game put Skye on the forest path under control.**

![Darkened Skye / gargoyle](images/dsk/gargoyle.png)

*Skye's first scene with a gargoyle, before control returns on the path.*

The game's own Controls screen gave the mapping: move and strafe on the stick, lean and turn on the C-stick, jump on R and attack on L. The staff attack, L held for a moment, swings and lands on the hedge with spark effects. Hooded creatures waited in the open field. Skye's health ring emptied while the camera was being turned, and the screen faded back to the level's start: a death and a respawn. No fight has been won yet.

The record keeps the open items in plain view. No DSP program had been uploaded by the point reached, so this game's sound is still unknown. An earlier STATUS line had said this game's boot was checked on the newest renderer release before it had ever been booted. The line was corrected, and the correction says what it replaces.

> **Lab 22**  
> Read your STATUS file's lines about runs, one by one, and find for each one the log or picture that shows the run happened. Correct any line that has none, and say in the correction what it replaces.

**Source**  [DSK / docs/STATUS.md  L100-104](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L100-L104) · [DSK / README.md](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/README.md)

<a id="ch-13"></a>

## 13. Replay the evidence

### 13.01  Your turn at the controls

**Every port in this book can record the pad by video field and play it back. A recorded route is the cheapest evidence another person can check.**

[BEY / README.md  L254-258](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L254-L258)

```
The pad of channel 1 can be recorded and replayed by video field:
`BEY_PAD_RECORD=FILE` writes `FIELD BUTTONS X Y` lines,
`BEY_PAD_REPLAY=FILE` plays them back and then hands the pad back to live
input. A run is deterministic, so a recorded route replays exactly; give
each replay its own empty `--save-dir`. Other switches: `BEY_TRACE_PAD`,
```

A route file is plain text: one line per pad change, with the field, the buttons and the stick. Replay plays it back and then hands the pad back to live input, so a route can carry a run to a scene and leave the rest to you. Each host names its switches after its game, with the same format.

| Port | Record and replay | What the recorded route reached |
| --- | --- | --- |
| Beyblade VForce | `BEY_PAD_RECORD`, `BEY_PAD_REPLAY` | Registration, the hall and a tournament battle |
| Harvest Moon | `HM_PAD_RECORD` | Boot to the module move, then to the second module's link |
| BIONICLE Heroes | `BH_PAD_RECORD`, from a save state | A fight on Piraka Bluff |
| Finding Nemo | `FN_PAD_RECORD`, `FN_PAD_REPLAY` | An empty card to two minutes of Going To School |
| Super Mario Sunshine | `SMS_PAD_SCRIPT` for headless holds | The film skip to the title and file select |

> **Lab 23**  
> Record one route on the port you built in chapter 2, from an empty card to the first scene you chose in chapter 1. Replay it into a second empty save folder. Write down the field at which control returns to you.

**Source**  [BEY / README.md  L245-260](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L245-L260) · [FN / README.md  L266-270](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/README.md#L266-L270) · [HM / docs/STATUS.md  L86-92](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L86-L92) · [SMS / README.md  L195-199](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L195-L199)

### 13.02  What makes a replay exact

**A route replays exactly only when nothing in the run depends on the renderer's timing or on files left by an earlier run.**

[BEY / README.md  L262-264](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L262-L264)

```
Performance switches: `BEY_DET_SYNC=0` raises GPU draw-done / token
interrupts when the renderer reports them instead of at the emulated point
that published them (faster, but replays are no longer exact);
```

Three things can break an exact replay, and the hosts name each one. GPU draw-done and token interrupts are raised at the emulated point that published them. Raising them when the renderer reports instead is faster, and the replay is no longer exact. Depth peeks answered from the renderer's snapshot depend on its timing too, so Super Mario Sunshine can answer them with zero for exact runs. And every replay needs its own empty save folder, because a card left by an earlier run changes the menus the route walks through.

[SMS / README.md  L199-203](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L199-L203)

```
runs. Give each replay its own empty `--save-dir`. `SMS_EFB_PEEK=0` answers
depth peeks with 0 instead of the renderer's snapshot, which is not
deterministic; use it for exact replays. `SMS_DET_SYNC=0` raises GPU
draw-done / token interrupts when the renderer reports them instead of at the
emulated point (faster, not exact).
```

> **List what your run reads from outside**  
> For one replay, list everything the guest reads that does not come from the disc or the route: the card, the clock, the renderer's answers. Each one is either fixed for the replay or a reason it can drift.

**Source**  [BEY / README.md  L262-273](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L262-L273) · [SMS / README.md  L195-203](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L195-L203)

### 13.03  When a route stops replaying

**A route belongs to the host revision it was recorded on. Fixing the host's timing can change what the same inputs do.**

The first port's tournament route stopped replaying after the ARAM fix from chapter 4, and had to be recorded again. An older route of the same port shows the other half of the problem: recorded before deterministic GPU sync, it replays the same way every time, yet in the battle it no longer reproduces the run that was played. Falsebound Kingdom's route drifted and stopped on the battle briefing; the rest of that run was driven by hand. Harvest Moon found a quieter cause:

[HM / docs/STATUS.md  L154-156](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L154-L156)

```
- Route replays are exact while the renderer's shader cache is warm; with a cold
  cache, compile stalls moved the title inputs and the replay started a New
  Game. Replays for checks run with the cache warm.
```

With a cold shader cache, compile stalls on the first run moved the title inputs, and the replay started a New Game. Runs for checks now start with the cache warm.

> **Date your routes**  
> Keep the host commit and the renderer version next to each route file. When a host change lands, replay every route once and note which still reach their scene.

**Source**  [HM / docs/STATUS.md  L150-156](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L150-L156) · [BEY / README.md  L159-163](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L159-L163)

### 13.04  Short routes from save states

**A route from boot to a fight can take many minutes. A save state at the level's start makes the route that matters short.**

[FN / docs/STATUS.md  L105-107](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L105-L107)

```
- 01:18 save states: `--load-state` of the level-start state (field 10249)
  went straight into the level at 60 FPS; F5 at field 11395, swam to the
  sand, F7 back by the anemone, play went on.
```

The later ports save the machine with F5 and load it with F7, or start from a file with `--load-state`. BIONICLE Heroes recorded its fight from the level-start state, and Cars made states at the start line and mid-race. A state belongs to one lifted core: the host refuses a state made by another lift, another state version or another game. So a state and a route are kept together with the core that made them.

**Source**  [FN / docs/STATUS.md  L105-107](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L105-L107) · [BW / host/gc_host.cpp  L3540-3556](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L3540-L3556) · [BH / docs/STATUS.md  L57-61](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L57-L61)

### 13.05  Compare two runs by their pictures

**Two runs are the same when every game picture comes at the same field with the same draw count. A screenshot that looks the same is weaker evidence.**

[BEY / README.md  L266-267](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L266-L267)

```
`BEY_FRAME_LOG=FILE` writes one line per game
picture (field, monotonic ns, REL module, draws) for frame-time statistics;
```

The frame log writes one line per game picture: the field, a time, the active REL module and the draw count. Two replays of one route should give identical lines apart from the time. BIONICLE Heroes and Finding Nemo compared their replays this way and found them identical to the live run. BIONICLE Heroes also names the one exception: the first picture after a state load carries a draw count from the load itself, so it is left out of the comparison.

> **Lab 24**  
> Replay one route twice with the frame log on. Compare the two logs with the time column removed. If any line differs, find the first one, and look at what the game read just before it.

**Source**  [BEY / README.md  L266-268](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L266-L268) · [BH / docs/STATUS.md  L61-64](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L61-L64) · [FN / docs/STATUS.md  L96-97](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L96-L97)

### 13.06  Read a run without fooling yourself

**Each record in this book says how a run was started and on which renderer. Those two facts decide what the run can prove.**

[FBK / docs/STATUS.md  L39-44](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L39-L44)

```
  run was started straight from the host, on a local development build of
  Eye of Providence (HEAD `ffd4dc9`, not a release).
- 18:37 won again from the launcher (**PLAY**; `fbk-gc` a child of the
  launcher), still on the development renderer.
- 18:49 won again from the launcher on the **Eye of Providence 0.1.3
  release** that `scripts/build_eop.sh` downloads (pinned SHA-256): load the
```

The first win in Falsebound Kingdom came from a run started straight from the host, on a development build of the renderer. It counted for the clock and proved nothing about the path a player takes. The same battle was then won from the launcher's PLAY button on the renderer release that setup downloads. The records keep these apart everywhere: quick tests are marked as quick tests, a run on an unreleased renderer says so, and timing taken on a busy machine is marked as not clean.

> **Three questions for every run**  
> How was it started: from the launcher, or straight from the host? Which renderer: a release that setup downloads, or a local build? What else was the machine doing? Write the three answers next to the result before you draw any conclusion from it.

**Source**  [FBK / docs/STATUS.md  L33-48](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L33-L48) · [BH / docs/STATUS.md  L70-70](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L70-L70)

<a id="ch-14"></a>

## 14. Start your own port

### 14.01  Give the next person a head start

**You have a disc, the public tools and ten examples. The first decision is which host to copy. Write that decision down before you change anything.**

![Cars / launcher](images/cars/launcher.png)

*A launcher is part of the handoff. A new player can choose the disc, set up, change the renderer's settings and press PLAY without knowing the shell commands the author used.*

Every port in this book copied the newest host that was working at the time, not the oldest or the closest in genre. Copy the newest one, then use the other nine as references for specific problems. Read the SDK dates, the microcode and the disc layout of your game first. They tell you which chapters to open.

**Need modules that load at run time?**  Read Beyblade for one fixed address, Falsebound Kingdom for slots per battle, and Harvest Moon for a module that imports another and a module that moves.

**Need sound?**  Read Beyblade for AX and MusyX, Super Mario Sunshine for a microcode that is not AX, and Dino Thunder for the rule that a microcode is accepted only by its fingerprint.

**Need movies?**  Read Dino Thunder, Finding Nemo and Cars for frames the CPU writes into the XFB.

**Source**  [CARS / README.md  L21-44](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/README.md#L21-L44) · [DSK / README.md](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/README.md)

### 14.02  A brief another person can use

**Write down the deliverable, the material available at the start and the first action a player must be able to perform.**

The following is a new exercise for this book. Give it to a developer or a coding agent. Fill the brackets for your own project. A reader should be able to start with the brief and finish by handing the port to someone else.

**A reusable port brief**

```text
Target [disc edition, region and revision] on [machine and operating system].
Start from [template repository and revision] and name what you copy.
The first visible goal is [scene and player action].
The player supplies [their own disc and nothing else].
Keep the lifter and the renderer at pinned public revisions.
Every unknown address, register, microcode or command is a loud stop.
Keep the disc, the lifted code, the cores and the saves out of the tree.
Mark the first lift, first boot, first picture and first input separately.
Record a route to the goal and the host revision it was recorded on.
Return the launcher path, the route, the observed result
and the first thing that was not verified.
```

#### Decide what to time

Record a start event and a finish event. "The lift compiled", "the title appeared", "a player won the first battle" and "the save was found on a second start" are useful milestones with very different costs. Falsebound Kingdom timed to the first battle won. Its record also shows what the clock left out: the launcher run on the release renderer came after.

> **When the brief changes**  
> If someone supplies an extra reference or a working host halfway through, add that fact to the run notes with its time. It tells the next person which work can be skipped.

**Source**  [FBK / docs/STATUS.md  L3-5](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L3-L5) · [FBK / docs/STATUS.md  L33-48](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L33-L48)

### 14.03  Ask the disc first

**Most of the decisions in this book were answered by the disc before the first boot. Ask it these questions in this order.**

| Question | Where it mattered | Check first |
| --- | --- | --- |
| Game ID, revision and the SHA-256 of `main.dol`? | Every port's disc check; Harvest Moon's maker code | The magic word at `0x1C`, not the shape of the ID |
| REL modules, and which imports which? | Beyblade, Falsebound Kingdom, Harvest Moon | The REL headers' import tables |
| An ELF or a map on the disc? | Finding Nemo, Cars | Convert it and compare it with `main.dol` |
| The OS kernel's revision and date? | Darkened Skye | The strings "Revision" and "built" |
| The date of each SDK library? | Cars | GX, OS, AX and DVD may all differ |
| Which DSP microcode is uploaded? | Sunshine, Dino Thunder, Battalion Wars | Its length and hash at the boot ROM's upload |
| How are the movies decoded? | Dino Thunder, Finding Nemo, Cars | Whether frames come from GX or from the CPU |

> **Lab 25**  
> Answer the seven questions for your disc before the first lift. Keep the answers in your STATUS file with the tool and command that gave each one.

**Source**  [HM / host/gc_disc.cpp  L45-54](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L54) · [CARS / docs/STATUS.md  L12-25](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L12-L25) · [DSK / docs/STATUS.md  L18-21](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L18-L21) · [DT / host/gc_host.cpp  L1408-1418](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1408-L1418)

### 14.04  Draw the line around a change

**A fact about one disc, a fix to the host and a renderer feature belong in different places. The earlier ports show where each kind went.**

| Observation | First home for the change | Regression check |
| --- | --- | --- |
| A different vertex-count register in `GXBegin` | The lift profile | The word-for-word GX proof |
| A stripped `_exit` left as a zero word | `known_stops` in the lift profile | The lift refuses if the word changes |
| A module linked at several addresses | The profile's `images`, and one core per address in the host | A loud stop names any new address |
| A new DSP microcode | The host's fingerprint list | Dumped parameter blocks against the frame's offsets |
| A wrong register half or device block | The host, then every host copied from it | One recorded route per port, replayed |
| A frame written by the CPU | A renderer release, pinned by every port | A frame-by-frame check for flashed frames |
| A reference that differs from the game | An opt-in tool option that names the difference | The tool's old output on every old input, byte for byte |

**Source**  [LIFT / README.md  L61-62](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/README.md#L61-L62) · [DSK / docs/STATUS.md  L47-66](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L47-L66) · [DT / README.md  L252-272](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L252-L272)

### 14.05  Compare the ten lift records

**The lift records show the size of the job each disc set, before any boot.**

| Port | Functions lifted | Images in the core | Known stop |
| --- | --- | --- | --- |
| Beyblade VForce | 2,345 | `menu.rel` (533), `battle.rel` (377) | none |
| Super Mario Sunshine | 13,141 | none | none |
| Falsebound Kingdom | 2,786 | five battle modules, by slot | none |
| Harvest Moon | 12,191 | `wlp1` at two addresses (1,355 at the first), `wlp2` (889) | none |
| Dino Thunder | 11,297 | none | none |
| BIONICLE Heroes | 8,008 | none | `8022299C` |
| Battalion Wars | 13,748 | none | `801447C0` |
| Finding Nemo | 5,759 | none | `8006F1C4` (`_exit`) |
| Cars | 13,674 | none | none |
| Darkened Skye | 4,215 | none | `800F4D50` (`_exit`) |

A large executable is not a hard port by itself. Sunshine and Cars were among the largest, and their first lifts ran clean. The small ones brought modules, slots or an old SDK. Read the record for what the lift had to be told, not only for how much it produced.

> **Lab 26**  
> Add your port as an eleventh row. Fill in each column from your lift's own record, not from memory.

**Source**  [BEY / PROVENANCE.md  L30-37](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md#L30-L37) · [SMS / README.md  L73-76](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L73-L76) · [FBK / README.md  L234-234](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/README.md#L234-L234) · [HM / docs/STATUS.md  L37-38](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L37-L38) · [DT / docs/STATUS.md  L27-28](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L27-L28) · [BH / docs/STATUS.md  L21-29](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L21-L29) · [BW / README.md  L242-242](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/README.md#L242-L242) · [FN / docs/STATUS.md  L46-50](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L46-L50) · [CARS / docs/STATUS.md  L55-65](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L55-L65) · [DSK / docs/STATUS.md  L78-99](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L78-L99)

### 14.06  A result worth handing over

**A port is ready to hand over when someone else can repeat the result from the launcher, and the record says plainly what was not checked.**

**A launcher run on a release renderer**  Start the game from PLAY, with the renderer release that setup downloads. Name the release in the record. A direct host start or a local renderer build is a quick test and is marked as one.

**A route and its revision**  Keep the route that reaches the scene, the host commit it was recorded on and the renderer version. Replay it once after every host change.

**The open list**  Write what was not verified in the same place as what was: the sound not listened to, the save not continued, the fight not won, the other platforms not built. The ports in this book keep these items in their STATUS files and READMEs, next to what was verified.

**Corrections as corrections**  When a record turns out wrong, add a correction that says what it replaces and leave the wrong line visible. Finding Nemo's ELF comparison and Darkened Skye's renderer line are both kept that way.

**Source**  [FN / docs/STATUS.md  L21-32](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L21-L32) · [DSK / docs/STATUS.md  L100-100](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L100-L100) · [BEY / docs/STATUS.md  L234-244](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L234-L244)

### 14.07  Field notes for the first five checks

**These are the checks that stopped the earlier ports first. Run them in this order on a new disc.**

**1. The loader**  Clear the DOL's bss before copying its sections, and write the apploader's boot block field by field. Compare the arena line the OS prints with a reference boot.

**2. The device map**  Log one access to each device block the game polls. Check the 16-bit halves of every 32-bit register the host serves as halves.

**3. The microcode**  Hash the DSP program at its upload and accept it only by that hash. Dump its parameter blocks before you trust any offset.

**4. The GX proof**  Prove `GXBegin` word for word against a named game, record the count register and the `__GXData` slot, and write down what the proof did not check.

**5. The first wait**  When the game waits forever, find what it waits on: a status bit, a FIFO breakpoint, an interrupt register, a voice that never ends. Model that, and nothing more.

> **Lab 27**  
> Take your port through the five checks and record each result with its date and the host commit. Hand the record to someone else with the brief from 14.02, and let them run the launcher path without help.

**Source**  [BEY / host/gc_disc.cpp  L162-187](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L162-L187) · [BEY / host/gc_host.cpp  L102-106](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L102-L106) · [DT / host/gc_host.cpp  L1408-1418](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1408-L1418) · [SMS / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/lift/dgx.json#L1-L16) · [DT / host/gc_host.cpp  L2010-2021](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L2010-L2021)

## Source index

The following revisions are the source for this edition. Each link opens the exact commit.

**Beyblade VForce: Super Tournament Battle**  GBTE70 · Ember 1.1  
[thebabyhippo303/Beyblade-GC-Ember1.1-Template at 40764e244c500f00869a930c88f89001448006df](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/tree/40764e244c500f00869a930c88f89001448006df) · [Provenance](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/LICENSE)

![Beyblade VForce / launcher](images/bey/launcher.png)

*A fresh host and three images in one core*

**Super Mario Sunshine**  GMSE01  
[thebabyhippo303/SMS-GC-TNRP-RT at 7b3e34d82ea206be35c640db86fc70fd41f6abbf](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/tree/7b3e34d82ea206be35c640db86fc70fd41f6abbf) · [Provenance](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/LICENSE)

![Super Mario Sunshine / launcher](images/sms/launcher.png)

*A microcode told by its bytes*

**Yu-Gi-Oh! The Falsebound Kingdom**  GYFEA4  
[thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up at 524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/tree/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0) · [Provenance](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/LICENSE)

![Yu-Gi-Oh! The Falsebound Kingdom / launcher](images/fbk/launcher.png)

*A battle module for every slot*

**Harvest Moon: A Wonderful Life**  GYWEE9  
[thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP at d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/tree/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1) · [Provenance](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/LICENSE)

![Harvest Moon: A Wonderful Life / launcher](images/hm/launcher.png)

*Text from texture memory*

**Power Rangers: Dino Thunder**  GRUE78  
[thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up at 3a36255827326582b562814682e7b3568a209427](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/tree/3a36255827326582b562814682e7b3568a209427) · [Provenance](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/LICENSE)

![Power Rangers: Dino Thunder / launcher](images/dt/launcher.png)

*Frames the CPU wrote*

**BIONICLE Heroes**  GVHE4F  
[thebabyhippo303/Bionicle-heros-recomp at 4203621d4a0958fb5726905dd888c7bd5145bcd1](https://github.com/thebabyhippo303/Bionicle-heros-recomp/tree/4203621d4a0958fb5726905dd888c7bd5145bcd1) · [Provenance](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/LICENSE)

![BIONICLE Heroes / launcher](images/bh/launcher.png)

*A finish after a token*

**Battalion Wars**  G8WE01  
[thebabyhippo303/Batallion-Wars-recomp at 4ac944bd4e265c1506dda34ea1c96609250886db](https://github.com/thebabyhippo303/Batallion-Wars-recomp/tree/4ac944bd4e265c1506dda34ea1c96609250886db) · [Provenance](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/LICENSE)

![Battalion Wars / launcher](images/bw/launcher.png)

*Display lists into guest RAM*

**Finding Nemo**  GNEE78  
[thebabyhippo303/Finding-Nemo-Recomp-Bringup at df08f3b046d79e1248882ca0ff4c555ae35b4eee](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/tree/df08f3b046d79e1248882ca0ff4c555ae35b4eee) · [Provenance](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/LICENSE)

![Finding Nemo / launcher](images/fn/launcher.png)

*A disc that brought its own names*

**Cars**  GKJE78  
[thebabyhippo303/Cars-Recomp-GC-Bringup at 840c12ca1c5f553860c94926a25551c9e885ef09](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/tree/840c12ca1c5f553860c94926a25551c9e885ef09) · [Provenance](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/LICENSE)

![Cars / launcher](images/cars/launcher.png)

*Rows past the copy*

**Darkened Skye**  GDQE7L  
[thebabyhippo303/Darkened-Sky-Recomp-Bring-Up at 88dfc99ca86d01b7851383b93e0ac6dc58112136](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/tree/88dfc99ca86d01b7851383b93e0ac6dc58112136) · [Provenance](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/PROVENANCE.md) · [License](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/LICENSE)

![Darkened Skye / main menu](images/dsk/main-menu.png)

*A proof that names its difference*

**Tools**

[Nimbus Lifter: thebabyhippo303/Nimbus-Lifter at 70c9e2c9b58d974e8929e955878f051981de7795](https://github.com/thebabyhippo303/Nimbus-Lifter/tree/70c9e2c9b58d974e8929e955878f051981de7795) · the lifter later ports pin, with `images`, `known_stops` and the GX proof options

[Eye of Providence 0.1.5: thebabyhippo303/eye-of-providence at 2da143065a5fe389615094eb97d5617a9cc1cfd5](https://github.com/thebabyhippo303/eye-of-providence/tree/2da143065a5fe389615094eb97d5617a9cc1cfd5) · the renderer release every port's setup downloads, at its tag commit

## Lab record

For this edition no port was rebuilt and no route was replayed by the editors. Every listing was copied from its pinned revision and checked line by line against that revision. Every source link names the full commit. Every picture was compared byte for byte with the copy in its repository at the pinned commit.

Play results, lift figures and the order of events are attributed to each project's own records: its README, `docs/STATUS.md`, `PROVENANCE.md` and git history at the listed revision, and the working notes kept while the ports were brought up. Where a project's record marks a result as a quick test, a run on an unreleased renderer or a measurement that is not clean, this book says so too. Timing figures are left out of this edition until they are measured again on an idle machine.

The labs are exercises for the reader. Their expected results come from the project records, not from runs made for this book.

## Credits and reuse

This book studies the engineering of public port projects. Source excerpts retain their project attribution and license terms. Refer to the license, notices and provenance in each linked revision. Game images document the running software. The underlying games, characters and marks belong to their respective rights holders.

The Nimbus Recompilation Project. Ten GameCube projects with contributions credited in their histories, built on the public Nimbus Lifter and Eye of Providence. The Beyblade VForce template's repository names Ember 1.1. The vendored Hashi components are GPL-3.0 in each repository, as upstream Hashi now is.

[TNRP's Declassified Recomp Survival Guide](https://nimbusrecomp.org/textbook/) · [Public templates](https://nimbusrecomp.org/#templates)
