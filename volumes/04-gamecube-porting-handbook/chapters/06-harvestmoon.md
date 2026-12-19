<a id="ch-6"></a>

## 6. Harvest Moon: A Wonderful Life

### 6.01  A farm on a host that already ran two games

**This port started from the Super Mario Sunshine host. The disc brought two things the earlier games did not have together: code modules that load and move while the game runs, and a font the game never reads from RAM.**

![Harvest Moon: A Wonderful Life / first morning](images/hm/first-morning.png)

![Harvest Moon: A Wonderful Life / farm](images/hm/farm-morning.png)

*Free control on the first morning in the farmhouse, then the farm outside it. Both come from the native port.*

The intake read a newer SDK, from 2003, and found three REL modules on the disc: `wlp0`, `wlp1` and `wlp2`. Their headers say how they depend on each other. `wlp2` imports only from the main program. The other two import from `wlp2`, so `wlp2` is a shared base loaded together with one of them. The DSP program is AX, so the sound path came across unchanged. The lift produced 12,191 functions.

The game reached its title, then the farm, then free control on day one. The diary writes the memory card, Continue loads it back, and the same card image loads in a reference. Sleeping through the night into the next morning works too.

| Read this file | Follow this decision |
| --- | --- |
| `host/gc_disc.cpp` | Is this file a disc, and where does its apploader put the arena? |
| `lift/lift-profile.json` | Which module is lifted for which address? |
| `lift/rel-wlp1-profile.json` | How does a module import from one that is not linked yet? |
| `host/gc_host.cpp` | Which lifted copy runs when a module has moved? |

> **First checkpoint**  
> Read the REL headers on your disc before the first boot. Write down which module imports from which. That order tells you which address you will be guessing first.

**Source**  [HM / docs/STATUS.md  L3-31](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L3-L31) · [HM / docs/STATUS.md  L35-48](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L35-L48)

### 6.02  Read the disc by its magic word

**The first stop said the DOL had no sections and no entry point. The host had taken the whole disc for a bare DOL.**

[HM / host/gc_disc.cpp  L45-54](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L54)

```cpp
    // A GameCube disc carries the disc magic word at 0x1C (its six-byte id
    // ends in the maker code, which is not always digits: Natsume's is "E9").
    // Anything else is treated as a bare DOL (games are usually lifted from
    // the disc, but a DOL alone is enough to boot the CPU side).
    const uint8_t* b = image_.data();
    const bool looks_disc = size >= 0x440 && be32(b + 0x1C) == 0xC2339F3Du && be32(b + 0x420) != 0 &&
                            be32(b + 0x420) < size;
    if (looks_disc) {
        is_disc_ = true;
        return parse_disc_header(error);
```

The inherited check asked for a six-character ID whose last two characters are digits. Those two characters are the maker code, and Natsume's is `E9`. The test failed, the disc was read as a DOL, and the DOL parser found nothing it could use. Every GameCube disc carries the same magic word at `0x1C`. The check now reads that word instead.

The fix went back to the Sunshine host as well. A check that only happened to pass for earlier games is a check the next game will fail.

> **Lab 10**  
> List every test your host uses to decide what a file is. For each one, write down which field of the format it reads and whether that field is defined by the format or only common in the games you have seen.

**Source**  [HM / host/gc_disc.cpp  L45-56](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L56) · [HM / docs/STATUS.md  L39-41](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L39-L41)

### 6.03  A module that imports from one not yet linked

**Within 25 ms of boot the game linked `wlp1`. The lifter could not resolve its calls into `wlp2`, which would not be linked for minutes.**

