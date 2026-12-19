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
