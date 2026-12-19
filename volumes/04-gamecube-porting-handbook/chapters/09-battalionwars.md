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