[HM / lift/rel-wlp1-profile.json  L1-16](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/rel-wlp1-profile.json#L1-L16)

```json
{
 "schema": 1,
 "target": "gc",
 "id": "GYWR02",
 "options": {
  "rel_base": "0x8035CFA0",
  "rel_bss": "0x803C6C40",
  "gx_profile": "dgx-rel.json",
  "rel_imports": [
   {
    "file": "wlp2.rel",
    "base": "0x803CB740"
   }
  ]
 }
}
```

`wlp1` was lifted for the base and BSS read from guest RAM at the stop. Its imports from `wlp2` needed an address too, so the profile gives one: the first 32-byte boundary after `wlp1`'s BSS. It is marked provisional, and the host names the real address if the game links `wlp2` anywhere else.

The guess held up because the rule behind it held up. When `wlp2` did link, at the scene slot, its BSS sat at the address predicted from the module's base plus its file size rounded to 32 bytes. That prediction was written down before the run that confirmed it.

> **A guess is allowed if it can fail loudly**  
> Write a provisional address only where the host will stop and name the real one. Record the rule you used to make the guess, so the confirming run tests the rule, not just the number.

**Source**  [HM / lift/rel-wlp1-profile.json  L1-16](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/rel-wlp1-profile.json#L1-L16) · [HM / docs/STATUS.md  L45-48](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L45-L48) · [HM / docs/STATUS.md  L108-112](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L108-L112)

### 6.04  A module that moves

**About 340 guest seconds in, after the puppy scene, the game unloaded `wlp1` and linked it again at another address.**

[HM / lift/lift-profile.json  L7-23](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/lift-profile.json#L7-L23)

```json
    "images": [
      {
        "member": "wlp1.rel",
        "profile": "rel-wlp1-profile.json",
        "prefix": "rel2_"
      },
      {
        "member": "wlp1.rel",
        "profile": "rel-wlp1b-profile.json",
        "prefix": "rel2b_"
      },
      {
        "member": "wlp2.rel",
        "profile": "rel-wlp2b-profile.json",
        "prefix": "rel3b_"
      }
    ]
```

The game places the module wherever its heap has room. One lift for one address could not serve it. The profile now lifts `wlp1` twice, once for each address the game was seen to use, under two prefixes, and lifts `wlp2` for the scene slot.

[HM / host/gc_host.cpp  L3395-3413](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_host.cpp#L3395-L3413)

```cpp
            if (here) {
                // A module the game links at more than one address (Harvest Moon's wlp1 moves with the heap) has one
                // lifted core per address: the one lifted for where it is linked now runs.
                const Core* other = nullptr;
                for (size_t k = 1; k < m.cores.size(); ++k) {
                    const Core& c = m.cores[k];
                    if (c.rel_id != id) continue;
                    if (c.rel_base == mod && (!c.rel_bss || has_section_at(c.rel_bss))) return k;
                    other = &c;
                }
                if (other) {
                    char buf[200];
                    std::snprintf(buf, sizeof buf, "REL module %u is linked at %08x, its core was lifted for %08x (bss %08x)",
                                  id, mod, other->rel_base, other->rel_bss);
                    m.loud_stop(buf, pc);
                }
                char buf[120];
                std::snprintf(buf, sizeof buf, "REL module %u (linked at %08x) has no lifted core", id, mod);
                m.loud_stop(buf, pc);
```

The host runs the copy lifted for where the module is linked now. A module seen at an address no copy was lifted for is a loud stop that names both addresses. A recorded route of 140 input changes from boot to the move checks every new core by replay, and it ran through the move to the frame limit.

> **Watch for a third address**  
> `docs/STATUS.md` says what to do if the game keeps finding new places: make the module's placement deterministic instead of lifting more copies. Count the addresses you have seen before choosing either way.

**Source**  [HM / lift/lift-profile.json  L1-25](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/lift/lift-profile.json#L1-L25) · [HM / host/gc_host.cpp  L3395-3413](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_host.cpp#L3395-L3413) · [HM / docs/STATUS.md  L82-92](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L82-L92)

### 6.05  Text drawn from memory the game had reused

**The title menu was garbled and the dialog text drew as black boxes. The font was intact in RAM at field 900 and gone by field 1,100.**

![Harvest Moon: A Wonderful Life / dialog](images/hm/takakura-dialog.png)

*Takakura's dialogue after the fix. The same box drew black squares before it.*

The search went step by step. A renderer probe found the font: one I4 atlas, 1008 by 648, one quad per glyph. A RAM dump showed the atlas intact at fields 300 and 900. Between 900 and 1,100 the game read other files into that memory. The font file itself never arrived by a disc read, and ARAM did not put it there either. Decoding, palettes, deferral and GPU decode were ruled out one at a time.

The answer was in the hardware, not the host. The game preloads the font into texture memory, TMEM, at boot and then reuses its RAM before the title. From then on it draws text from TMEM. A reference showed the same reuse of that RAM, so the game was behaving correctly. The renderer did not model TMEM preloads and read the texture from RAM at draw time. The renderer now keeps the bytes of each preload, and a later change models TMEM for the pieces the game streams into it during play.

[HM / docs/STATUS.md  L96-104](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L96-L104)

```
- The font (`font.tpl` image 0, I4 1008x648) is preloaded into TMEM at boot
  (`GXPreLoadEntireTexture`) and its RAM reused before the title screen; the
  game draws text from TMEM. Confirmed against the reference: guest RAM at the
  moment the font archive is mounted (frame 1013) shows the same reuse there.
- Eye of Providence did not model TMEM preloads and read the texture from RAM
  at draw time: garbled menus, black boxes. Fixed in Eye of Providence
  `8d5b4ef` (a preloaded map reads the bytes of its load). Text now reads
  correctly (`docs/screenshots/takakura-dialog.png`). Needs an Eye of
  Providence build with that commit (0.1.3 does not have it).
```

The title's pink patch turned out to be the same stale memory. It went away with the same fix.

> **When the bytes are gone, ask where else they live**  
> If data vanishes from RAM but the game still uses it, list the other memories it could be in: TMEM, ARAM, the locked cache, the EFB. Then check whether a reference reuses that RAM too before you call it corruption.

**Source**  [HM / docs/STATUS.md  L59-72](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L59-L72) · [HM / docs/STATUS.md  L94-107](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L94-L107) · [HM / docs/STATUS.md  L121-124](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L121-L124)

### 6.06  The arena twelve bytes lower

**The boot block copied from the earlier ports put the arena top at the FST. This disc's apploader leaves it twelve bytes lower.**

[HM / host/gc_disc.cpp  L205-212](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L205-L212)

```cpp
        // As this disc's apploader (built Sep 16 2003) leaves them, read from the
        // reference's low memory: the FST at the top of RAM (room for the stated
        // maximum, 32-byte aligned), bi2 (the 0x2000 bytes at disc 0x440) just
        // below it, and ArenaHi 12 bytes lower than the FST's own rule gives
        // (the game reports "Arena : ... - 0x817f47a0"). Apploaders differ:
        // Super Mario Sunshine's (2002) ends the arena at the FST.
        fst_addr = (0x80000000u + ram_size - fst_max) & ~31u;
        arena_hi = (0x80000000u + ram_size - 12u - fst_max) & ~31u;
```

The value was read from the reference's low memory, and the game's own boot report confirms it. Applying the same rule to Super Mario Sunshine broke its match with its reference, so that change was reverted there. Sunshine's 2002 apploader ends the arena at the FST.

The record draws the general lesson itself. Each host reproduces one apploader's result. The robust fix for every host in this family is to run the disc's own apploader at boot, as the hardware does, and read the result.

> **Lab 11**  
> Find the apploader's build date on your disc. Compare your host's boot block with the low memory of a reference boot, word by word, before the first long run. Write down every word that differs and why.

**Source**  [HM / host/gc_disc.cpp  L190-234](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L190-L234) · [HM / docs/STATUS.md  L226-236](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L226-L236)

### 6.07  A fix that broke another scene

**A renderer change fixed one scene on the farm and filled a village field with coloured garbage at dusk. It was found by playing on, and held out of the release.**

![Harvest Moon: A Wonderful Life / see-through fade](images/hm/see-through-fade.png)

![Harvest Moon: A Wonderful Life / village field](images/hm/village-field-garbage.png)

*The building fades finely and the player shows through it. Below, the village field at dusk with the same renderer change: blocks of coloured garbage.*

When a building stands between the camera and the player, the game fades it with a screen-door dissolve. Small masks are projected onto the screen with a scale register set by hand. The renderer ignored a hand-set coordinate scale outside indirect texturing and stretched the mask across the screen in 40-pixel blocks. The change that honoured the scale fixed the fade.

Later, by the log house in the village, the fenced field filled with garbage from about 7 PM. The previous renderer release drew the old blocky fade there and no garbage. With only the new change reverted, the garbage went away. A probe at that spot found exactly one draw the new rule changed: a 320 by 224 copy sampled through a texture coordinate whose scale register still said 512 by 512. The release that followed shipped the two TMEM fixes and the lighting fix from Sunshine, and left this change out.

> **Bisect before you explain**  
> When a picture breaks after several changes, take them out one at a time on the same save at the same spot. Name the change that causes it first. Only then probe for why.

**Source**  [HM / docs/STATUS.md  L139-150](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L139-L150) · [HM / docs/STATUS.md  L172-216](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L172-L216) · [HM / docs/STATUS.md  L255-261](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L255-L261)
