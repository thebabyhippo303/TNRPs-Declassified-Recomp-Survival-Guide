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
