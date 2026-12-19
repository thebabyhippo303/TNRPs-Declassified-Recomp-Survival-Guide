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
