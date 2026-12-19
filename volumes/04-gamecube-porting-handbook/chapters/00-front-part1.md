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
