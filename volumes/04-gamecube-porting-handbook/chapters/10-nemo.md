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
