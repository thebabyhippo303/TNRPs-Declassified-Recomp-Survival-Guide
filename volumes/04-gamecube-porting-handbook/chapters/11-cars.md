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
