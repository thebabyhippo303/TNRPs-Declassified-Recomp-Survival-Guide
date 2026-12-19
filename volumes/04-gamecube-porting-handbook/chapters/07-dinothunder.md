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
