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
