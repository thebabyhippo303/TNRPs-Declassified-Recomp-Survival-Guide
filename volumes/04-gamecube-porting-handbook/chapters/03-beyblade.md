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
