# TNRP's Declassified Recomp Survival Guide

*The Nimbus Recompilation Project · First edition, December 2026*

A free textbook on static recompilation, written from the code and records of The Nimbus Recompilation Project. This is the Markdown edition for AI readers and text tools. The page-turning reader is at https://nimbusrecomp.org/textbook/ and the PDF at https://nimbusrecomp.org/textbook/TNRP-Declassified-Recomp-Survival-Guide.pdf.

## Contents

- Part I · Foundations
  - Chapter 1: Why Static Recompilation: What a Native Game Can Be
  - Chapter 2: Leave the Box Behind: Why a Recompiled Emulator Runs Slow
- Part II · Bringing a Game Up
  - Chapter 3: From Disc to First Playable Fight
  - Chapter 4: Speeding Up a Lifted Core
  - Chapter 5: Zero Shader Stutter
- Part III · Look and Sound
  - Chapter 6: How to Make HD Texture Packs
  - Chapter 7: Sound and Movies
- Part IV · Shipping
  - Chapter 8: Taking a Recompiled Game Online
  - Chapter 9: Shipping Without Breaking Older Games
  - Chapter 10: From One App to Three

---

> **Notice**
>
> TNRP's Declassified Recomp Survival Guide. First edition, December 2026. © 2026 The Nimbus Recompilation Project.
>
> Game titles named in this book are trademarks of their respective owners. This book and the project are not affiliated with or endorsed by them. No game data is included or distributed.
>
> Code listings are excerpts from the project's source trees, printed unchanged with their file paths and line numbers. Measurements are taken from the project's own work logs and release records and are stated with what was measured and where.

---

*Preface*

## About This Book

This book collects what the Nimbus Recompilation Project learned while turning console games into native programs. The games come from four consoles, GameCube, Game Boy Advance, PSP and PlayStation 2, and they all run on one shared engine: one renderer, one host per console and one launcher. Each game's own code is lifted ahead of time into native code and issues typed commands straight into that renderer. Nothing is emulated.

Every chapter was written from the project's code and records. When a chapter gives a number, it was measured on one of the project's own games, and the chapter says what was measured and on what. When it prints code, the code is unchanged and its file and line numbers are given.

### How the book is organised

**Part I · Foundations.** Why recompile at all, and the one rule that decides whether the result is fast: leave the console's hardware behind.

**Part II · Bringing a Game Up.** From a disc or ROM to a core that fights, then to a fast core and a renderer with zero shader stutter.

**Part III · Look and Sound.** HD texture packs built from a static inventory of the game, and the audio and movies around it.

**Part IV · Shipping.** Online play across platforms, releases that never break the games already released, and one engine released as several apps.

### How each chapter is built

Every chapter has the same skeleton, so a reader can find the same kind of material in the same place: a chapter map and a diagram, the sections that teach the method, **Gotchas That Cost Real Hours** (the mistakes that cost the project time, with where each one happened), **What You Can Copy Right Away** (the ideas to take to your own project), and reference code printed line by line.

### Conventions

Pills mark the console a passage is about: [GC] [GBA] [PSP] [PS2]. "The Nimbus Lifter" is the project's lifter for all four consoles. Paths are relative to the source tree. Frame rates are uncapped unless a passage says otherwise.

---

*TNRP's Declassified Recomp Survival Guide*

# Part I · Foundations

Why recompile at all, and the one rule that decides whether a port is fast: nothing emulated.

---

<!-- Chapter 1: Why Static Recompilation: What a Native Game Can Be -->

*Chapter 1 · Foundations*

# Why Static Recompilation: What a Native Game Can Be

The first static core in this project ran at 57 fps while the emulator it came from ran at 267. Anyone who sees that number asks: why do this at all? This chapter answers from the project's own records. A game that is native code on one shared engine runs on three platforms from one tree, plays online across all of them, gains multiplayer modes it never had, takes mods because its code is yours, gets texture packs built from the game itself, and, once the box is gone, beats the emulator it started behind. Chapter 2 explains how to get there; this one explains why it is worth the trip.

72 Builds · Cross-Play Online · Multiplayer Added · Mods and Packs · From the Project's Records · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Question: 57 Against 267

On its first measured day, a fully lifted GameCube core drew 57 fps in a scene where the stock emulator drew 267 on the same laptop. Chapter 2 explains why: its graphics still went through an emulator's path. But the number raises a fair question for anyone starting a port. An emulator already runs the game. Why rebuild it as native code?

Because an emulator can only be the console. A native game on a shared engine can be more than the console ever was. The rest of this chapter is the list, each item taken from the project's records:

*Figure 1 — What a game gains when it becomes native code on a shared engine.*

> Diagram labels: ONE NATIVE ENGINE · WHAT EACH GAME GAINS · REACH · Linux, Windows, · Android from one tree; · one renderer for · four consoles · ONLINE · Every platform in · one match; rooms, · Quick Match, friends · NEW MODES · Local 2 players, · two-console games on · one screen, full- · screen online views · MODS · Cameras, HUD rules, · energy effects, cel · ink, true 60, 16:9 · PACKS · Enumerated from the · game, five tiers, · GPU formats, linked · in the launcher · None of these needs the console to exist at run time. All of them need the game's code to be yours.

*Section 02 · Reach*

## Reach: 24 Games, 3 Platforms, 72 Builds

A port is native code, so it builds for whatever the engine builds for. One tree produces Linux x86-64, Windows x64 and Android arm64 packages for every game. The multi-game app carries 16 games across four consoles; three standalone apps carry the rest. Counting the cartridge that holds two games as two, that is 24 games on three platforms: 72 builds of games from one engine.

| Console | Games in the multi-game app |
|---|---|
| [GameCube] | Budokai, Budokai 2, Sagas |
| [GBA] | Supersonic Warriors, Taiketsu |
| [PSP] | Tenkaichi Tag Team, Shin Budokai, Shin Budokai – Another Road, Ridge Racer 2, Gundam vs. Gundam NEXT PLUS, Bleach: Heat the Soul 7 |
| [PS2] | Infinite World, Super Dragon Ball Z, Budokai Tenkaichi 3, Ultimate Ninja 5, Yu Yu Hakusho Forever |
| [Standalone] | Three GBA apps: A Link to the Past with Four Swords, and The Minish Cap; three Sonic Advance games; two Kirby games |

**One renderer, byte for byte.** The latest candidate's release check found the shared renderer byte-identical across all 22 packaged copies on the three platforms. Four very different consoles draw through one binary.

**Every row on every platform.** The release record for the multi-game app counts 48 of 48 rows: 16 games times the Linux package, the Android package and the Windows package. A game is not released on one platform and "coming later" on another.

*Section 03 · Online*

## Every Platform Plays Together

Every game in the multi-game app has a cross-play record, and all platforms play together online. A phone, a handheld, a Linux laptop and a Windows desktop can be in the same match, because each runs the same native core and the netplay layer compares the game's own state.

| Recorded run | Result |
|---|---|
| **Yu Yu Hakusho, two Android handhelds** | 14,538 fields over LAN and 8,605 over the relay, 0 desyncs |
| **Yu Yu Hakusho, a Windows desktop against a Linux PC** | 11,342 fields, 0 desyncs |
| **Yu Yu Hakusho, a desync between laptop and handheld** | Detected at field 11,280, resynced in 1.2 seconds, match played on to K.O. |
| **Four Swords, four players on four machines** | Two Linux, two Windows; every device runs all four consoles: 3,070+ fields, 0 desyncs, 59.6 fps |

The multi-game app uses lockstep; the standalone apps use rollback (chapter 8). Both work only because every device runs the same native code to the same state.

*Section 04 · New Modes*

## Multiplayer the Games Never Had

An emulator reproduces the console, so it reproduces the console's limits: a link-cable game needs two consoles, an ad hoc game needs two handhelds, and a split-screen game stays split. A native port can change that, because the host, the renderer and the launcher are yours.

| Game | The original | What the port adds |
|---|---|---|
| **Every game with a two-player mode** | Two pads on one console, where the console had them | LOCAL 2 PLAYERS works in every game; all five PS2 games read the second pad (before, only one did) |
| **GBA link-cable games** | Two GBAs and a cable | Both consoles in one window, side by side; online, each player sees and hears their own GBA |
| **PSP ad hoc games** | Two handhelds in the same room | Two consoles side by side on one desktop; online, one console per device in the game's own network mode |
| **Four Swords** | 2–4 linked GBAs, multiplayer only | 2–4 players on one screen in a 2×2 split at 59.7 fps; four players online across platforms |
| **Budokai Tenkaichi 3** | Versus only as a split screen on one TV | Online, each device shows its own fighter full screen |
| **Ridge Racer 2** | Ad hoc Wireless Battle for 2–8 handhelds | Private online rooms that open at the game's own Wireless Battle menu, plus local 2 players |

> **How the full-screen view works without changing the game**
>
> The lifter places hooks at three of the game's own functions: the one that picks which player the camera favours, the one that decides whether a character is drawn, and the one that draws the blinding overlay. When the game gives neither side priority, the hook answers with this device's player. The simulation is untouched and camera cuts keep the game's own answer. Because the pictures now differ by design, the desync check hashes the fight state instead of draw memory, and a host refuses a core without the hooks.

*Section 05 · Mods*

## Mods, Because the Code Is Yours

In a native port the game's functions have names and addresses in your tree, and its pictures pass through your renderer. A mod becomes a table row, a hook or a shader option, built once and offered per game.

**Ridge Racer 2: a chase camera.** The host flips the game's own camera-preference word once, right after the game's startup write, so the race opens in third person and the player's button still toggles it. A chase setting of 1, 2 or 3 scales the chase distance the game loads per race and adjusts its pitch and swing. After a live change, the player record and chase object were byte-identical to a race loaded with that setting.

**Ridge Racer 2: HUD rules in the renderer.** A per-game table names the race HUD's textures by address and texel hash. Each frame the renderer keeps, hides or moves each group; the game itself is never touched. An enhanced look adds bloom, grading and a speed blur that starts at a real 120 km/h.

**PSP fighters: energy effects.** One fighting game's treatment of energy (hot core, banding, bright rim) is applied to every additive draw, and offered on every PSP fighter in the app.

**GameCube: anime effects and cel ink.** Effect draws are tagged in the renderer and drawn as a hard rim around a near-white core in their own hue, with optional speed lines, impact accents, energy lighting and world effects. Sagas, the one GameCube game without cel shading, gets character ink at the display copy. The two games that already had it keep their own.

**GBA fighters: a cel level.** The two GBA fighting games get a cel level from 0 to 11, default 3, chosen in the compose shader by the number of colour bands on sprites (listing 1).

**True 60, widescreen, sharp HUD.** Sagas runs its game loop once every few video frames, set by a byte in its memory; the host holds that byte at 1, and the game simulates and draws 60 times a second at the same game speed. GameCube games show 16:9 when they draw widescreen. Twelve games' HUDs are drawn at internal resolution, checked by a gate.

*Section 06 · Texture Packs*

## Texture Packs Built From the Game

A replacement pack under an emulator is usually built from what someone dumped while playing. A native port can do better, because the game's own decoders are in your tree: enumerate every texture statically, then upscale. The current rule: enumerate and lift every graphic from the disc or ROM first, capture alpha before any upscaling, then build 4x masters and the packs. A playthrough is never the inventory, and coverage below 96.5% of the whole static inventory fails.

### Worked example: Ridge Racer 2

| Step | Result |
|---|---|
| **Static decode** | The game's data file decoded with the game's own compression routine: 5,445 keys, plus 7,130 derived liveries, 12,265 keys in all |
| **Keys the renderer asks for** | The renderer's own key and decode functions reproduce all 5,445; a key log from a real race resolved 334 of 334 |
| **Against a play dump** | 540 textures dumped while playing: 341 exact, 125 crops, 73 run-time palettes, 1 palette, and 0 found only in the dump |
| **Alpha** | Kept per image from the game's data; 4,856 keys fully opaque |

**Five packs, GPU formats.** PC 2x, 3x and 4x in BC7; an Android 2x-lite pack; an Android full pack in ASTC. Each is DDS with baked mip chains; a PNG or WebP payload fails the gate. Handhelds get only the 2x-lite pack.

**Whole-pack preload, where it is the rule.** The three newest games (Ultimate Ninja 5, Gundam vs. Gundam, Bleach) load the whole compressed pack before play. On Gundam vs. Gundam: a 624.6 MiB payload, 1.31 GiB peak GPU memory against 9.76 GiB uncompressed, and zero HD reads or uploads during play.

**Loading chosen per game.** Because the loader is yours, each game gets the loading that suits it: a whole tier preloaded with an on-demand fallback over budget, an asynchronous upload under a per-frame byte budget, or creation just before first use.

**Linked in the launcher, sharded on disk.** A pack loads only when linked in the launcher; the bootstrap clears any environment override. Files are sharded into 256 folders, never more than 1,000 per folder: on one handheld's storage, 12,000 files in one folder took 23.7 s to write and the same files at 250 per folder 0.78 s.

*Section 07 · Speed*

## Faster Than Where It Started

The answer to "57 against 267" is the end of the same story. Once the box was gone (chapter 2), the final GameCube core ran the same scene on the same laptop at 301–317 fps at 1x and 172 at 5x, against the stock emulator's 297–305 and 135–136. In the release race before it: 297.0 against 263.8 at 1x and 165.7 against 86.8 at 5x, nearly twice as fast.

| Comparison | Ours | Theirs |
|---|---|---|
| **GameCube, final core vs stock emulator, 1x / 5x** | 301–317 / 172 fps | 297–305 / 135–136 fps |
| **PS2 fighter vs a public native port, desktop, 2x** | 215.2 fps median | 144.3 fps median |
| **The same, on an Android handheld, 2x, capped at 30** | 29.97 fps | 27.6–28.8 fps (16.4–17.2 at 3x) |

At 4x on the desktop both ports were limited by the GPU and finished level (74.4 against 73.4). The records hold no measured comparison against an emulator on Android, and this chapter claims none.

*Section 08 · The Price*

## What It Takes

None of this is free. Here is what a project should plan for:

**Per-game work.** Every game needs its lift, its host settings, start states, a texture inventory, harvested shader rows and its gates. The engine is shared; the knowledge of each game is not.

**Each game pays for the next.** A method proven on one game is the starting point for the next: boot-time shader precompile, start states, static texture inventories and rollback all began on one game and became tooling for every game after it.

**Proof on real devices.** Every claim here comes from a run on real hardware through the real app: cross-platform matches, handheld frame rates, pack loads. That testing is part of the cost of every release.

**Start right, or start over.** Cores optimized before their online hooks were in them had to be thrown away with the candidate built on them (chapter 2). Settle what a game needs from its core at the start of its port.

*Section 09 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. Judging the method by day one** *(GameCube, first core)* 57 against 267 looked like a failed method. It was an unfinished port still inside an emulator's graphics path. Judge by the released result.

- **2. Interpolation called "60 fps"** *(PS2 fighter)* In-between pictures were offered where true 60 was asked for. They are not the same feature; say which one you built.

- **3. Hooks that lie to the game** *(Full-screen online)* First attempts made the game believe it was not in split screen and desynced from the first second. Change what is drawn, never what is simulated.

- **4. A pack from a playthrough** *(Texture packs)* A dump only holds what was played. Enumerate statically, and count coverage against the whole inventory.

- **5. One folder with every file** *(Android storage)* Creating files in a crowded folder slowed linearly on one handheld. Shard packs into small folders.

*Section 10 · Bring Your Own Game*

## What You Can Copy Right Away

**Build every platform from one tree.** Native code plus one renderer gives every game every platform; check the renderer is byte-identical across packages.

**Add modes in the host, not the game.** Side-by-side consoles, per-device views and online rooms live in the host and launcher; the game's simulation stays as it was.

**Mods as rows and hooks.** A camera word flipped once, a HUD table, an effect tag: per-game data on shared code.

**Packs from a static inventory.** Decode with the game's own routines, verify against the renderer's keys, then upscale and compress to GPU formats.

*Section 11 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Two excerpts from the standalone tree's copy of the shared renderer, marked with their line numbers. No code line was changed. Paths are relative to the source tree.

**Listing — 1. renderer/base/native/sagas/game_visuals.hpp lines 29–40 — A Cel Level for Games That Never Had One** (C++ · 12 lines)

```cpp
// Cel level profile for the AGB host-cel titles (settings key "cel_level"):
// 0 = off, 1..11 strength, default 3. The level selects the compose shader's
// OBJ colour-band count; fewer bands = stronger cel. The legacy boolean "cel"
// key migrates without changing the picture: 1 used 12 bands (level 3) and
// any value >= 2 used 8 bands (level 7).
inline constexpr int cel_level_default=3;
inline constexpr int cel_level_max=11;
constexpr int resolve_cel_level(bool has_level,int level,bool has_legacy,int legacy,bool default_on=true) noexcept {
  if(has_level) return level<0?0:(level>cel_level_max?cel_level_max:level);
  if(has_legacy) return legacy<=0?0:(legacy==1?cel_level_default:7);
  return default_on?cel_level_default:0;
}
```

**Listing — 2. renderer/base/native/sagas/settings_menu.hpp lines 486–497 — Effects Offered Per Game** (C++ · 12 lines)

```cpp
  if(movie_pack)check("HD movies","hd_movies",1,"Upscaled movies; Classic graphics show the original ones",kIcFilm);   // every console with a linked movie pack (Sagas, Ridge Racer 2: live_graphics.cpp update_movie_override)
  if(gc){
   head("EFFECTS");
   if(native_cel)note("This game's own cel shading is kept as it is.");
   else check("Cel shading","cel",0,"Sculpted shadows and selective ink on the characters",kIcPen);   // was unreachable in the 1.x page (a dead else); the GFX button sets the same key
   check("Anime effects","afx",0,"Coloured energy, see-through auras and soft smoke",kIcSpark);
   combo("Shadows","lfx_shadows",{{0,"Original"},{1,"Hard-edged"},{2,"Sharper - characters redrawn into the shadow"}},0,"How the game's shadows are drawn",kIcDrop);
   check("Speed lines","afx_lines",0,"Bursts on energetic effects (with Anime effects)",kIcBolt,kNow,!anime_fx());
   check("Impact accents","afx_impact",0,"Short flashes on hits (with Anime effects)",kIcBolt,kNow,!anime_fx());
   slider("Impact brightness","afx_flash_max",0,40,25,"%d%%","0 switches the flash off",kIcSun);
   check("Energy lighting","lfx_kilight",0,"Coloured light from energy effects on the surroundings",kIcSun);
   check("World effects","wfx",0,"Stylised sky, water, haze and light for the surroundings",kIcLayers);
```

---

<!-- Chapter 2: Leave the Box Behind: Why a Recompiled Emulator Runs Slow -->

*Chapter 2 · Architecture*

# Leave the Box Behind: Why a Recompiled Emulator Runs Slow

Many recompilation projects lift the CPU and then carry the rest of the console along: a decoder for its graphics commands, a copy of its video memory, a software rasterizer, interpreter shaders and a fallback for every miss. The result is an emulator in a new box. It runs like one, or worse, because the cost was never in the CPU. This chapter shows where the frame time goes when the box comes along, measured on our own games, and how the direct, native way gets it back. A lifted core is the start of a port, not the port.

Nothing Emulated · Direct Typed Commands · One Shared Renderer · No Fallback Path · Measured on Released Games · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Box: What Gets Carried Along

Static recompilation turns a game's machine code into native code ahead of time. That removes the interpreter for the CPU, and it is where most projects stop thinking. The game still talks to a graphics chip, a sound chip, vector units and memory-mapped registers. If the port answers those the way the console did (by decoding the same command bytes, keeping the same memory layout and running the same pipeline in software), the console's hardware has simply been rebuilt in software around native CPU code. The CPU is fast; everything around it is an emulator.

The rule this project builds on: **a game's core is the game itself, recompiled to native code, issuing direct typed graphics commands into one shared renderer. There is no emulation, no interpreter, no simulated hardware underneath, and no fallback path.** If you catch yourself building something that pretends to be the console, you have misunderstood the job.

*Figure 1 — The lifted core is the same in both rows. Everything to its right decides whether the port is fast.*

> Diagram labels: SAME LIFTED CORE · TWO WAYS TO DRAW A FRAME · THE BOX · Lifted CPU code · (native) · Raw command bytes · into a decoder · Copy of video memory, · register state, clock · Software raster, · readback, interpreter · GPU, late and · underused · THE DIRECT WAY · Lifted CPU code · Typed calls: draws, state, uploads, · placed by generators at the call sites · One shared renderer: targets keyed by · address, blending as GPU state · GPU does the work

*Section 02 · The Evidence*

## Where the Frame Time Goes

Every figure below was measured on one of our own games and is taken from its work log. Read them together and one pattern stands out: once the CPU code is lifted, it is a small share of the frame, and the parts carried along from the console are most of it.

| Game and part | What was measured |
|---|---|
| [GC] **First static core, still inside an emulator-derived graphics backend** | 57 fps uncapped at 1x, while the stock emulator drew 267 fps on the same laptop. One host thread was saturated; 14.5% of its samples were command-FIFO processing. The profile's conclusion: compiling ahead of time alone "does not turn that instruction-level code into efficient native matrix/render algorithms". |
| [GC] **The same game, finished: native core, typed records, shared renderer** | The final core ran the same scene on the same laptop at 301–317 fps at 1x and 172 fps at 5x, against the stock emulator's 297–305 and 135–136. In the release race before it: 297.0 against 263.8 fps at 1x (+12.6%) and 165.7 against 86.8 at 5x (+90.9%). |
| [PS2] **Vector unit run by an exact model** | Worker busy time for 300 fight frames: 5,619 ms. With native vector programs: 1,087 ms, about 3.6 ms a frame. The log's verdict: "the exact model was the frame". |
| [PS2] **Framebuffer reads through a software rasterizer** | 1.3 to 2.2 seconds per read, and 192 seconds of software rendering in one run. The direct redo reads the GPU's own target instead: about 10 to 13 ms per read, measured on one laptop GPU. |
| [GC] **An interpreter shader for the console's colour combiner** | Correct for all 824 harvested configurations, and 9.55 times (lean variant, geometric mean) to 29–34 times (full variant) the fill cost of per-program shaders on a handheld GPU, in a synthetic fill test. The cost "is the interpreter itself". |
| [PS2] **A CPU fallback for batches the fast path did not take** | 6 of 10 stage batches went to the CPU vertex program: 5 MB of CPU-expanded vertices in a frame of 8–10 MB. Sent to the GPU instead: 215.4 against 193.8 fps at 2x on 1.87 against 2.69 cores, and 449 KB against 2,326 KB of frame data a field. |
| [PS2] **Generic shading on a handheld** | Every pass ran generic variants, with 13.6 snapshot copies a frame for the console's destination-alpha test. With framebuffer fetch: 24.99 to 28.56 fps. With native rows for the game's passes as well: 41.70, and 46.50 later, at about 45 passes a frame. |
| [PS2] **The lifted CPU code itself** | On a desktop profile of a fight, all lifted game code was 7.83% of the process. The renderer thread ran at 65% of a core and the graphics collector at 59%. Hand-matched C for the hottest functions could have touched at most 1.87%. |

> **What the numbers say**
>
> Lifting the CPU is necessary and nowhere near sufficient. The first core above was fully lifted and ran at about a fifth of the speed of the emulator it came from, because the graphics were still handled the emulator's way. The finished port of the same game, with the box gone, beats that emulator, by 91% at 5x. Every large win in this table came from removing a piece of console hardware that had been rebuilt in software.

*Section 03 · Anatomy*

## The Parts of the Box, and What Replaces Each

A box is rarely built on purpose. Each part arrives as the quickest way to get pictures on the screen, and each one stays because removing it means rewriting the path. Learn to recognise them:

| Part of the box | How to recognise it | What replaces it |
|---|---|---|
| **Command-stream decoder** | The core writes the console's raw command bytes (a graphics FIFO, display lists, DMA packets) and something parses them every frame | Typed calls placed at the game's own graphics call sites; zero raw bytes parsed at run time |
| **Memory mirror** | A CPU-side copy of the console's video memory, with page tracking and swizzling | Immutable uploads and render targets kept as GPU textures, keyed by guest address |
| **Software raster and readback** | Pixels computed on the CPU so the game can read them back, or so a picture matches the console | GPU passes; reads served from the GPU's own target |
| **Interpreter** | A loop, or an uber shader, that reads the console's programs and executes them at run time | Programs compiled ahead of time; a missing one is a loud stop, found and compiled before release |
| **Fallback path** | "If the fast path misses, use the slow one", and nobody counts the misses | No fallback in a product build; a miss is an error that names itself |
| **Exactness against an emulator** | The release bar is "same pixels as the emulator", so the console's construction is kept everywhere | A per-game law chosen on purpose (Section 06); emulators are references during development only |

The test to apply to any piece of code before tuning it: **is it emulating console hardware?** Memory mirrors, swizzle and page tracking, and exactness gates against an oracle are the signs. If it is, don't optimize it. Route its work into the shared renderer the way the other consoles do.

*Section 04 · Architecture*

## The Direct Way, Console by Console

Four consoles with four very different graphics chips go through one shared renderer, and the rule is the same for each: the game's own calls become native GPU work, with no console chip rebuilt in between. This is how each front end does it, or is required to:

**GameCube: typed records instead of FIFO bytes.** On the console, the graphics library writes command bytes to a gather pipe and the chip parses them. Here, code generators give every graphics store site in the lifted core a direct branch: register writes, matrix loads, array setup and draws become 32-byte typed records in one ordered stream that only the CPU thread writes. Each record is the exact equivalent of the command it stands for, so token offsets and presents stay where the FIFO would have put them. The release renderer has no FIFO decoder at all; display lists are converted once per version.

**GBA: the host captures, it never draws.** At the start of each visible line the host checks whether video memory, palette, sprite table or video registers changed since the current span began. If they did, it closes the span and hands the renderer an immutable snapshot with its first line and line count. The renderer builds the frame in GPU passes: a background resolve, sprite materials, the sprite window and a compose pass that applies the console's colour effects from its registers. The boundary rule is printed in Section 11: no CPU raster image is accepted.

**PS2: no graphics memory, no rasterizer.** The direct redo removed the 4 MB video memory mirror, the software rasterizer, the readback machine and the swizzle code. Each upload is kept immutable, and a list per 256-byte block records which uploads hold it. Render targets are GPU textures keyed by address. A read the game needs is served from the GPU target through a hidden frame. Blending, clamping and tests map onto GPU pipeline state. The vector-unit programs are compiled ahead of time to native code.

**PSP: the same rule, written as a gate.** A PSP port is held to the same rule as the others: no display-list decoding compiled into a release build, and for every game a record showing zero parsed command bytes and at least one typed draw. Section 07 shows how the gate checks it on the source and on the finished binaries.

The pattern is the same for every console: **the game's own calls become typed work at the call site, and the GPU does what the console's chip did.** No console gets its own renderer and no console is an exception. A new console is the fifth of the same kind.

*Section 05 · Results*

## What Leaving the Box Bought

Removing the box does not make a game fast by itself. It makes the frame tunable, because the time is now in native passes and native code you can measure one by one.

### GameCube: from a fifth of the emulator's speed to ahead of it

| Build | Our core, 1x / 5x | Stock emulator, 1x / 5x |
|---|---|---|
| **Static C on an emulator-derived backend** | 57 / 57 fps | 267 / 106 fps |
| **Core tuning under way** | about 185 / about 98 | 220–300 / 87 |
| **Release race, profile-guided core** | 297.0 / 165.7 | 263.8 / 86.8 |
| **Direct typed records, no FIFO decoder** | 346 / 185 | 297–305 / 136 |
| **Final core** | 301–317 / 172 | 297–305 / 135–136 |

Uncapped fps in one scene on one laptop. The rows come from different days, builds, emulator versions and scripts, and each is read with its own record. The direction is not in doubt: the port started at a fifth of the emulator's speed while it carried the emulator's graphics path, and it finished ahead at every scale, nearly twice as fast at 5x.

The GBA path shows the same sequence pass by pass.

| Step | Result on a handheld at 8x internal resolution |
|---|---|
| **The CPU picture** | The first high-resolution design drew the N-times picture on CPU threads, exact to the console at every scale. At 4x with an HD pack, that picture, not the CPU core, was most of the frame time. |
| **Snapshots and a GPU compositor** | The host hands over snapshots; the renderer composes. Per-pass timers then showed the background pass re-walking tile maps for each of the 64 sub-pixels of every original pixel: 25 ms of a 30 ms frame. |
| **Resolve once per original pixel** | Each background's material computed once at 1x, then only sampled at 8x: a menu went from 32 to 109–118 fps uncapped. |
| **Six steps on fights** | One span per frame with per-line registers, caches keyed by page versions, capture off the host thread: fights went from 47–50 to 133–162 fps uncapped. |

None of those steps could be taken while a CPU picture stood in the way. The same holds on the PS2: with the exact model gone, the vector-unit worker dropped to about 3.6 ms a frame and the lifted CPU thread became the long pole. That is where a port should be: the remaining cost is the game's own code, and the next tools are the ones from chapter 4, on speeding up a lifted core.

*Section 06 · Per-Game Law*

## The Console Is a Reference, Not a Judge

A box survives because of one argument: "it has to match the console". Matching is a choice, and it is made per game. Our released games are picture-identical because that law was chosen for them. A later fighting game was given a different law (speed against the other ports, judged by eye on real fights) once it was clear that console-exact construction was costing the race. Public ports had beaten us on GPU time by drawing outlines, glow and depth effects natively instead of rebuilding the console's multi-pass construction.

**What stays exact.** Game logic. Both players in an online match run the same inputs to the same state, and every platform computes the same results. Where the console's behaviour is undefined, for example the result of a division by zero, the port gives the original hardware's answer, identically on every platform.

**What may change.** How a picture is built. Native effects, merged passes and dropped console-layout passes are allowed per game, as per-game opt-ins on shared code, while the other games stay unchanged and are proven so.

> **Emulators belong in the lab**
>
> An emulator is a fine reference: it shows what a scene should look like and gives digests to compare during development. It never ships, it never becomes the runtime, and "same pixels as the emulator" is never the release bar by default.

*Section 07 · Enforcement*

## Gates That Keep the Box Out

A rule that is not checked gets broken by the next deadline. The release gate checks the rule twice, once on the source and once on the finished packages, and the decoders and interpreter are compiled out rather than switched off.

| Check | What fails the release |
|---|---|
| **Source, GameCube** | The renderer source must carry the no-FIFO build path, and every release renderer build must set the no-FIFO option |
| **Source, GBA** | The snapshot scene interface must exist |
| **Source, PSP and PS2** | The no-decoder build flags must be set; no live call into a display-list, DMA or packet parser; each game needs a record with zero parsed bytes |
| **Finished binaries** | Each packaged renderer and host is searched for the build marker and for decoder strings, on every platform's package |
| **No interpreter** | The production vector-unit path must never reach the interpreter, a fast fallback or a verify mode; a missing or rejected native table stops the game |
| **Coverage** | A missing vector program is a hard stop, never a fallback. The coverage sweep must show 0 misses, 100% coverage and 0 traps |

Development builds may still run a missing program so that a harvest can find and record it, but that code sits inside a block a release build never compiles. The gate strips that block before it reads the function bodies (listing 2).

*Section 08 · Discipline*

## Why the Work Gets Pulled Back

Every step of a port offers a shortcut back into the box, and the lanes on this project took those shortcuts again and again. Each time, the owner pulled the work back. The corrections were never about style. Each one had a reason, and the reason is the lesson:

**Because a box runs like garbage.** A fully lifted core at 57 fps against the emulator's 267 is not a port anyone wants. Nobody plays a recompilation that is slower than the emulator it replaces. Speed is the reason to recompile at all.

**Because there is one engine.** Every game runs on the same renderer, host and launcher. A shortcut taken for one game becomes a defect in the engine every game shares, and an engine change is proven against every game it touches. Anything specific to one game goes behind that game's flags and tables.

**Because parity means built the same way.** A checklist once called the sound and video units "modelled" and called that parity. Parity is architecture first: the same shared renderer, the same shared runtime, native, nothing emulated. What one game has, every game has, and a fix lands once for all of them.

**Because the bar is set outside.** Public ports of the same games, and the emulators players already have, are what a release is measured against: "all eyes will be on it". A research write-up or an emulator's design is a starting point, never the spec.

**Because a fallback hides the truth.** A fallback turns every miss into a quiet slowdown that nobody counts: not the developer, not the reviewer, not the player. A change wrapped in fallbacks at 78,585 memory accesses grew the code 6% and cut instructions by about 1%; the owner wanted the structural cut instead.

**Because architecture skipped early costs everything later.** Cores for one game were optimized, recorded and signed before the session hooks its online mode needed were in them. The final cores and the candidate built on them were thrown away and redone. Settle what the game needs from the core at the start of the port, then do the final core pass once.

*Section 09 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. A fast CPU inside a slow box** *(GameCube, first core)* A fully lifted core ran at 57 fps where the emulator it came from ran at 267, because its graphics were still handled the emulator's way. With the box gone, the finished core beat that emulator at every scale. Lift the CPU, then leave the box.

- **2. Zero emulation for the CPU only** *(PS2 renderer)* The CPU and vector units went native while the renderer kept a graphics-chip emulator. Apply the rule to every part of the console.

- **3. Tuning the box** *(PS2 renderer)* Hours of tuning went into a software path that was later deleted. Ask "is this emulating hardware?" before tuning anything.

- **4. A fallback that hides its misses** *(PS2 stage batches)* Six of ten stage batches quietly took the CPU path. Count every miss, and make a miss an error in a product build.

- **5. A generic shader for every pass** *(PS2 on a handheld)* A game with no native rows ran its whole frame on generic variants. A draw without its row has to be visible, not silently slow.

- **6. A correct interpreter** *(GameCube combiner)* An interpreter shader matched every configuration and cost 10 to 30 times the fill. Correct is not the same as acceptable.

- **7. A gate marker the release binary lacks** *(Binary gate)* One binary check looked for a statistics message that a final renderer does not print. Choose a marker the release binary carries, and test the gate on a release build.

- **8. Exactness as the default** *(Fighting game)* Pixel equality with an emulator held a game to the console's construction while other ports drew it natively. Choose the law per game, on purpose.

*Section 10 · Bring Your Own Game*

## What You Can Copy Right Away

**Profile before you believe the lift.** Measure where the frame goes once the CPU is lifted. If the lifted code is a small share, the work is in what surrounds it.

**Typed calls at the call site.** Hook the game's own graphics calls with generated code and emit typed records; never collect raw command bytes for a decoder.

**GPU-side memory, keyed by address.** Keep uploads immutable and targets on the GPU; serve reads from the GPU target, never from a CPU mirror.

**A miss is an error.** No interpreter and no fallback in a product build; a missing program stops loudly and is compiled before release.

**Gate the source and the binary.** Compile decoders out, then search the finished packages for them on every platform.

**One renderer for every console.** A new console is another front end into the same renderer, built the same way as the others.

*Section 11 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Two excerpts marked with their line numbers. No code line was changed. Paths are relative to the source tree.

**Listing — 1. renderer/base/native/sagas/agb_graphics.h lines 9–25 — The Snapshot the Host Hands Over** (C · 17 lines)

```c
// The machine captures these immutable bytes before entering the next visible
// scanline. Submit spans in increasing scanline order when registers/memory change.
// IO BG2/BG3 references are signed28.8 screen-line-zero origins. A machine
// capturing internal references must subtract PB/PD times the effective screen
// line (first_line, rounded down to its BG mosaic group when enabled).
// No CPU raster image is accepted at this boundary.
typedef struct NimbusAgbGraphicsSnapshot {
 const uint8_t *vram, *palette, *oam, *io;
 size_t vram_bytes, palette_bytes, oam_bytes, io_bytes;
 uint64_t machine_tick;
 uint16_t first_line, line_count;
} NimbusAgbGraphicsSnapshot;
enum NimbusAgbGraphicsUnsupported {
 NAGB_INVALID=1, NAGB_BITMAP=2, NAGB_AFFINE_BG=4, NAGB_WINDOW=8,
 NAGB_BLEND=16, NAGB_MOSAIC=32, NAGB_AFFINE_SINGULAR=64,
 NAGB_ARENA_FULL=128, NAGB_OBJ_WINDOW=256
};
```

**Listing — 2. tools/releases/2.3/gate23.py lines 778–795 — No Interpreter Fallback in a Product Build** (Python 3 · 18 lines)

```python
def no_interpreter(tree):
    # owner 2026-11-08: any build with an interpreter fallback fails
    src = (tree / 'runtime/nimbus-ps2-hle/src/ps2_vu1.c').read_text(errors='replace')
    live = re.sub(r'#ifndef NIMBUS_PS2_RELEASE.*?#endif', '', src, flags=re.S)
    def body(sig):
        i = live.find(sig)
        if i < 0: need(False, f'VU1 host has {sig}'); return ''
        j = live.index('{', i); d = 0; k = j
        while True:
            d += (live[k] == '{') - (live[k] == '}')
            if d == 0: return live[j:k + 1]
            k += 1
    run = body('static void vu1_run_main(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_fast(_from)?\s*\(', run), 'no VU1 interpreter fallback: the production VU1 path never enters the fast path / interpreter')
    top = body('void ps2_vu1_run(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_(interp|fast)\s*\(|\bvu1_verify_run\s*\(', top), 'no VU1 interpreter fallback: no interpreter or verify mode can be selected in a product build')
    aot = body('void ps2_vu1_set_aot(')
    need('refused' not in aot and 'fast path' not in aot, 'no VU1 interpreter fallback: a missing or rejected native VU1 table stops the game')
```

---

*TNRP's Declassified Recomp Survival Guide*

# Part II · Bringing a Game Up

From a disc or ROM to a native core that fights, then to a fast core with no shader stutter.

---

<!-- Chapter 3: From Disc to First Playable Fight -->

*Chapter 3 · Nimbus Lifter*

# From Disc/ROM to First Playable Fight

How a brand-new game goes from a disc image or cartridge dump to a native core that holds a real fight with the Nimbus Lifter — one lifter, four console front ends: intake, the executable, the import and gap list, a strict lift, a gated build, the boot-and-close-gaps loop, deterministic pad routes, and first-run saves. Every step names the tool that does it and the released game that taught it, across four consoles and 24 native ports.

GameCube · PowerPC · Direct GX · Game Boy Advance · ARM/Thumb · PPU · PSP · Allegrex · GE · PlayStation 2 · EE + VU · GS · Worked Examples From Released Ports · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Route & the Rules That Never Bend

A new game is almost never a research project. It is the route the last game of its console took, run in order, with the tools that already exist. The order is the same on every console; only the tools differ. When the order was skipped, a game that booted in ninety minutes spent the next nine hours producing nothing a player could launch.

All lifting is done by the **Nimbus Lifter**: one lifter with a front end per console, each in its own folder — `tools/nimbus-lifter-gc` (PowerPC), `tools/nimbus-lifter-gba` (ARM/Thumb), `tools/nimbus-lifter-psp` (Allegrex) and `tools/nimbus-lifter-ps2` (EE, vector units and I/O processor). The front ends share the rules below and one runtime contract; they differ only in what each console's executable and hardware need.

Pick your **model game** first: the newest released game on the same console. Its intake file, its lift command and its boot log are your template. Every section below names the model we used.

*Figure 1 — The eight bring-up steps. Steps 1–4 only read the disc; nothing is lifted until the gap list and the media questions are answered by tools.*

> Diagram labels: THE BRING-UP ROUTE · SAME ORDER ON EVERY CONSOLE · 01 · INTAKE · Identity, files, containers, · code outside the executable · 02 · EXECUTABLE · The exact form the lifter · takes; sizes and hashes · 03 · IMPORTS & GAPS · What the game calls that the · host does not answer yet · 04 · MEDIA NEED · Codecs decided by tools that · read code and data, not names · 05 · STRICT LIFT · Unsupported = failed lift; · two lifts byte-identical · 06 · GATED BUILD · Dev core; gate before and · after; provenance recorded · 07 · BOOT & CLOSE GAPS · Read the stop line, close it, · repeat; loud stops only · 08 · FIRST FIGHT + SAVES · Held for minutes, zero traps; · empty card saves and reloads · Registration, shader rows, HD packs, online play and speed come after the first fight, in that order. They are other chapters.

> **Rules That Never Bend**
>
> 1. **Native, no emulation, no interpreter.** The game's code is lifted ahead of time to C and compiled. There is no interpreter fallback in a product build, ever. An emulator may be run as a *reference oracle* to compare against; its code never ships.
> 2. **An unsupported instruction is a failed lift, not a warning.** The lifter refuses to emit C when anything reached is unknown, and two lifts of the same inputs must be byte-identical.
> 3. **Never invent success.** A call, error code, struct layout or behaviour you have not observed is a loud stop in the code. Lenient modes exist for surveys and are never released.
> 4. **A call only the new game makes lives in the new game's own table**, switched on by its game id, so the released games never pass through it.
> 5. **Names come only from permissive headers and the executable's own strings** — never from GPL tables, and no GPL source is ever copied in.
> 6. **Facts are measured by tools, not read by eye.** A codec, a container, a save size or an overlay base is decided by the tool that reads code and data, never by a file name or a count.
> 7. **Game data never goes inside the source tree.** Discs, executables, lifted C, cores, saves and pictures live in a per-game work folder; only reports and tables are committed.

### The tool map

| Step | Nimbus Lifter · GC | Nimbus Lifter · GBA | Nimbus Lifter · PSP | Nimbus Lifter · PS2 |
|---|---|---|---|---|
| **Intake** | `new_port.sh` | `agb_intake.py` | `psp_intake.py` | `isomap.py` + the game's `intake.py` |
| **Executable** | `main.dol` (+ RELs); functions via `recomp discover` | The ROM itself; RAM copies via `agb_ram_copies.py` | `reference_boot.py` (zero BOOT) or `prx_reloc.py` | ELF + `islands.py`, `mwo3.py`, `irxsplit.py` |
| **Gap list** | Hardware, 0xC00 handler, DSP microcode, `dgx_game.py` | BIOS services, device rows | `imports_report.py` → `HLE-GAPS.tsv` | Syscall stubs vs kernel switch, IOP servers |
| **Lift** | `python3 -m recomp` emit + chain stages | `build_native_core.sh` | `nimbus-lifter-psp/lift.py` | `nimbus-lifter-ps2/lift.py --strict` |
| **Build + gate** | `build_c19_game.sh`, `dgx_gate.sh` | same script (all platforms) | `build_lifted.sh` | `build_lifted.sh` + `core_gate.py` |
| **Gap loop** | Headless boot, trace switches, `stage_ee.py` | `relift_native.sh` | `relift_loop.sh` + `sys_ext` rows | Seeds + relift, `vu1native.py` |
| **Saves** | 16-Mbit card image | EEPROM / SRAM / Flash row | `SAVEDATA` folder | Folder card `port0/` |

*Section 02 · GameCube*

## GameCube: DOL to Direct GX

On GameCube the SDK — OS, DVD, audio, pads, GX — is *recompiled with the game*, not imported. So the "gap list" is not a list of system calls: it is the hardware the host must answer, the 0xC00 system-call handler, and the DSP microcode the game uploads. The GameCube front end of the Nimbus Lifter discovers the functions, emits C and builds the core, and its chain stages rewrite hardware access, hook Direct GX and handle interrupts. It was proven equivalent on our three released GameCube ports; Budokai 2 was the game that made the chain game-agnostic, and Budokai 1 was the third through it.

**1 · Intake.** ```bash
bash tools/nimbus-lifter-gc/bin/new_port.sh GAMEID DISC.iso
```

Reads the disc and changes nothing. Writes `INTAKE.txt` (id, title, file count, DOL size and hash, SDK strings, middleware, engine hints), `FILES.tsv`, `orig/main.dol` and a `GAME_PROFILE.md` from the template. **You fill in** the profile: RELs, symbol map, SDK date, the 0xC00 handler words, the DSP microcode, the idle-loop PC.

**2 · Discover the functions.** ```bash
python3 -m recomp discover --game GAMEID --dol orig/main.dol --out DISCOVERY [--truth MAP]
```

Reads the DOL's code and identifies every function range; with a known map as `--truth` it reports how far discovery agrees. SDK names are copied by signature (`sig_name.py`) and middleware is named from its own error strings (`strref_name.py`). REL modules are lifted with `--rel FILE --rel-base N`.

**3 · The GameCube gap list.** ```bash
python3 tools/nimbus-lifter-gc/chain/dgx/dgx_game.py --dol MAIN.dol --symbols SYMBOLS.txt --out dgx.json
```

Proves word for word that the game's GX library matches the one Direct GX already hooks, or stops. Then match the 0xC00 handler (7 words on one SDK, 9 with two nops on others) and fingerprint the DSP microcode. **You write** `host.conf` (idle loop, frame byte) and `chain.json` (the thread-switch yield points).

**4 · Emit & build.** ```bash
python3 -m recomp emit --game GAMEID --dol orig/main.dol --ranges RANGES --out TREE
python3 -m recomp build --tree TREE --out CORE --game GAMEID
```

Emit lifts the DOL (or a linked REL) into buildable C; build compiles it with the owned CPU runtime and records every input. The chain stages in `tools/nimbus-lifter-gc/chain` then apply the MMIO-first rewrite driven by a fault profile, the Direct GX hooks and the interrupt exits, and `build_c19_game.sh GAME OUT` produces the released form.

> **Direct GX: no FIFO at runtime**
>
> The game's GX layer hands the shared renderer **typed 32-byte records** on a ring; each record is an exact equivalent of what the FIFO would have carried. The release renderer is built with the FIFO decoder compiled out. Before this pass, FIFO decoding cost 14.5% of the CPU thread. The gate is `bash tools/dgx/dgx_gate.sh RENDERER.so LABEL=CORE.so`; the game's own `replay_gate.sh` checks the RAM hash, every checkpoint, the frame digest and **zero FIFO bytes**.

### Boot and close the gaps

Boot headless for a minute with DVD tracing on. Phase 1 ends when no "no native code at" line remains; phase 2 when cold boot, title, menus, gameplay with input and a card save and load all run with no "unimplemented instruction" line. Events are scheduled in guest cycles (486 MHz CPU, timebase ratio 12); interrupts are taken only at dispatch boundaries, and guest threads run on fibers. Audio stays recompiled guest code; the host's DSP mailbox fingerprints the uploaded microcode and serves it from a shared implementation.

### Worked example: the Budokai games

| Fact | Budokai 2 (GZ3E70) | Budokai (GD7E70) |
|---|---|---|
| Disc files · `main.dol` | 6,642 · 3,035,872 B | 5,272 · 2,307,104 B |
| Functions found / in the core | 6,800 / 6,821 | 5,186 / 5,207 |
| Call sites · thunks | 55,882 · 3,281 | 46,668 · 2,392 |
| What it taught | A heuristic scanner left 111 functions as 29 gap ranges → function ranges are discovered and checked against a truth map | 21,265,451 boot-time register faults → MMIO-first stage, 0 faults; interrupt-in-loop livelock → stage EE |
| Milestone | A first quick core reached a battle unmodified on 2026-10-22; the port was ordered on 2026-10-28 and released on 2026-11-01 | Third game through the chain; 437 SDK names copied by signature |

*Section 03 · Game Boy Advance*

## Game Boy Advance: Cartridge to Native Core

The GBA route leans on an **oracle**: an MIT-licensed emulator, pinned to one commit, run offline to record every instruction the game executes and to compare RAM region by region. It is never released. The newest GBA ports — the Sonic and Kirby standalone apps — are the model; Sonic Advance has the cleanest record from cartridge to gameplay.

**1 · Intake.** ```bash
python3 tools/nimbus-lifter-gba/agb_intake.py ARCHIVE ROOT
```

Treats the archive as untrusted, reads the ROM in memory, and writes a read-only copy plus `INTAKE.txt`: hashes, header and checksum, id, and every save-library string (`EEPROM_V`, `SRAM_V`, `FLASH*_V`) and link-library string with its offset. **It decides nothing**: the save chip is measured on the oracle.

**2 · Record the routes on the oracle.** ```bash
agb_step ROM SAVE SCRIPT OUTDIR --to FRAME [--from STATE] [--input2 SCRIPT2]
```

Start from the hand-over state captured from the real BIOS, never from an emulator's skip-intro state. `cov_trace` records every instruction start; `agb_input_walk.py OUT.in --seed N` writes random, player-like input to reach code scripted routes miss. **You write** the route scripts.

**3 · Lift & build, every platform.** ```bash
bash tools/nimbus-lifter-gba/build_native_core.sh CONF OUTDIR [linux|windows|android]
```

Discovery from traces, the accepted list, the ARM/Thumb recompiler, a split into compilation units, and one shared library. An unsupported instruction fails the build. **You write** the game's CONF: ROM hash, traces, entries, RAM copies, and keys such as `LZ77_IMAGES` when the game unpacks a second program into RAM.

**4 · Close the gaps automatically.** ```bash
bash tools/nimbus-lifter-gba/relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES]
```

Each round builds the core, runs it headless on the CONF's scripts, and turns every "missing translation at ADDR" stop into an entry. It stops on RAM code no copy line covers, on a fault, or after ROUNDS — it never guesses.

> **Devices, BIOS and saves**
>
> All devices — clock, LCD, bus, DMA, timers, IRQ, link, EEPROM, backup — live in one runtime with a contract test each; a new game normally writes no device code. The BIOS never executes: its services are re-implemented, charged time from an oracle-fitted table, and interruptible. The host captures the picture at each line as immutable spans and the shared renderer composes them once. The save chip is chosen by a per-game row; measure first with `agb_backup_trace`, which logs every access to the save window and which Flash IDs the game's library accepts.

### Worked example: Sonic Advance (ASOE78)

| Stage | What happened |
|---|---|
| **Intake** | 8,388,608 B, header checksum OK; `FLASH_V126` and a multi-player link library found by offset |
| **Save chip** | The library accepts three Flash IDs and refuses three; the ID decides the erase path, so the row answers the one the oracle presents |
| **Route** | One script from language select to the first act, run to frame 7,000 (35,564 trace records) |
| **First core** | 59,171 records, 0 unsupported; first stop at field 7 was a missing translation on a host with no Flash device |
| **Exactness** | 7,000 frames natively with 0 bytes of RAM difference against the oracle at every 500 frames, and an identical save |
| **From the app** | First-zone gameplay from the Library; save byte-identical to the oracle's and read back on a second start — about 50 minutes after intake, by the files' timestamps |
| **Growth** | 103,688 records by the fourth core, after the RAM-unpacked Chao Garden and six random-walk traces were added |

*Section 04 · PSP*

## PSP: ISO, Imports & the Game's Own Table

The PSP route is the most complete one, with a command for every step. The model is the newest released PSP port, Bleach: Heat the Soul 7, which went from intake to a run that reached a fight in about 66 minutes.

**1 · Intake.** ```bash
python3 -I tools/psp-intake/psp_intake.py GAME.iso OUTDIR
```

Writes the volume descriptors, the file tree, `PARAM.SFO`, `UMD_DATA`, module headers and a zero-BOOT check, plus `FILES.tsv` with hashes. **You write** `INTAKE.md`: check the UMD and disc ids agree, record the executable form, containers, media and overlays.

**2 · The executable.** ```bash
python3 tools/nimbus-lifter-psp/prx_reloc.py IN.prx OUT.elf --base 0x08804000
```

A plain `BOOT.BIN` is relocated. When it is all zeros, a reference capture produces the decrypted executable — run it twice and require byte-identical dumps. **You write** a row in the host's executable intake table: sizes and both hashes. A row with an all-zero hash is refused.

**3 · Imports & the gap list.** ```bash
python3 -I tools/nimbus-lifter-psp/imports_report.py EBOOT.bin OUTDIR PSPSDK_ROOT UOFW_ROOT
```

Writes `IMPORTS.tsv` (library, NID, name, stub, call sites). **You write** `HLE-GAPS.tsv`: each NID searched in the system layer and sorted into "not part of a native port" (answered "not available") and "needed for play".

**4 · Media need, then lift.** A media need tool decides whether the game needs the separately built audio component. A "yes" needs code evidence *and* data evidence, and the tool scans inside archives. Then register the game in `games.py`, start an empty seed file, and lift with `lift.py --main ... --imports-tsv ... --game-id ID --seeds ...`. A non-empty `unsupported.json` means no C.

```bash
NIMBUS_PSP_INCLUDE=runtime/nimbus-cpu-psp/include GAME_ID=ID tools/nimbus-lifter-psp/build_lifted.sh LIFT/split -O1 CORE
GAME_ID=ID LIFT_ARGS="--main ... --imports-tsv ..." tools/nimbus-lifter-psp/relift_loop.sh WORKDIR
```

> **The game's own table**
>
> Calls only the new game imports go in a new `sys_ext<version>.c` table, registered behind a game-id check in one line, so the older games never reach it. Bleach needed 15 rows; the whole table is printed in Section 10. Every change to shared code is listed with the file, what changed, and why the released games stay on the same path — and then the released games are played through the launcher to show it.

### Worked example: Bleach (NPHG00087)

| Fact | Value |
|---|---|
| Disc | 559,153,152 B, 1,012 files; `BOOT.BIN` all zero → two 25-second reference captures gave the same 2,314,320 B executable |
| Imports | 39 libraries, 348 functions (310 named, 38 unknown); 254 answered, 94 absent |
| First lift | 7,724 functions, nothing unsupported, no seeds needed |
| Media need | "No": all 47 music streams use the older, plain format |
| Timeline | Intake 16:22 · first native boot to logos 16:38 · title and menus 16:54 · run reaching the fight 17:28 |
| Fight proof | 18,000 fields (300.3 s of game time), 0 unimplemented imports, 25,272,318 draws with 0 unsupported |

*Section 05 · PlayStation 2*

## PlayStation 2: ELF, Islands, VU1 & the Core Gate

The PS2 has the most moving parts: the main CPU, two vector units, the graphics synthesizer and an I/O processor running its own modules. Every vector-unit program becomes native C ahead of time, and a gate refuses to compile a core that does not follow the released games. The model is Yu Yu Hakusho Forever, the newest PS2 port.

**1 · Intake: disc, ELF, islands, modules.** ```bash
python3 -I tools/un5/isomap.py GAME.iso OUT/iso --extract OUT/files
python3 -I tools/nimbus-lifter-ps2/islands.py ELF --text LO:HI
```

Map every sector, then classify code outside the text range: run-in-place islands are lifted with `--code`; code the game copies elsewhere is not. Overlays go through `mwo3.py`, packed I/O modules through `irxsplit.py`.

**2 · Syscalls & the gap list.** List the syscall stubs and check them against the kernel's switch and the I/O servers the host answers. Kernel-mode I/O shows up as `lui 0xB000` sites, which mean `--io-kseg1`. **You write** the gap notes and any opt-in rows for this game only.

**3 · Strict lift.** ```bash
python3 -I tools/nimbus-lifter-ps2/lift.py --elf ELF --seeds SEEDS.tsv --out LIFT --game-id ID --code LO:HI --strict [--io-kseg1] [--overlay FILE:BASE:END]
```

`--strict` turns any unknown instruction in reached code into a failed lift; the lifter re-executes itself with a fixed hash seed so two lifts are byte-identical. Each runtime "no entry" trap means: add a seed, relift.

**4 · Gated build.** ```bash
NIMBUS_PS2_INCLUDE=runtime/nimbus-cpu-ps2/include SONAME=libID.so bash tools/nimbus-lifter-ps2/build_lifted.sh LIFT -O2 OUT
```

The core gate runs before compiling (every vector-unit upload block covered, the raw GIF path present, no `vu1_aot.c`, `-ffp-contract=off`) and after linking (no interpreter symbols; the core kicks native VU1 programs). On failure the core is deleted.

> **Vector-unit programs: native C, discovered statically**
>
> Find the upload chains in the ELF (`elfmpg.py`), build the static cover (`mkstatic_entries.py`), and generate C with `vu1native.py --dump DIR --out LIFT --efu-zero --own-entries --carry` (VU0 micro mode adds `--vu0`). Jump targets come from `vu1jrscan.sh`, never by hand. An uncompiled program is a loud trap at runtime. `vu1diff.sh` compares against the exact model; adding entry labels to a proven program once re-segmented its timing, hence `--baseline`.

### Worked example: Yu Yu Hakusho Forever (SLPS-25499)

| Fact | Value |
|---|---|
| Disc | 98 files; main ELF 2,213,936 B, no overlays; 15 I/O modules, five byte-identical to Ultimate Ninja 5's |
| Census | 442,660 instructions, 0 unknown; 7,013 functions; 168 syscall stubs; two islands — a kernel patch (not lifted) and a 159-entry static-initialiser table (lifted) |
| First lift | 8,013 functions, 461,694 instructions, 45,231 dispatch entries, 0 unsupported; second lift byte-identical |
| Vector units | 20 upload chains; on the final candidate 1,590 of 1,590 VU1 and 3 of 3 VU0 programs bound, 0 misses |
| New hardware | The DMA controller's memory FIFO; VU0 run in the VU float mode as a per-game row |
| Morning of bring-up | A dev core loaded the character-select state with 0 traps at 08:30; the first online match through the launcher was at about 12:17 the same day |

*Section 06 · Repeatable Runs*

## Pad Routes, Save States & Determinism

A bring-up is a loop of the same run, many times. A **pad route** plays the game from boot to the fight with no hands; a **save state** skips the minutes before it; a **digest** proves two runs did the same thing. Each host reads a simple script format.

| Console | Script format | Example |
|---|---|---|
| [PS2] | `<frame> <buttons hex, active-low> [LX LY RX RY]`; a line applies from its frame on; analog 80 is centre | `900 ffbf` (Cross) · `906 ffff` (release) |
| [PSP] | `FIELD BUTTONS [FIELDS_HELD=6] [LX LY]`; names or hex; `+N` is relative | `1200 START` |
| [GameCube] | Inline `--input "9:A,12:A,25:START"` in emulated seconds; ranges as `a-b:BTN` | `--input "9:A,25:START"` |
| [GBA] | `FROM TO KEYS`, inclusive frames, keys joined by `+` | `1000 1005 START` |

A PS2 button that is pressed is a 0 bit: START `0800`, CROSS `0040`, CIRCLE `0020`, DOWN `4000`. Routes can be recorded from live play in a dev build and replay field for field from boot. After a state load the host skips the lines already applied, so one script serves both a run from boot and a run from a state.

### The four commands of every bring-up

```bash
# boot headless for N frames with a route, a fresh card and digests
nimbushost-ps2 --iso GAME.iso --core libGAME.so --memcard run1/mc --pad-script route.pad --no-live-pad --frames 6300 --digest-every 1500

# save a state at frame 6000 (only at a main-loop boundary; it retries for up to 600 frames, then fails loudly)
nimbushost-ps2 ... --save-state f6000.nps2 --save-state-at 6000

# load it and run to an absolute frame
nimbushost-ps2 ... --load-state f6000.nps2 --frames 6120

# determinism: two runs, each with its own empty card, must print the same frame lines
diff <(grep '^frame ' a/out.txt | sed -E 's/ t=[0-9.]+s//') <(grep '^frame ' b/out.txt | sed -E 's/ t=[0-9.]+s//')
```

A frame line carries the RAM hash, scratchpad, vector-unit state, draw and transfer counts, and the trap count. The PSP host prints a final digest and needs `--rtc-base fixed`, because its default clock is the wall clock. Release hosts reject the test switches outright.

> **Old states carry old bugs**
>
> A state captured with an earlier core replays that core's memory. At the final check, regenerate every state from boot with the exact host and core being proven, and say in the report whether a run started from boot or from a state.

*Section 07 · Proof*

## What Counts as a First Fight & First-Run Saves

**A first fight is.** - a real fight, not a menu, logo or attract demo;
- held for minutes and stopped cleanly;
- zero unimplemented imports and zero unsupported draws in the report;
- looked at: a person confirms the picture is a real 3D fight before the gate records it;
- finally, started through the real launcher on the real build — headless runs are development checks only.

**First-run saves.** 1. Start on an empty card.
2. Play until the game writes its save.
3. A second start must load it.
4. Only then try a supplied save — and measure it first.

A save service copies what fits and returns success, so a wrong file looks like a load. Bleach's supplied save was 147,472 B at 7.999 bits per byte: an encrypted console save. The game's own save was 147,456 B and reloaded.

| Console | Save medium the host gives the game |
|---|---|
| [GameCube] | A raw 16-Mbit card image at the byte level of the card interface; one card per game |
| [GBA] | The battery save of the exact chip and size, chosen by a per-game row (EEPROM, SRAM or Flash with its ID) |
| [PSP] | A `SAVEDATA/<ID>/<slot>/` folder; a folder holding only an encrypted parameter file is refused |
| [PS2] | A folder card with `port0/`; a seed folder named exactly like the real save is copied in unless the card already holds it |

The PS2 fight gate ties all of this to one core: it records the core's hash, refuses a run with any trap or loud stop, refuses a save folder that is not the game's real one, and needs a `fight.ok` written only after someone looked at the fight. It is printed in Section 10.

*Section 08 · Survival Manual*

## Gotchas That Cost Real Hours

Every line below happened on a released port. The fix is the rule we follow now.

- **1. A codec decided from a file count** *(PSP · Bleach)* 47 music streams were read as the newer audio format and a decision was taken on it; the need tool said the plain format 45 minutes later. Ask the tool, which reads both the code and the data.

- **2. The need tool never looked inside archives** *(PSP · Gundam)* Movies sat inside an archive, so the game released without its sound component and desktop builds stopped when a movie started. The tool now scans every file.

- **3. An encrypted save counted as loaded** *(PSP · Bleach)* The service copied what fit and returned success. Measure size and entropy first; make the provided save by playing.

- **4. One shared rule broke four older games** *(PSP · Gundam)* A whole-pack preload barrier closed the older PSP games when their packs were linked. New behaviour is selected in one place by game id, and the released games are played after every shared change.

- **5. The lift ran out of memory** *(PSP · Gundam)* 56,771 functions did not fit in about 8 GB. `lift.py --stream-emit` writes the C through a disk spool; the output stays byte-identical.

- **6. An interrupt enabled inside a loop was never taken** *(GameCube · Budokai)* The audio loop re-enabled interrupts mid-slice, every slice ended with them off, and the game livelocked. Stage EE exits to the dispatcher when an interrupt is pending.

- **7. Twenty-one million register faults at boot** *(GameCube · Budokai)* Hardware registers were reached through the fault path. A fault profile drives the MMIO-first stage, down to zero faults.

- **8. Gap ranges no pass could target** *(GameCube · Budokai 2)* A heuristic scanner merged 111 functions into 29 chunks. Discovery now finds every range and reports its agreement with a truth map.

- **9. A save-state layout shifted by 0x60 bytes** *(GameCube · all three)* One tentative definition moved a section; replays diverged in 870 of 6,912 frames and the gate missed it because it tested the old binary. A layout check now runs, and the gate is pointed at the binary under test.

- **10. Booting from an emulator's skip-intro state** *(GBA · Supersonic Warriors)* A DMA register was left set, the interrupt table was still empty at the first VBlank, and the game jumped to address 0. Capture the real hand-over state.

- **11. A second program unpacked into RAM** *(GBA · Sonic Advance)* Tiny Chao Garden is decompressed into RAM and reuses the main game's addresses, so discovery mis-read it. Declare it with `LZ77_IMAGES` and check the seed.

- **12. Scripted routes miss code** *(GBA · Kirby)* Menu code reached only by hand play stopped the core. Random-walk seeds from `agb_input_walk.py` find it before players do.

- **13. The save size from the brief was wrong** *(GBA · Supersonic Warriors)* The EEPROM was 512 bytes, not 8 KB, and each block is stored reversed. Measure the chip on the oracle.

- **14. Black screen: timer writes went to RAM** *(PS2 · Ultimate Ninja 5)* Timer 2 was written through the kernel-segment mirror, so the scheduler idled forever. `--io-kseg1`; the next game reused it from the intake.

- **15. Jump targets rediscovered over six rebuilds** *(PS2 · Yu Yu Hakusho)* An overnight attempt debugged vector-unit stalls one at a time and was reverted. `vu1jrscan.sh` finds them all in one pass, and the model game's timing flags come first.

- **16. "Zero traps" from a run that never reached a fight** *(PS2 · 1.8)* The save folder had the wrong name, so the route never left the menus. The fight gate now refuses any folder but the game's real save.

*Section 09 · Bring Your Own Lifter*

## What You Can Copy Right Away

The intake scripts, deterministic pad-script replays, automated relift loops, per-game HLE isolation tables and binary gates (`core_gate.py` / `fight_gate.py`) don't care what lifter emitted the C. You could wrap an open-source lifter like PS2Recomp, N64Recomp or XenonRecomp in those exact same guardrails and immediately avoid 90% of the usual bring-up headaches.

**Intake before anything is lifted.** `new_port.sh`, `agb_intake.py`, `psp_intake.py` and the PS2 intake pattern read the disc or cartridge, hash it, list every file and container, and decide nothing. Point them at your game first; they only read.

**Deterministic pad-script replays.** A route file, a save state at a fixed frame, and a digest per frame. Two runs on fresh cards must print the same frame lines; when they don't, your lifter or runtime has a non-deterministic bug, and you know the frame it started.

**Automated relift loops.** `relift_native.sh` and `relift_loop.sh` turn every "missing translation" or "no entry" stop into a new seed and relift, and stop on anything they can't explain. Any lifter that accepts extra entry points fits this loop.

**Per-game HLE isolation tables.** Calls only the new game makes go in its own table, registered behind its game id in one line (`sys_ext23.c` and its registration). Your released games never pass through a new game's answers.

**Binary gates.** `core_gate.py` refuses to compile a core that breaks the rules before and after linking: every vector-unit block covered, no interpreter symbols. `fight_gate.py` binds a fight proof — zero traps, the game's real save, a fight someone looked at — to the exact core hash.

**What you still bring.** The lifter itself, a runtime that answers your console's hardware, and the renderer path. The guardrails above tell you, early and loudly, where each of those is wrong.

*Section 10 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line, in Route Order)

Each listing is a complete Nimbus Lifter file as the released ports use it, except the pad-script excerpt, which is three whole functions from the PS2 host. Comments that named internal reviewers or work folders were shortened; no code line was changed. Paths are relative to the tool folder or the source tree.

**Listing — 1. tools/nimbus-lifter-gc/recomp/frontend/rel.py — The REL Module Reader** (Python 3 · 131 lines)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""REL versions 1..3, based on the public WiiBrew-linked REL format.

Parsing and linking are separate. Relocation is transactional: an invalid import
or patch leaves every input module untouched.
"""
from dataclasses import dataclass
import struct
from .dol import Image,Section

def align(value,boundary):
    if boundary<=0 or boundary&(boundary-1):raise ValueError('REL alignment must be a power of two')
    return (value+boundary-1)&-boundary

@dataclass(frozen=True)
class Module:
    identifier: int
    version: int
    sections: tuple[Section,...]
    imports: tuple[tuple[int,tuple],...]
    prolog: int
    epilog: int
    unresolved: int
    base: int
    end: int

    def image(self):return Image(tuple(s for s in self.sections if s.data),self.prolog)

def load(data,base):
    if len(data)<0x40:raise ValueError('truncated REL header')
    identifier,_,_,count,table,_,_,version,bss_size,rel_offset,imports,import_size=struct.unpack_from('>12I',data)
    header={1:0x40,2:0x48,3:0x4C}.get(version)
    if header is None or len(data)<header or not identifier:raise ValueError('invalid REL version or module id')
    alignment,bss_align=struct.unpack_from('>2I',data,0x40) if version>=2 else (32,32)
    if align(base,alignment)!=base or base<0 or base+len(data)>1<<32:raise ValueError('invalid REL base')
    if table<header or table+8*count>len(data):raise ValueError('invalid REL section table')
    if import_size%8 or imports+import_size>len(data) or import_size and imports<header:raise ValueError('invalid REL import table')
    sections=[];extent=base+len(data);bss_total=0;file_intervals=[]
    for index in range(count):
        packed,size=struct.unpack_from('>2I',data,table+index*8)
        offset=packed&~1;executable=bool(packed&1)
        if not size:sections.append(Section(index,0,b'',executable,offset));continue
        if offset:
            if offset<header or offset+size>len(data):raise ValueError('REL section outside file')
            if any(offset<b and a<offset+size for a,b in file_intervals):raise ValueError('overlapping REL sections')
            file_intervals.append((offset,offset+size));address=base+offset;body=data[offset:offset+size]
        else:
            bss_total+=size
            if bss_total>bss_size:raise ValueError('REL BSS sections exceed header size')
            address=align(extent,bss_align);extent=address+size
            if extent>1<<32:raise ValueError('REL BSS address overflow')
            body=bytes(size)
        if executable and (address|size)&3:raise ValueError('unaligned REL code')
        sections.append(Section(index,address,body,executable,offset))
    if bss_total!=bss_size:raise ValueError('REL BSS size mismatch')
    entry=[]
    for j in range(3):
        index=data[0x30+j];offset=struct.unpack_from('>I',data,0x34+j*4)[0]
        if not index:entry.append(0);continue
        if index>=count or offset>=len(sections[index].data):raise ValueError('invalid REL entry point')
        entry.append(sections[index].address+offset)
    streams=[];seen=set()
    for position in range(imports,imports+import_size,8):
        module,stream=struct.unpack_from('>2I',data,position)
        if module in seen:raise ValueError('duplicate REL import')
        seen.add(module)
        if stream<rel_offset or stream<header:raise ValueError('invalid REL relocation stream')
        rows=[]
        while True:
            if stream+8>len(data):raise ValueError('unterminated REL relocations')
            row=struct.unpack_from('>HBBI',data,stream);stream+=8
            rows.append(row)
            if row[1]==203:break
        streams.append((module,tuple(rows)))
    return Module(identifier,version,tuple(sections),tuple(streams),*entry,base,extent)

def patch(buffer,offset,kind,target,place):
    if not 0<=target<1<<32:raise ValueError('REL target address overflow')
    width=2 if kind in (3,4,5,6) else 4
    if offset<0 or offset+width>len(buffer) or offset&(width-1):raise ValueError('REL patch out of bounds or unaligned')
    if kind==1:value=target
    elif kind in (3,4,5,6):
        if kind==3 and target>65535:raise ValueError('ADDR16 overflow')
        value=(target if kind in (3,4) else target>>16 if kind==5 else (target+0x8000)>>16)&65535
    elif kind in (2,7,8,9,10,11,12,13):
        relative=kind>=10
        displacement=target-place if relative else target
        displacement=(displacement+(1<<31))%(1<<32)-(1<<31)
        bits=26 if kind in (2,10) else 16
        if displacement&3 or not -(1<<(bits-1))<=displacement<(1<<(bits-1)):
            raise ValueError('REL branch relocation overflow or misalignment')
        mask=((1<<bits)-1)&~3
        previous=int.from_bytes(buffer[offset:offset+4],'big')
        value=(previous&~mask)|(displacement&mask)
        if kind in (8,9,12,13):
            prediction=(kind in (8,12)) != (displacement<0)
            value=(value&~0x200000)|(0x200000 if prediction else 0)
    else:raise ValueError(f'unsupported REL relocation {kind}')
    buffer[offset:offset+width]=value.to_bytes(width,'big')

def link(module,modules=()):
    peers={module.identifier:module}
    for other in modules:
        if other.identifier in peers:raise ValueError('duplicate REL module identifier')
        peers[other.identifier]=other
    bodies=[bytearray(s.data) for s in module.sections]
    for identifier,rows in module.imports:
        if identifier and identifier not in peers:raise ValueError(f'unresolved REL import {identifier}')
        section=None;offset=0
        for delta,kind,index,addend in rows:
            if kind==203:break
            if kind==202:
                if index>=len(bodies) or not bodies[index]:raise ValueError('invalid REL patch section')
                section=index;offset=0;continue
            offset+=delta
            if kind in (0,201):continue
            if section is None:raise ValueError('REL patch before SECTION')
            target=addend
            if identifier:
                sections=peers[identifier].sections
                if index>=len(sections) or not sections[index].data or addend>len(sections[index].data):
                    raise ValueError('invalid REL symbol section or offset')
                target+=sections[index].address
            patch(bodies[section],offset,kind,target,module.sections[section].address+offset)
    sections=tuple(Section(s.index,s.address,bytes(bodies[s.index]),s.executable,s.offset) for s in module.sections)
    return Module(module.identifier,module.version,sections,module.imports,module.prolog,module.epilog,module.unresolved,module.base,module.end)
```

**Listing — 2. tools/nimbus-lifter-gc/recomp/frontend/dol.py — The DOL Reader** (Python 3 · 67 lines)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""DOL container, from the public WiiBrew format description (DL-1)."""
from dataclasses import dataclass
import struct

@dataclass(frozen=True)
class Section:
    index: int
    address: int
    data: bytes
    executable: bool
    offset: int = 0

    @property
    def end(self):
        return self.address + len(self.data)

@dataclass(frozen=True)
class Image:
    sections: tuple[Section, ...]
    entry: int
    bss_address: int = 0
    bss_size: int = 0

    def read(self, address, size):
        for section in self.sections:
            if section.address <= address and address + size <= section.end:
                start = address - section.address
                return section.data[start:start + size]
        raise ValueError(f"unmapped image range {address:08X}+{size:X}")

    @property
    def text(self):
        return tuple(s for s in self.sections if s.executable)

def load(data: bytes) -> Image:
    if len(data) < 256:
        raise ValueError("truncated DOL header")
    fields = struct.unpack_from(">57I", data)
    sections = []
    intervals = []
    for index in range(18):
        offset, address, size = fields[index], fields[18 + index], fields[36 + index]
        if not size:
            continue
        if offset < 256 or offset + size > len(data):
            raise ValueError(f"DOL section {index}: invalid file bounds")
        if address + size > 1 << 32:
            raise ValueError(f"DOL section {index}: address overflow")
        if index < 7 and (address | size) & 3:
            raise ValueError(f"DOL text {index}: unaligned code")
        if any(address < s.end and s.address < address + size for s in sections):
            raise ValueError("overlapping DOL virtual sections")
        if any(offset < b and a < offset + size for a, b in intervals):
            raise ValueError("overlapping DOL file sections")
        intervals.append((offset, offset + size))
        sections.append(Section(index, address, data[offset:offset + size], index < 7, offset))
    bss, bss_size, entry = fields[54:57]
    if bss + bss_size > 1 << 32:
        raise ValueError("DOL BSS address overflow")
    # BSS can cover holes between initialised sections; do not reject that layout.
    if not any(s.executable and s.address <= entry < s.end and not entry & 3 for s in sections):
        raise ValueError("DOL entry is outside executable sections")
    return Image(tuple(sorted(sections, key=lambda s: s.address)), entry, bss, bss_size)
```

**Listing — 3. tools/nimbus-lifter-gc/chain/stage_ee.py — Leave to the Dispatcher on a Pending Interrupt** (Python 3 · 68 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""stage_ee.py SRC_TREE DST_TREE PLAN_IN PLAN_OUT: kit/chain's interrupt-enable step, for every game built from now on
(owner 2026-10-29: game-agnostic, no band-aids; existing cores - Sagas C19B, Budokai 2 c19r1-bolt - stay as they are).

On hardware an mtmsr that sets MSR[EE] while an external or decrementer interrupt is pending takes it at once. The
host (host-n6/nimbus-host-ee) only checks between dispatches, so a loop whose slices always end with EE off (Budokai 1's
audio middleware's ARAM ring: OSDisableInterrupts / count / OSRestoreInterrupts) never took it. Cores built with this step export
`nimbus_irq_pending`, which the host keeps = (PI cause & mask) || decrementer pending, and leave to the dispatcher right
after such an mtmsr (ctx->pc = the next instruction), where the host takes the interrupt.

Per function file with an mtmsr (`// ADDR: mtmsr` then `ctx->msr = ...;`):
  - the plain body (func_X_orig, no register caching, ctx->downcount live) gets after each mtmsr
      if (nimbus_irq_pending && (ctx->msr & 0x8000u)) { ctx->pc = NEXT; return; }
  - the optimised wrapper (func_X: cached registers, local downcount) runs func_X_orig instead, so no cached value is
    lost on that exit (these are the SDK's interrupt enable/disable/restore functions and exception paths: small).
  - callers see a call that did not return straight and leave to the dispatcher by their own existing path.
DST_TREE is a copy of SRC_TREE with its own paths; PLAN_OUT is PLAN_IN on DST_TREE. Exit 1 on any site it cannot place."""
import json, re, shutil, sys
from pathlib import Path

src, dst, plan_in, plan_out = (Path(a).resolve() for a in sys.argv[1:5])
if dst.exists():
    sys.exit(f'{dst} exists')
shutil.copytree(src, dst, symlinks=True)
S, D = str(src) + '/', str(dst) + '/'
for p in dst.rglob('*'):  # the copy's own paths (unity batches include funcs/ by absolute path)
    if p.is_file() and not p.is_symlink() and p.suffix in ('.c', '.h', '.json', '.tsv', '.txt'):
        t = p.read_text(errors='surrogateescape')
        if S in t:
            p.write_text(t.replace(S, D), errors='surrogateescape')

MT = re.compile(r'^\s*// ([0-9A-F]{8}): mtmsr\b')
SET = re.compile(r'^(\s*)ctx->msr = [^;]+;\s*$')
LABEL = re.compile(r'^label_([0-9A-F]{8}):')
files = sorted(f for f in (dst / 'funcs').glob('func_*.c') if 'ctx->msr = ' in f.read_text())
sites = 0; defined = False; report = []
for f in files:
    name = f.stem; L = f.read_text().split('\n')
    o0 = next((i for i, l in enumerate(L) if re.match(rf'static .*void {name}_orig\(CPUState\* ctx\) {{$', l)), None)
    w0 = next((i for i, l in enumerate(L) if l == f'void {name}(CPUState* ctx) {{'), None)
    if o0 is None or w0 is None or not o0 < w0:
        sys.exit(f'{f.name}: no {name}_orig before {name}: layout not handled')
    out = []; n = 0
    for i, l in enumerate(L):
        out.append(l)
        if o0 < i < w0 and SET.match(l) and i > 0 and MT.match(L[i - 1]):
            nxt = next((LABEL.match(x).group(1) for x in L[i + 1:w0] if LABEL.match(x)), None)
            if nxt is None:
                sys.exit(f'{f.name}:{i + 1}: no instruction after the mtmsr')
            out.append(f'{SET.match(l).group(1)}if (nimbus_irq_pending && (ctx->msr & 0x8000u)) {{ ctx->pc = 0x{nxt}u; return; }}   /* ee */')
            n += 1
        if i == w0:
            out.append(f'    {{ {name}_orig(ctx); return; }}   /* ee: this function has an mtmsr - the plain body, which can leave there */')
    mt_total = sum(1 for i, l in enumerate(L) if o0 < i < w0 and SET.match(l))
    if n == 0 or n != mt_total:
        sys.exit(f'{f.name}: {n} of {mt_total} mtmsr sites placed')
    inc = max(i for i, l in enumerate(out[:20]) if l.startswith('#include'))
    decl = 'volatile int nimbus_irq_pending = 0;   /* ee: kept by the host (nimbus-host-ee) */' if not defined else 'extern volatile int nimbus_irq_pending;'
    defined = True
    out.insert(inc + 1, decl)
    f.write_text('\n'.join(out)); sites += n; report.append(f'{name}\t{n}')

plan = json.loads(plan_in.read_text()); t = json.dumps(plan).replace(S, D).replace('"' + str(src) + '"', '"' + str(dst) + '"')
plan = json.loads(t); plan['tree_id'] = plan.get('tree_id', '') + '-ee'
plan_out.parent.mkdir(parents=True, exist_ok=True); plan_out.write_text(json.dumps(plan, indent=1) + '\n')
(dst / 'EE_SITES.tsv').write_text('function\tmtmsr sites\n' + '\n'.join(report) + '\n')
print(f'stage_ee: {len(files)} functions, {sites} mtmsr sites -> {dst}; plan {plan_out}')
```

**Listing — 4. tools/nimbus-lifter-gba/agb_intake.py — Untrusted Cartridge Intake** (Python 3 · 166 lines)

```python
#!/usr/bin/env python3
"""GBA cartridge intake: the INTAKE.txt facts of a new game, from the ROM itself.

  agb_intake.py ARCHIVE ROOT [--by NAME] [--note TEXT]   write ROOT/<ID>/intake/{ARCHIVE copy, x/rom.gba, INTAKE.txt}
  agb_intake.py ARCHIVE --print                           the same facts on stdout, nothing written

ARCHIVE is a .zip holding exactly one .gba, or a bare .gba. The archive is untrusted: member names are checked (no folders, no
'..', one .gba only, at most 32 MiB), the ROM is read into memory and written by this tool into a fresh x/ folder; nothing is
extracted by the zip library. 7z and rar are refused (unpack them by hand into an empty folder and pass the .gba).

Facts, and only facts: size, sha256, sha1, crc32; the header (title, game code, maker, version, the fixed 0x96 byte, the header
checksum against the computed one); the destination letter of the game code (4th character) as printed, with the usual letter table;
every save-library string (EEPROM_V, SRAM_V, SRAM_F_V, FLASH_V, FLASH512_V, FLASH1M_V) and link-library string (MultiSio*,
MultiBoot*, RFU*; an RFU match without 'RFU_' is printed as possibly data) with its offset; every embedded cartridge header (a copy of the ROM's own
logo bytes at +4 of a 4-aligned offset other than 0: its game code, maker and the word at +0xC0, which is the multiboot entry of a
single-pak download image; the review on B8KE01). No save size, link mode or region decision is made here: the chip size is measured on the oracle
(consoles/gba.md 13.2) and the game decides its link modes. Nimbus id = game code + maker (AZLE + 01 -> AZLE01).

Taught by AZLE01 and BZME01 (hand intakes, 2026-11-28); written for the GBA sweep (SABA, KirBA), 2026-12-01.
"""
import argparse, datetime, hashlib, pathlib, re, shutil, sys, zipfile, zlib

MAX_ROM = 32 * 1024 * 1024
SAVE_LIBS = (rb'EEPROM_V\d{3}', rb'SRAM_F_V\d{3}', rb'SRAM_V\d{3}', rb'FLASH1M_V\d{3}', rb'FLASH512_V\d{3}', rb'FLASH_V\d{3}')
LINK_LIBS = (rb'MultiSio[0-9A-Za-z_]*', rb'Multi[Bb]oot[0-9A-Za-z_]*', rb'RFU[0-9A-Za-z_]*')
# The destination letter of a GBA game code, as it is printed in the Nintendo code convention. Printed beside the letter, never used to decide.
DEST = {'E': 'USA', 'P': 'Europe', 'J': 'Japan', 'D': 'Germany', 'F': 'France', 'I': 'Italy', 'S': 'Spain', 'X': 'Europe (other)',
        'Y': 'Europe (other)', 'K': 'Korea', 'C': 'China', 'U': 'Australia'}

def fail(msg):
    sys.exit(f'agb_intake: {msg}')

def read_rom(archive):
    """(member name or None, rom bytes); refuses anything but one plain .gba."""
    suffix = archive.suffix.lower()
    if suffix == '.gba':
        if archive.stat().st_size > MAX_ROM:
            fail(f'{archive}: larger than 32 MiB')
        return None, archive.read_bytes()
    if suffix in ('.7z', '.rar'):
        fail(f'{archive}: {suffix} is not read here; unpack it by hand into an empty folder and pass the .gba')
    if suffix != '.zip':
        fail(f'{archive}: not a .zip or .gba')
    with zipfile.ZipFile(archive) as z:
        infos = z.infolist()
        for i in infos:
            n = i.filename
            if n.startswith('/') or '\\' in n or '..' in n.split('/'):
                fail(f'{archive}: unsafe member name {n!r}')
        gba = [i for i in infos if not i.is_dir() and i.filename.lower().endswith('.gba')]
        if len(gba) != 1:
            fail(f'{archive}: {len(gba)} .gba members ({[i.filename for i in gba]}); exactly one is taken')
        g = gba[0]
        if '/' in g.filename:
            fail(f'{archive}: the .gba sits in a folder inside the zip ({g.filename!r}); unpack by hand')
        if g.file_size > MAX_ROM:
            fail(f'{archive}: {g.filename} declares {g.file_size} bytes, over 32 MiB')
        with z.open(g) as f:
            data = f.read(MAX_ROM + 1)
        if len(data) > MAX_ROM or len(data) != g.file_size:
            fail(f'{archive}: {g.filename} read {len(data)} bytes, declared {g.file_size}')
        return g.filename, data

def strings(data, patterns):
    out = []
    for pat in patterns:
        for m in re.finditer(pat, data):
            out.append((m.start(), m.group(0).decode('ascii')))
    return sorted(set(out))

def embedded_headers(d):
    """(offset, code, maker, word at +0xC0) for every 4-aligned copy of this ROM's own logo block (0x04-0x9F) past offset 0."""
    logo, out, at = d[0x04:0xA0], [], 1
    if len(set(logo)) < 16:
        return None   # a blank or filler logo block would match every run of filler: not scanned
    while True:
        at = d.find(logo, at)
        if at < 0:
            return out
        h = at - 4
        if h > 0 and h % 4 == 0 and h + 0xC4 <= len(d):
            out.append((h, d[h + 0xAC:h + 0xB0].decode('ascii', 'replace'), d[h + 0xB0:h + 0xB2].decode('ascii', 'replace'),
                        int.from_bytes(d[h + 0xC0:h + 0xC4], 'little')))
        at += 1

def facts(archive):
    member, d = read_rom(archive)
    if len(d) < 0xC0:
        fail(f'{archive}: {len(d)} bytes is too short for a GBA header')
    title = d[0xA0:0xAC].rstrip(b'\0').decode('ascii', 'replace')
    code = d[0xAC:0xB0].decode('ascii', 'replace')
    maker = d[0xB0:0xB2].decode('ascii', 'replace')
    if not re.fullmatch(r'[0-9A-Z]{4}', code) or not re.fullmatch(r'[0-9A-Z]{2}', maker):
        fail(f'{archive}: header code {code!r} maker {maker!r} are not a game code; no id is made up')
    computed = (-(sum(d[0xA0:0xBD]) + 0x19)) & 0xFF
    return {
        'archive': archive, 'member': member, 'rom': d,
        'archive_sha256': hashlib.sha256(archive.read_bytes()).hexdigest(),
        'size': len(d), 'sha256': hashlib.sha256(d).hexdigest(), 'sha1': hashlib.sha1(d).hexdigest(),
        'crc32': '%08x' % zlib.crc32(d),
        'title': title, 'code': code, 'maker': maker, 'version': d[0xBC],
        'fixed96': d[0xB2], 'hdr_chk': d[0xBD], 'hdr_computed': computed,
        'save': strings(d, SAVE_LIBS), 'link': strings(d, LINK_LIBS),
        'embedded': embedded_headers(d), 'id': code + maker,
    }

def lines(f, by, note, stored_archive=None):
    dest = f['code'][3]
    hdr_ok = 'ok' if f['hdr_chk'] == f['hdr_computed'] else 'MISMATCH'
    fixed_ok = 'ok' if f['fixed96'] == 0x96 else f'MISMATCH (0x{f["fixed96"]:02x})'
    src = f'source: {f["archive"]}' + (f' (copied to {stored_archive})' if stored_archive else '')
    out = [f'{f["id"]} - GBA cartridge intake by {by}, {datetime.date.today().isoformat()}, tools/nimbus-lifter-gba/agb_intake.py.',
           f'{src}; archive sha256 {f["archive_sha256"]}',
           f'member: {f["member"]!r}, one .gba, read in memory and written to x/rom.gba' if f['member'] else 'member: a bare .gba, copied to x/rom.gba',
           f'rom: {f["size"]:,} B  sha256 {f["sha256"]}  sha1 {f["sha1"]}  crc32 {f["crc32"]}',
           f'header: title {f["title"]!r}, game code {f["code"]}, maker {f["maker"]}, version {f["version"]}, fixed 0x96 {fixed_ok}, '
           f'header checksum 0x{f["hdr_chk"]:02x} computed 0x{f["hdr_computed"]:02x} {hdr_ok} -> Nimbus id {f["id"]}',
           f'destination letter: {dest!r} ({DEST.get(dest, "not in the letter table")}, by the code convention only)']
    out.append('save library: ' + (', '.join(f'{s} at 0x{o:x}' for o, s in f['save']) if f['save'] else 'NONE FOUND (no save, or a library this tool does not know: look)'))
    out.append('  (the chip size is measured on the oracle, never taken from the string: consoles/gba.md 13.2)')
    link = [f'{s} at 0x{o:x}' + ('' if s.startswith('RFU_') else ' (possibly data)' if s.startswith('RFU') else '') for o, s in f['link']]
    out.append('link library: ' + (', '.join(link) if link else 'none found'))
    emb = f['embedded']
    if emb is None:
        out.append('embedded cartridge headers: not scanned (the logo block at 0x04 is blank or filler)')
    else:
        out.append(f'embedded cartridge headers: {len(emb)}' + (': ' + ', '.join(f'0x{o:x} {c}{m} +0xC0={w:08x}' for o, c, m, w in emb) if emb else ''))
    if note:
        out.append(f'note: {note}')
    return out

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('archive', type=pathlib.Path)
    ap.add_argument('root', type=pathlib.Path, nargs='?', help='games root, e.g. ~/Games/GBA; the tool makes ROOT/<ID>/intake')
    ap.add_argument('--print', action='store_true', help='print the facts, write nothing')
    ap.add_argument('--by', default='agb_intake.py')
    ap.add_argument('--note', default='')
    a = ap.parse_args()
    f = facts(a.archive)
    if a.print or a.root is None:
        print('\n'.join(lines(f, a.by, a.note)))
        return
    intake = a.root.expanduser() / f['id'] / 'intake'
    if intake.exists() and any(intake.iterdir()):
        fail(f'{intake} exists and is not empty; an intake is written once (move it aside to redo)')
    (intake / 'x').mkdir(parents=True, exist_ok=True)
    stored = intake / a.archive.name
    shutil.copyfile(a.archive, stored)
    (intake / 'x' / 'rom.gba').write_bytes(f['rom'])
    (intake / 'x' / 'rom.gba').chmod(0o444)
    text = '\n'.join(lines(f, a.by, a.note, stored)) + '\n'
    (intake / 'INTAKE.txt').write_text(text)
    sys.stdout.write(text)
    print(f'written: {intake}/INTAKE.txt, {intake}/x/rom.gba (read only)')

if __name__ == '__main__':
    main()
```

**Listing — 5. tools/nimbus-lifter-gba/build_native_core.sh — Native Core From Recorded Inputs** (Bash · 69 lines)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# build_native_core.sh CONF OUTDIR [linux|windows|android]: a GBA game's native core (agb-native-r1) from its recorded inputs, every step in
# one place, so a standalone port (AZLE01 first) or a shipped game rebuilds the same core from the same inputs.
# The recipe is the one the shipped natives were built with (Taiketsu's phase-2 core build for BDBE70, the AZLE01 relift):
#   agb_discover (trace + entries + RAM copies, no pointer scan) -> accepted list (discovered records + the trace's RAM records, BIOS records
#   dropped) -> agb_native_recomp --pipeline-development (phase model 2) -> agb_native_split_tu -> compile the split units, the CPU runtime
#   (runtime/nimbus-cpu-agb/src, hidden) and runtime/nimbus-agb/core/agb_native_module.c -> one shared library exporting the core module.
# CONF is a bash file of plain assignments:
#   GAME=AZLE01  ROM=/path/rom.gba  ROM_SHA256=<64 hex>  TRACE="/path/cov_trace.txt [more ...]"  [ENTRIES=/path/entries.txt]  [RAM_COPIES="ROMADDR:RAMADDR:LEN:THUMB ..."]
#   [ACCEPTED=/path/accepted.txt: skip discovery and emit this list as it is]  [BLOCK_SIZE=64]  [CORE_VERSION=agb-native-r1]  [OPT=-O1]
#   [LZ77_IMAGES="ROMADDR:RAMADDR ...": BIOS LZ77 streams the game unpacks into RAM and runs; a RAM_COPIES source may then lie in RAM]
#   [RAM_SEED_CHECK=1: a copy variant is seeded only with trace entries whose recorded opcode matches it (two programs at one RAM address)]
#   (both unset: discovery runs exactly as before; ASOE78 taught them: its Tiny Chao Garden is an LZ77 program entered by SoftReset)
#   [LITERAL_ENTRIES=1: agb_discover --literal-entries: stored callbacks (odd ROM literals on a Thumb push-lr) seeded to a fixed point; unset: as before.
#    B8KE01 taught it: object-state functions reached only through pointers the code stores from literal pools]
#   [RULE_SEEDS="callbacks,tables,switches,lr-returns": agb_discover --rule-seeds: the TriBA recipe for code no branch reaches (stored callbacks,
#    Thumb function-pointer tables, compiler switch tables, ARM lr-call return sites), to a fixed point; unset: as before]
# TRACE may name several cov_trace files (e.g. one per mode): they are concatenated. Relative paths in CONF are relative to the CONF file. Runtime sources: NIMBUS_SOURCE_ROOT (default: the product checkout above this mirror).
# Output in OUTDIR: the core (linux libnimbus-agb-core-GAME.so, windows nimbus-agb-core-GAME.dll, android libnimbus-agb-core-GAME-arm64.so),
# accepted.txt, native.c, unsupported.json, SOURCE.txt (sha256 of every input, tool and output, the compiler). An unsupported record stops the
# build: nothing falls back to an interpreter. Discovery needs Python with Capstone 5.0.9 (PYTHON, default python3).
set -euo pipefail
(( $# >= 2 )) || { echo 'usage: build_native_core.sh CONF OUTDIR [linux|windows|android]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); O=$2; T=${3:-linux}; cd_conf=$(dirname "$conf")
GAME= ROM= ROM_SHA256= TRACE= ENTRIES= RAM_COPIES= LZ77_IMAGES= RAM_SEED_CHECK= LITERAL_ENTRIES= RULE_SEEDS= ACCEPTED= BLOCK_SIZE=64 CORE_VERSION=agb-native-r1 OPT=-O1
source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); TR=(); for t in $TRACE; do TR+=("$(abs "$t")"); done; ENTRIES=$(abs "$ENTRIES"); ACCEPTED=$(abs "$ACCEPTED")
[ -n "$GAME" ] && [ -s "$ROM" ] || { echo "CONF needs GAME and an existing ROM" >&2; exit 2; }
got=$(sha256sum "$ROM" | cut -d' ' -f1); [ "$got" = "$ROM_SHA256" ] || { echo "ROM sha256 $got is not the CONF's $ROM_SHA256" >&2; exit 1; }
S=${NIMBUS_SOURCE_ROOT:-$here/../../..}; S=$(realpath "$S"); PY=${PYTHON:-python3}
[ -d "$S/runtime/nimbus-cpu-agb/src" ] && [ -f "$S/runtime/nimbus-agb/core/agb_native_module.c" ] || { echo "no GBA runtime under $S (set NIMBUS_SOURCE_ROOT)" >&2; exit 2; }
case $T in
  linux)   CC=${CC:-clang-20}; LIB=libnimbus-agb-core-$GAME.so; LDF=(-shared) ;;
  windows) MW=${LLVM_MINGW:-$HOME/nimbus-toolchains/llvm-mingw-20250709-ucrt}; CC=$MW/bin/x86_64-w64-mingw32-clang; LIB=nimbus-agb-core-$GAME.dll
           LDF=(-shared -static -Wl,--no-insert-timestamp) ;;   # no build time in the PE header: the same inputs give the same DLL
  android) NDK=${ANDROID_NDK:-$HOME/nimbus-toolchains/android-ndk-r29}; CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang
           LIB=libnimbus-agb-core-$GAME-arm64.so; LDF=(-shared -Wl,-z,max-page-size=16384) ;;
  *) echo "platform $T: linux|windows|android" >&2; exit 2 ;;
esac
command -v "$CC" > /dev/null || [ -x "$CC" ] || { echo "no compiler $CC for $T" >&2; exit 2; }
mkdir -p "$O"; O=$(realpath "$O"); W=$(mktemp -d "${TMPDIR:-/tmp}/agb-core-$GAME.XXXXXX"); trap 'rm -rf "$W"' EXIT
if [ -n "$ACCEPTED" ]; then cp "$ACCEPTED" "$O/accepted.txt"
else
  (( ${#TR[@]} )) || { echo "CONF needs TRACE (cov_trace output) or ACCEPTED" >&2; exit 2; }
  for t in "${TR[@]}"; do [ -s "$t" ] || { echo "no trace $t" >&2; exit 2; }; done; cat "${TR[@]}" > "$W/trace.txt"
  maps=(); for m in $RAM_COPIES; do maps+=(--ram-copy "$m"); done; for m in $LZ77_IMAGES; do maps+=(--lz77 "$m"); done; [ "$RAM_SEED_CHECK" = 1 ] && maps+=(--ram-seed-check); [ "$LITERAL_ENTRIES" = 1 ] && maps+=(--literal-entries); [ -n "$RULE_SEEDS" ] && maps+=(--rule-seeds "$RULE_SEEDS")
  ents=(); [ -n "$ENTRIES" ] && while read -r e _; do [ -n "$e" ] && [ "${e:0:1}" != "#" ] && ents+=(--entry "$e"); done < "$ENTRIES"
  "$PY" -I "$here/agb_discover.py" "$ROM" "$W/disc.cov" --audit "$W/disc.json" --trace "$W/trace.txt" --no-pointer-scan "${maps[@]}" "${ents[@]}" > "$W/discover.log"
  { echo "# $GAME accepted (build_native_core.sh: discovery + the trace's RAM records, no BIOS records)"
    awk '!/^#/ && substr($1,1,2) != "00" {print $1, $2, $3}' "$W/disc.cov" "$W/trace.txt" | LC_ALL=C sort -u; } > "$O/accepted.txt"
fi
python3 -I "$here/agb_native_recomp.py" "$O/accepted.txt" "$O/native.c" --unsupported "$O/unsupported.json" --game-id "$GAME" --rom "$ROM" \
  --block-size "$BLOCK_SIZE" --pipeline-development > "$W/recomp.log" || { echo "emit failed: $(head -c 400 "$O/unsupported.json")" >&2; exit 1; }
python3 -I "$here/agb_native_split_tu.py" "$O/native.c" "$W/split" > /dev/null
R=$S/runtime/nimbus-cpu-agb; CF=(-std=c11 "$OPT" -fPIC -fvisibility=hidden -w -I "$R/include" -ffile-prefix-map="$W"=. -ffile-prefix-map="$S"=.)
mkdir "$W/obj"; export CC W; export CFS="${CF[*]}"
sed "s|^|$W/split/|" "$W/split/MANIFEST.txt" | xargs -P"${JOBS:-$(nproc)}" -I{} sh -c '"$CC" $CFS -I "$W/split" -c "{}" -o "$W/obj/$(basename "{}" .c).o"'
for f in "$R"/src/*.c; do "$CC" "${CF[@]}" -c "$f" -o "$W/obj/rt_$(basename "$f" .c).o"; done   # the CPU helpers the generated code calls, hidden in the core
"$CC" "${CF[@]}" -DNIMBUS_AGB_CORE_GAME="\"$GAME\"" -DNIMBUS_AGB_CORE_VERSION="\"$CORE_VERSION\"" -c "$S/runtime/nimbus-agb/core/agb_native_module.c" -o "$W/obj/module.o"
"$CC" "${LDF[@]}" -o "$O/$LIB" $(ls "$W"/obj/*.o | LC_ALL=C sort)
{ echo "game $GAME core_version $CORE_VERSION platform $T opt $OPT block_size $BLOCK_SIZE"
  echo "compiler $("$CC" --version | head -1)"
  echo "records $(grep -vc '^#' "$O/accepted.txt")"
  cd "$here"; sha256sum agb_discover.py agb_native_recomp.py agb_native_split_tu.py build_native_core.sh
  cd "$S"; find runtime/nimbus-cpu-agb runtime/nimbus-agb/core -type f \( -name '*.c' -o -name '*.h' \) | LC_ALL=C sort | xargs sha256sum
  sha256sum "$conf" "$ROM" "${TR[@]}" ${ENTRIES:+"$ENTRIES"} "$O/accepted.txt" "$O/native.c" "$O/$LIB"; } > "$O/SOURCE.txt"
echo "built $O/$LIB ($T, $(grep -vc '^#' "$O/accepted.txt") records) $(sha256sum "$O/$LIB" | cut -c1-16)"
```

**Listing — 6. tools/nimbus-lifter-gba/relift_native.sh — The Relift Loop** (Bash · 38 lines)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]: the relift loop over build_native_core.sh (2.4; the AZLE01 relift
# loop made generic, BZME01 first). Each round builds the core from CONF, runs the native dev host headless on the CONF's scripts, and
# turns the stop "missing translation at ADDR" into a discovery entry (appended to the CONF's ENTRIES file); it ends on a run with no stop,
# a stop that is not a ROM translation (RAM code outside every RAM_COPIES line needs a copy line, a fault needs a person), or after ROUNDS.
# RAM code inside a RAM_COPIES line (e.g. an LZ77_IMAGES program) becomes an entry like ROM code.
#   CONF   build_native_core.sh conf; ENTRIES must name a file (created when missing). INPUT=script [INPUT2=script for a --link 2 run].
#   HOST   a dev nimbushost-agb-native (DEV_TOOLS=1). WORK: output folder (core/, run/, relift.log). FRAMES default 6000.
# The ARM/Thumb mode of a new entry is the one the stop line reports; a link stop line has none, so it is inferred from the code (ARM when at
# least 8 of 16 words carry the always condition), as the AZLE01 relift loop did.
set -uo pipefail
(( $# >= 3 )) || { echo 'usage: relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); host=$(realpath "$2"); W=$3; R=${4:-6}; F=${5:-6000}; shift $(( $# >= 5 ? 5 : $# ))
[ "${1:-}" = "--" ] && shift; extra=("$@")
cd_conf=$(dirname "$conf"); GAME= ROM= ENTRIES= INPUT= INPUT2= RAM_COPIES=; source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); ENTRIES=$(abs "$ENTRIES"); INPUT=$(abs "$INPUT"); INPUT2=$(abs "$INPUT2")
[ -n "$ENTRIES" ] && [ -n "$INPUT" ] || { echo "CONF needs ENTRIES and INPUT for a relift" >&2; exit 2; }
touch "$ENTRIES"; mkdir -p "$W"; W=$(realpath "$W")
mode_of() { python3 -I -c 'import sys; r=open(sys.argv[1],"rb").read(); o=int(sys.argv[2],16)&0x1ffffff; w=[int.from_bytes(r[o+i:o+i+4],"little") for i in range(0,64,4)]; print(0 if sum((x>>28)==0xE for x in w)>=8 else 1)' "$ROM" "$1"; }
for i in $(seq 1 "$R"); do
  if ! bash "$here/build_native_core.sh" "$conf" "$W/core" linux > "$W/build.log" 2>&1; then echo "round $i: build failed: $(tail -1 "$W/build.log")" | tee -a "$W/relift.log"; exit 1; fi
  core=$(ls "$W"/core/libnimbus-agb-core-*.so); rm -rf "$W/run"; mkdir -p "$W/run"
  args=(--rom "$ROM" --core "$core" --out "$W/run" --headless --input "$INPUT" --frames "$F"); [ -n "$INPUT2" ] && args+=(--link --input2 "$INPUT2")
  timeout 1800 "$host" "${args[@]}" "${extra[@]}" > "$W/run/out.txt" 2> "$W/run/err.txt"
  stop=$(grep -m1 "pair stopped\|machine stopped" "$W/run/err.txt")
  echo "round $i: $(grep -vc '^#' "$W/core/accepted.txt") records, core $(sha256sum "$core" | cut -c1-16); ${stop:-no stop in $F frames}" | tee -a "$W/relift.log"
  a=$(echo "$stop" | grep -o "missing translation at [0-9a-f]*" | head -1 | awk '{print $4}')
  [ -z "$a" ] && break
  t=$(echo "$stop" | grep -o "missing translation at $a (thumb [01])" | grep -o "[01])" | tr -d ')'); [ -z "$t" ] && t=$(mode_of "$a")
  case $a in 08*|09*|0a*|0b*|0c*|0d*) printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES";;
    *) # RAM code: an entry when a RAM_COPIES line already maps that address (its bytes are known, e.g. inside an LZ77_IMAGES program);
       # otherwise the copy itself is missing and a person adds it (ASOE78 Tiny Chao Garden taught the first case).
       if python3 -I -c 'import sys; a=int(sys.argv[1],16); sys.exit(0 if any(int(d,16)<=a<int(d,16)+int(n,16) for _,d,n,_ in (c.split(":") for c in sys.argv[2].split())) else 1)' "$a" "$RAM_COPIES"; then
         printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES"
       else echo "RAM code at $a (thumb $t): add its ROM -> RAM copy to RAM_COPIES" | tee -a "$W/relift.log"; break; fi;; esac
done
```

**Listing — 7. tools/nimbus-lifter-psp/imports_report.py — Imports Report** (Python 3 · 62 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Census of a PSP ELF: IMPORTS.tsv + IMPORT-SUMMARY.md.
usage: imports_report.py ELF OUTDIR PSPSDK_ROOT UOFW_ROOT"""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elf_psp, nid

def main(elf, out, pspsdk, uofw):
    data = open(elf, 'rb').read()
    e = elf_psp.PspElf(data).parse()
    table = nid.build_table(pspsdk, uofw, data)
    e.count_call_sites()
    mi = e.modinfo
    rows = []
    for im in e.all_imports():
        name = table.get(im.nid, 'UNKNOWN')
        im.name = name
        rows.append(im)
    with open(os.path.join(out, 'IMPORTS.tsv'), 'w') as f:
        f.write('library\tnid\tresolved_name\tstub_addr\tcall_site_count\n')
        for im in rows:
            f.write('%s\t0x%08x\t%s\t%s\t%d\n' % (
                im.lib, im.nid, im.name,
                '0x%08x' % im.stub_addr if im.stub_addr else 'VAR', im.calls))
    bylib = collections.OrderedDict()
    for im in rows:
        bylib.setdefault(im.lib, []).append(im)
    L = []
    L.append('# Import summary\n')
    L.append('Libraries: %d. Imports: %d (functions %d, variables %d). Resolved %d, unknown %d.\n' % (
        len(bylib), len(rows), sum(1 for i in rows if not i.is_var), sum(1 for i in rows if i.is_var),
        sum(1 for i in rows if i.name != 'UNKNOWN'), sum(1 for i in rows if i.name == 'UNKNOWN')))
    L.append('## Module info\n')
    if mi:
        L.append('name `%s`, attr 0x%04x, version 0x%04x, gp 0x%08x, modinfo at 0x%08x, ent %#x-%#x, stub %#x-%#x\n' % (
            mi.name, mi.attr, mi.version, mi.gp, mi.addr, mi.ent_top, mi.ent_end, mi.stub_top, mi.stub_end))
    L.append('entry 0x%08x\n' % e.entry)
    L.append('## Libraries (resolved/unknown/total, call sites)\n')
    L.append('| library | ver | attr | funcs | vars | resolved | unknown | call sites |\n|---|---|---|---|---|---|---|---|')
    libs = {l.name: l for l in e.import_libs}
    for n, ims in bylib.items():
        l = libs[n]
        r = sum(1 for i in ims if i.name != 'UNKNOWN')
        L.append('| %s | %d | 0x%04x | %d | %d | %d | %d | %d |' % (
            n, l.version, l.attr, l.nfuncs, l.nvars, r, len(ims) - r, sum(i.calls for i in ims)))
    L.append('\n## Exports\n')
    for x in e.export_libs:
        L.append('- lib `%s` ver %d attr 0x%04x: %d funcs, %d vars' % (x.name, x.version, x.attr, x.nfuncs, x.nvars))
        for n, a in x.funcs + x.vars:
            L.append('  - 0x%08x -> 0x%08x %s' % (n, a, table.get(n, 'UNKNOWN')))
    L.append('\n## Unknown NIDs by call_site_count\n')
    L.append('| library | nid | stub | calls |\n|---|---|---|---|')
    for im in sorted((i for i in rows if i.name == 'UNKNOWN'), key=lambda i: -i.calls):
        L.append('| %s | 0x%08x | 0x%08x | %d |' % (im.lib, im.nid, im.stub_addr, im.calls))
    open(os.path.join(out, 'IMPORT-SUMMARY.md'), 'w').write('\n'.join(L) + '\n')
    print('\n'.join(L[:6]))

if __name__ == '__main__':
    main(*sys.argv[1:5])
```

**Listing — 8. tools/nimbus-lifter-psp/games.py — Per-Game Lifter Fields** (Python 3 · 31 lines)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Per-game lifter configuration (Nimbus 1.7: the Nimbus Lifter PSP front end serves more than one PSP game).

overlay_region: (lo, hi) guest range whose static jal/j targets are dynamic overlay calls, or None (no code overlays).
pack_extent:    start sector of the overlay container file in the ISO (None: no overlay container).
prx_base:       load base of a relocatable main module (ELF 0xFFA0); the lifter and the host get the image relocated
                to it by prx_reloc.py (None: fixed-address ET_EXEC).
seeds / soname: default seeds file (relative to this directory) and core file name.
"""
GAMES = {
    "NPJH50107": {"title": "Gundam vs. Gundam NEXT PLUS", "overlay_region": (0x09BCF800, 0x09C46C00),
                  "pack_extent": 361568, "prx_base": None, "seeds": "seeds/NPJH50107.tsv", "soname": "libpsp_npjh50107.so",
                  "overlay_format": "mwo3", "overlay_bank_bytes": 0x13e00, "overlay_members": 480},
    "ULUS10537": {"title": "Dragon Ball Z: Tenkaichi Tag Team", "overlay_region": (0x08A814A0, 0x08AEFB70),
                  "pack_extent": 57104, "prx_base": None, "seeds": "seeds/ULUS10537.tsv", "soname": "libpsp_ulus10537.so"},
    "ULUS10234": {"title": "Dragon Ball Z: Shin Budokai - Another Road", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10234.tsv", "soname": "libpsp_ulus10234.so"},
    "ULUS10081": {"title": "Dragon Ball Z: Shin Budokai", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10081.tsv", "soname": "libpsp_ulus10081.so"},
    "UCES00422": {"title": "Ridge Racer 2", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/UCES00422.tsv", "soname": "libpsp_uces00422.so"},
    # 2.3: fixed-address ET_EXEC at 0x08804000 (one segment, file 0x234980, memory 0x447000), no code overlays (games/NPHG00087/INTAKE.md)
    "NPHG00087": {"title": "Bleach: Heat the Soul 7", "overlay_region": None,
                  "pack_extent": None, "prx_base": None, "seeds": "seeds/NPHG00087.tsv", "soname": "libpsp_nphg00087.so"},
}

def get(game_id):
    if game_id not in GAMES:
        raise SystemExit("unknown game id %r (tools/nimbus-lifter-psp/games.py knows %s)" % (game_id, ", ".join(sorted(GAMES))))
    return GAMES[game_id]
```

**Listing — 9. runtime/nimbus-psp-hle/src/sys/sys_ext23.c — One Game's Own System Table** (C · 45 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// Nimbus 2.3 (NPHG00087, Bleach: Heat the Soul 7) sys additions, in their own HLE table (nimbus_psp_sys_ext23_hle, registered by the host
// after the 2.0 table) so the bindings of the five earlier PSP games stay exactly as they were (none of them imports these NIDs):
//   sceImposeGetLanguageMode (sys_power.c), the scePower battery and clock queries (sys_power.c),
//   sceDisplayWaitVblank and sceDisplayGetFramePerSec (sys_display.c),
//   sceFontGetNumFontList, sceFontGetFontList, sceFontGetCharGlyphImage_Clip (sys_font17.c),
//   sceNpDrmSetLicenseeKey, sceKernelGetGPI (below).
// No row here returns success without doing the call's work; anything not modelled is a loud stop.
#include "sys_internal.h"
int sys_font23_get_glyph_clip(NimbusPspCtx*); int sys_font23_get_num_list(NimbusPspCtx*); int sys_font23_get_list(NimbusPspCtx*);   /* sys_font17.c */

/* int sceNpDrmSetLicenseeKey(const u8 key[16]), scePspNpDrm_user 0xa1336091. The game hands over the key its protected data files (the optional
 * data install on the memory stick) would be opened with. Nimbus reads the game's data from the disc only and has no protected-file reader:
 * the two calls that would consume the key (sceNpDrmEdataSetupKey 0x08d98894, sceNpDrmEdataGetDataSize 0x219ef5cc) are not bound and stop
 * loudly. So the whole effect of this call is its argument check: 0 for a readable 16-byte key. */
static int npdrm_set_licensee_key(NimbusPspCtx* c) {
  NimbusPspSys* s = sys_of(c);
  if (!sys_ptr(c, SYS_A0(c), 16)) return sys_stop(c, s, 0, "sceNpDrmSetLicenseeKey", "bad key pointer 0x%08x", SYS_A0(c));
  SYS_RET(c, 0);
  return NIMBUS_PSP_RUN;
}

/* u32 sceKernelGetGPI(void), UtilsForUser 0x37fb5c42 (uOFW sysmem exports.exp): the eight GPI switches of a development kit. A retail console
 * has none and reads 0, which is what a game's debug-option check expects. */
static int utils_get_gpi(NimbusPspCtx* c) { SYS_RET(c, 0); return NIMBUS_PSP_RUN; }

static const NimbusPspHleFn k_ext23[] = {   /* sorted by NID */
  { 0x0afd0d8bu, "scePower", "scePowerIsBatteryExist", sys_power_is_battery_exist, 0, 100 },
  { 0x2085d15du, "scePower", "scePowerGetBatteryLifePercent", sys_power_battery_percent, 0, 100 },
  { 0x24fd7bcfu, "sceImpose", "sceImposeGetLanguageMode", sys_impose_get_language, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0x27f6e642u, "sceLibFont", "sceFontGetNumFontList", sys_font23_get_num_list, NIMBUS_PSP_HLE_F_TRACE, 500 },
  { 0x34f9c463u, "scePower", "scePowerGetPllClockFrequencyInt", sys_power_get_pll_int, 0, 100 },
  { 0x36cdfadeu, "sceDisplay", "sceDisplayWaitVblank", sys_display_wait_vblank_any, NIMBUS_PSP_HLE_F_BLOCKS, 300 },
  { 0x37fb5c42u, "UtilsForUser", "sceKernelGetGPI", utils_get_gpi, NIMBUS_PSP_HLE_F_TRACE, 100 },
  { 0x87440f5eu, "scePower", "scePowerIsPowerOnline", sys_power_is_online, 0, 100 },
  { 0xa1336091u, "scePspNpDrm_user", "sceNpDrmSetLicenseeKey", npdrm_set_licensee_key, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0xbc75d85bu, "sceLibFont", "sceFontGetFontList", sys_font23_get_list, NIMBUS_PSP_HLE_F_TRACE, 1000 },
  { 0xbd681969u, "scePower", "scePowerGetBusClockFrequencyInt", sys_power_get_bus_int, 0, 100 },
  { 0xca1e6945u, "sceLibFont", "sceFontGetCharGlyphImage_Clip", sys_font23_get_glyph_clip, 0, 4000 },
  { 0xd3075926u, "scePower", "scePowerIsLowBattery", sys_power_is_low_battery, 0, 100 },
  { 0xdba6c4c4u, "sceDisplay", "sceDisplayGetFramePerSec", sys_display_get_fps, 0, 100 },
  { 0xfdb5bfe9u, "scePower", "scePowerGetCpuClockFrequencyInt", sys_power_get_cpu_int, 0, 100 },
};
static const NimbusPspHle k_ext23_hle = { NIMBUS_PSP_HLE_ABI, sizeof(NimbusPspHle), k_ext23, (uint32_t)(sizeof k_ext23 / sizeof k_ext23[0]) };
const NimbusPspHle* nimbus_psp_sys_ext23_hle(void) { return &k_ext23_hle; }
```

**Listing — 10. host-n6/nimbushost_psp_machine.c line 700 — Registering It Behind the Game Id** (C · 1 lines)

```c
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
```

**Listing — 11. tools/product/games/SLUS21678/tools/intake.py — Disc Intake Pattern** (Python 3 · 121 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""intake.py --iso DISC.iso --out DIR   (Nimbus 2.1, SLUS-21678)

Read-only disc intake for Dragon Ball Z: Budokai Tenkaichi 3 (USA). Walks the ISO9660 tree, records every file with
its disc position (LBA) and size, extracts the boot files (SYSTEM.CNF, the boot program, BIN/*, every *.IRX) into DIR,
hashes them, parses each IRX (module name and version from .iopmod, import and export tables) and writes
DIR/INTAKE-FACTS.json and DIR/FILES.tsv. DIR is game data: it must be outside ~/nimbus (refused otherwise).
Large files (AFS, PSS) are hashed in place and not extracted: the host reads them from the disc."""
import argparse, hashlib, json, os, struct, sys

SEC = 2048

def die(m): sys.exit('intake.py: ' + m)

def walk(f, lba, size, path, out):
    f.seek(lba * SEC); d = f.read(size); o = 0
    while o < len(d):
        n = d[o]
        if n == 0:
            o = (o // SEC + 1) * SEC; continue
        e_lba, e_size = struct.unpack_from('<I', d, o + 2)[0], struct.unpack_from('<I', d, o + 10)[0]
        flags, nl = d[o + 25], d[o + 32]; name = d[o + 33:o + 33 + nl]
        o += n
        if name in (b'\0', b'\1'): continue
        nm = name.decode('latin-1')
        if flags & 2: walk(f, e_lba, e_size, path + nm + '/', out)
        else: out.append((path + nm.split(';')[0], e_lba, e_size, nm))

def sha_range(f, lba, size):
    h = hashlib.sha256(); f.seek(lba * SEC); left = size
    while left:
        b = f.read(min(left, 1 << 22))
        if not b: die('short read')
        h.update(b); left -= len(b)
    return h.hexdigest()

def irx_facts(b):
    r = {'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()}
    if b[:4] != b'\x7fELF': r['error'] = 'not ELF'; return r
    e_type = struct.unpack_from('<H', b, 16)[0]; shoff = struct.unpack_from('<I', b, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    r['e_type'] = '0x%04x' % e_type
    secs = [struct.unpack_from('<10I', b, shoff + shentsize * i) for i in range(shnum)]
    text = None
    for s in secs:
        if s[1] == 0x70000080:   # .iopmod
            p = s[4]; mi = struct.unpack_from('<6I', b, p); ver = struct.unpack_from('<H', b, p + 24)[0]
            nm = b[p + 26:b.index(b'\0', p + 26)].decode('latin-1')
            r.update(module=nm, version='%d.%d' % (ver >> 8, ver & 0xFF), start='0x%x' % mi[1], text_size=mi[3], data_size=mi[4], bss_size=mi[5])
        if s[1] == 1 and (s[2] & 4) and text is None: text = (s[4], s[5])
    imps, exps = [], []
    if text:
        t0, tn = text; i = t0
        while i + 20 <= t0 + tn:
            w0, w1 = struct.unpack_from('<II', b, i)
            if w0 == 0x41E00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; ords = []
                while j + 8 <= t0 + tn:
                    a, c = struct.unpack_from('<II', b, j)
                    if a == 0 and c == 0: break
                    if a == 0x03E00008 and (c >> 16) == 0x2400: ords.append(c & 0xFFFF)
                    else: break
                    j += 8
                imps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'ordinals': ords}); i = j; continue
            if w0 == 0x41C00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; n = 0
                while j + 4 <= t0 + tn and struct.unpack_from('<I', b, j)[0] != 0: n += 1; j += 4
                exps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'count': n}); i = j; continue
            i += 4
    r['imports'] = imps; r['exports'] = exps
    return r

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--iso', required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--hash-all', action='store_true', help='also sha256 every file on the disc (slow: reads the whole disc)')
    a = ap.parse_args()
    if os.path.realpath(a.out).startswith(os.path.realpath(os.path.expanduser('~/nimbus')) + os.sep): die('refusing to extract game data under ~/nimbus')
    os.makedirs(a.out, exist_ok=True)
    facts = {'iso': os.path.basename(a.iso), 'iso_size': os.path.getsize(a.iso)}
    h = hashlib.sha256()
    with open(a.iso, 'rb') as f:
        while True:
            b = f.read(1 << 22)
            if not b: break
            h.update(b)
        facts['iso_sha256'] = h.hexdigest()
        f.seek(16 * SEC); pvd = f.read(SEC)
        if pvd[0] != 1 or pvd[1:6] != b'CD001': die('no ISO9660 primary volume descriptor at sector 16')
        facts['pvd'] = {'system_id': pvd[8:40].decode('latin-1').rstrip(), 'volume_id': pvd[40:72].decode('latin-1').rstrip(),
                        'volume_sectors': struct.unpack_from('<I', pvd, 80)[0], 'logical_block': struct.unpack_from('<H', pvd, 128)[0],
                        'volume_set_id': pvd[190:318].decode('latin-1').rstrip(), 'publisher': pvd[318:446].decode('latin-1').rstrip(),
                        'preparer': pvd[446:574].decode('latin-1').rstrip(), 'application': pvd[574:702].decode('latin-1').rstrip(),
                        'created': pvd[813:829].decode('latin-1'), 'root_lba': struct.unpack_from('<I', pvd, 158)[0], 'root_size': struct.unpack_from('<I', pvd, 166)[0]}
        files = []; walk(f, facts['pvd']['root_lba'], facts['pvd']['root_size'], '', files); files.sort(key=lambda x: x[1])
        rows = []; ext = {}
        for path, lba, size, raw in files:
            up = path.upper(); sha = ''
            small = up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG') or size <= (8 << 20)
            if small:
                f.seek(lba * SEC); b = f.read(size); sha = hashlib.sha256(b).hexdigest()
                if up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG'):
                    p = os.path.join(a.out, path); os.makedirs(os.path.dirname(p) or a.out, exist_ok=True); open(p, 'wb').write(b); ext[path] = b
            elif a.hash_all: sha = sha_range(f, lba, size)
            rows.append((path, lba, size, lba * SEC, sha))
        facts['file_count'] = len(rows)
        facts['files'] = [{'path': p, 'lba': l, 'size': s, 'byte_offset': o, 'sha256': x} for p, l, s, o, x in rows]
        with open(os.path.join(a.out, 'FILES.tsv'), 'w') as o:
            o.write('path\tlba\tsize\tbyte_offset\tend_byte\tsha256\n')
            for p, l, s, off, x in rows: o.write('%s\t%d\t%d\t%d\t%d\t%s\n' % (p, l, s, off, off + s, x))
    cnf = ext.get('SYSTEM.CNF', b'').decode('latin-1'); facts['system_cnf'] = cnf
    boot = None
    for ln in cnf.splitlines():
        if ln.upper().replace(' ', '').startswith('BOOT2='): boot = ln.split('\\')[-1].split(';')[0].strip()
    facts['boot_program'] = boot
    facts['irx'] = {p: irx_facts(b) for p, b in sorted(ext.items()) if p.upper().endswith('.IRX')}
    json.dump(facts, open(os.path.join(a.out, 'INTAKE-FACTS.json'), 'w'), indent=1, sort_keys=True)
    print('intake: %s, %d bytes, sha256 %s, volume %s, %d files, boot %s, %d IRX' % (facts['iso'], facts['iso_size'], facts['iso_sha256'], facts['pvd']['volume_id'], len(rows), boot, len(facts['irx'])))

if __name__ == '__main__':
    main()
```

**Listing — 12. tools/nimbus-lifter-ps2/elfmpg.py — Find the Vector-Unit Upload Chains** (Python 3 · 29 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""elfmpg.py ELF OUT.pkl: every VIF1 MPG (micro program upload) block in a PS2 boot ELF, grouped into the chains the game sends together.
OUT.pkl: list of chains; a chain is a list of (elf offset, VU1 load address, pair count, data offset, bytes). Only chains holding an end marker are kept."""
import pickle, struct, sys
import numpy as np
elf, out = sys.argv[1:3]
b = open(elf, 'rb').read(); a = np.frombuffer(b[:len(b) & ~3], dtype='<u4')
blks = []
for i in np.nonzero(((a >> 24) & 0x7F) == 0x4A)[0].tolist():
    w = int(a[i]); ad = w & 0xFFFF; n = (w >> 16) & 0xFF or 256
    if ad >= 0x800 or ad + n > 0x800: continue
    s = i + 1 + ((i + 1) % 2)
    if s + 2 * n > len(a): continue
    blks.append((i * 4, ad, n, s * 4, b[s * 4:s * 4 + 8 * n]))
blks.sort(); chains = []; cur = []
for x in blks:
    if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
    else:
        if cur: chains.append(cur)
        cur = [x]
if cur: chains.append(cur)
def has_end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
real = [c for c in chains if any(has_end(x) for x in c)]
print('MPG headers', len(blks), 'pairs', sum(x[2] for x in blks), '| chains', len(chains), '| chains with an end marker', len(real), 'blocks', sum(len(c) for c in real), 'pairs', sum(x[2] for c in real for x in c))
print("unique blocks", len({(x[1], x[4]) for c in real for x in c}))
print('ELF span of real chains', hex(min(c[0][0] for c in real)), hex(max(c[-1][3] + 8 * c[-1][2] for c in real)) if real else '')
for c in real[:12]: print('chain @', hex(c[0][0]), 'blocks', len(c), 'load', ' '.join('%03x+%d' % (x[1], x[2]) for x in c[:9]))
pickle.dump(real, open(out, 'wb'))
```

**Listing — 13. tools/nimbus-lifter-ps2/mkstatic_entries.py — Static Vector-Unit Cover** (Python 3 · 66 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Static VU1 programs, one per real start address (vu1native.py compiles each line of static_programs.txt as ONE program, the union of
# its starts, so a line must hold a single start or the program only matches when all of the union is in memory):
# for every ELF chain (elfmpg.py) snapshot VU1 micro memory after each block upload, and add that image at the block's own address and
# at every start address seen in a capture that falls inside the block. Reaches that run into words the chain never loaded are dropped.
# usage: mkstatic_entries.py CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (appends to DUMP_DIR/static_programs.txt, writes the images it needs)
#        mkstatic_entries.py --provenance CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (2.2, opt-in, writes nothing: run it BEFORE adding programs; says for every
#        captured program (programs.txt + .imem of each CAPTURE_DIR) whether all its reachable pairs are code of the ELF chains: ELF / partial / none)
import hashlib, os, pickle, sys
here = os.path.dirname(os.path.abspath(__file__)); sys.path[0:0] = [here, os.path.join(here, '..', '..', 'tools', 'nimbus-lifter-ps2')]; sys.setrecursionlimit(20000)   # works from the tools/nimbus-lifter-ps2 folder
import vu1native as V

provenance = '--provenance' in sys.argv[1:]   # 2.2 opt-in report; without the flag nothing below changes
if provenance: sys.argv.remove('--provenance')
chains = pickle.load(open(sys.argv[1], 'rb')); dump = sys.argv[2]; caps = sys.argv[3:]
if provenance:
    import collections
    elf = collections.defaultdict(set)   # VU1 address -> the 8-byte pairs the ELF's chains load there
    for c in chains:
        for off, ad, n, s, b in c:
            for q in range(n): elf[(ad + q) & 0x7FF].add(b[8 * q:8 * q + 8])
    tot, bad = collections.Counter(), 0
    for d in caps:
        p = os.path.join(d, 'programs.txt'); per = collections.Counter()
        for l in open(p) if os.path.isfile(p) else []:
            f = l.split()
            if len(f) != 2: continue
            key, st = f[0], int(f[1], 16); img = open(os.path.join(d, key + '.imem'), 'rb').read()
            pr = V.reachable(img, st); hit = sum(1 for pc in pr if img[8 * pc:8 * pc + 8] in elf[pc])
            cls = 'ELF' if hit == len(pr) else ('none' if hit == 0 else 'partial'); per[cls] += 1; tot[cls] += 1
            if cls != 'ELF': bad += 1; print('%s %s start %03x pairs %d in-ELF %d  %s' % (os.path.basename(os.path.normpath(d)), key, st, len(pr), hit, cls))
        print('%s: %s' % (d, dict(per) if per else 'no programs.txt / no programs'))
    print('captured programs by provenance: %s of %d (%s)' % (dict(tot), sum(tot.values()), 'all code of the ELF chains' if tot and not bad else 'NOT all from the ELF: some code is not in the chains, static entries cover only the ELF part'))
    sys.exit(1 if bad else 0)
seen_starts = set()
for d in caps + [dump]:
    p = os.path.join(d, 'programs.txt')
    for l in open(p) if os.path.isfile(p) else []:
        f = l.split()
        if len(f) == 2: seen_starts.add(int(f[1], 16))
for extra in (os.path.join(dump, 'extra_starts.txt'),):
    if os.path.isfile(extra): seen_starts |= {int(t, 16) for t in open(extra).read().split()}

static = os.path.join(dump, 'static_programs.txt')
have = set(l.strip() for l in open(static)) if os.path.isfile(static) else set()
lines, images, dropped = [], set(), 0
for c in chains:
    img = bytearray(16384); loaded = bytearray(2048)
    for off, ad, n, s, b in c:
        img[8 * ad:8 * ad + 8 * n] = b
        for q in range(n): loaded[(ad + q) & 2047] = 1
        snapshot = bytes(img); key = hashlib.sha256(snapshot).hexdigest()[:16]
        for e in sorted({ad} | {x for x in seen_starts if ad <= x < ad + n}):
            reach = V.reachable(snapshot, e)
            if not all(loaded[pc & 2047] for pc in reach): dropped += 1; continue
            line = '%s %03x' % (key, e)
            if line in have: continue
            have.add(line); lines.append(line)
            if key not in images:
                images.add(key)
                path = os.path.join(dump, key + '.imem')
                if not os.path.isfile(path): open(path, 'wb').write(snapshot)
with open(static, 'a') as f:
    for l in lines: f.write(l + '\n')
print('start addresses seen %d, new static programs %d (images %d), dropped for leaving loaded code %d' % (len(seen_starts), len(lines), len(images), dropped))
```

**Listing — 14. tools/nimbus-lifter-ps2/core_gate.py — The Core Gate** (Python 3 · 100 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""core_gate.py pre LIFTDIR HLE_SRC DETFLAGS | core_gate.py post COMPILED_CORE
Owner 2026-11-08: a PS2 core cannot be compiled unless it follows Infinite World. Run by build_lifted.sh: `pre` before anything compiles, `post` on the linked core (which is deleted on failure)."""
import re, shutil, struct, subprocess, sys
from pathlib import Path

def die(msg): sys.exit('CORE GATE FAILED, core not built: ' + msg)
def tool(name):
    for t in (name + '-20', name):
        if shutil.which(t): return t
    die(name + ' not found')

def elf_blocks(path):
    b = open(path, 'rb').read(); n = len(b) // 4; a = struct.unpack('<%dI' % n, b[:n * 4]); blks = []
    for i, w in enumerate(a):
        if ((w >> 24) & 0x7F) != 0x4A: continue
        ad = w & 0xFFFF; c = (w >> 16) & 0xFF or 256
        if ad >= 0x800 or ad + c > 0x800: continue
        s = i + 1 + ((i + 1) % 2)
        if s + 2 * c > n: continue
        blks.append((i * 4, ad, c, s * 4, b[s * 4:s * 4 + 8 * c]))
    blks.sort(); chains = []; cur = []
    for x in blks:
        if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
        else:
            if cur: chains.append(cur)
            cur = [x]
    if cur: chains.append(cur)
    def end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
    return [x for c in chains if any(end(y) for y in c) for x in c]

def pre(lift, hle, det):
    lift, hle = Path(lift), Path(hle); nat = lift / 'vu1_native.c'
    if not nat.is_file(): die('no generated native VU1 code (vu1_native.c)')
    man = (lift / 'MANIFEST.txt').read_text().split(); files = sorted(f.name for f in lift.glob('vu1n_*.c'))
    if not files or any(f not in man for f in files) or 'vu1_native.c' not in man: die('native VU1 files are not all in the build list')
    if 'vu1_aot.c' in man: die('an interpreter-backed VU1 table is in the build list')
    src = nat.read_text(errors='replace')
    if not re.search(r'k_table = \{ 2,', src): die('VU1 table is not the native type')
    be = lift / 'boot.elf'
    if not be.is_file(): die('lift folder has no boot.elf to check VU1 coverage against')
    def arr(n): return {int(a): [int(x.strip().rstrip('ull'), 16) for x in b.split(',')] for a, b in re.findall(n + r'_(\d+)\[\] = \{ ([^}]*) \}', src)}
    pcs, raw = arr('vnd_pcs'), arr('vnd_raw'); exact = {}; masked = {}
    for k in pcs:
        for pc, w in zip(pcs[k], raw[k]): exact.setdefault(pc, set()).add(w); masked.setdefault(pc, set()).add(w & ~0x7FF)
    blks = elf_blocks(be); miss = 0
    if '"SLES55605"' in (lift / 'dispatch.c').read_text(errors='replace'):
        # 2.2 (owner 2026-11-14, "Skip lifted CPU code", scoped to SLES55605 only): a block whose header address the lifter emitted as a VU0
        # instruction (VU0I(c, word, addr) in the lifted C) is the game's own CPU code that only looks like a VIF1 MPG header, not microcode.
        # The other PS2 games are counted exactly as before (they hold such look-alikes too: IW 64, SDBZ 181, BT3 61 - a later decision).
        vu0 = set()
        for f in lift.glob('tu_*.c'):
            vu0 |= {int(x, 16) for x in re.findall(r'VU0I\(c, 0x[0-9a-f]{8}u, 0x([0-9a-f]{8})u\)', f.read_text(errors='replace'))}
        d = be.read_bytes(); phoff = struct.unpack_from('<I', d, 0x1C)[0]; segs = []
        for i in range(struct.unpack_from('<H', d, 0x2C)[0]):
            t, off, va, pa, fs = struct.unpack_from('<5I', d, phoff + 32 * i)
            if t == 1 and fs: segs.append((off, va, fs))
        def va_of(off): return next((v + off - o for o, v, fs in segs if o <= off < o + fs), None)
        cpu = [x for x in blks if va_of(x[0]) in vu0]
        blks = [x for x in blks if va_of(x[0]) not in vu0]
        print(f'core gate (pre): SLES55605: {len(cpu)} look-alike blocks in lifted CPU code not counted (owner 2026-11-14)')
    for off, ad, n, s, code in blks:
        for q in range(n):
            w = int.from_bytes(code[8 * q:8 * q + 8], 'little')
            if w not in exact.get(ad + q, ()) and (w & ~0x7FF) not in masked.get(ad + q, ()): miss += 1
    if not blks or miss: die(f'VU1 coverage of the ELF is not 100% ({miss} pairs missing in {len(blks)} blocks)')
    flags = open(det).read().split()
    for f in ('-ffp-contract=off',):
        if f not in flags: die('determinism flags lack ' + f)
    t = '\n'.join((hle / f).read_text(errors='replace') for f in ('ps2_gs.c', 'ps2_gsq.c', 'ps2_vu1.c'))
    for n in ('gif_feed', 'ps2_gs_gif_run', 'ps2_gs_path3', 'ps2_gif_path1', 'ps2_gsq_gif'):
        if not re.search(r'\b' + n + r'\s*\(', t): die('raw GIF path is missing ' + n)
    if 'ps2_gif_path1(m, qaddr)' not in (hle / 'ps2_vu1.c').read_text(errors='replace'): die('VU1 XGKICK does not go down the raw GIF path')
    gen = (Path(__file__).parent / 'vu1native.py').read_text(errors='replace')
    if 'set(A) != set(B)' not in gen: die('vu1native.py merge_variants can fold programs with different reaches')
    if 'def full_reach' not in gen or 'extra_starts' not in gen[gen.index('def full_reach'):gen.index('def full_reach') + 400]: die('vu1native.py does not key on dynamic jump starts')
    v = (hle / 'ps2_vu1.c').read_text(errors='replace')
    if not re.search(r'for \(uint32_t k = 0; k < 2048; k\+\+\) \{ uint64_t w; memcpy\(&w, imem\(m\) \+ 8 \* k, 8\); h = ', v): die('VU1 capture does not key on the full VU1 memory image')
    print(f'core gate (pre): pass, {len(files)} native VU1 programs, {len(blks)} ELF blocks 100% covered, raw GIF path present, generator rules hold')

def post(core):
    data = open(core, 'rb').read(); KICK = 'ps2_vu1_kick'
    for s in (b'vu1_run_interp', b'vu1_run_fast', b'vu1_verify_run', b'pre-decoded fast path', b'nimbus_ps2_vu1_interp'):
        if s in data: die('interpreter fallback found in the compiled core: ' + s.decode())
    if data[:2] == b'MZ':
        p = subprocess.run([tool('llvm-objdump'), '-p', core], capture_output=True, text=True).stdout
        if KICK not in p: die('core does not import ' + KICK)
        print('core gate (post): pass, imports', KICK, '(Windows import table)'); return
    und = subprocess.run([tool('llvm-nm'), '-D', '--undefined-only', core], capture_output=True, text=True).stdout
    if not re.search(r'\b' + KICK + r'\b', und): die('core does not import ' + KICK)
    dis = subprocess.run([tool('llvm-objdump'), '-d', '--no-show-raw-insn', core], capture_output=True, text=True).stdout
    calls = len(re.findall(r'\b(?:call[a-z]*|bl?|jmp[a-z]*)\s+[0-9a-fx]+\s+<' + KICK + r'(?:@plt)?[+>]', dis))
    if not calls: die('core imports ' + KICK + ' but never calls it')
    print('core gate (post): pass,', calls, 'call sites to', KICK, ', no interpreter symbols')

if __name__ == '__main__':
    if sys.argv[1] == 'pre': pre(*sys.argv[2:5])
    elif sys.argv[1] == 'post': post(sys.argv[2])
    else: sys.exit('usage: core_gate.py pre LIFTDIR HLE DETFLAGS | post CORE')
```

**Listing — 15. host-n6/nimbushost-ps2.c lines 220–267 — Pad-Script Reader** (C · 48 lines)

```c
static void pad_apply(Ps2Machine* m, uint16_t buttons, const uint8_t analog[4]) {
  m->pad_buttons[0] = buttons;
  memcpy(m->pad_analog[0], analog, 4);
  ps2_pad_pressure_from_buttons(buttons, m->pad_pressure[0]);
}
static void pad_script_step(Ps2Machine* m, Host* h) {
  /* lines: "<frame> <buttons-hex active-low> [LX LY RX RY]" (analog hex, 80 = centre; omitted = centred); a line applies from its
   * frame on. Button word = Sony paddata order: 0800 START 0100 SELECT 1000 UP 4000 DOWN 8000 LEFT 2000 RIGHT 0040 CROSS 0020 CIRCLE
   * 0080 SQUARE 0010 TRIANGLE 0004 L1 0008 R1 0001 L2 0002 R2 0200 L3 0400 R3 (a pressed bit is 0). Pressure bytes follow the buttons. */
  while (h->pad_script && m->frame >= h->next_pad_frame) {
    if (h->next_pad_frame != UINT64_MAX) {
      pad_apply(m, h->next_pad_buttons, h->next_pad_analog);
      ps2_log(m, "pad script: frame %" PRIu64 " buttons %04x analog lx %02x ly %02x rx %02x ry %02x", m->frame, h->next_pad_buttons,
              h->next_pad_analog[2], h->next_pad_analog[3], h->next_pad_analog[0], h->next_pad_analog[1]);
    }
    char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
    h->next_pad_frame = UINT64_MAX;
    while (fgets(line, sizeof line, h->pad_script)) {
      if (line[0] == '#' || line[0] == '\n') continue;
      int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
      if (n == 2 || n == 6) {
        h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
        h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
        break;
      }
      if (n >= 1) fprintf(stderr, "pad script: bad line (want '<frame> <hex>' or '<frame> <hex> LX LY RX RY'): %s", line);
    }
    if (h->next_pad_frame == UINT64_MAX) { fclose(h->pad_script); h->pad_script = NULL; }
  }
}

/* after a state load the script resumes after the lines already applied (frames <= the state's frame) */
static void pad_script_seek(Host* h, uint64_t frame) {
  if (!h->pad_script) return;
  char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
  h->next_pad_frame = UINT64_MAX;
  while (fgets(line, sizeof line, h->pad_script)) {
    if (line[0] == '#' || line[0] == '\n') continue;
    int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
    if ((n == 2 || n == 6) && fr > frame) {
      h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
      h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
      return;
    }
    lx = ly = rx = ry = 0x80;
  }
  fclose(h->pad_script); h->pad_script = NULL;
}
```

**Listing — 16. tools/nimbus-lifter-ps2/fight_gate.py — Fight Proof Bound to One Core** (Python 3 · 46 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""fight_gate.py record GAME CORE NATIVE_C SAVE_DIR RUN_DIR... [--platform P] | fight_gate.py check GAME CORE [--platform P]     P = linux | windows | android
1.9: each platform core has its own proof file GAME-P.txt (the same evidence rules for every platform; a proof names one exact core). Without --platform the old single file GAME.txt is used.
Owner 2026-11-08: static ELF coverage only sees the blocks in the ELF. A PS2 core is NOT valid until it has booted with a valid save, played real 3D fights,
had every runtime VU1 memory image and dynamic jump start captured and compiled in, and finished full-length fights with zero traps.
Each RUN_DIR holds out.txt, err.txt and frames.txt (the frame count the run was asked for) and fight.ok (written only after a human or agent has looked at a screenshot of a real 3D fight from that run).
record writes ~/nimbus-builds-proof/GAME.txt; check fails unless that proof names this exact core."""
import hashlib, re, sys
from pathlib import Path
PROOF = Path.home() / 'nimbus-builds-proof'
PLATFORMS = ('linux', 'windows', 'android')
# The fight gate table (2.4): each PS2 game with runtime fight proofs and its real save folder (the seed every proof
# boots with; the same names as in the recorded proofs, ~/nimbus-builds-proof/*.txt "save" lines). record refuses another folder for a game listed here.
SAVE_NAMES = {'SLUS21442': 'BASLUS-21442SDBZ', 'SLUS21678': 'BASLUS-21678DBZT3', 'SLES55605': 'BESLES-55605NARUTO5', 'SLPS25499': 'BISLPS-25499-sys'}
platform = None
if '--platform' in sys.argv:
    i = sys.argv.index('--platform'); platform = sys.argv[i + 1] if i + 1 < len(sys.argv) else ''; del sys.argv[i:i + 2]
    if platform not in PLATFORMS: sys.exit('FIGHT GATE FAILED: unknown platform ' + platform)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def die(m): sys.exit('FIGHT GATE FAILED: ' + m)
if sys.argv[1] == 'record':
    game, core, nat, save = sys.argv[2:6]; runs = sys.argv[6:]
    if not runs: die('no fight runs given')
    s = Path(save); 
    if s.name == 'seed' or not re.match(r'B[AEI]S', s.name) or not any(s.iterdir()): die('save folder must be the game\'s real save name, got ' + s.name)
    if game in SAVE_NAMES and s.name != SAVE_NAMES[game]: die(f'{game}: the save folder must be {SAVE_NAMES[game]} (the fight gate table), got {s.name}')   # PS2 save folder: B + region (A USA, E Europe, I Japan) + product code (2.2: UN5's is BESLES-55605NARUTO5)
    lines = []
    for r in runs:
        d = Path(r); out = (d / 'out.txt').read_text(errors='replace'); err = (d / 'err.txt').read_text(errors='replace'); want = int((d / 'frames.txt').read_text().strip())
        m = re.findall(r'total traps (\d+); frames (\d+)', out)
        if not m: die(f'{r}: no end-of-run line')
        traps, got = map(int, m[-1])
        if traps or re.search(r'no compiled program|LOUD TRAP', err): die(f'{r}: traps {traps}')
        if got < want or 'HALTED' in out[out.rfind('total traps'):][:120]: die(f'{r}: stopped at frame {got} of {want}')
        if not (d / 'fight.ok').is_file(): die(f'{r}: no fight.ok, nobody has confirmed a real 3D fight in a screenshot')
        lines.append(f'run {d.name} frames {got} traps 0 fight confirmed')
    PROOF.mkdir(exist_ok=True); (PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')).write_text((f'platform {platform}\n' if platform else '') + f'core_sha256 {sha(core)}\nvu1_native_sha256 {sha(nat)}\nsave {s.name}\n' + '\n'.join(lines) + '\n'); print('fight gate: recorded', len(lines), 'runs for', game)
elif sys.argv[1] == 'check':
    game, core = sys.argv[2:4]; p = PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')
    if platform == 'windows' and not p.is_file() and (PROOF / f'{game}.txt').is_file(): p = PROOF / f'{game}.txt'   # the first proof (1.9, Windows core) predates per-platform files; it still has to name this exact core
    if not p.is_file(): die(f'{game}: no fight proof' + (f' for the {platform} core' if platform else '') + ', core has not completed the runtime fights')
    t = p.read_text()
    if f'core_sha256 {sha(core)}' not in t: die(f'{game}: fight proof is for a different core')
    print('fight gate: pass', game)
else: sys.exit(__doc__)
```

---

<!-- Chapter 4: Speeding Up a Lifted Core -->

*Chapter 4 · Nimbus Lifter*

# Speeding Up a Lifted Core

A lifted core that holds a fight is correct, not fast. This chapter shows how our cores were made fast without losing a single bit of exactness. Measure first, fix the architecture, add fast paths in the Nimbus Lifter, write hand natives where the profile says to, and finish with PGO and BOLT. The spine is C19B, the GameCube core that set the standard for the other 23.

GameCube · C19B · Game Boy Advance · PSP · PlayStation 2 · Before/After Numbers From Released Ports · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## Measure Before You Touch Anything

Every lever in this chapter was kept or thrown away on a number, and the number has rules. Five things are measured, and each one has a job.

| Measure | What it decides | How |
|---|---|---|
| **Uncapped game fps** | Whether a change is kept | Pacing off, settings matched, A/B against the build before the change |
| **Steady (paced) fps** | Whether it goes into a release | Through the real launcher, capped; must hold the game's original rate |
| **Spikes and dips** | Whether it feels right | Per-second fps series: mean, p95, lowest full second, peak, and the 1% low (1000 / p99 of the frame interval) |
| **Frame times** | Whether the average is lying | p50, p99, max, and every frame over budget (16.7 ms at 60, 33.3 ms at 30) listed with its time |
| **Where the time goes** | What to change next — never the verdict | GPU per pass and CPU per thread, in a separate development run |

> **Rules for a number you can trust**
>
> 1. **Sustained fights only.** Never menus, logos or attract demos. Report the mean of 300-frame windows, never a peak.
> 2. **Matched A/B.** Same replay, scale, pack, pinned clock and the same real swapchain pixel size; check the renderer's framebuffer-size line in both runs.
> 3. **Interleave A B B A**, cool down between arms, change one lever at a time, nothing else heavy on the timed machine.
> 4. **Game fps, not speed percentages.** Compare instructions per frame first, plain core against plain core; live fps differences under about 5% are not results.
> 5. **Profiling is compiled out of what you time.** On Gundam vs. Gundam, profiling cost 174 vs 187 fps at 1x.
> 6. **Keep the last proven best.** A lever that does not beat it is not kept, however clever it is.

```bash
# the guided runner: uncapped, paced and instrumented legs in order, with an A1 B1 B2 A2 array
tools/nimbus-bench/perf_pass/perf_pass.sh run PLAN.json

# the canonical stats (1% low, nearest-rank p95, full-second buckets, over-budget list)
tools/releases/2.4/perf66.py

# Android fight: fps per 300 frames, GPU ms, clocks and temperature
SER=... SCALE=2 PACK=1 tools/android/device_fight.sh TAG GAME PAD STOP_FIELD
```

> **A real trap: fewer instructions, lower fps**
>
> C19B removed 8.7–9.3% of the CPU thread's instructions per frame against C18B. Yet its mean fps on one 30-second run was 300.6 against 326.2, on a laptop sitting at 88–97 °C; its p95 and peak were higher. Heat, not code, set the mean. That is why the rules above exist.

*Section 02 · The Ladder*

## The Order of Work

Architecture first, final cores last. The big wins were almost never compiler passes: they were a lock storm, a texture path, a frame-buffer mask, a renderer pass that did twice the work. Compiler work comes after those are fixed, and PGO and BOLT come last because they bake in the exact code they were trained on.

*Figure 1 — The ladder. Each rung keeps the frame digests of the rung below it, or it is not kept.*

> Diagram labels: THE SPEED LADDER · EVERY RUNG PROVEN EXACT BEFORE THE NEXT · 01 · MEASURE · Uncapped A/B on · a sustained fight · 02 · ARCHITECTURE · Runtime, renderer, · locks, lean path · 03 · FAST PATHS · In the Nimbus Lifter · and the renderer · 04 · HAND NATIVES · Hot functions only, · difference-tested · 05 · PGO · Trained on replays · with pinned digests · 06 · BOLT · On the PGO build, · jump tables checked · PGO and BOLT need the architecture frozen: the release chain only runs them with an explicit architecture-frozen confirmation.

### Where the big wins really came from

| Game | Lever | Before → after | Kind |
|---|---|---|---|
| [PS2] Super DBZ | A 1-bit frame-buffer mask treated as no mask | RP5 fight about 6 → 60 fps; render 167 → 6.38 ms | Renderer |
| [PS2] Infinite World | Stencil destination-alpha test + exact blend | Shadow passes 502 → about 32 per frame; laptop 30 → 58 fps at 1x | Renderer |
| [PS2] Infinite World | Graphics worker join fix (lock storm) | RP5 console time per frame −11 to −21% | Runtime |
| [PS2] Tenkaichi 3 | Lean frame data path | 2,326 → 449 KB per field; 97.6 → 232.6 fps at 2x | Runtime |
| [PS2] Ultimate Ninja 5 | Five renderer and VU1 levers | Laptop 63 / 53 / 41 → 130 / 111 / 70 fps at 1x / 2x / 3x | Renderer + lifter |
| [PSP] Ridge Racer 2 | One dual-source pass instead of two | RP5 12-car window 124.5 → 195 fps | Renderer |
| [GBA] Supersonic Warriors | Lazy device time (46k advance calls per frame) | Story run 14.5 → 10.7 s; about 400 fps single | Host |
| [GC] Sagas | Direct GX instead of a FIFO | FIFO work had been 14.5% of the CPU thread | Architecture |
| For scale | PGO + BOLT | Ridge Racer 2: −3.7% / −6.4% CPU per field on Linux; Tenkaichi 3 on RP5: no measurable gain (GPU-bound) | Compiler |

*Section 03 · GameCube · The Standard*

## The Standard: C19B, Rung by Rung

C19B is the Sagas core that every other core was measured against. It is a native x86-64 library the host loads in place of the console CPU: 9,969 guest functions, 155 MB after BOLT. Budokai and Budokai 2 ship the same recipe. Every rung below was kept only after replays matched the reference RAM hashes.

| Rung | What it does | Measured |
|---|---|---|
| **First plain core** | One C function per guest function, nothing else | 57 fps uncapped at 1x |
| **Code generator** | Guest registers in C locals, loop budgets, condition field 0 in its own local, batched gather-pipe stores; 42,089 calls made direct | About 413% of real time |
| **Header passes** | `fpfast`, `f32bits`, an FMA tie guard, the cycle counter in a register (`dcreg`), an inline guard | `fpfast` alone −3.1% cycles; all together −8.3% cycles, −4.6% instructions, −38.7% instruction-cache misses; C17: 297 fps at 1x, 165.7 at 5x |
| **Two hand natives** | Hot functions rewritten, difference-tested (Section 07) | −9.7% cycles, −10.5% instructions |
| **MMIO-first** | Hardware registers reached directly instead of through the fault path, driven by a fault profile | Budokai: 21,265,451 boot faults → 0 |
| **Direct GX** | GX writes become typed records on a 32 MiB ring; no FIFO decoder in the renderer | C18B: 346 fps at 1x, 185 at 5x |
| **Call thunks** | One small function per callee; a call site shrinks from about 200 bytes to about 15 | −3.1 to −5.5% instructions per frame |
| **Naked fastmem** | Guest loads and stores with no branch per access; a miss faults and the host runs it on the hardware model | Core text 164.7 → 103.3 MB (−37.3%); kept as the leaner base, not for fps |
| **C19B release recipe** | Clang `-O2`, x86-64-v3, ThinLTO, IR PGO alone on 17 replay profiles, BOLT from 15 sampled replays (ext-tsp, cdsort, hot/cold split, ICF; jump tables 0 at risk, 0 broken) | 301–317 fps at 1x, 172 at 5x (C15B: about 185 and 98) |

**Why -O2, and why IR PGO alone.** Against the earlier recipe, `-O2` replaced `-O3`, and IR-only profiles beat IR plus context-sensitive profiles before BOLT. All training comes from exact replays, so no player is needed. Floating-point contraction is off and there is no fast-math: exactness is the contract.

**At run time.** The host maps the core's code onto 2 MiB pages and pins the CPU thread to one fast core, moving the other threads away. Interrupts are taken only at dispatch boundaries, and idle loops are skipped by a per-game `idle_pc`. On Arrival at 1x the CPU thread is the busiest thread; at 5x the GPU sets the limit.

```bash
# the chain stages that produced C19B live in the GameCube front end of the Nimbus Lifter
tools/nimbus-lifter-gc/chain/stage_b.py      # code generator (cg/ passes: regalloc, loopbudget, cr0, gpbatch, callproto ...)
tools/nimbus-lifter-gc/chain/stage_d.py      # header passes (fpfast, fmatie, f32bits, dcreg, inlguard)
tools/nimbus-lifter-gc/chain/stage_cg12.py   # MMIO-first, fed by fm_profile.py from a NIMBUS_FM_DIAG=1 run
tools/nimbus-lifter-gc/chain/stage_f.py      # call thunks
tools/nimbus-lifter-gc/chain/release_game.sh # release recipe: PGO, BOLT, gates
```

*Section 04 · Game Boy Advance*

## Game Boy Advance

The GBA CPU is small, so the lifter mattered less than the host and the compositor. The first probe spent 99.86% of its time in one dispatch switch, about 235 µs per guest instruction, and a single -O0 file needed 6.9 GB to compile.

| Lever | Where | Measured |
|---|---|---|
| **Split build** | `agb_native_recomp.py --block-size 64`, then `agb_native_split_tu.py` (32 blocks per unit) | Build in 53 s at about 200 MB per process instead of one 6.9 GB file |
| **-O2 release core** | Build flags | Taiketsu 113 → 131 fps single console; Supersonic Warriors digests identical and no faster on x86 |
| **Lazy device time** | Host: devices advance on demand instead of 46k calls per frame | Story run 14.5 → 10.7 s; link run 62 → 43 s; about 400 fps single, about 306 on the RP5 |
| **Host fast paths** | Taiketsu runs 2.74x the instructions per frame of Supersonic Warriors | ×1.061, then ×1.077; 153.1 fps for a one-player fight |
| **Threaded pair** | Two consoles on two threads (`NIMBUS_AGB_PAIR_THREADS=0` restores one) | 76.8 → 123.9 fps rendered at 8x; 10 of 10 runs identical, zero race reports |
| **Compositor resolves once** | Renderer: resolve at 1x, sample at Nx | RP5 at 8x: 32 → 109–118 fps; fights after six steps 47–50 → 133–162 fps |

Every level must give the same digests per memory region (`agb_digest_compare.py`), and shared edits are re-proven on Supersonic Warriors' digest before they land.

*Section 05 · PSP*

## PSP

| Lever | Game | Measured |
|---|---|---|
| **Skip repeat presents; pad buffer copies to 4 KiB** | Tag Team | About +30%; submit 4.4 → 1.6 ms; laptop 6x 145 / 40 (1% low) → 299 / 89–92 fps |
| **Core PGO + Android allocator settings** | Tag Team | RP5 337 → 494 fields/s (+46%), mostly the allocator; PGO alone 1.5–6% |
| **Register caching and inline vector moves** | All PSP games (default in `tools/nimbus-lifter-psp`; `--no-reg-cache`, `--no-vfpu-inline` turn them off) | Made for the more than 10,500 helper call sites in the lifted code; no isolated fps figure was recorded |
| **One dual-source pass** | Ridge Racer 2 | RP5 124.5 → 195 fps; weakest window 38–42 → 147; final digest unchanged |
| **Capture and profiling compiled out** | Gundam vs. Gundam | 174 → 187 fps at 1x, 182 → 191 at 4x |
| **PGO + BOLT** | Ridge Racer 2 | CPU per field −3.7% / −6.4% Linux, −2.5% / −3.0% Windows (PGO only), −1.6% / −0.8% arm64 |

*Section 06 · PlayStation 2*

## PlayStation 2

On PS2 the vector units and the graphics path dominate. The PS2 front end of the Nimbus Lifter makes every opt-in prove that, when absent, its output is unchanged byte for byte.

| Lever | Game | Measured |
|---|---|---|
| **Lift-time folds** — VU0 macro and MMI ops inline, FlushCache inline, whitelisted syscalls without resume labels | Infinite World | 81.45 → 62.35 ms per fight frame, digests identical |
| **Native VU1 generator** — `vu1native.py`, branch-free SIMD flags | Infinite World | Worker 5,619 → 1,087 ms per 300 frames; boot to fight 424 → 129 s |
| **VU0 hand natives** — `lift.py --hand` | Tenkaichi 3 | 28 routines 4.00% → 1.00% of samples; EE thread −18%; RP5 transform 87.79 → 22.89 ns |
| **VU1 fast form** — `vu1native.py --fast` with `vu1_fast.h` | Tenkaichi 3 | VU1 thread 27.5% → 11.7% of a core; RP5 per run 964 → 391 ns |
| **Spin skip** — `lift.py --spin-skip HEAD:BRANCH` | Yu Yu Hakusho | Fight path wall time 223 → 101 s; digest series 130 / 130 equal |
| **PGO + BOLT** | Tenkaichi 3 on RP5 | 4.695 / 4.654 → 4.613 (PGO) → 4.645 / 4.667 ms (BOLT): no measurable gain, the device is GPU-limited |

> **How PS2 levers are proven**
>
> `vu1diff.sh` checks native VU1 against the exact model (6,000 of 6,000 Infinite World runs identical). `vu1same.sh` compares bit for bit: the whole VU1 state, all data memory, every kick and trap (Tenkaichi 3 fast form: 3,000 and 9,282 runs, 0 differ). Fuzzing runs on arm64 too, and the GS packet stream of a whole fight is compared by hash. The core gate and the fight gate from chapter 3 still apply to every faster core.

*Section 07 · Hand Natives*

## Hand Natives, Proven Exact

A hand native is a human-written replacement for one hot lifted function. It is only worth writing where the profile says the time is: on Tenkaichi 3, lifted code was 7.83% of CPU time, and the best a replacement could reach was 1.87%.

**Exact on a stated region, declining elsewhere.** A native bound with `lift.py --hand` returns 1 when it ran and 0 when it declined; on 0 the lifted twin runs. So a native can cover the common case only and still never be wrong.

**The difference test.** `hy_diff` runs native and lifted side by side and compares all 1,312 context bytes and every touched memory page bit for bit, with untouched pages made inaccessible. GameCube rewrites run 2,000 cases at two seeds; `f32bits` was tested on all 232 inputs.

**Prove the test can fail.** `hy_diff_proof.sh` compiles deliberately wrong variants of a native and checks that the difference test catches them. A test that has never failed proves nothing.

**Prove it is opt-in.** `hy_regress.sh` relifts the released games and compares their source hashes, so adding a native to one game provably changes no other game's output.

*Section 08 · Last Rungs*

## PGO and BOLT, Last

PGO teaches the compiler which paths are hot; BOLT lays the finished binary out by measured use. Both are tied to the exact code they were trained on, so they come after everything else is frozen.

**PGO with pinned digests.** ```bash
pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE TOOLS   # -> core.profdata + PGO.txt
pgo_core.sh build SPLITDIR core.profdata OUTDIR -O2
```

Every training run must reproduce its expected digest, or training stops. The build deletes the core if the compiler reports an out-of-date profile, a hash mismatch or a control-flow change.

**BOLT with jump tables checked.** ```bash
perf record -e cycles:u -c 2000000 -j any,u -t PID
perf2bolt -p perf-N.data -o perf-N.fdata --lite --strict=0 CORE; merge-fdata ...
jt_boundary.py CORE skip-jt.txt
llvm-bolt CORE -o GAME.so -data=perf.fdata -reorder-blocks=ext-tsp \
  -reorder-functions=cdsort -split-functions -split-all-cold -split-eh -icf=1 -skip-funcs=...
jt_boundary.py GAME.so --all   # exit 3 = a broken table: the output is refused
```

> **Proving a final core really is optimised**
>
> `core_opt.py check GAME PLATFORM CORE` reads BOLT from the core itself (its original-text section survives strip) and PGO from a record written at build time that ties this exact core to the profile that built it. Windows PE cores take PGO only. On ARM, `arm_check.py` checks computed jumps, long-branch stubs and the loader's rules after BOLT.

| Game | Step | Measured |
|---|---|---|
| Sagas (GC) | BOLT alone | −5% CPU-thread cycles; −7% with 2 MiB code pages |
| Sagas (GC) | PGO + BOLT (C17 vs C16) | Instructions −9.2% / −9.8%; laptop fps within noise; ARM replay +5.5% RG Slide, +6.5% RP5 |
| Ridge Racer 2 (PSP) | PGO on 42 runs | −3.7% / −6.4% CPU per field (Linux); BOLT 1.2% slower than PGO alone on the Slide |
| Tenkaichi 3 (PS2) | PGO + BOLT on RP5 | No measurable gain: the core is about 4.7 of 33 ms |

A flat result still ships: on handhelds the same frame for less CPU means less heat and battery, so efficiency is kept even when fps is capped.

*Section 09 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. Final cores before the architecture was settled** *(PS2 · Tenkaichi 3)* PGO and BOLT cores were signed, then found to lack per-player view hooks. Both passes, a candidate and hours of testing were thrown away. PGO and BOLT now need an explicit architecture-frozen confirmation.

- **2. A BOLT jump table into padding** *(GC · Sagas)* BOLT read an entry targeting a function's adjacent cold fragment as "end of function" and left it pointing at padding; the core crashed around field 6,040. `jt_boundary.py` now skips those functions and refuses a broken output.

- **3. BOLT broke an ARM computed jump** *(PSP · Ridge Racer 2)* The first arm64 BOLT output moved a computed-jump function. `arm_check.py` caught it; a later core passed 88 of 88 gate runs.

- **4. PGO trained on one scene** *(PSP · Gundam vs. Gundam)* Only 3.2% of functions were profiled. Retrained on an 18,400-field fight from boot: 6.1%.

- **5. A glob lost nine of ten recordings** *(GC · BOLT training)* Old builds moved and the training set silently shrank. An explicit recording manifest now stops the run if one is missing.

- **6. Sixteen hours of A/B instead of reading the code** *(PS2 · Tenkaichi 3)* Reading the renderer path found the lean path that took 2x from 97.6 to 232.6 fps. Profile first, then choose what to rewrite.

- **7. Fps quoted from menus and mismatched windows** *(Windows · 2.x)* A big number came from logo and menu stretches at a different window size. Sustained fights only, and check the framebuffer size line.

- **8. Labels re-segmented VU timing** *(PS2 · VU lane)* Entry labels added to a proven program made 5,346 of 42,671 runs differ from the exact model. Hence `vu1native.py --baseline`.

- **9. Correct on x86, wrong on ARM** *(PS2 · Tenkaichi 3)* A lane mask in the VU1 fast form lost the sticky S bit only on NEON. Fuzzing on the RP5 found it. Run every difference test on arm64 too.

- **10. The first cycle-counter pass was not exact** *(GC · Sagas)* Fall-through exits lost cycle charges and 12 RAM words differed. Sync at the end of every body, plus a static verifier.

- **11. An audio worker fought the idle skip** *(GC · Sagas)* A 4 ms mix deadline in guest time met an idle skip that covers guest time at once: 41,622 waits and −9.3% fps. The worker stays off.

- **12. A PGO core from an older lift** *(PSP · Tag Team)* It trapped in the Customize menu. One canonical lift per release, and the build refuses a stale profile.

- **13. Peak present rate mistaken for a win** *(PS2 · 1.8)* A lean shader showed 79.8 / 119.7 fps at peak while whole-run means went 60.2 → 57.1. Means of sustained windows decide.

- **14. "No pack" still ran with the pack** *(Android runner)* Settings turned a linked pack back on, so A/B arms differed. The runner now writes the pack-off switch explicitly.

*Section 10 · Bring Your Own Lifter*

## What You Can Copy Right Away

None of the guardrails in this chapter care which lifter emitted the C. Put them around any core that compiles from C and the usual speed work stops breaking games.

**The A B B A fight loop.** Uncapped, matched, interleaved and cooled, on a sustained fight, with the stats of `perf66.py`'s `timing_stats` (printed in Section 11).

**Native or decline.** The return-1-or-0 contract for hand natives, the side-by-side difference test, and the mutant proof that the test can fail.

**Digest-pinned PGO.** `pgo_core.sh`: training runs that must reproduce their digests, and a build that refuses a stale profile.

**BOLT you can trust.** `jt_boundary.py` before and after BOLT, `arm_check.py` on ARM, and `core_opt.py` to prove a final core is what it claims.

*Section 11 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Each listing is a complete Nimbus file as the released ports use it, except the `perf66.py` excerpt, which is its whole `timing_stats` function. Comments that named internal lanes, reviewers or machines were shortened; no code line was changed. Paths are relative to the tool folder or the source tree.

**Listing — 1. tools/releases/2.4/perf66.py lines 150–177 — timing_stats** (Python 3 · 26 lines)

```python
def timing_stats(ms, target):
    """Recompute the pass summary from unrounded, successive game-picture intervals."""
    n = len(ms)
    ordered = sorted(ms)
    duration = math.fsum(ms) / 1000
    # Full seconds only; count each frame at its interval's endpoint, in (start, end].
    seconds = [0] * int(duration)
    elapsed = 0.0
    budget = 1000 / target
    over = []
    for interval in ms:
        if interval > budget:
            over.append((elapsed / 1000, interval))
        elapsed += interval
        bucket = max(0, math.ceil(elapsed / 1000 - 1e-10) - 1)
        if bucket < len(seconds):
            seconds[bucket] += 1
    p99 = ordered[min(n - 1, n * 99 // 100)]  # same reciprocal-p99 low as make_race_proof.py
    fps_sorted = sorted(seconds)
    return dict(frames=n, duration_s=duration, fps_avg=n / duration,
                fps_1pct_low=1000 / p99, fps_by_second=seconds,
                fps_mean_second=(sum(seconds) / len(seconds) if seconds else 0),
                fps_p95=(fps_sorted[(len(fps_sorted) * 95 + 99) // 100 - 1] if seconds else 0),  # nearest rank
                fps_min_second=min(seconds, default=0), fps_peak=max(seconds, default=0),
                frame_ms_p50=median(ordered), frame_ms_p99=p99, frame_ms_max=ordered[-1],
                over_budget_frames=len(over)), over
```

**Listing — 2. tools/nimbus-bench/unc_fps.py — Uncapped Fps From the Host Log** (Python 3 · 26 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""unc_fps.py LOG [SECONDS]: game FPS and speed from a host log after a state load (uncapped.sh).
The PE token advances once per game frame, so tokens per wall second = game frames shown per second; speed% alone
is not comparable across emulators (an emulator may let emulated time run while it waits on its GPU thread, so its game
renders fewer frames per emulated second at high resolutions).
Prints "FPS SPEED P95 PEAK": the window's mean game fps and speed %, then the 95th percentile (nearest rank) and the
highest of its per-second game fps (one per host status line; owner 2026-10-26: every benchmark records the 95%
figure and the absolute peak with the mean)."""
import re, sys
w = float(sys.argv[2]) if len(sys.argv) > 2 else 30
on, rows = False, []
for l in open(sys.argv[1], errors='replace'):
    if l.startswith('[state] loaded'):
        on = True
    m = re.match(r'\[host\] t=([\d.]+)s emu=([\d.]+)s.* token=([0-9a-f]+)', l)
    if on and m:
        rows.append((float(m[1]), float(m[2]), int(m[3], 16)))
if len(rows) < 5:
    print('? ? ? ?'); sys.exit()
b = rows[0][0]; win = [x for x in rows if b + 3 <= x[0] <= b + 3 + w]
toks = sum((q[2] - p[2]) % 65536 for p, q in zip(win, win[1:]))
dt, de = win[-1][0] - win[0][0], win[-1][1] - win[0][1]
per_s = sorted(((q[2] - p[2]) % 65536) / (q[0] - p[0]) for p, q in zip(win, win[1:]) if q[0] > p[0])
p95 = per_s[min(len(per_s) - 1, max(0, -(-95 * len(per_s) // 100) - 1))] if per_s else 0.0
print(f'{toks / dt:.0f} {100 * de / dt:.0f} {p95:.0f} {per_s[-1] if per_s else 0:.0f}')
```

**Listing — 3. tools/nimbus-lifter-gba/agb_native_split_tu.py — Split the Core Into Units** (Python 3 · 55 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Split a generated native game module (agb_native_recomp.py --block-size N) into many translation units.

The generated file is one C file: a preamble (includes + static inline helpers), one static block function per
dispatch block, the block table, the outer dispatcher, and the program descriptor. One 60 MB translation unit is
slow to optimise; the block functions are independent, so they compile in parallel once they live in separate files.

Output: DIR/preamble.inc, DIR/blocks_<k>.c (block functions with external linkage), DIR/dispatch.c (prototypes,
table, dispatcher, descriptor), DIR/MANIFEST.txt (one C file per line, build order irrelevant). The semantics of
the generated code are unchanged; only linkage and file boundaries move. Qualification is unaffected (still none).

usage: agb_native_split_tu.py GENERATED.c OUTDIR [--blocks-per-tu N]
"""
import argparse, hashlib, os, pathlib, re, sys

BLOCK_RE = re.compile(r'^static NimbusAgbExit (\w+_block_\d+)\(')
TABLE_RE = re.compile(r'^typedef NimbusAgbExit \(\*NativeBlockDispatch\)')

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('generated'); p.add_argument('outdir'); p.add_argument('--blocks-per-tu', type=int, default=32)
    a = p.parse_args()
    if a.blocks_per_tu < 1: p.error('--blocks-per-tu must be >= 1')
    text = pathlib.Path(a.generated).read_text()
    lines = text.split('\n')
    starts = [i for i, l in enumerate(lines) if BLOCK_RE.match(l)]
    table = next((i for i, l in enumerate(lines) if TABLE_RE.match(l)), None)
    if not starts or table is None or table < starts[-1]:
        sys.exit('not a block-split generated module (no block functions / block table); regenerate with --block-size')
    preamble = lines[:starts[0]]
    names = [BLOCK_RE.match(lines[i]).group(1) for i in starts]
    bounds = starts + [table]
    out = pathlib.Path(a.outdir); out.mkdir(parents=True, exist_ok=True)
    for old in out.glob('blocks_*.c'): old.unlink()
    (out / 'preamble.inc').write_text('\n'.join(preamble) + '\n')
    files = []
    for k in range(0, len(starts), a.blocks_per_tu):
        chunk = range(k, min(k + a.blocks_per_tu, len(starts)))
        body = ['#include "preamble.inc"']
        for j in chunk:
            fn = lines[bounds[j]:bounds[j + 1]]
            fn[0] = fn[0][len('static '):]  # external linkage so dispatch.c can reference it
            body.extend(fn)
        name = f'blocks_{k // a.blocks_per_tu:03d}.c'
        (out / name).write_text('\n'.join(body) + '\n'); files.append(name)
    dispatch = ['#include "preamble.inc"'] + [f'NimbusAgbExit {n}(NimbusAgbCpu*,const NimbusAgbCpuHost*,uint64_t*);' for n in names] + lines[table:]
    (out / 'dispatch.c').write_text('\n'.join(dispatch)); files.append('dispatch.c')
    (out / 'MANIFEST.txt').write_text('\n'.join(files) + '\n')
    digest = hashlib.sha256(text.encode()).hexdigest()
    (out / 'SOURCE.sha256').write_text(f'{digest}  {os.path.basename(a.generated)}\n')
    print(f'{len(starts)} block functions -> {len(files) - 1} block TUs + dispatch.c in {out} (source sha256 {digest[:16]})')

if __name__ == '__main__':
    main()
```

**Listing — 4. games/SLUS21678/natives/vu1/vu1_fast.h — VU1 Fast-Form Helpers** (C · 122 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// vu1_fast.h (Nimbus 2.1): helpers for the Budokai Tenkaichi 3 (SLUS-21678) VU1 programs that tools/nimbus-lifter-ps2/vu1native.py
// generates with its BT3-only opt-in `--fast DIR`. The generated vu1_native_common.h includes it after ps2_vu1_native.h; no other game's
// programs ever include it, so Infinite World and Super DBZ are untouched. Every helper has the same result bit for bit as the reference
// helper it replaces (ps2_vu1_native.h) on every input the VU1 can see, floats are PS2 bit patterns, there is no FMA and no host-specific
// float op: only the vector extensions the reference already uses plus the one SSE2 / NEON conversion each platform has. What differs from
// the reference is when work is done, never what is stored:
//
// 1. Lazy MAC / STATUS. The reference computes nmac = vn_mac(result, raw, dest) and nst = vn_status_of(nmac, nst) at every FMAC-class op.
//    None of the nine BT3 programs reads MAC or STATUS (no FMEQ / FMAND / FMOR / FSEQ / FSSET / FSAND / FSOR; the generator checks that
//    and refuses the lazy form otherwise), so the two registers matter only as the state the run leaves behind, and at every exit
//    (promote(all) + VN_EXIT) that state is
//        mac    = vn_mac of the LAST FMAC-class op the run executed, or the entry value when none ran
//        status = (entry & 0xFF0) | st(last) | (OR over every executed op of st(op)) << 6, or the entry value when none ran
//    (vn_status_of: low four bits replaced by this op's st, bits 6..9 are the sticky copy and only ever gain bits, bits 4, 5, 10, 11 are
//    never touched by an FMAC op; st(m) has one bit per MAC nibble that is non-zero: Z, S, U, O; vn_mac never sets U).
//    So only the last op's result and dest are kept (free: a register rename) and the sticky OR is kept as per-lane accumulators.
//    Two forms, picked per run by the wrapper from the entry STATUS:
//      F  tracks Z (result is +-0), S (sign bit of the result) and O (raw result is Inf / NaN), each over the op's dest lanes: exact for any entry STATUS.
//      O  tracks O only: exact when the entry STATUS already has the sticky Z and S bits (STATUS & 0xC0 == 0xC0), because OR-ing a bit that is
//         already set changes nothing. In a real run that is every run after the first FMAC op of the process.
//    O additionally skips the O bit of an op whose result feeds the next pair's accumulate op on the same four lanes (see VL_OP_L).
//    Trap exits (a loud trap: the machine stops) store the latest rather than the last promoted flags; no run of the game traps.
// 2. Vector forms of FTOI / ITOF / CLIPW (the reference converts lane by lane through a stack array: a store-forwarding stall each).
// 3. Range compare for the dispatcher (vl_covered): the reference counts matching pairs one by one with no early exit.
#pragma once
#include "ps2_vu1_native.h"
#include <string.h>

/* ---------------------------------------------------------------- lazy MAC / STATUS */
VN_INL v4u vl_dm(unsigned dest) { v4u m = { dest & 8 ? ~0u : 0u, dest & 4 ? ~0u : 0u, dest & 2 ? ~0u : 0u, dest & 1 ? ~0u : 0u }; return m; }   /* dest bit 8 = lane 0 (x) */
#define VL_DECL() v4f lmu_ = { 0.0f, 0.0f, 0.0f, 0.0f }, lmr_ = { 0.0f, 0.0f, 0.0f, 0.0f }; uint32_t ldm_ = 0, lhave_ = 0; \
  v4u lz_ = { 0, 0, 0, 0 }, ls_ = { 0, 0, 0, 0 }, lo_ = { 0, 0, 0, 0 }
/* the last op: result (for Z / S), raw result (for O), dest */
#define VL_LAST(UT, UR, DEST) lmu_ = (UT); lmr_ = (UR); ldm_ = (DEST); lhave_ = 1
/* F: every op contributes Z, S, O */
#define VL_OP_F(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lz_ |= (v4u)(((v4u)ut_ & 0x7FFFFFFFu) == 0u) & dm_; ls_ |= (v4u)ut_ & dm_; lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* O: every op contributes O only (Z and S are already sticky in the entry STATUS) */
#define VL_OP_O(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* L: the op contributes no O of its own. Used only for an op that writes ACC on all four lanes and is followed, in the next pair, by an op that reads ACC
 * and writes all four lanes (madda / madd / msuba / msub families): lane k of that op's result is acc[k] +- x[k] * y[k] (or the same sum with the product
 * folded), and a sum or difference with an Inf or NaN operand is Inf or NaN whatever the other operand is (Inf + finite = Inf, Inf + Inf = Inf, Inf - Inf = NaN,
 * NaN stays NaN), so an Inf / NaN lane in this op's result is an Inf / NaN lane in the next op's result, which sets the same O bit. With VN_SATURATE = 1 the
 * stored ACC would be folded to Fmax and the argument would fail, so there the op tracks O like any other. */
#if VN_SATURATE
#define VL_OP_L VL_OP_O
#else
#define VL_OP_L(UT, UR, DEST) do { VL_LAST(UT, UR, DEST); } while (0)
#endif
VN_INL uint32_t vl_mac(v4f mu, v4f mr, uint32_t dm, uint32_t have, uint32_t mac_in) { return have ? vn_mac(mu, mr, dm) : mac_in; }
VN_INL uint32_t vl_st(uint32_t m) { return (m & 0x000Fu ? 1u : 0u) | (m & 0x00F0u ? 2u : 0u) | (m & 0x0F00u ? 4u : 0u) | (m & 0xF000u ? 8u : 0u); }   /* the st of vn_status_of */
VN_INL uint32_t vl_status_f(uint32_t mac_last, uint32_t have, v4u z, v4u s, v4u o, uint32_t status_in) {
  /* VN_MASK4 needs lanes that are all ones or all zeros (arm64: it adds the bits 1, 2, 4, 8 of the lanes; x86 movmskps takes the sign bits): z and o are such masks, s holds raw result words
   * ORed together, so make its sign bits a mask first (found by the arm64 run of the harness: the S sticky bit was lost there) */
  uint32_t st_all = (VN_MASK4(z) ? 1u : 0u) | (VN_MASK4((v4u)((v4i)s < 0)) ? 2u : 0u) | (VN_MASK4(o) ? 8u : 0u);
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
VN_INL uint32_t vl_status_o(uint32_t mac_last, uint32_t have, v4u o, uint32_t status_in) {
  uint32_t st_all = VN_MASK4(o) ? 8u : 0u;   /* Z and S sticky bits are in status_in already */
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
#define VL_FINISH_F() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_f(ml_, lhave_, lz_, ls_, lo_, status); }
#define VL_FINISH_O() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_o(ml_, lhave_, lo_, status); }
#define VL_STICKY_OK(V) (((V)->r.status & 0xC0u) == 0xC0u)

/* ---------------------------------------------------------------- vector FTOI / ITOF / CLIPW */
#if defined(__SSE2__)
#include <emmintrin.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)_mm_cvttps_epi32((__m128)x); }          /* truncate; out of range or NaN: 0x80000000 */
#elif defined(__aarch64__)
#include <arm_neon.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)vcvtq_s32_f32((float32x4_t)x); }        /* truncate, saturating, NaN: 0 */
#else
VN_INL v4i vl_cvtt(v4f x) { v4i r; for (int k = 0; k < 4; k++) r[k] = (int32_t)x[k]; return r; }
#endif
/* vn_ftoi: x = src * sc; per lane: x >= 2^31 -> 0x7FFFFFFF, x <= -2^31 -> 0x80000000, otherwise the platform's scalar (int32_t)x (x86 cvttss2si, arm64 fcvtzs: the
 * same instruction family as the vector conversion, so NaN and the saturation of the platform agree lane by lane). 2147483647.0f is 2^31 as a float.
 * NaN note: the reference writes that last conversion as a C cast, whose value for a NaN lane is poison to the compiler, so what the reference's optimised code does with
 * a NaN FTOI input depends on the optimisation of the surrounding program (found by fuzzing: one case differed between the reference and its own literal twin, in a mode that
 * is not the VU1 thread's). This version always gives the hardware conversion (x86 0x80000000, arm64 0). No real program feeds a NaN to FTOI: a NaN needs an
 * Inf operand, or an integer bit pattern read as a float, and the BT3 programs do neither. */
#ifdef VL_NAN_CHECK   /* test builds only (tests/vu1bench.c): count FTOI inputs that are NaN, the one place where the reference's own result depends on the compiler (see the NaN note below) */
extern long vl_nan_ftoi;
#define VL_NAN_NOTE(X) do { v4i nn_ = (v4i)((X) != (X)); if (nn_[0] | nn_[1] | nn_[2] | nn_[3]) vl_nan_ftoi++; } while (0)
#else
#define VL_NAN_NOTE(X) do { } while (0)
#endif
VN_INL v4f vl_ftoi(v4f src, float sc) {
  v4f x = src * sc; VL_NAN_NOTE(x); v4i r = vl_cvtt(x); v4i big = (v4i)(x >= 2147483648.0f);
  r = (big & 0x7FFFFFFF) | (~big & r);
  return (v4f)r;
}
/* vn_itof: per lane (float)(int32_t) * sc; the vector conversion rounds in the current FP mode exactly like the scalar one */
VN_INL v4f vl_itof(v4f src, float sc) { v4i s = (v4i)src; v4f c = __builtin_convertvector(s, v4f); return c * sc; }
/* vn_clipw: the six clip bits (x > |w|, x < -|w|, y > |w|, y < -|w|, z > |w|, z < -|w|), bit 0 first; compares are ordered (NaN: false) like the scalar ones */
VN_INL uint32_t vl_clipw(v4f fs, float w) {
  v4f wv = vn_splat(fabsf(w)); v4f nw = -wv;
  v4i gt = (v4i)(fs > wv), lt = (v4i)(fs < nw);
  v4i lo = __builtin_shufflevector(gt, lt, 0, 4, 1, 5), hi = __builtin_shufflevector(gt, lt, 2, 6, 3, 7);
  return VN_MASK4(lo) | ((VN_MASK4(hi) & 3u) << 4);
}

/* ---------------------------------------------------------------- dispatcher: is the compiled program still in micro memory? */
/* A program is a list of ranges of consecutive pairs (words equal to the compiled ones) and a short list of single pairs compared under a mask (runtime
 * patched branch immediates; none in the BT3 programs). Same truth value as the reference's vn_coverage(...) == n, with an early exit. */
typedef struct VnRange { uint32_t pc, len; const uint64_t* raw; } VnRange;
typedef struct VnMasked { uint32_t pc; uint64_t raw, msk; } VnMasked;
VN_INL int vl_covered(const uint8_t* I, const VnRange* r, uint32_t nr, const VnMasked* mk, uint32_t nm) {
  for (uint32_t i = 0; i < nr; i++) if (memcmp(I + 8u * r[i].pc, r[i].raw, 8u * r[i].len)) return 0;
  for (uint32_t i = 0; i < nm; i++) { uint64_t w; memcpy(&w, I + 8u * mk[i].pc, 8); if ((w ^ mk[i].raw) & mk[i].msk) return 0; }
  return 1;
}

/* ---------------------------------------------------------------- exactness domain (added after the arm64 and -O0 runs)
 * Against the reference set built with the same compiler and flags the results are bit for bit equal for every run the game makes (12,282 recorded demo-fight runs, the digest
 * runs over the whole fight) and for all fuzz cases whose operands are finite normal numbers. Built at -O0, where every helper runs as written and nothing is folded, the two sets
 * are equal for ALL fuzz cases, Inf / NaN / denormal words and NaN payloads included. With optimisation on, the reference is not stable against its own other compiles for those
 * operands (x * 1.0f folds to x and skips the FTZ / DAZ flush of a denormal; the payload and sign of a NaN follow the operand order the register allocator picked; FTOI of a NaN is
 * a poison C cast), and the fast set differs from the reference in cases of the same kind. A change here is tested with tests/vu1bench.c: check on the real records, fuzzf and
 * fuzz at the shipped level and at -O0 (tests/mkrefdef.sh makes the reference for the -O0 comparison of the NaN-into-FTOI cases). */
```

**Listing — 5. tools/ps2hy/hy_diff_proof.sh — Prove the Difference Test Can Fail** (Bash · 20 lines)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# hy_diff_proof.sh LIFTDIR ADDR "MUTANTS" [hy_diff args...]   (Nimbus 2.1; dev check)
# The mutation check of the EE difference test: the native bound at ADDR in LIFTDIR (a lift made with --hand) is built once as written
# (HY_MUTANT=0: hy_diff must find no difference) and once per number in MUTANTS (-DHY_MUTANT=n: a deliberately wrong variant compiled
# from the same file; hy_diff must find a difference). The proof natives under games/SLUS21678/natives/proof/ carry such variants.
# Prints one line per build and "hy_diff proof: PASS" only if the exact form passes and every variant is caught. env as hy_diff.sh.
set -uo pipefail
H=$(cd "$(dirname "$0")" && pwd)
L=$1; A=$2; MUT=$3; shift 3
ok=1
out=$(XDEF=-DHY_MUTANT=0 bash "$H/hy_diff.sh" "$L" --fn "$A" "$@" 2>&1); rc=$?
line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//'); capl=$(echo "$out" | grep -m1 'captured .* records' | sed 's/^ *//')
if [ $rc -eq 0 ]; then echo "exact $A: PASS ($line; $capl)"; else echo "exact $A: FAIL rc=$rc ($line; $capl)"; echo "$out" | grep -m3 '^DIFF'; ok=0; fi
for n in $MUT; do
  out=$(XDEF=-DHY_MUTANT=$n bash "$H/hy_diff.sh" "$L" --fn "$A" --verbose 1 "$@" 2>&1); rc=$?
  first=$(echo "$out" | grep -m1 '^DIFF\|breaks contract R3' | cut -c1-170); line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//' | cut -c1-120)
  if [ $rc -eq 1 ]; then echo "mutant $n: CAUGHT ($first) [$line]"; else echo "mutant $n: NOT CAUGHT rc=$rc [$line]"; ok=0; fi
done
if [ $ok = 1 ]; then echo "hy_diff proof: PASS"; exit 0; else echo "hy_diff proof: FAIL"; exit 1; fi
```

**Listing — 6. tools/nimbus-lifter-psp/pgo_core.sh — Digest-Pinned PGO** (Bash · 91 lines)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# PGO build of the lifted core (Nimbus 1.6; see games/ULUS10537 notes). Bit-exactness: PGO only changes
# layout/inlining/branch decisions; the C semantics are fixed by determinism.flags (-ffp-contract=off ...), and the three
# script digests were checked identical on x86-64 Linux, Windows (llvm-mingw), RP5 and RG Slide (arm64, NDK r29 clang 21
# reading this LLVM-20 profile).
#
# usage: pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE PSP_TOOLS_DIR   -> WORKDIR/core.profdata (+ PGO.txt: sha256, inputs, digests)
#        pgo_core.sh build SPLITDIR PROFDATA OUTDIR [OPT=-O2]           -> OUTDIR/<SONAME> (build_lifted.sh with -fprofile-use)
# env:   CC (training build: a host-native clang, default clang-20; build: any clang >= the profile's LLVM version), PROFDATA_TOOL
#        (llvm-profdata-20), PGO_CUSTOMIZE_SEED/_INPUT/_DIGEST (train: optional Customize run, see below), NIMBUS_PSP_INCLUDE (runtime/nimbus-cpu-psp/include, as build_lifted.sh), JOBS, SONAME, LINKX (as build_lifted.sh).
#        PGO_HOST_ARGS (train, 2.0): host arguments used INSTEAD of `--exe EXE` in every training run, split on spaces, e.g. Ridge Racer 2:
#        PGO_HOST_ARGS="--exe-from-iso --rtc-base fixed" (pass any word as EXE; set the audio component path for a game that needs it
#        and give each PGO_RUNS line its SEED_DIR). Unset = `--exe EXE`, the Tag Team path, unchanged.
# The profile is a build input: keep it next to the release inputs and record its sha256 with the core's.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
# 2.0: the core name follows GAME_ID the way build_lifted.sh does (default ULUS10537 = libpsp_ulus10537.so); both are exported so the
# build_lifted.sh calls below name the core and pick the seeds the same way. Another game must bring its own training runs (PGO_RUNS).
GAME_ID=${GAME_ID:-ULUS10537}; : "${SONAME:=libpsp_$(echo "$GAME_ID" | tr 'A-Z' 'a-z').so}"; export GAME_ID SONAME
mode=${1:?usage: pgo_core.sh train|build ...}; shift
case $mode in
train)
  S=$1; W=$2; HOST=$3; ISO=$4; EXE=$5; P=$6; mkdir -p "$W/raw"; rm -f "$W"/raw/*.profraw
  LINKX="${LINKX:-} -fprofile-instr-generate" bash "$HERE/build_lifted.sh" "$S" "-O2 -fprofile-instr-generate" "$W/gen" >/dev/null
  grep -q "link rc=0" "$W/gen/summary.txt" || { echo "pgo_core.sh: instrumented build failed ($W/gen/summary.txt)" >&2; exit 1; }
  : > "$W/PGO.txt"
  # 1.7: PGO_RUNS=FILE replaces the three Tag Team runs: one run per line "NAME FIELDS INPUT EXPECTED_DIGEST [SEED_DIR]" (INPUT relative to
  # PSP_TOOLS_DIR unless absolute; SEED_DIR = memory-stick contents copied into the run's stick; '#' lines ignored). Unset = Tag Team's runs.
  RUNS=("menu 2600 input-bootosk.txt 2297b5616024567b" "1v1 8200 input-battle.txt 91a20992e46d3591" "2v2 8300 input-battle-2v2.txt 2fa01a2b2e630162")
  if [ -n "${PGO_RUNS:-}" ]; then RUNS=(); while read -r l; do case "$l" in ""|\#*) continue;; esac; RUNS+=("$l"); done < "$PGO_RUNS"; fi
  [ -n "${PGO_RUNS:-}" ] || [ "$GAME_ID" = ULUS10537 ] || { echo "pgo_core.sh: GAME_ID $GAME_ID needs its own training runs (PGO_RUNS); the default runs are Tag Team's" >&2; exit 1; }
  HARGS=(--exe "$EXE"); if [ -n "${PGO_HOST_ARGS:-}" ]; then read -r -a HARGS <<< "$PGO_HOST_ARGS"; fi   # 2.0: see PGO_HOST_ARGS above
  for t in "${RUNS[@]}"; do
    set -- $t; rm -rf "$W/ms"; [ -n "${5:-}" ] && cp -r "$5" "$W/ms"
    case "$3" in /*) IN=$3;; *) IN=$P/$3;; esac
    LLVM_PROFILE_FILE="$W/raw/$1-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$2" --log "$W/train-$1.log" --input "$IN" >/dev/null 2>&1
    d=$(grep -m1 "final digest" "$W/train-$1.log" | awk '{print $3}')
    echo "train $1 fields $2 input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16)${5:+ seed $(basename "$5")} digest $d (expected $4)" | tee -a "$W/PGO.txt"
    [ "$d" = "$4" ] || { echo "pgo_core.sh: training run $1 digest mismatch" >&2; exit 1; }
  done
  rm -rf "$W/ms"
  # Optional 4th training run = the MODES-A Customize script on the unlocked save (the path run5 trapped in).
  # PGO_CUSTOMIZE_SEED = save dir holding PSP/SAVEDATA/ULUS10537 (copied into the run's memory stick); PGO_CUSTOMIZE_INPUT (default
  # $P/inputs/modes-customize.txt, stop field = its '# END n' line); PGO_CUSTOMIZE_DIGEST = expected final digest (optional).
  # The run must stop by FIELD at END with 0 LOUD TRAP lines, else training fails.
  if [ -n "${PGO_CUSTOMIZE_SEED:-}" ]; then
    IN=${PGO_CUSTOMIZE_INPUT:-$P/inputs/modes-customize.txt}; END=$(sed -n 's/^# END //p' "$IN"); want=${PGO_CUSTOMIZE_DIGEST:-}
    [ -n "$END" ] && [ -d "$PGO_CUSTOMIZE_SEED/PSP/SAVEDATA" ] || { echo "pgo_core.sh: customize run needs '# END n' in $IN and PSP/SAVEDATA in $PGO_CUSTOMIZE_SEED" >&2; exit 1; }
    rm -rf "$W/ms"; cp -r "$PGO_CUSTOMIZE_SEED" "$W/ms"
    LLVM_PROFILE_FILE="$W/raw/customize-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$END" --log "$W/train-customize.log" --input "$IN" >/dev/null 2>&1 || true
    d=$(grep -m1 "final digest" "$W/train-customize.log" | awk '{print $3}'); tr=$(grep -c "LOUD TRAP" "$W/train-customize.log" || true)
    echo "train customize fields $END input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16) digest $d (expected ${want:-not pinned}) traps $tr" | tee -a "$W/PGO.txt"
    grep -q "^stop: FIELD after field $END " "$W/train-customize.log" || { echo "pgo_core.sh: customize training run did not reach field $END" >&2; exit 1; }
    [ "$tr" = 0 ] || { echo "pgo_core.sh: customize training run hit $tr LOUD TRAP line(s)" >&2; exit 1; }
    [ -z "$want" ] || [ "$d" = "$want" ] || { echo "pgo_core.sh: customize training run digest mismatch" >&2; exit 1; }
    rm -rf "$W/ms"
  fi
  ${PROFDATA_TOOL:-llvm-profdata-20} merge -o "$W/core.profdata" "$W"/raw/*.profraw
  { echo "split SOURCE.sha256: $(head -1 "$S/SOURCE.sha256" 2>/dev/null)"; echo "profdata sha256: $(sha256sum "$W/core.profdata" | cut -d' ' -f1)"; echo "tool: $(${PROFDATA_TOOL:-llvm-profdata-20} --version | grep -m1 version)"; } | tee -a "$W/PGO.txt" ;;
build)
  S=$1; PD=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); O=$3; OPT=${4:--O2}
  # F3 (fixa3c): the profile must have been trained on THIS split. PGO.txt (written by 'train', next to the profile or named by PGO_TXT)
  # records the split SOURCE.sha256 and the profdata sha256; any mismatch refuses the build (a stale profile must never apply silently).
  [ -f "$S/SOURCE.sha256" ] || { echo "pgo_core.sh: $S/SOURCE.sha256 missing (split with split_tu.py)" >&2; exit 1; }
  want=$(cut -d' ' -f1 "$S/SOURCE.sha256" | head -1); pdsha=$(sha256sum "$PD" | cut -d' ' -f1); PT=""
  for c in ${PGO_TXT:-} "$(dirname "$PD")"/PGO.txt "$(dirname "$PD")"/PGO-*.txt; do
    [ -f "$c" ] && grep -q "^profdata sha256: $pdsha" "$c" && { PT=$c; break; }
  done
  [ -n "$PT" ] || { echo "pgo_core.sh: no PGO*.txt next to $PD (or PGO_TXT) records profdata sha256 $pdsha: refusing an unrecorded profile" >&2; exit 1; }
  got=$(sed -n 's/^split SOURCE.sha256: \([0-9A-Za-z]*\).*/\1/p' "$PT" | tail -1)
  [ "$got" = "$want" ] || { echo "pgo_core.sh: STALE PROFILE: $PT was trained on split source ${got:-?}, this split is $want. Re-run 'pgo_core.sh train' on this split (or ship -O2 without PGO)." >&2; exit 1; }
  echo "pgo_core.sh: profile $(basename "$PD") ($pdsha) matches split SOURCE.sha256 $want"
  # no -Wno-profile-* here: out-of-date warnings are collected below and fail the build; 'unprofiled' (no data for a file) is only counted.
  bash "$HERE/build_lifted.sh" "$S" "$OPT -fprofile-use=$PD" "$O"
  cat "$O/summary.txt"
  if [ -s "$O/compile-errors.txt" ]; then
    echo "pgo_core.sh: compiler messages in $O/compile-errors.txt" >&2; head -5 "$O/compile-errors.txt" >&2
    if grep -qE "profile-instr-out-of-date|hash mismatch|Function control flow change" "$O/compile-errors.txt"; then
      echo "pgo_core.sh: out-of-date profile data detected; removing the core" >&2; rm -f "$O/$SONAME"; exit 1
    fi
    echo "unprofiled/other compiler messages: $(grep -c "profile-instr-unprofiled" "$O/compile-errors.txt" || true) unprofiled" >> "$O/summary.txt"
  fi
  echo "profdata sha256 $pdsha" >> "$O/summary.txt"
  # The profile is a build input: record it next to the core with the split and seed hashes
  echo "profdata sha256 $pdsha (trained on split $want, record $(basename "$PT") sha256 $(sha256sum "$PT" | cut -d' ' -f1))" >> "$O/CORE-PROVENANCE.txt"
  echo "split SOURCE.sha256 $want" >> "$O/summary.txt" ;;
*) echo "usage: pgo_core.sh train|build ..." >&2; exit 2;;
esac
```

**Listing — 7. tools/nimbus-bolt/jt_boundary.py — BOLT Jump-Table Check** (Python 3 · 95 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""jt_boundary.py CORE.so [OUT.txt]: find the functions a BOLT run would break through a jump-table entry that targets
the boundary between a function and its compiler-split .cold fragment.

The bug (found 2026-10-26, frozen C17B crash in hy_80095318): when foo.cold starts exactly where foo ends and a jump
table entry targets foo.cold's first block, llvm-bolt (LLVM 20) reads the entry as "foo + size" (one past foo's end,
which it accepts as a __builtin_unreachable target) and keeps it there when it moves foo.cold. In the output the
entry points at the padding after foo's last instruction; execution slides into the next function, whose ret pops
foo's alignment slot and re-enters foo with a garbage argument (C17B: hy_80095318 case 6, the owner's 04:45 crash).

Only a dispatch in foo's hot part is affected (a dispatch inside foo.cold sees the address as its own start).
Input of BOLT: AT-RISK = an entry equal to foo's end that is the start of foo.cold right after it; pass those names to
llvm-bolt -skip-funcs (OUT.txt lists them). Output of BOLT (--all: every split function): BROKEN = an entry equal to
foo's end where no fragment of foo starts (padding); exit status 3. Default scope: functions whose .cold is adjacent."""
import bisect, re, struct, subprocess, sys
ARGS = [a for a in sys.argv[1:] if not a.startswith('--')]   # flags (--all, --warn) are not file names
CORE = ARGS[0]; OUT = ARGS[1] if len(ARGS) > 1 else None
nm = subprocess.run(['nm', '-S', '--defined-only', CORE], capture_output=True, text=True).stdout
syms = {}; frags = {}
for l in nm.splitlines():
    f = l.split()
    if len(f) == 4 and f[2] in 'tTwW':
        syms[f[3]] = (int(f[0], 16), int(f[1], 16))
# a fragment's function: the name without its .cold part - foo.cold, BOLT's foo.cold.0 and foo.cold.cold.0, and GCC-built
# libraries' foo.part.0.cold (2026-10-27, the renderer's system zstd: the first dot is not where the function name ends)
base_of = lambda n: re.sub(r'\.cold(\..*)?$', '', n)
for n, (a, z) in syms.items():  # every text fragment of a function
    frags.setdefault(base_of(n), []).append((a, z))
pairs = [n for n in syms if not n.endswith('.cold') and n + '.cold' in syms]
adjacent = [n for n in pairs if syms[n][0] + syms[n][1] == syms[n + '.cold'][0]]
check = adjacent if '--all' not in sys.argv else pairs
ph = subprocess.run(['readelf', '-lW', CORE], capture_output=True, text=True).stdout
segs = [(int(f[2], 16), int(f[1], 16), int(f[4], 16)) for f in (l.split() for l in ph.splitlines()) if f and f[0] == 'LOAD']
blob = open(CORE, 'rb').read()
def rd32(va):
    for v, o, fs in segs:
        if v <= va and va + 4 <= v + fs: return struct.unpack_from('<i', blob, o + va - v)[0]
    return None
names = check + [n + '.cold' for n in check]
risk = set(); broken = set(); tables = 0; bad_total = 0
for k in range(0, len(names), 400):
    chunk = names[k:k + 400]
    dis = subprocess.run(['llvm-objdump-20', '-d', '--no-show-raw-insn', '--disassemble-symbols=' + ','.join(chunk), CORE],
                         capture_output=True, text=True).stdout
    cur = None; win = []
    for line in dis.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m: cur = m.group(1); win = []; continue
        if cur is None or ':' not in line: continue
        try: at = int(line.split(':', 1)[0], 16)
        except ValueError: continue
        if not (syms[cur][0] <= at < syms[cur][0] + syms[cur][1]): continue  # past the symbol: unlabeled code
        ins = line.split(':', 1)[1].strip()
        win.append(ins); win = win[-12:]
        if not re.match(r'jmpq?\s+\*%r', ins): continue
        lea = next((w for w in reversed(win) if re.match(r'leaq?\s+-?0x[0-9a-f]+\(%rip\)', w) and '#' in w), None)
        if not lea or not any(w.startswith('movslq') for w in win): continue
        T = int(lea.split('#')[1].split()[0], 16)
        cmp = next((w for w in reversed(win) if re.match(r'cmp[lq]?\s+\$0x[0-9a-f]+,', w)), None)
        n = int(re.match(r'cmp[lq]?\s+\$(0x[0-9a-f]+)', cmp).group(1), 16) + 1 if cmp else 64
        base = base_of(cur)
        hs, hz = syms[base]; cs, cz = syms[base + '.cold']
        fr = frags.get(base, [])
        inside = lambda t: any(a <= t < a + z for a, z in fr)
        starts = {a for a, z in fr}
        ents = []
        for i in range(n):
            r = rd32(T + 4 * i)
            if r is None: break
            ents.append(T + r)
        if not cmp:  # no bound found: keep the entries that stay inside the function's fragments
            ents = [t for t in ents if inside(t) or t in {a + z for a, z in fr}] or ents[:1]
        # broken / at risk: the entry is a fragment's end (one past its last byte) - in a BOLT input that is the start of
        # an adjacent .cold (BOLT will misread it), in a BOLT output it is padding - or it is in no fragment at all
        # Only a dispatch in the hot part is affected: decoding foo, BOLT reads an entry equal to foo's end as "past the
        # end". A dispatch inside foo.cold sees the same address as its own start and is handled right (C17B
        # func_801D88E0 entry 19). "outside" entries (no fragment of foo) are listed as warnings: in the cores seen so
        # far they are the same before and after BOLT (bound guesses or shared code), so they are not BOLT damage.
        bad = [(i, t) for i, t in enumerate(ents) if t == hs + hz and cur == base]
        out = [(i, t) for i, t in enumerate(ents) if not inside(t) and t != hs + hz]
        tables += 1
        if bad:
            pad = [(i, t) for i, t in bad if t not in starts]
            if pad: broken.add(base)
            else: risk.add(base)
            bad_total += len(bad)
            print('%s %s table %#x entries %d: %s' % ('BROKEN' if pad else 'AT-RISK', base, T, len(ents), ', '.join(
                '#%d->%#x (= end of %s%s)' % (i, t, base, ': padding' if t not in starts else ', start of its .cold') for i, t in bad)))
        if out and '--warn' in sys.argv:
            print('warn %s table %#x: %d of %d entries in no fragment of %s' % (base, T, len(out), len(ents), base))
print('%s: %d split functions, %d with the .cold right after the hot part; %d jump tables checked; %d AT-RISK, %d BROKEN'
      % (CORE, len(pairs), len(adjacent), tables, len(risk), len(broken)))
if OUT: open(OUT, 'w').write(''.join(n + '\n' for n in sorted(risk | broken)))
sys.exit(3 if broken else 0)
```

**Listing — 8. tools/releases/2.2/core_opt.py — Prove a Core Is PGO + BOLT** (Python 3 · 77 lines)

```python
#!/usr/bin/env python3
"""Owner order 2026-11-09: a final build fails if its PS2 Linux or Android core is not both PGO'd and BOLTed.
BOLT is read from the core itself (.bolt.org.text survives strip). PGO leaves nothing in the file, so it is proven by a
record written at build time that ties this exact core (after strip and redact) to the profile that built it.
  core_opt.py record GAME PLATFORM CORE --profdata FILE [--pgo-txt FILE] [--note TEXT]
  core_opt.py check GAME PLATFORM CORE
2.0 (owner order 2026-11-10 "pgo and bolt linux and android, pgo windows"): the Ridge Racer 2 core (UCES00422) is checked the same
way on linux and android (PGO record + BOLT in the file). Its Windows core is a PE, which BOLT cannot process: there the proof is the PGO
record alone (<GAME>-windows-pgo.txt) for a core that carries no profiling runtime. A PSP core's record also names the lift it was trained
on and its training runs (--pgo-txt = the PGO.txt that tools/nimbus-lifter-psp/pgo_core.sh train wrote next to the profile)."""
import argparse, hashlib, os, struct, subprocess, sys, time
from pathlib import Path

PROOF = Path(os.environ.get('NIMBUS_BUILDS_PROOF') or Path.home() / 'nimbus-builds-proof')
PS2_GAMES = ('SLUS21842', 'SLUS21442', 'SLUS21678', 'SLES55605')
PLATFORMS = ('linux', 'android')
PSP_GAMES = ('UCES00422',)                  # PSP cores with a PGO + BOLT order; their records need --pgo-txt
PGO_ONLY = {'windows': PSP_GAMES}           # platform -> games whose core there is PGO without BOLT (PE)
TRAINING_RUNS = {'UCES00422': 42}           # the 21 tracks, normal and reverse

def fail(msg):
    print(msg); sys.exit(1)
def sections(d):
    if d[:6] != b'\x7fELF\x02\x01': fail('not a 64-bit little-endian ELF core')
    off = struct.unpack_from('<Q', d, 40)[0]; es, n, sx = struct.unpack_from('<HHH', d, 58)
    if not n or sx >= n or off + es * n > len(d): fail('core has no section table')
    so = struct.unpack_from('<Q', d, off + sx * es + 24)[0]; names = []
    for i in range(n):
        nm = struct.unpack_from('<I', d, off + i * es)[0]; e = d.index(b'\0', so + nm); names.append(d[so + nm:e].decode('ascii', 'replace'))
    return names
def inspect(core, platform='linux'):
    d = Path(core).read_bytes()
    if platform in PGO_ONLY:
        if d[:2] != b'MZ' or len(d) < 0x40 or d[struct.unpack_from('<I', d, 0x3c)[0]:][:4] != b'PE\0\0': fail(f'{core}: not a PE core')
        for m in (b'__llvm_profile', b'__llvm_prf', b'.lprfd', b'.lprfc'):
            if m in d: fail(f'{core}: instrumented core ({m.decode()} present), not a final core')
        return hashlib.sha256(d).hexdigest()
    if b'__llvm_profile' in d: fail(f'{core}: instrumented core (__llvm_profile present), not a final core')
    if '.bolt.org.text' not in sections(d): fail(f'{core}: not BOLTed (no .bolt.org.text section)')
    return hashlib.sha256(d).hexdigest()
def record_path(game, platform): return PROOF / (f'{game}-{platform}-pgo.txt' if platform in PGO_ONLY else f'{game}-{platform}-pgo-bolt.txt')
def pgo_txt(path, prof_sha, game):
    """the lift and the training runs behind a PSP profile, from pgo_core.sh's PGO.txt; the file must be the one written for this profile"""
    t = Path(path).read_text(); lines = t.splitlines()
    if f'profdata sha256: {prof_sha}' not in lines: fail(f'{path}: is not the training record of this profile ({prof_sha[:16]})')
    src = [l.split()[2] for l in lines if l.startswith('split SOURCE.sha256: ') and len(l.split()) > 2]
    runs = [l for l in lines if l.startswith('train ')]
    bad = [l for l in runs if l.split(' digest ')[-1].split(' ')[0] != l.split('(expected ')[-1].split(')')[0].split(' ')[0]]
    if len(src) != 1 or len(src[0]) != 64: fail(f'{path}: no split SOURCE.sha256 line')
    if bad or len(runs) < TRAINING_RUNS.get(game, 1): fail(f'{path}: {len(runs)} training runs ({len(bad)} with a digest other than the expected one); {TRAINING_RUNS.get(game, 1)} wanted')
    return src[0], len(runs), hashlib.sha256(t.encode()).hexdigest()
def fields(p):
    return dict(l.split(' ', 1) for l in p.read_text().splitlines() if ' ' in l)

ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=('record', 'check')); ap.add_argument('game', choices=PS2_GAMES + PSP_GAMES); ap.add_argument('platform', choices=PLATFORMS + tuple(PGO_ONLY)); ap.add_argument('core'); ap.add_argument('--profdata'); ap.add_argument('--pgo-txt'); ap.add_argument('--note', default='')
a = ap.parse_args()
if a.platform in PGO_ONLY and a.game not in PGO_ONLY[a.platform]: fail(f'{a.game} has no {a.platform} PGO record kind')
sha = inspect(a.core, a.platform); rec = record_path(a.game, a.platform); kind = 'PGO' if a.platform in PGO_ONLY else 'PGO + BOLT'
if a.cmd == 'record':
    if not a.profdata or not Path(a.profdata).is_file() or Path(a.profdata).stat().st_size < 1024: fail('record needs --profdata: the merged profile this core was built with')
    if subprocess.run(['llvm-profdata-20', 'show', a.profdata], capture_output=True).returncode: fail(f'{a.profdata}: not a readable profile')
    psha = hashlib.sha256(Path(a.profdata).read_bytes()).hexdigest(); extra = ''
    if a.game in PSP_GAMES:
        if not a.pgo_txt or not Path(a.pgo_txt).is_file(): fail('record needs --pgo-txt for this game: the PGO.txt written by pgo_core.sh train for this profile')
        src, n, tsha = pgo_txt(a.pgo_txt, psha, a.game); extra = f'split_source {src}\ntraining_runs {n}\npgo_txt_sha256 {tsha}\npgo_txt_path {a.pgo_txt}\n'
    PROOF.mkdir(parents=True, exist_ok=True)
    rec.write_text(f'core_sha256 {sha}\nprofdata_sha256 {psha}\nprofdata_path {a.profdata}\n{extra}recorded {time.strftime("%Y-%m-%d %H:%M")}\nnote {a.note or "-"}\n')
    print(f'recorded {rec}: core {sha[:16]} {kind}')
else:
    if not rec.is_file(): fail(f'no PGO record for this core: {rec}')
    f = fields(rec)
    if f.get('core_sha256') != sha: fail(f'PGO record names core {f.get("core_sha256", "?")[:16]}, this core is {sha[:16]}')
    if len(f.get('profdata_sha256', '')) != 64: fail('PGO record has no profile hash')
    if a.game in PSP_GAMES:
        if len(f.get('split_source', '')) != 64: fail('PGO record does not name the lift (split_source) the profile was trained on')
        if not f.get('training_runs', '').isdigit() or int(f['training_runs']) < TRAINING_RUNS.get(a.game, 1): fail(f'PGO record has {f.get("training_runs", "no")} training runs, {TRAINING_RUNS.get(a.game, 1)} wanted')
    print(f'{a.game} {a.platform}: core {sha[:16]} is {kind}')
```

---

<!-- Chapter 5: Zero Shader Stutter -->

*Chapter 5 · Renderer*

# Zero Shader Stutter

A native port that hitches whenever a new effect appears feels worse than an emulator. Our rule is simple: every GPU pipeline a game can need is built before frame 1, and building one afterwards crashes on purpose. This chapter covers how that holds on four consoles and three kinds of GPU: content-independent boot sets, fast shader rows, a one-time first-open pass, a four-device harvest, and the proof that a released game compiles nothing mid-game.

Desktop · per-draw state · Adreno · fixed blend · Mali · no dual source · PS2 · PSP · GBA · Numbers From Released Ports · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Rule: Nothing Compiles After Boot

On a handheld, building one GPU pipeline costs far more than a frame. On the RP5, a state-only pipeline build took 118–150 ms, against a frame budget of 16.7 ms. Build three in a fight and the player sees it. Caching after the fact doesn't fix that, because the first time is the time that hurts.

So every pipeline and shader module a game can need is built at boot, before frame 1. Then the renderer calls `lock()`. From that moment any creation prints its key and calls `abort()`. There is no fallback path that quietly compiles and carries on: a missing state is a bug to fix before shipping, not a hitch for players to find.

```bash
[pipes] LOCKED: 284 pipelines and 4 shader modules built at boot; any later creation aborts
[pipes] FATAL: pipeline creation after the boot lock (...). Nothing may compile after boot: this state is missing from the boot precompile set. Aborting.
```

| Game | Before the lock | After |
|---|---|---|
| [PSP] Ridge Racer 2 | 37 pipelines built mid-race on the RP5, 10 of them blocking for 118–150 ms; a first launch with no manifest created 130 in a race | 0 after the lock |
| [PS2] Infinite World | 75 pipelines created in a fight, 3.7 s in total, worst 149.5 ms | 0 |
| [PS2] Ultimate Ninja 5 | 17 mid-game creations | 0, with its own rows |

*Figure 1 — The four moments that keep a game stutter-free.*

> Diagram labels: FROM APP OPEN TO A LOCKED FIRST FRAME · 01 · FIRST-OPEN PASS · Every game's boot set into · the console's shared cache · 02 · GAME START · Boot set for this device class: · loaded from cache, 0 stored · 03 · LOCK() · Any later creation prints · its key and aborts · 04 · EVERY DRAW · Exact row if the shape matches, · else the uber shader (or RMW) · Rows only decide speed. The boot set and the lock decide that nothing ever compiles mid-game.

Every creation goes through a small set of wrappers that check the lock first; a source scan fails the build if any call bypasses them. One exception exists and is counted: the PS2 front end may build a *specialised* pipeline in the background after the lock, drawing with its boot pipeline until the specialised one is ready — never a wait, never a skipped draw, at most 512 per session.

*Section 02 · What Gets Built*

## Content-Independent Boot Sets

The tempting shortcut is to play the game, log every pipeline it asks for, and precompile that list. We rejected it: "151 runs for one game and still a sample". A list of what one player happened to see is never the set of what the game can draw.

Instead, the boot set follows from the console's register rules and the device's capabilities, never from what was played:

**One uber shader per console.** Each console's graphics state is expressed by one general shader plus a fixed list of variants. The set of variants is finite because the console's register space is finite.

**Static key vs dynamic block.** Each draw's state splits into a *static key*, baked into a pipeline, and a *dynamic block* sent through setters at draw time. Only the static keys need pipelines.

**One header, two users.** `for_each_boot_key(caps, f)` and `resolve_static(...)` live in one constexpr header per console. The boot builder and the draw path use the same code, so they can't drift apart.

**Device capabilities in the key.** `BootCaps` carries what the device can do per draw (dynamic blend, dual-source blending). Each device class gets the boot set it actually needs.

### Boot records of the released games

| Game(s) | Pipelines / shader modules at boot |
|---|---|
| [GBA] Supersonic Warriors, Taiketsu | 24 / 1 |
| [PSP] Tag Team, Shin Budokai, Another Road, Ridge Racer 2 | 146 / 8 |
| [PSP] Gundam vs. Gundam | 169 / 8 |
| [PSP] Bleach | 205 / 8 |
| [PS2] Infinite World, Super DBZ, Tenkaichi 3, Ultimate Ninja 5 | 93 / 5 |
| [PS2] Yu Yu Hakusho | 284 / 4 |

A boot record (`renderer/base/precompile/<ID>/boot-set.json`) stores the counts, `locked: true`, zero creations after the lock, the per-game stencil rule, and a fingerprint of the console's shader sources. The build refuses a renderer whose record is stale. A record must be made on a real GPU; records made on a CPU adapter were all deleted and are refused. The PS2 boot logic was swept on the CPU over 650,798,560 keys across 8 device classes with 0 failures.

GameCube is the one console not under the lock yet. It keeps its own path, and a later release will add specialised shaders on top of it.

*Section 03 · Three Kinds of GPU*

## Per-Draw State vs Handheld Blend Tables

Our renderer runs on our own build of Dawn (WebGPU), with added setters for primitive, depth, stencil and colour-target state. On Vulkan these map to the extended dynamic state extensions, so on capable desktop GPUs blend state is set per draw and needs no extra pipelines.

Handhelds without per-draw blend bake a short **fixed blend table** into their boot set. Any blend state outside the table is drawn by a **read-modify-write** program that blends in the shader. The table only decides which states get the faster fixed-function path. It can never make a state unreachable.

| Device class | Example | Per-draw blend | Dual-source blend |
|---|---|---|---|
| **desktop** | RTX 5070, Intel Arc, RADV | Yes | Yes |
| **adreno** | Retroid Pocket 5 (Adreno 650) | No — fixed table + RMW | Yes |
| **mali** | RG Slide (Mali-G57) | No — fixed table + RMW | No |

*Section 04 · The Fast Path*

## Fast Shader Rows

The uber shader is correct for every draw, but on a handheld the general path is slow. A **row** is one boot pipeline with every field of a draw's shape folded in: {whole shape word, program, depth class, blend entry, device classes}. A pass uses a row only when the shape matches it exactly; anything else falls back to the general shader, which is still exact.

**Where rows live.** PS2: `kExact` in `gs_boot.hpp`, with per-game flags; Yu Yu Hakusho has its own table and its own fingerprint key. PSP: `kRows` in `ge_regs.hpp`. A static assert checks every table at compile time.

**Pack-on twins.** An HD replacement texture is bound in a different texture mode, so each draw state needs a second row for play with the pack on. 2.0 released 26 twins.

**The parity rule.** Every fight draw has a row on every device class, with the HD pack on and off. The release gate checks the harvest records for this.

**How rows are found.** Development builds dump each draw as a `[rows] ROW|off` line (`GSCORE_DBG_ROWS`, `GECORE_DBG_ROWS`, `AGB_DBG_ROWS`). Every `off` shape is a row still to write.

| Game | What rows changed |
|---|---|
| [PS2] Tenkaichi 3, RP5 at 2x | 34.9 → 83.0 fps with the pack off, 35–37 → 77.7 with it on, after a cap that left 28% / 59% of draws on the general shader was removed |
| [PS2] Tenkaichi 3, RG Slide at 2x | 25.0 → 41.7 fps; 0 mid-game creations |
| [PS2] Yu Yu Hakusho | 41 → 51 rows; boot set 274 → 280, then 284 pipelines |
| [PSP] Gundam vs. Gundam | A row key without blend state resolved every row wrongly on fixed-blend phones (280 pipelines, 0 rows used); after the fix 23 of 23 rows |

*Section 05 · Once Per Install*

## The Shared Cache & the First-Open Pass

Each console has one pipeline cache shared by its games (`shader-cache/<gc|gba|psp|ps2>/dawn_cache.db`). On the app's first open, a pass builds every registered game's boot set and writes a marker. If the GPU adapter changes, the marker is dropped and the pass runs again. The player sees one "Preparing shaders for all games. This happens once." and never waits for shaders at a game start again.

```bash
[pipes] pipeline cache ...: A rows loaded, B not found, C stored     # "0 stored" = this start compiled nothing
```

| Device (class) | Pipelines prepared | First-open pass | First start of each game afterwards |
|---|---|---|---|
| RP5 (adreno) | 2,936 | 32.1 s | 0 not found, 0 stored |
| RG Slide (mali) | 2,596 | 34.4 s | 0 not found, 0 stored |
| Laptop, Intel Arc (desktop) | 1,879 | 5.2 s | 0 not found, 0 stored |

All 13 games were prepared in each pass, and each of the five games that can't be waived stored 0 pipelines at its first start. The cache only speeds up boot. It is never what makes the game correct; the lock is.

*Section 06 · Don't Guess*

## When to Harvest (and When Not To)

Harvesting takes four devices, so it's done when the records are stale and at no other time. **Only a change to the shader tables makes records stale**: rows, a new boot pipeline, the shader text, or the marked regions of the hardware renderer. Changes to menus, the launcher, Android code, saves, netplay, hosts or movies need no harvest. A stale *dev set* does not make *row records* stale.

> **The order, every time**
>
> 1. **Ask the tool:** `tools/orch/what_is_stale.sh GAME` reports boot records, row records, dev set and devices. It only reads.
> 2. **Batch** every pending table change and harvest once.
> 3. **Edit** the table, then **compile-check** it (the static assert).
> 4. **Check the new rows against the last harvest** before spending device time: `rows_cover.sh TREE GAME RECORDS` must print "0 differ from the harvest" on the old table and "0 have no row" on the new one.
> 5. **Re-record the boot records** on a real GPU.
> 6. **Build one dev set**, hold the tree, and **harvest**.

```bash
python3 -I renderer/base/tests/precompile_gate/verify_precompile.py renderer/base --fingerprint PS2   # or PSP, GBA, SLPS25499
```

*Section 07 · One Command, Four Devices*

## The Four-Device Harvest

```bash
tools/android/harvest_rows.sh --game ID --dev-build SET --pack-dir ANDROID_PACK --iso DISC --pc-pack PC_PACK [--pad P --stop N --save S] [--perf-states 1,4,8,13]
```

**Preflight, or nothing runs.** It checks the dev set's hashes against the tree, and each handheld's installed APK hash, pack file count, free space, battery and that no game is running. One device not ready means nothing runs anywhere. There is deliberately no option to harvest a subset.

**The run.** The handhelds run in parallel, pack on then pack off; then the laptop runs headed with the PC pack (never the Android one); then the RTX 5070 leg runs on Windows. Each run is a real fight driven by a pad script to a stop field.

**Records, then a sealed session.** `make_rows_record.py` turns each log into a record and refuses a log with no boot-set line, no shapes, the wrong pack state or any fatal line. Only when every run passes does `devset24.py session` move the records into the tree with a sealed `HARVEST-SESSION.json`.

**Read the result.** The off-row table (`facts.shapes` where `row` is false) is the to-do list. `check-session TREE GAME` must print `ROWS-SESSION-OK`.

### Worked example: one day of 2.4

| Step | What happened |
|---|---|
| **The miss** | Shader tables changed on two days and nobody harvested; the missing rows surfaced hours before a freeze. From then on, signing a dev APK runs `harvest_due.sh` and announces a due harvest by itself. |
| **DEV 20370 harvest** | Yu Yu Hakusho: 28 of 184 shape lines had no row. Tenkaichi 3: 8 records, 2–3 shapes off. Ultimate Ninja 5: 40 records over five performance states. |
| **Rows written** | 10 Yu Yu Hakusho rows, 3 Tenkaichi 3 rows, 3 flags and 7 rows for Ultimate Ninja 5; `rows_cover` reproduced the old harvest with 0 differences and left 0 shapes without a row; 649,406,887 boot-test checks, 0 failed |
| **Boot records** | Re-recorded on the Intel Arc for 5 PS2 games; Yu Yu Hakusho 274 → 284 pipelines with a new fingerprint |
| **DEV 20371 harvest** | All three games 0 shapes off on RP5, RG Slide, laptop and RTX 5070, pack on and off: `ROWS-SESSION-OK` |
| **First-open records** | Made on the same build for adreno, mali and desktop (Section 05) |

*Section 08 · Evidence*

## Proving Zero Stutter

A released game proves it compiles nothing mid-game with four records, each made by a tool and checked by a gate:

**1 · Boot record.** The `LOCKED` line, its counts equal to the header, and 0 creations after the lock, made on a real GPU with a current fingerprint.

**2 · Row records.** A sealed harvest session with 0 off-row shapes per device class, pack on and off.

**3 · First-open records.** One per device class: every game prepared, and 0 pipelines stored at each game's first start afterwards (`make_firstopen_record.py`).

**4 · The stutter gate.** `quick_gate.sh` launches each front end twice, first on empty caches and then again; both must show `mid-game pipeline creations: 0`. A Vulkan-layer cross-check can confirm it at the driver level.

On Windows the driver-level layer agreed on Infinite World: no pipeline creation after present 445 of 22,456.

*Section 09 · Beyond What We Released*

## Taking It Further: Harvest More, Automate Everything

The boot set guarantees no game ever compiles mid-game. Rows decide how much of a fight runs on the *fast* path, and our harvests are a set of routes on four devices. You can go further on both axes: harvest more extensively, and automate the whole loop until no step needs hands.

**Harvest more extensively.** - **Many routes per game:** let the game table hold several pad scripts and stop fields per game — every mode, stage, character, round transition and super move — instead of one fight. One Bleach stop field missed a round transition and its effects until it was extended from 8,546 to 11,546.
- **Every state:** each scale, pack on and off, every performance option state (Ultimate Ninja 5 already harvests five).
- **More GPU families:** each new handheld GPU is a device class of its own; add it to the device table and to the class bits.
- **Routes found by playing:** record a person's or an agent's play as a pad script, so a route found by sight replays on all four devices.

**Automate every step.** - **Today automated:** the due check at signing, the whole device loop from one command, record checks, the sealed session, and the release gates.
- **Draft rows from off-row shapes:** feed a harvest's off-row shapes straight into `rows_cover` and print a draft row patch per device class, as the PSP row generator already does for Gundam.
- **First-open records by themselves:** after a dev install, run the first-open pass and each game's first start on every device and write the record.
- **One chain when a harvest is due:** boot re-record, dev set, harvest, check, behind one confirmation.
- **A nightly staleness report** over every game.

> **What not to automate away**
>
> More harvesting makes more draws fast; it never replaces the content-independent boot set and the lock. A list of what was played is a sample, however long it gets. Keep the lock as the guarantee and use the harvest only to speed things up.

*Section 10 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. "Zero compiles" from a run that never left the menus** *(PSP · Ridge Racer 2)* The player then hit 10 blocked builds on a course no harvest had seen. Fix: the content-independent boot set and the lock.

- **2. Harvests on half-ready devices** *(2.2)* A failed install and an unchecked pack copy, and the runs went ahead anyway: two stale harvests in one night. Fix: the preflight inside the tool; one device failing stops everything.

- **3. A subset option left records stale** *(Harvest tool)* Harvesting only some devices let the laptop's records go stale. The option was removed.

- **4. A harvest for a menu change** *(Harvest rules)* Device time spent on nothing. Fix: `WHEN-TO-HARVEST.md` and `what_is_stale.sh`.

- **5. Tables changed and nobody harvested** *(PS2 · 2.4)* Missing rows surfaced hours before a freeze. Fix: `harvest_due.sh` runs at every dev APK signing.

- **6. A row key without blend state** *(PSP · Gundam)* Every row resolved wrongly on fixed-blend phones; the RP5 built 280 pipelines and used none of its rows.

- **7. A pipeline cap** *(PS2 · Tenkaichi 3)* A 150-pipeline cap left most draws on the general shader: 35 vs 83 fps. Preloading costs almost nothing, so don't cap it.

- **8. Boot records from a CPU adapter** *(All)* All were removed; records must come from a real GPU.

- **9. A crashed run labelled OK** *(RG Slide · 2.4)* The GPU was lost at frame 6,473 of 13,000 and a partial record passed. Fix: any fatal line refuses the record.

- **10. The fingerprint missed the row tables** *(PSP · Gundam)* An updated handheld compiled 28 pipelines at its first start. The fingerprint now covers the fast-row tables.

- **11. First-open built one game per console** *(2.0)* Games with their own rows were left out, so one first start compiled 372. The pass now builds every registered game.

- **12. Counting in total, not per front end** *(Renderer)* One boot aborted on "39 built, 38 declared". Count per console front end.

*Section 11 · Bring Your Own Renderer*

## What You Can Copy Right Away

**The lock.** A boolean and an abort around every pipeline and shader-module creation, called once before frame 1. It is the cheapest guarantee in this book (printed in Section 12).

**Keys from rules, not from play.** A static key enumerated from the console's register rules and the device's capabilities, shared by the boot builder and the draw path.

**Rows checked offline.** `rows_cover`: run the renderer's own row matcher over the last harvest's shapes before you spend device time.

**Two-launch stutter gate.** Empty caches, then a second launch; both must report zero mid-game creations.

*Section 12 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Each listing is a complete Nimbus file as the released ports use it, except the first, which is the lock's functions from the renderer header. Comments that named internal lanes, people or machines were shortened; no code line was changed. Paths are relative to the tool folder or the source tree.

**Listing — 1. renderer/base/include/nimbus/pipeline_events.hpp lines 119–161 — lock() and the Guard** (C++ · 43 lines)

```cpp
inline bool locked() { return st().locked.load(std::memory_order_acquire); }
// A creation was attempted (or completed) after the lock: print what it was and abort. Never returns.
[[noreturn]] inline void fatal_after_lock(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  char hex[2 * 64 + 1];
  key_hex(key, n, hex);
  std::fprintf(stderr,
               "[pipes] FATAL: %s creation after the boot lock (%s, %s, key %s). Nothing may compile after boot: this state is missing "
               "from the boot precompile set. Aborting.\n",
               what, front_name(front < kFronts ? front : kPost), kind ? kind : "-", hex);
  std::fflush(stderr);
  std::abort();
}
// Called BEFORE a creation is attempted (Scope, timed, timed_module): after the lock nothing is even started.
inline void guard(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  if (locked()) fatal_after_lock(front, what, kind, key, n);
}
// Called once by the glue, after the boot precompile pass has finished on every thread and before frame 1.
inline void lock() {
  auto& s = st();
  if (s.locked.exchange(true, std::memory_order_acq_rel)) return;
  s.lock_ns.store(now_ns());
  uint64_t p = 0, m = 0;
  for (unsigned f = 0; f < kFronts; f++) { p += s.before[f].load() + s.miss[f].load(); m += s.modules[f].load(); }
  std::fprintf(stderr, "[pipes] LOCKED: %" PRIu64 " pipelines and %" PRIu64 " shader modules built at boot; any later creation aborts\n", p, m);
  std::fflush(stderr);
}
// A shader module was created (called by timed_module after the creation; a completion after the lock aborts as well).
inline void module_created(unsigned front, const char* label) {
  auto& s = st();
  if (front >= kFronts) front = kPost;
  if (s.locked.load(std::memory_order_acquire)) fatal_after_lock(front, "shader module", label, nullptr, 0);
  s.modules[front].fetch_add(1, std::memory_order_relaxed);
}
// Wrap EVERY shader-module creation: auto m = timed_module(kGe, "PSP GE uber shader", [&] { return dev.CreateShaderModule(&md); });
template <class F>
inline auto timed_module(unsigned f, const char* label, F&& fn) {
  guard(f, "shader module", label, nullptr, 0);
  auto m = fn();
  module_created(f, label);
  return m;
}
inline uint64_t modules_total() { uint64_t n = 0; for (unsigned f = 0; f < kFronts; f++) n += st().modules[f].load(); return n; }
inline uint64_t modules_front(unsigned f) { return f < kFronts ? st().modules[f].load() : 0; }
```

**Listing — 2. tools/android/rows_cover/rows_cover.sh — Check New Rows Against a Harvest** (Bash · 30 lines)

```bash
#!/bin/bash
# rows_cover.sh TREE GAME RECORDS_DIR      (one small compile, a few seconds; changes nothing)
# 2026-11-29 (2.4, DEV 20370 harvest: YYH 10 shapes off the rows, BT3 2): BEFORE a new dev set is built and the four devices are
# harvested again, ask whether the row table of TREE (renderer/base/graphics/gscore/include/gscore/gs_boot.hpp and its splices) gives
# every shape of a harvest's records a fast row. It compiles the tree's own table and runs the renderer's own lookup (exact_row) for each
# shape with the device class of its record, and also compiles the table's static_asserts (malformed or duplicate rows, the YYH count).
#   TREE         a checkout that holds renderer/base/graphics/gscore/include (a sparse checkout is enough)
#   GAME         SLPS25499 | SLUS21678 | SLES55605 | ... (picks the game's row set as gs_hw.cpp does)
#   RECORDS_DIR  the harvest's records: the harvest run's records folder, or TREE/renderer/base/precompile/<GAME>/rows
# Run it on the OLD table first: it must reproduce the harvest ("0 differ from the harvest"); then on the edited table: "0 have no row".
# It is a check of the table, not a harvest: the record of rule 3.7 is still made only by harvest_rows.sh on the four devices.
# Exit 0: every shape has a row. 1: some have none (listed). 2: could not compile or read.
set -u
T=${1:?TREE}; G=${2:?GAME}; R=${3:?RECORDS_DIR}; HERE=$(cd "$(dirname "$(realpath "$0")")" && pwd)
I=$T/renderer/base/graphics/gscore/include; [ -f "$I/gscore/gs_boot.hpp" ] || { echo "rows_cover: no $I/gscore/gs_boot.hpp"; exit 2; }
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
python3 -I - "$R" > "$W/shapes.inc" <<'PY' || { echo "rows_cover: could not read the records in $R"; exit 2; }
import json, sys, glob
n = 0
for f in sorted(glob.glob(sys.argv[1] + '/*.json')):
    r = json.load(open(f))
    if r.get('format') != 'nimbus.rows-harvest.v1': continue
    name = f.split('/')[-1][:-5]; cls = r['facts'].get('device_class') or r.get('device_class')
    c = {'adreno': 0, 'mali': 1, 'desktop': 2}[cls]
    for s in r['facts']['shapes']:
        print(f'  {{"{name}", {c}, 0x{s["shape"]}u, {s["prog"]}, {s["depth"]}, {s["blend"]}, {1 if s.get("row") else 0}, {s["passes"]}}},'); n += 1
if not n: sys.exit('no nimbus.rows-harvest.v1 record with shapes')
PY
g++ -std=c++20 -fconstexpr-ops-limit=2000000000 -fconstexpr-loop-limit=100000000 -I "$I" -I "$W" "$HERE/rows_cover.cpp" -o "$W/rows_cover" 2> "$W/err" || { echo "rows_cover: the table does not compile (a static_assert of gs_boot.hpp fails?):"; grep -E "error|static assertion" "$W/err" | head -6 | cut -c1-300; exit 2; }
"$W/rows_cover" "$G"
```

**Listing — 3. tools/android/rows_cover/rows_cover.cpp — The Renderer's Own Row Matcher, Offline** (C++ · 33 lines)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// rows_cover.cpp: does the row table of a tree give every harvested fight shape a fast row? Compiled by rows_cover.sh against the
// tree's own gs_boot.hpp, with the shapes of a harvest's records in shapes.inc. The lookup is the renderer's own (exact_row), with the
// device class of each record: adreno = dual source, fixed blend; mali = no dual source, fixed blend; desktop = dual source, per-draw blend.
#include <cstdio>
#include <cstdint>
#include "gscore/gs_precompile.hpp"
using namespace nimbus::gscore;
struct S { const char* rec; int cls; uint32_t spec; int prog, depth, blend, had_row; long passes; };
static const S shapes[] = {
#include "shapes.inc"
};
int main(int argc, char** argv) {
  const char* game = argc > 1 ? argv[1] : "";
  const uint32_t g21 = precompile::game_gs21(game);
  const uint8_t rowset = (g21 & precompile::kGs21Rows) ? 1 : (g21 & precompile::kGs21OwnRows) ? 2 : (g21 & precompile::kGs24YyhRows) ? 3 : 0;   // gs_hw.cpp, where caps.rowset is set
  int off_now = 0, off_before = 0, n = 0, differ = 0;
  for (const S& s : shapes) {
    BootCaps c = kReferenceCaps; c.rowset = rowset; c.dual = s.cls != 1; c.dynamic_blend = s.cls == 2;
    const uint8_t blend = s.blend == 255 ? kDynamicBlend : uint8_t(s.blend);
    const int r = exact_row(uint8_t(s.prog), uint8_t(s.depth), blend, s.spec, c);
    n++; if (!s.had_row) off_before++;
    if (r < 0) { off_now++; std::printf("  NO ROW: %s shape %08x program %d depth %d blend %d passes %ld%s\n", s.rec, s.spec, s.prog, s.depth, s.blend, s.passes, s.had_row ? "  (HAD a row in the harvest: this table lost it)" : ""); }
    if ((r < 0) != (s.had_row == 0)) differ++;
  }
  std::printf("ROWS-COVER %s rowset %u: %d shapes in the records, %d were off the rows in the harvest, %d have no row in this table (%d differ from the harvest)\n",
              game, unsigned(rowset), n, off_before, off_now, differ);
  std::printf("rows %u; reference pipelines of SLPS25499 by this table: %zu, its header says %zu\n", unsigned(kExactCount),
              std::size_t([] { BootCaps c = kReferenceCaps; c.rowset = 3; if (precompile::game_gs21("SLPS25499") & precompile::kGs21NativeRows) c.stencil = false;
                               return boot_draw_pipelines(c) + boot_utility_pipelines(c) + precompile::native_effect_pipelines(precompile::game_gs21("SLPS25499")); }()),
              precompile::kBootPipelinesSLPS25499);
  return off_now ? 1 : 0;
}
```

**Listing — 4. tools/releases/2.4/make_firstopen_record.py — First-Open Record** (Python 3 · 107 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""make_firstopen_record.py (2.2; PARITY 3.11, owner 2026-11-16: "shaders are loaded one single time once on initial app launch"; "parity where all games
are loaded at launch ... like it worked in 2.0 ... now we need to do the same for 2.2"; "btk3, gvg, un5 added to first time shader pass").

The proof record of one device class: the app's FIRST-OPEN shader pass prepared EVERY game that has a boot shader set, and the first start of each game
after it compiled nothing.

  make_firstopen_record.py make --class desktop|adreno|mali --device NAME --tree TREE --first-open-log LOG --start ID=LOG [--start ID=LOG ...] --out FILE
  make_firstopen_record.py check RECORD.json --tree TREE [--games ID,ID,...]

--first-open-log  the log of the first-open session (Android: <files>/first-open.log; desktop: the launcher's first-open run), with the renderer's lines
                  "[precompile] <ID> (<core>): boot set built: N pipelines ..." (one per prepared game) and "[precompile] first-open done: ...".
--start ID=LOG    the log of that game's FIRST start after the pass (through the launcher), with the renderer's line
                  "[pipes] pipeline cache <when>: A rows loaded, B not found, C stored (compiled in this start)": the LAST such line of the log is read;
                  C must be 0.
The record carries the shader-table fingerprints of the tree (PS2, PSP, GBA: tests/precompile_gate/verify_precompile.py --fingerprint): a record made with
other tables is STALE. Nothing is taken on trust: check re-reads the numbers from the record only, the gate compares fingerprints and the game list.
"""
import argparse, hashlib, json, re, subprocess, sys, time
from pathlib import Path

FORMAT = 'nimbus.first-open.v1'; CONSOLES = ('PS2', 'PSP', 'GBA'); CLASSES = ('desktop', 'adreno', 'mali')
BUILT = re.compile(r'\[precompile\] (\S+) \([^)]*(?:\([^)]*\))?[^)]*\): boot set built: (\d+) pipelines')
DONE = re.compile(r'\[precompile\] first-open done: (\d+) consoles \(([^)]*)\), (\d+) pipelines built, (\d+) ms')
CACHE = re.compile(r'\[pipes\] pipeline cache [^:]*: (\d+) rows loaded, (\d+) not found, (\d+) stored')

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
OWN_KEY_GAMES = ('NPHG00087', 'SLPS25499')   # games whose rows have their own fingerprint key (verify_precompile.py PER_GAME_FP); 2.4: SLPS25499
def tree_fingerprints(tree):
    vp = Path(tree) / 'renderer/base/tests/precompile_gate/verify_precompile.py'; out = {}
    for c in (*CONSOLES, *OWN_KEY_GAMES):
        r = subprocess.run([sys.executable, '-I', str(vp), str(Path(tree) / 'renderer/base'), '--fingerprint', c], capture_output=True, text=True)
        v = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else ''
        if r.returncode != 0 or not re.fullmatch(r'[0-9a-f]{64}', v):
            if c in OWN_KEY_GAMES[1:]: continue   # 2.4: a tree from before SLPS25499 had its own key (then it is required only where the record names the game)
            return None
        out[c] = v
    return out

# 2.2 OWNER WAIVER PATH FOR RULE 3.11 (owner 2026-11-16: "IM FINE WITH THOSE 11 SHARING A SHARED SET AND JUST THE BT3 GVG AND UN5 SPECIALIZED ROWS BEING ADDED AND
# THE OTHER 11 GETTING A WAVER FOR INDIVIDUAL SHADER LOADING AND KEEPING 2.1 FUNCTION EXPANDED WITH THE 3 GAMES FOR 2.2"; TTT/UN5_2_2/OWNER-DECISIONS-2.2.md).
# The same shape as the 3.7 / 3.8 / 3.10 paths: valid only on a candidate, in its OWNER-DECISIONS-2.3.json while the build record holds that file's sha256, with
# HIS words naming the game (its id), the platform and the build. A waived row prints WAIVED (owner), never PASS. The games below
# must have their own rows in the first-open pass.
WAIVER_ROW = 'shaders-rule-311'
NOT_WAIVABLE = ('SLUS21678', 'SLES55605', 'NPJH50107', 'NPHG00087', 'SLPS25499')   # 2.4: owner, YYH needs its own harvest
CLASS_PLATFORMS = {'desktop': ('linux', 'windows'), 'adreno': ('android',), 'mali': ('android',)}
def waiver(cand, game, platform, build):
    """the owner's 3.11 waiver for this game, platform and build, or None"""
    if game in NOT_WAIVABLE or not cand: return None
    cand = Path(cand); recp = cand / 'BUILD-RECORD.json'; p = cand / 'OWNER-DECISIONS-2.3.json'
    try:
        rec = json.loads(recp.read_text()) if recp.is_file() else None
        if not rec or not p.is_file() or hashlib.sha256(p.read_bytes()).hexdigest() != rec.get('owner_decisions_sha256'): return None
        for e in json.loads(p.read_text()).get('exceptions', []):
            if e.get('row') != WAIVER_ROW or e.get('game') != game or e.get('platform') != platform or e.get('build') != build: continue
            q = str(e.get('quote', '')); a = str(e.get('asked', ''))
            if q.strip() and a.strip() and game in q and platform.lower() in q.lower() and build in q: return e
    except (OSError, ValueError): return None
    return None

def check_record(path, fingerprints=None, games=None, cls=None):
    """problems of a record ([] = good): format, class, current shader tables, every wanted game prepared by the pass and started with 0 compiled"""
    try: r = json.loads(Path(path).read_text())
    except (OSError, ValueError) as e: return [f'unreadable ({type(e).__name__})']
    bad = []
    if r.get('format') != FORMAT: return [f'format {r.get("format")!r}, not {FORMAT}']
    if r.get('device_class') not in CLASSES or (cls and r.get('device_class') != cls): bad.append(f'device class {r.get("device_class")!r}' + (f', not {cls}' if cls else ''))
    p = r.get('pass') or {}; st = r.get('starts') or {}
    if fingerprints is not None:
        keys = (*CONSOLES, *(k for k in OWN_KEY_GAMES if k in (games or st)))
        if any(not fingerprints.get(k) or (r.get('fingerprints') or {}).get(k) != fingerprints[k] for k in keys):
            bad.append('STALE: made with other shader tables than the tree has')
    if not isinstance(p.get('games'), dict) or not p.get('done'): bad.append('the first-open pass did not report "first-open done"')
    for g in (games or sorted(set(p.get('games') or {}) | set(st))):
        n = (p.get('games') or {}).get(g)
        if not isinstance(n, int) or n <= 0: bad.append(f'{g}: not prepared by the first-open pass'); continue
        s = st.get(g)
        if not isinstance(s, dict) or not isinstance(s.get('stored'), int): bad.append(f'{g}: no first start after the pass recorded'); continue
        if s['stored'] != 0: bad.append(f'{g}: its first start after the pass compiled {s["stored"]} pipelines (must be 0)')
    return bad

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('make'); m.add_argument('--class', dest='cls', required=True, choices=CLASSES); m.add_argument('--device', required=True); m.add_argument('--tree', required=True)
    m.add_argument('--first-open-log', required=True); m.add_argument('--start', action='append', default=[]); m.add_argument('--out', required=True)
    c = sub.add_parser('check'); c.add_argument('rec'); c.add_argument('--tree', required=True); c.add_argument('--games', default='')
    a = ap.parse_args()
    fp = tree_fingerprints(a.tree)
    if fp is None: sys.exit('the shader-table fingerprints of the tree could not be computed')
    if a.cmd == 'check':
        b = check_record(a.rec, fp, [g for g in a.games.split(',') if g] or None)
        print('ok   ' + a.rec if not b else 'FAIL ' + a.rec + ': ' + '; '.join(b)); return 1 if b else 0
    text = Path(a.first_open_log).read_text(errors='replace'); games = {g: int(n) for g, n in BUILT.findall(text)}; d = DONE.findall(text)
    starts = {}
    for s in a.start:
        g, _, log = s.partition('='); t = Path(log).read_text(errors='replace'); rows = CACHE.findall(t)
        if not rows: sys.exit(f'{log}: no "[pipes] pipeline cache ..." line (not a renderer log of a game start)')
        l, nf, stored = (int(x) for x in rows[-1]); starts[g] = dict(loaded=l, not_found=nf, stored=stored, log=Path(log).name, log_sha256=sha(log))
    rec = dict(format=FORMAT, device_class=a.cls, device=a.device, made=time.strftime('%Y-%m-%d %H:%M:%S %Z'), fingerprints=fp,
               **{'pass': dict(games=games, done=bool(d), consoles=d[-1][1] if d else '', pipelines=int(d[-1][2]) if d else 0, ms=int(d[-1][3]) if d else 0,
                               log=Path(a.first_open_log).name, log_sha256=sha(a.first_open_log))}, starts=starts)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True); Path(a.out).write_text(json.dumps(rec, indent=1, sort_keys=True) + '\n')
    b = check_record(a.out, fp); print(('ok   ' if not b else 'FAIL ') + a.out + ('' if not b else ': ' + '; '.join(b))); return 1 if b else 0

if __name__ == '__main__': sys.exit(main())
```

**Listing — 5. renderer/base/tests/stutter_gate/quick_gate.sh — Stutter Regression Gate** (Bash · 31 lines)

```bash
#!/bin/bash
# Nimbus 2.0 stutter regression gate, level a1: after any renderer or shader edit, run every front end's gate script with
# the shipped manifests on the machine's own GPU and display, in parallel; fail on ANY pipeline created after the gate.
#
#   quick_gate.sh RENDERER.so MANIFESTS_ROOT TABLE.tsv OUTDIR [JOBS]
#
# TABLE.tsv (tab-separated; '#' comments): game  script  fronts  command-template
#   (the template must use no other curly braces: they are gate_run.py placeholders; write "$var" instead of ${var})
#   command-template = the game's host command with gate_run.py placeholders {out} {work} {launch} {run} and {renderer};
#   fronts = the front ends the script exercises (the GameCube front end, agb, gecore, gscore, post, imgui, movie), for the report.
#   Example rows: the tests/stutter_gate/quick_gate.*.tsv files.
# Each row runs gate_run.py (first launch on empty caches + second launch, proof record, Vulkan-layer cross-check when the layer is
# found in $NIMBUS_VKLAYER). A CPU adapter is never used (owner 2026-11-25); the renderer refuses one.
# Exit 0 = every row PASS. The summary lists each row's mid-game counts and its proof record.
set -u
G=$(readlink -f "$1"); M=$(readlink -f "$2"); T=$(readlink -f "$3"); O=$(mkdir -p "$4" && readlink -f "$4"); J=${5:-4}
D=$(cd "$(dirname "$0")" && pwd)
run_row() {   # game script fronts template
  local g=$1 s=$2 f=$3 t=$4 r="$O/$1-$2-$(printf %s "$4" | md5sum | cut -c1-6)"   # one folder per row (several rows may share a game and script)
  local cmd; cmd=${t//\{renderer\}/$G}
  # shellcheck disable=SC2086
  python3 "$D/gate_run.py" --game "$g" --script "$s" --platform linux --renderer "$G" --manifest "$M/$g" --out "$r" \
     ${NIMBUS_VKLAYER:+--vklayer "$NIMBUS_VKLAYER"} --timeout "${QUICK_GATE_TIMEOUT:-1800}" -- bash -c "$cmd" > "$r.txt" 2>&1
  echo "$g $s [$f]: $(tail -1 "$r.txt")"
}
export -f run_row; export G M O D
grep -v '^\s*#' "$T" | grep -v '^\s*$' | while IFS=$'\t' read -r g s f t; do printf '%s\0%s\0%s\0%s\0' "$g" "$s" "$f" "$t"; done |
  xargs -0 -n 4 -P "$J" bash -c 'run_row "$0" "$1" "$2" "$3"' | tee "$O/summary.txt"
n=$(grep -c "STUTTER GATE PASS" "$O/summary.txt"); all=$(grep -c . "$O/summary.txt")
echo "QUICK STUTTER GATE: $n of $all rows PASS (records under $O)"
[ "$n" = "$all" ] && [ "$all" -gt 0 ]
```

---

*TNRP's Declassified Recomp Survival Guide*

# Part III · Look and Sound

HD texture packs built from the game itself, and the audio and movies that go with it.

---

<!-- Chapter 6: How to Make HD Texture Packs -->

*Chapter 6 · Game Graphics & Asset Pipeline*

# How to Make HD Texture Packs

A complete, battle-tested field manual for bringing up production HD texture packs on a brand-new statically recompiled game — from static ROM/disc byte enumeration and GPU alpha capture through straight-color tiering, BC7/ASTC 4×4 full-mip encoding, and live gameplay verification. Built from the tools, rules, and hard-won scars of 24 released native ports across four console generations.

GameCube · GX · Game Boy Advance · PPU · PSP · GE · PlayStation 2 · GS · 24 Released Port Recipes · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Non-Negotiable Pipeline Order & Pack Rules

Most HD texture pack projects fail in the first afternoon for the same reason: someone turns on a runtime texture dumper, plays a few stages, feeds whatever PNGs landed on disk into an AI upscaler, and ships a zip. The result is an unmaintainable pack whose coverage drifts with every new stage, whose alpha breaks UI masks or translucent effects, and whose lower tiers show black fringes around every cutout.

Across 24 native ports spanning GameCube, GBA, PSP, and PlayStation 2, we learned to enforce a strict six-stage order. Every stage creates an immutable, hash-verified artifact before the next stage is allowed to start.

*Figure 1 — The six-stage HD texture pack pipeline. Skipping Stage 01 (static enumeration) or Stage 02 (runtime GPU alpha capture) causes silent key misses and transparency corruption discovered only after hours of GPU upscaling.*

> Diagram labels: END-TO-END ORDER OF OPERATIONS · NO STAGE MAY SKIP ITS PREDECESSOR · 01 · INVENTORY · Static ROM / Disc · Decode tables & banks. · 0 unexplained bytes. · Gate: ≥96.5% cov. · 02 · ALPHA + KEYS · Runtime Upload · Measure GPU alpha · per class & key hash. · Never guess alpha · 03 · CLASSIFY · Dedupe & Chains · UI, portrait, char, · stage, effect, ground. · A/B judge samples · 04 · 4x MASTERS · Lossless Masters · Deterministic fp32. · Edge/wrap pad + fill. · Immutable SHA-256 · 05 · TIERS + DDS · Straight-RGB → Pack · 2x/3x RGB+A split. · BC7 / ASTC 4×4 + mips. · ≤2% RMS fallback · 06 · SEAL + PROVE · In-Game Proof · texpack-seal-v2 ZIP. · Live fight key check. · PC + 2x-lite verify · Golden Rule: Playthrough dumps NEVER replace Stage 01. After Stage 01 exists, unlocked-save sweeps close runtime-bound palette/layout gaps — every capture maps back to the inventory.

> **Standing Production Pack Rules**
>
> 1. **Static enumeration comes first — playthrough dumps are never the inventory.** Decode the ROM or disc's actual tables, archives, and compressed containers first and account for every byte ("0 unexplained"). Measure coverage as `replaced_keys / whole_static_inventory`. **Below 96.5% is a fail.** Unlocked-save gameplay sweeps come *after* the static inventory exists, solely to resolve runtime-bound palettes or layouts — and every sweep capture must match an inventory record.
> 2. **Capture true GPU alpha before upscaling anything.** Never assume one game's alpha range applies to another game on the same console. Probe what THIS game actually uploads to the GPU per class and record the exact rule alongside the inventory.
> 3. **One immutable 4× master; derive 3× and 2× with straight-color resizing.** Never rebuild masters from a compressed pack, and never resize premultiplied RGBA (which destroys hidden RGB under `alpha = 0`). Resize RGB and alpha channels independently with Lanczos.
> 4. **Whole-pack preloaded GPU compression with full mip chains.** Ship PC packs as **BC7 (DXGI 98)** and Android packs as **ASTC 4×4 (DXGI 134)** inside DX10 DDS containers with complete mip chains built offline — zero on-the-fly mip generation or PNG decoding during gameplay.
> 5. **The per-texture 2% RMS exception rule.** Each compressed texture is measured against its master in both RGB and alpha (`RMS ≤ 0.02`, i.e. `PSNR ≥ 33.98 dB`; per-tile GBA packs use `3%`). If one difficult gradient or UI element exceeds the bound, *only that single texture* ships as a marked uncompressed RGBA8 full-mip DDS (`NPSP v3, word 56 = 1`). Never ship loose PNGs inside a compressed pack, and never let one tricky texture block the entire pack.
> 6. **Five standard deliverables + 2×-lite for handhelds.** Build PC 2×, PC 3×, PC 4× (BC7), Android 2×-lite (ASTC 4×4), and Android full (merged 2×/3×/4× ASTC 4×4). Only the `-Android-2x-lite` pack goes on memory-constrained handhelds.

*Section 02 · Extraction & Static Inventory*

## Static Enumeration, Dumping & Byte Accounting

When starting a brand-new game, your first job is not to run an upscaler — it is to build a **complete, joinable inventory** of every texture stored on the disc or cartridge. Follow the game's actual loader code (already lifted in your static recompilation!) back from the texture bind call through decompression and archive reads to exact byte offsets.

**Five Joinable Inventory Tables.** - `ranges.tsv` — Container, member, byte offset, stored length, decoded length, format, and purpose. Sort by start offset and verify zero unexplained gaps.
- `images.tsv` — Occurrence, picture index, native size, stored size, row pitch, palette, crop, and decoded RGBA SHA-256.
- `keys.tsv` — Exact renderer lookup name mapped to deduplicated image ID, palette variant, and fallback policy.
- `class.tsv` — Image ID mapped to content class (`ui`, `logo`, `portrait`, `skin`, `stage`, `art`, `effect`, `ground`), upscale chain, padding mode, and alpha policy.
- `LAYOUT.tsv` (GBA) — Sheet path, native 1× `(x, y)` placement, and expected 8×8 tile hash.

**Three Views to Save per Asset.** 1. **Stored native bytes** — Exact bytes handed to the console GPU before decoding. Hashing a decoded PNG produces the wrong key on GC/PSP/PS2.
2. **Decoded native RGBA PNG** — Reference art for deduplication, classification, alpha inspection, and upscaling.
3. **Placement & geometry metadata** — Row stride, padded dimensions, sub-rect crop inside an atlas, and palette bindings. Two records can share one visual master while needing different keys because their stored pitch differs.

**Deduplicate twice:** deduplicate decoded RGBA art before upscaling (never pay GPU time twice for identical pixels), while keeping every distinct key and occurrence in `keys.tsv`.

### How to Dump & Extract Statically on Each Console

**GameCube · gxtex Static ISO Extractor.** Walk the ISO's archives (`.act`, `.acb`, `.cdd`, `TPL`, or custom disc packs) with a small per-game plugin under `gxtex`. Decode with a Python twin of the GX texture decoder and cross-check against a live runtime dump (`--validate`) to catch any dynamically constructed or unmapped assets.

```bash
python3 -m gxtex extract --iso GAME.iso --game GAMEID   --out static/ --validate runtime_dump/ --report extract-report.json
```

**GBA · Whole-ROM Map (The Taiketsu Standard).** Map the entire cartridge ROM first: trace pointer tables (fighter tables, animation tables, LZ77/BIOS-compressed tile/map/palette streams) and classify every ROM region until unexplained bytes are accounted for. Build a 1× yardstick `NAGBMAP1` map asserting `missing=0, invalid_layout=0`, then run unlocked-save sweeps to bind dynamic palette/OAM combinations back to the static inventory.

```bash
python3 tools/agb/agb_rom_inventory.py GAME.gba --out inv/
python3 tools/agb/agb_assets_build.py --original-root static/   --image-root static/ --scale 1 --output yardstick.nagbmap
```

**PSP · Archive Walker + Renderer Key Cross-Check.** Identify the UMD container (AFS archives, single `PACKFILE.BIN`, FPK/PRS, or EBOOT block tables) and decode the native format (GIM, TIM2, RHG, RTS/RCS). Always cross-check extracted keys against the renderer's own C key/decode library (`tex_decode.c` / `nge_tex_make_key`) and verify zero unaccounted archive bytes.

```bash
python3 build_static.py GAME.iso static/ --ge-check libtex_decode.so
# Cross-check runtime fight keys with a miss-log probe pack:
# NIMBUS_PSP_TEX_MISS_MAX=100000
```

**PS2 · Disc Container + Index Planes.** Unpack the disc container (AFS+BPE, scrambled CVM/CCS, FPIX/XPIX/TIM2, LGTX/EBTX, or #AMT banks) into unique decoded PNGs, `keys.tsv`, and `images.tsv` (including both Rule B alpha-zeroed keys and `key_full`). Save 8-bit palette index planes (`.idx.png`) when a game swaps CLUTs at runtime so late palette variants can be baked without re-extracting.

```bash
python3 build_static.py disc/ static/
# Verify static keys against live 3D gameplay upload logs
# before running GPU upscaling.
```

*Section 03 · Draw-Time Identity & Alpha Contract*

## Draw-Time Keys, Hashing & GPU Alpha Capture

A replacement texture only appears on screen if its filename matches the **exact lookup key** the renderer constructs at draw time. Always compute keys from the native hardware bytes *before* upscaling: a `128×64` texture becomes `512×256` at 4×, but its lookup key still carries `128x64`.

*Figure 2 — Draw-time texture key contracts across all four console families. Always compute keys from raw native hardware bytes BEFORE upscaling, resizing, or color-correcting.*

> Diagram labels: HOW EACH CONSOLE CONSTRUCTS ITS DRAW-TIME REPLACEMENT KEY · GAMECUBE (GX · tex1_ Scheme) · tex1_{W}x{H}_{xxh64(base_blocks)}[_{xxh64(tlut[lo..hi])}]_{gxFmt} · Hash complete level-0 tiled blocks (8×8 / 8×4 / 4×4, 32 B or 64 B). · Indexed (C4/C8/C14X2): hash contiguous TLUT slice [min_idx .. max_idx] inclusive. · PSP (GE · KEYS-V2) · tex1_{SW}x{SH}_{xxh64(active_rows)}[_{xxh64(clut_bank)}]_{psm}[s] · Swizzled ('s'): 16 B × 8-row blocks (SW=pitch, SH=ceil8). Linear: tight rows. · Emit CLUT-free fallback ONLY when 2+ palettes share the same texels. · PLAYSTATION 2 (GS · Rule A vs Rule B) · tex1_{W}x{H}_{xxh64(payload)}[_{xxh64(clut)}]_{psm}[@{full_clut}] · Rule A: Full CLUT hash. Rule B: CLUT with alpha bytes zeroed + @full_clut variant. · Lookup order: key@full_clut → key → CLUT-free fallback. Block-aligned DDS only. · GAME BOY ADVANCE (PPU · NAGBMAP1 Tile Map) · fnv1a64(8x8_RGBA_zero_transparent) [+ 4-neighbor] → tile DDS · Expand tile to 8×8 RGBA, zero all 4 bytes where A=0, hash 256 B (4 flips). · Split sheets into per-tile DDS (8·N)² so mip chains never bleed across tiles.

### Stride & Padding Pitfalls in Key Hashing

One of the most common bugs when writing an extractor for a new game is hashing contiguous pixel bytes instead of hardware-pitched rows. Suppose a linear 8-bit texture is `13` pixels wide with a `16`-byte row pitch: there are `3` unused padding bytes at the end of every row. If your extractor hashes `13 × height` contiguous bytes from offset 0, row 1 hashes those 3 padding bytes and shifts every subsequent row out of alignment. On PSP swizzled textures, row pitch is padded to `16` bytes and height rounds up to a multiple of `8` rows — in Ridge Racer 2, **292 of 5,445 keys** differed from naive stored dimensions for this exact reason.

### Capturing True GPU Alpha Before Upscaling

Never assume a console's disc format equals its GPU upload format. Measure alpha on **this game's** live runtime uploads before burning a single GPU hour upscaling masters:

- **GameCube:** Opaque is `255`. Non-opaque alpha is upscaled by copying alpha into RGB, running the model, and taking channel 0 (binary alpha re-cut at `128`). GX formats `0–3` (I4/I8/IA4/IA8) are forced grayscale. **Crucial HUD fix:** AI upscalers frequently output alpha `252–254` on solid edges, which fails strict `alpha == 255` UI alpha tests — bake `alpha ≥ 252 → 255` (`alpha_snap: 252`) into the pack.
- **GBA:** Hardware tile alpha is strictly binary `{0, 255}` (palette index 0 transparent). Verify with an upload-alpha probe on live frames, assert `np.isin(alpha, (0, 255))` before encoding, and cut alpha at `128` after Lanczos downscaling.
- **PSP:** *Per-game alpha varies wildly!* Some titles (Tenkaichi Tag Team, Shin Budokai) upload `128` as opaque and expect packs to keep per-image max alpha `M = 128`. Others (Bleach: Heat the Soul 7) store `0..128` on disc in TIM2 palettes, swap T8 entries `8–15 ↔ 16–23` per 32-entry block, and rescale to `min(255, a * 255 // 128)` before GPU upload (so disc values `129..254` saturate to `255`). **How to prove it in 2 minutes:** link a tiny probe pack through the launcher with `NIMBUS_PSP_TEX_MISS_MAX=100000`, collect the live drawn keys, and test candidate palette conversion rules against that miss list until hit rate hits ~99.5%+.
- **PlayStation 2:** GS uses `0x80` as opaque (`1.0`). Enforce the two PS2 alpha invariants in every master and tier: **Rule (a)** never overwrite RGB under `orig_alpha == 0`; **Rule (b)** preserve bit 7 MSB parity `(hd_a >= 0x80) == (orig_a >= 0x80)` at every texel.

*Figure 4 — PlayStation 2 GS alpha geometry and the offline bake contract implemented in ps2_fixup.py (bit-exact port of the PS2 renderer's runtime fix-up so packs preload with zero runtime CPU work).*

> Diagram labels: PS2 GRAPHICS SYNTHESIZER ALPHA SCALE (0x80 = OPAQUE) & OFFLINE BAKE RULES · 0x00 .. 0x7F (MSB = 0) · 0x80 .. 0xFF (MSB = 1) · 0x00 transparent · 0x01–0x7F translucent · 0x80 = 1.0 opaque (GS MSB boundary!) · PS2 OFFLINE BAKE INVARIANTS (ps2_fixup.py) · Rule (a) Alpha-0 RGB: Never rewrite RGB under orig_alpha == 0 (bilinear restore · from original texels when a0=True so effect masks stay clean). · Rule (b) MSB Parity: (hd_a >= 0x80) == (orig_a >= 0x80) at every texel: · orig>=0x80 && hd<0x80 → clamp 0x80 | orig<0x80 && hd>=0x80 → clamp 0x7F · Mips: Alpha-weighted RGB; top-left texel alpha when MSB rule active. · Why MSB Crossing Breaks PS2 Games: · Many PS2 shaders test bit 7 (AEM / alpha-test / outline mask). A 1-LSB · upscaler drift from 0x80 to 0x7F punches holes through solid models.

*Section 04 · Art Preservation & Inference*

## Classification, AI Upscaling & Padding Rules

Running every texture in a game through a single generic upscaler either melts pixel-crisp HUD typography or leaves cel-shaded characters looking oily and plastic. Separate your deduplicated native inventory into hand-checked classes, judge 40–150 representative samples on side-by-side A/B contact sheets, and pin exact model weights (by SHA-256) before running the full batch.

| Content Class | Released Chain Recipe | Outside Tools & Models (Named Only) | Padding & Edge Handling |
|---|---|---|---|
| **UI, HUD, Logos, Glyphs** | `pp` (clean 4×) or `pp-checker` | PyTorch + Spandrel running `4x-PixelPerfectV4` | **Edge (replicate) padding** — wrap padding bleeds strokes across opposite glyph edges! |
| **Portraits & Roster Art** | `b50` (50% model + 50% nearest-4×) | `4xHDCube4Compact` (PyTorch + Spandrel) | Edge padding; preserves hand-drawn line weight without over-smoothing. |
| **Characters, Stages, Art, FX** | `b18s` (0.823 model + 0.177 orig, soft alpha) | `4xHDCube4Compact` (GBA sprites: `pp60rb40` + B18) | Auto per-axis padding (wrap on tiling textures, edge on cutouts); mandatory RGB fill under cutouts. |
| **Ground & Natural Surfaces** | `gtav` (0.823 model blend) | `4xTextures_GTAV_rgt-s_dither` (GBA BGs: `dd-usv2` + B18) | Wrap-pad `min(16, axis)` so seamless ground tiles never show seams at chunk borders. |
| **Toon Ramps & Runtime Art** | **Exclude (1× pass-through)** | None — let original 1× hardware texels serve | 1D toon ramps (e.g. 876 ramps in BT3, 17 in UN5) and runtime-tinted strips/text never belong in static packs. |

> **Deterministic Multi-GPU Upscaling & Cut-Out Color Fill**
>
> Use tiled inference (`256 px` tile core + `32 px` overlap context; halve core down to `32` on OOM), deterministic `fp32` (seed 0), and verify a shared sample across GPUs before sharding a run — our RTX 5070 and RTX 2080 SUPER shards matched within `≤ 1/255` per channel. Always spread visible edge colors under transparent pixels on cut-out foliage and decals before upscaling: on Ridge Racer 2, skipping cut-out color fill shifted road-arrow alpha edges by `+2.56 px`; adding color bleed fill dropped the shift to `-0.41 px`.
>
> *Third-party tools named above (PyTorch, Spandrel, Pillow, NumPy, Real-ESRGAN/ESRGAN model weights, Compressonator/BC7 and astcenc encoders) are outside tools — their source code is never reproduced here.*

*Section 05 · Tiering & GPU-Compressed Packaging*

## Straight-Color Tiers, GBA Tile Splitting & DDS Packing

Once your 4× masters pass validation and their SHA-256 hashes are recorded, derive lower tiers (`3×` and `2×`) from the 4× masters — never from an older compressed zip or lossy WebP. On GameCube, PSP, and PS2, never call Pillow's `RGBA.resize()` directly: split `RGB` and `A` into separate channels first so hidden RGB under `alpha = 0` survives intact.

*Figure 3 — Straight-color channel-split resizing vs premultiplied RGBA resizing. This single fix repaired hidden RGB across 4,104 Budokai masters, 6,079 Budokai 2 masters, 1,812 Sagas masters, and 25,690 Taiketsu masters.*

> Diagram labels: WHY LOWER TIERS MUST RESIZE RGB AND ALPHA SEPARATELY ("STRAIGHT-COLOR REPAIR") · ✗ WRONG: Pillow RGBA.resize((2W, 2H), LANCZOS) · Pillow premultiplies RGB × Alpha internally before resampling: · 4x Master Edge · RGB=(255,210,80) · A=0 (hidden RGB) · → · Premultiply · RGB × 0 = (0,0,0) · → · 2x / 3x Output · Black fringe! · Hidden RGB under A=0 is wiped to black; bilinear filtering and · shaders that read RGB independent of alpha show dark seams & color loss. · ✓ RIGHT: Split Channels → Resize Independently → Rejoin · Preserve straight RGB & exact alpha policy (repair.py): · rgb = im.convert('RGB') · .resize(sz, LANCZOS) · + · a = im.getchannel('A') · .resize(sz, LANCZOS) · → · putalpha · Clean! · Hidden RGB survives intact; binary alpha re-cuts at 128 when required; · verified by requiring 100% alpha-channel byte agreement on repair.

### GBA Per-Tile Isolation & Hidden-RGB Fill

On Game Boy Advance, encoding full sprite or background sheets as BC7/ASTC causes neighboring 8×8 tiles to bleed into each other across mip levels and 4×4 block boundaries. Instead, `gba_tile_split.py` crops every referenced `(8·N)²` tile from its sheet, bakes any piecewise-linear 5-bit color-LUT curve (`lut_id`) offline, asserts strictly binary `{0, 255}` alpha, deduplicates by baked pixel SHA-256, and fills every `alpha = 0` texel with the RGB of the nearest visible texel inside the **same 4×4 block** so the block encoder wastes zero bitrate fitting Lanczos ringing noise.

*Figure 5 — Why GBA packs split sheets into per-tile DDS textures and fill transparent texels with same-block nearest visible RGB (gba_tile_split.py) before BC7 / ASTC 4×4 compression.*

> Diagram labels: GBA RULE 3.8 TILE PACKS: ISOLATING 8×8 TILES & FILLING HIDDEN RGB FOR BC7/ASTC · 1. Master Sheet (4× = 32 px/tile) · Tile A · Tile B · Tile C · Tile D · Encoding whole sheets · lets lower mip levels · bleed Tile B into Tile A · across 4×4 blocks. · → · 2. gba_tile_split.py (Per-Tile DDS) · • Crop exact (8·N)² tile from sheet · • Bake color-LUT curve (lut_id → 0) · • Assert binary alpha {0, 255} · • Dedupe by baked pixels (SHA-256) · tiles/<hh>/<hash16>.dds + map.nagbmap · Every tile owns an isolated full mip chain. · → · 3. 4×4 Block Nearest Hidden-RGB · A=0 takes block RGB · A=0 texels inherit RGB · from nearest A>0 texel · in the SAME 4×4 block. · Zero visible pixel change; · eliminates BC7/ASTC waste!

### Finished DX10 DDS Format & Per-Texture 2% Fallback

All four consoles share one finished DX10 DDS container built by `texpack.py` + `texpack_codec` (compiled C++ wrapper over BC7/ASTC encoders). Every texture carries a complete mip chain down to `1×1` (alpha-weighted RGB; top-left alpha for PS2 MSB rule, mean alpha elsewhere) and NPSP metadata in header reserved words `32..68` (baked max alpha, magic `0x5053504E`, version `2` compressed / `3` original exception, logical dimensions, measured decoded max/min alpha, and PS2 bake flags).

*Figure 6 — The finished DX10 DDS contract and per-texture 2% RMS exception gate. One difficult gradient or UI strip falls back alone as a marked RGBA8 full-mip DDS without ever holding back or bloating the rest of the pack.*

> Diagram labels: PER-TEXTURE QUALITY GATE & FINISHED DX10 DDS CONTRACT (texpack.py) · Tier PNG + Bake · • GC: alpha≥252 → 255 · • PS2: hd_fix + MSB · • Full mip chain built · Compress + Measure · PC: BC7 (DXGI 98, q=2) · Android: ASTC 4×4 (134) · Check U8 + FP16 decode · Per-Texture Gate · RGB RMS ≤ 2% (≥33.98 dB) · Alpha RMS ≤ 2% · & W%4==0, H%4==0* · PASS · Ship Compressed DX10 DDS · NPSP v2 · word56=0 · DXGI 98 or 134 · FAIL · Ship Marked Original-Pixel DDS · NPSP v3 · word56=1 · RGBA8 (DXGI 28) · ONLY this texture falls back; never ship PNG. · *Non-4×4-aligned textures on GC/PS2/GBA ship as marked original-pixel DDS ("block alignment"), counted separately from 2% RMS quality exceptions.

```bash
# 1. Build the C++ BC7/ASTC codec helper once:
cmake -S tools/texpack -B build-texpack -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-texpack

# 2. Encode one tier (resumable via textures.jsonl):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/pc-4x --report rep/pc-4x   --format bc7 --quality 2 --codec build-texpack/texpack_codec   --profile gc --tier 4 --jobs 8 --resume

# 3. For Android ASTC 4x4 (measures both U8 and FP16 Vulkan decode against 2% RMS):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/android-2x --report rep/android-2x   --format astc4 --quality 60 --codec build-texpack/texpack_codec   --profile gc --tier 2 --jobs 8 --resume

# 4. Seal reproducibly and package as a 1980-01-01 stored ZIP:
python3 tools/texpack/texpack_seal.py out/pc-4x rep/pc-4x
python3 tools/texpack/texpack_dist.py dist/GameHD-PC-4x.zip out/pc-4x GameHD
```

*Section 06 · Reproducibility & Live Proof*

## Reproducible Sealing, Coverage & Live Proof

A zip that finishes building is *not* proof that a pack works. Every pack must clear four objective checks before it ever ships:

1. **Deterministic Seal & Readback (`texpack_seal.py` + `texpack_dist.py`):** Every DDS on disk must match its journal `output_sha256`. Strip all run-dependent fields (`generated`, `host`, `elapsed_seconds`, local paths) into `seal.json`, stamp `"sealed": "texpack-seal-v2"`, verify `"game"` and `"keys_version"` appear inside the first 16 KB of `manifest.json` (so the launcher's fast scanner finds them), write sorted `ZIP_STORED` members with fixed timestamp `1980-01-01 00:00:00` and mode `0644`, then read the entire zip back byte-for-byte. The exact same inputs produce the exact same SHA-256 on any machine, any day.
2. **Pack-vs-Masters & Key-Loader Check:** Verify every output key maps back to the original recorded master (catches wrong palette variants sharing a key — as caught on 6 Tenkaichi 3 textures) and run the real C++ loader check against the extracted zip (100% positive lookups hit, 100% negative probes miss).
3. **Whole-Inventory Static Coverage (≥ 96.5%):** Compute `replaced_in_pack / static_inventory_total` and state both numbers explicitly. Cross-check against keys logged from an actual gameplay fight or race (e.g. 334/334 static race keys on Ridge Racer 2; 99.517% held-out draw hit rate on Taiketsu).
4. **Real Launcher Proof (PC + Android 2×-Lite):** Never test by environment variable or direct host launch (that hides broken launcher manifest links!). Link the zip through the actual launcher UI, start a real gameplay fight or race (menus are not proof), confirm zero on-the-fly HD texture work on the renderer thread, and visually inspect UI edges, alpha cutouts, and costumes on both PC and an Android handheld running `-Android-2x-lite`.

*Section 07 · Survival Manual*

## 14 Battle-Scarred Gotchas That Break Texture Packs

Every trap below actually happened during our 24-game production runs and cost real hours before we turned it into an automated check. Read this list before launching your first upscale.

- **1. Playthrough dumps masquerading as extraction** *(GBA / TriBA)* Dumping textures during play misses unvisited rooms, alternate costumes, and boss phases — the count grows every run (+5,570 from one idle demo!) with no denominator. Always build the static ROM/disc inventory first (≥96.5% coverage).

- **2. Copying another game's alpha rule** *(Bleach vs Tag Team)* Tag Team uploads 128 as opaque, so its pack keeps 128. Bleach stores 128 on disc but rescales `min(255, a*255//128)` before GPU upload. Applying Tag Team's 128 rule to Bleach made characters half-transparent and broke every palette key.

- **3. Premultiplied resize wiping hidden RGB** *(GC & GBA)* Standard `Image.resize()` on RGBA premultiplies by alpha, turning hidden RGB under `A=0` black and creating dark fringes on lower tiers. Always split RGB and L-alpha channels and resize separately (`repair.py`).

- **4. Upscaler alpha 252–254 failing UI alpha test** *(Budokai 1)* Neural upscalers leave 252–254 on opaque borders. GameCube UI shaders testing `alpha == 255` drop those pixels into jagged holes. Bake `alpha ≥ 252 → 255` via `alpha_snap: 252` in the GC pack profile.

- **5. Wrap padding bleeding across glyph edges** *(Tag Team)* Wrap-padding works for seamless ground tiles, but on text glyphs and HUD icons it copies strokes from the right edge onto the left edge. Always use replicate/edge padding for UI, logos, portraits, and glyphs.

- **6. Stored width/height ≠ renderer key size** *(RR2 & Another Road)* Non-power-of-two PSP textures pad row pitch to 16 B and height to 8 rows. Hashing naive stored sizes missed 292 keys on Ridge Racer 2 and 218 on Another Road. Cross-check keys with the renderer's own key function.

- **7. Missing color bleed under cut-out alpha** *(Ridge Racer 2)* Foliage and road-arrow cutouts with black RGB under `A=0` shift edges when upscaled and mipmapped (`+2.56 px` edge shift). Spreading visible RGB under transparent texels cut the shift to `-0.41 px`.

- **8. Hard-cutting soft alpha at 128** *(Tag Team)* The stock B18 blend thresholded alpha at 128, shredding soft smoke, aura, and glow gradients. Keep hard alpha cuts strictly for binary-alpha GBA tiles; use soft-alpha `b18s` on PSP and PS2.

- **9. Over-generating PSP CLUT-free fallbacks** *(PSP Pipeline)* Only write a palette-free fallback key when *two or more palettes* share the exact same texels. Adding fallbacks to single-palette textures masks palette bugs and causes wrong-costume swaps.

- **10. PS2 alpha MSB bit-7 crossing & A=0 RGB** *(IW, SDBZ, BT3, UN5)* A 1-LSB upscaler drift from `0x80` to `0x7F` flips GS bit 7 and punches holes in models or breaks outline passes. Bake `ps2_fixup.hd_fix` offline and refine blocks whose BC7/ASTC decode crosses `0x80`.

- **11. GBA sheet mip-bleed & BC7 ringing** *(SABA & KirBA)* Compressed sprite sheets bleed adjacent 8×8 tiles at mip 1+. Split sheets into isolated per-tile DDS textures (`gba_tile_split.py`) and fill `A=0` texels with same-4×4-block nearest visible RGB.

- **12. Treating the 2% rule as a pack-wide fail** *(Shin Budokai)* Having 186 textures exceed 2% RMS does NOT fail the pack — those 186 ship as marked uncompressed RGBA8 DDS exceptions while the remaining ~90% stay compressed. Report exception counts; never loosen or fail the whole pack.

- **13. Rebuilding masters from packs or WebP** *(SSW, BT3, UN5)* Rebuilding 4× masters from a lower tier or lossy WebP matched only 1 of 346 images on Supersonic Warriors. Masters are sacred, lossless, hash-pinned sources; always derive every tier and DDS straight from original masters.

- **14. Feeding non-4×4-aligned sizes to GPU codecs** *(GC & PS2)* WebGPU and the PS2 loader reject padded block dimensions on textures whose logical width or height isn't a multiple of 4. Route unaligned level-0 textures automatically to marked original-pixel RGBA8 DDS (`block alignment`).

*Section 08 · Field Reference Across 24 Native Ports*

## 24-Game Texture Pack Field Reference Matrix

Before designing a pipeline for a new game, find the released title below closest to yours (same console, then same archive/container family or alpha behavior) and adopt its proven settings and lessons.

### GameCube · 3 Released Ports (GD7E70 · GZ3E70 · GZEE70)

| Console | Game & ID | Static Source & Scale | Key Contract | Alpha Contract | Model Recipe & Key Lesson |
|---|---|---|---|---|---|
| [GameCube] | **DBZ: Budokai**GD7E70 | Static ISO (.act/.acb/.cdd/TPL; 5,281 unique) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + ≥252 snap; straight-RGB tiers | 4xHDCube4Compact (fp16); fixed HUD alpha 252–254 & 4,104 hidden-RGB masters |
| [GameCube] | **DBZ: Budokai 2**GZ3E70 | Static ISO (.act/.acb/.cdd; 6,677 unique) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + ≥252 snap; straight-RGB tiers | 4xHDCube4Compact; 6,079 hidden-RGB masters repaired by channel-split Lanczos |
| [GameCube] | **DBZ: Sagas**GZEE70 | Static disc archive + runtime union (4,167 unique) | `tex1_ + TLUT [lo..hi]` | Opaque 255 + ≥252 snap; straight-RGB tiers | 4xHDCube4Compact (256+32 tile, wrap-pad 16); BC7 & ASTC 4×4 packs |

### Game Boy Advance · 10 Released Ports (2 TNRP · 3 SABA · 2 KirBA · 3 TriBA)

| Console | Game & ID | Static Source & Scale | Key Contract | Alpha Contract | Model Recipe & Key Lesson |
|---|---|---|---|---|---|
| [GBA] | **DBZ: Taiketsu (Model)**BDBE70 | Whole-ROM static map + anim table @0x6fc9c0 + sweeps | `8×8 RGBA FNV-1a (A=0 zeroed) · NAGBMAP1` | Binary {0,255}; straight-RGB repair (25,690 masters) | GBA standard: ROM byte accounting, held-out draw survey 99.517%, B18 blend 0.823 |
| [GBA] | **DBZ: Supersonic Warriors**AZJE70 | Static fighter table @0x608004 + LZ77 + dumps | `8×8 RGBA FNV-1a · NAGBMAP1 (23,456 char)` | Binary {0,255}; straight-RGB tiers | Per-class chains (pp, pp-checker, hdcube-blend, gtav); no B18 blend |
| [GBA] | **Sonic Advance**ASOE78 | Static ROM inventory (68,441 tiles, 96.75% bound) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binary {0,255} verified by runtime probe | spr: pp60rb40+B18; bg/metatiles: dd-usv2+B18; per-tile DDS + nearest hidden-RGB |
| [GBA] | **Sonic Advance 2**A2NE78 | Static ROM inventory (120,015 tiles, 98.11% bound) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binary {0,255} verified by runtime probe | 11,328 merged sheets; 5 single-pak units with own index.tsv; sample40 pre-approved |
| [GBA] | **Sonic Advance 3**B3SE78 | Static ROM inventory (121,937 tiles, 98.37% bound) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binary {0,255} verified by runtime probe | 16,080 merged files (9,677 spr / 6,403 bg); 98.27% pack coverage |
| [GBA] | **Kirby: Amazing Mirror**B8KE01 | Static ROM inventory (143,272 non-uniform) + sweeps | `8×8 RGBA FNV-1a + 364 4-neighbor contexts` | Binary {0,255} (agb_alpha_probe verified) | Caught 11-bit load-mask count bug; 820,348 plain + 364 context tile entries |
| [GBA] | **Kirby: Nightmare in Dream Land**A7KE01 | Static ROM inventory (124,514 tiles, 96.67% laid) | `8×8 RGBA FNV-1a + 635 4-neighbor contexts` | Binary {0,255} (upload-alpha audited) | Split 33 single-pak streams; procedural Air Grind rails explicitly excluded |
| [GBA] | **Zelda: A Link to the Past**AZLE01 | Early GBA sheet pack (lessons led to static rule) | `8×8 RGBA FNV-1a · NAGBMAP1 + LUT curve` | Binary {0,255}; ALTTP color-LUT baked | Taught why playthrough extraction drifts — drove the ≥96.5% static inventory rule |
| [GBA] | **Zelda: Four Swords**AZLE01 | Shared AZLE01 cart (separate multiplayer route) | `8×8 RGBA FNV-1a · NAGBMAP1 + FS LUT` | Binary {0,255}; FS_TMC color-LUT baked | Multi-game cartridge requires separate route accounting & LUT-baked tile dedupe |
| [GBA] | **Zelda: The Minish Cap**BZME01 | Early GBA sheet pack (paired with ALTTP/FS) | `8×8 RGBA FNV-1a · NAGBMAP1 + TMC LUT` | Binary {0,255}; FS_TMC_DARK/BRIGHT LUTs | Demonstrated piecewise-linear 5-bit color LUT baking before block compression |

### PlayStation Portable · 6 Released Ports

| Console | Game & ID | Static Source & Scale | Key Contract | Alpha Contract | Model Recipe & Key Lesson |
|---|---|---|---|---|---|
| [PSP] | **Gundam vs. Gundam NEXT PLUS (Model)**NPJH50107 | 4 AFS → word-XOR → .pzz → GIM (3,456 unique, 0 fail) | `KEYS-V2 swizzled 16×8 pitch (0 fallbacks)` | Full 0..255 (M=255; never 0x80) | PSP 2.2/2.4 standard: C1 + gtav_b18s ground; preload BC7/ASTC; 37/3,453 2% exc. |
| [PSP] | **Bleach: Heat the Soul 7**NPHG00087 | 707 FPK → PRS → TIM2/TTD (3,580 unique, 0 unacct.) | `KEYS-V2 tight linear rows + GE palette banks` | Disc 0..128 → GE min(255, a*255//128) + T8 swap | Taught the #1 alpha lesson: measure live GPU upload via miss-log probe pack first |
| [PSP] | **DBZ: Tenkaichi Tag Team**ULUS10537 | Single PACKFILE.BIN (14,097 entries, 71,391 zlib) | `KEYS-V2 level-0 TSIZE; multi-palette fallback` | Per-image M kept (many 128 opaque); soft b18s | Taught soft-alpha b18s (not hard 128 cut) and edge padding on glyph strips |
| [PSP] | **DBZ: Shin Budokai**ULUS10081 | 5 AFS → #AMT banks + EBOOT (1,524 unique) | `KEYS-V2 stride×padded rows (9 fallbacks)` | Tag Team per-image M kept (soft b18s) | Taught per-texture 2% rule (186 exceptions reported, never treated as pack fail) |
| [PSP] | **DBZ: Shin Budokai Another Road**ULUS10234 | 8 AFS → #AMB/#AMT banks (2,431 unique, 0 unacct.) | `KEYS-V2 stride×padded rows (32 fallbacks)` | Tag Team per-image M kept (soft b18s) | Caught 218 wrong stride keys early; proved 99.54% live draw hits via canonicalizer |
| [PSP] | **Ridge Racer 2**UCES00422 | EBOOT block table → RRP.DAT byte-LZ → .RTS/.RCS | `KEYS-V2 padded pitch & ceil-8 height (5,445)` | Per-image M kept; mandatory cut-out RGB fill | 292 NPOT keys differed from stored size; cut-out color fill removed edge shift |

### PlayStation 2 · 5 Released Ports

| Console | Game & ID | Static Source & Scale | Key Contract | Alpha Contract | Model Recipe & Key Lesson |
|---|---|---|---|---|---|
| [PS2] | **Ultimate Ninja 5 (Model)**SLES55605 | Scrambled DATA.CVM → gzip → CCS (9,962 unique) | `KEYS-V2 Rule B (alpha-0 CLUT) + @fullclut` | ps2-un5: msb=2, own_alpha, a0=off; 0x80 opaque | PS2 2.2/2.4 model: offline hd_fix bake, 17 ramps skipped, byte-reproducible zips |
| [PS2] | **Yu Yu Hakusho Forever**SLPS25499 | DATA.DAT (839 entries) → LZ LGTX/EBTX (2,682 uniq.) | `KEYS-V2 Rule A (full CLUT, 2,625 keys)` | PS2 rules (a) & (b); 0x80 opaque | Live 3D fight verification (1,901 frames / 591,759 upload-backed tex draws) |
| [PS2] | **DBZ: Budokai Tenkaichi 3**SLUS21678 | AFS + BPE → TexFile/TexEntry (13,225 unique, 0 unacct.) | `KEYS-V2 Rule B (876 toon ramps pass-through)` | ps2-bt3: msb=2 + own_alpha within ±8, a0=off | 6 shared-key palette bugs caught by pack-vs-masters check; cross-GPU ≤1/255 |
| [PS2] | **DBZ: Infinite World**SLUS21842 | Disc USR #AMT banks (2,788 banks, 8,465 unique) | `KEYS-V2 Rule A + 106 CLUT-free fallbacks` | ps2-iw: msb=1 + a0=on (7,427 textures clamped) | 1,086 all-alpha-0 textures preserved; 4,722 cropped originals handled cleanly |
| [PS2] | **Super Dragon Ball Z**SLUS21442 | GAME.DAT / INFO.DAT cipher → FPIX/XPIX/TIM2 (1,443) | `KEYS-V2 Rule A + 5 CLUT-free fallbacks` | ps2-sdbz: rules (a) & (b), msb=1 + a0=on (579) | First PS2 pack to bake rules (a) & (b) cleanly; validator allows 0x7F clamp value |

*Section 09 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Modules (Line-by-Line in Reading Order)

Below is the complete, self-contained reusable Nimbus toolkit needed to hash keys, derive straight-color tiers, split GBA tiles, bake PS2 GS fixups, validate DX10 DDS packs with the per-texture 2% RMS gate, and seal reproducible release zips for a **brand-new game** across all four consoles. Third-party dependencies (`numpy`, `Pillow`, BC7/ASTC encoders) are named, never reproduced; all game-specific paths are parameterized.

**Listing — 1. xxh64.py — Pure-Python XXH64 Key Hasher (Seed 0)** (Python 3 · 26 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""XXH64 (seed 0 by default) in plain Python, for checking small inputs (palettes) offline. Written from the published XXH64 algorithm
(the xxHash specification); checked in tests against the specification's test vectors."""
M = (1 << 64) - 1
P1, P2, P3, P4, P5 = 0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9, 0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5
def _rotl(x, r): return ((x << r) | (x >> (64 - r))) & M
def _round(acc, lane): acc = (acc + lane * P2) & M; acc = _rotl(acc, 31); return (acc * P1) & M
def _merge(acc, v): acc ^= _round(0, v); return (acc * P1 + P4) & M
def xxh64(data, seed=0):
    b = bytes(data); n = len(b); i = 0
    if n >= 32:
        v1, v2, v3, v4 = (seed + P1 + P2) & M, (seed + P2) & M, seed & M, (seed - P1) & M
        while i + 32 <= n:
            v1 = _round(v1, int.from_bytes(b[i:i + 8], 'little')); v2 = _round(v2, int.from_bytes(b[i + 8:i + 16], 'little'))
            v3 = _round(v3, int.from_bytes(b[i + 16:i + 24], 'little')); v4 = _round(v4, int.from_bytes(b[i + 24:i + 32], 'little')); i += 32
        h = (_rotl(v1, 1) + _rotl(v2, 7) + _rotl(v3, 12) + _rotl(v4, 18)) & M
        for v in (v1, v2, v3, v4): h = _merge(h, v)
    else: h = (seed + P5) & M
    h = (h + n) & M
    while i + 8 <= n: h ^= _round(0, int.from_bytes(b[i:i + 8], 'little')); h = (_rotl(h, 27) * P1 + P4) & M; i += 8
    if i + 4 <= n: h ^= (int.from_bytes(b[i:i + 4], 'little') * P1) & M; h = (_rotl(h, 23) * P2 + P3) & M; i += 4
    while i < n: h ^= (b[i] * P5) & M; h = (_rotl(h, 11) * P1) & M; i += 1
    h ^= h >> 33; h = (h * P2) & M; h ^= h >> 29; h = (h * P3) & M; h ^= h >> 32
    return h
def hexdigest(data, seed=0): return '%016x' % xxh64(data, seed)
```

**Listing — 2. gx.py — GameCube GX Block Sizing, Contiguous TLUT Range & tex1_ Key Naming** (Python 3 · 88 lines)

```python
"""GX texture format facts, buffer-size rules, and the tex1_ naming used by the GXRuntime renderer's texture dump
(gxcore_draw.cpp sagas_texture_dump / texture_replacement.cpp compute_referenced_tlut_hash)."""
from .xxh64 import xxh64

I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8, C4, C8, C14X2, CMPR = 0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14
TL_IA8, TL_RGB565, TL_RGB5A3 = 0, 1, 2

FORMAT_NAMES = {I4: 'I4', I8: 'I8', IA4: 'IA4', IA8: 'IA8', RGB565: 'RGB565', RGB5A3: 'RGB5A3', RGBA8: 'RGBA8',
                C4: 'C4', C8: 'C8', C14X2: 'C14X2', CMPR: 'CMPR'}
TLUT_NAMES = {TL_IA8: 'IA8', TL_RGB565: 'RGB565', TL_RGB5A3: 'RGB5A3'}

# (block width, block height) in texels; every block is 32 bytes except RGBA8 (64)
BLOCK = {I4: (8, 8), C4: (8, 8), CMPR: (8, 8),
         I8: (8, 4), IA4: (8, 4), C8: (8, 4),
         IA8: (4, 4), RGB565: (4, 4), RGB5A3: (4, 4), RGBA8: (4, 4), C14X2: (4, 4)}

def is_ci(fmt):
    return fmt in (C4, C8, C14X2)

def tex_buffer_size(w, h, fmt, mips=False, max_lod=0):
    """GXGetTexBufferSize."""
    bw, bh = BLOCK.get(fmt, (1, 1))
    bits = 64 if fmt == RGBA8 else 32
    if not mips:
        return bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
    total = 0
    while max_lod:
        total += bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
        if w == 1 and h == 1:
            return total
        w = 1 if w < 2 else w // 2
        h = 1 if h < 2 else h // 2
        max_lod -= 1
    return total

def referenced_range(fmt, base):
    """(lo, hi) palette indices referenced by the base-level bytes, or None (lo > hi)."""
    if fmt == C4:
        if not base:
            return None
        lo = min(min(b & 0xF, b >> 4) for b in set(base))
        hi = max(max(b & 0xF, b >> 4) for b in set(base))
    elif fmt == C8:
        if not base:
            return None
        lo, hi = min(base), max(base)
    else:
        vals = [((base[i] << 8) | base[i + 1]) & 0x3FFF for i in range(0, len(base) - 1, 2)]
        if not vals:
            return None
        lo, hi = min(vals), max(vals)
    return (lo, hi) if lo <= hi else None

def texture_name(w, h, fmt, data, tlut=None, ext='png'):
    """Renderer dump name for a texture, or None when the renderer would not dump it (CI without enough TLUT).
    data: texel bytes starting at the base level (may extend past it); tlut: palette bytes from the TLUT
    address on (as much as is available)."""
    base = bytes(data[:tex_buffer_size(w, h, fmt)])
    th = xxh64(base)
    if is_ci(fmt):
        if tlut is None:
            return None
        r = referenced_range(fmt, base)
        if r is None:
            return None
        lo, hi = r
        if 2 * (hi + 1) > len(tlut):
            return None
        lh = xxh64(bytes(tlut[2 * lo:2 * (hi + 1)]))
        return f'tex1_{w}x{h}_{th:016x}_{lh:016x}_{fmt}.{ext}'
    return f'tex1_{w}x{h}_{th:016x}_{fmt}.{ext}'

def parse_name(name):
    """tex1_ name -> dict(w, h, texhash, tluthash|None, fmt) or None."""
    stem = name.rsplit('/', 1)[-1].split('.', 1)[0]
    p = stem.split('_')
    if len(p) not in (4, 5) or p[0] != 'tex1':
        return None
    try:
        w, h = (int(v) for v in p[1].split('x'))
        return {'w': w, 'h': h, 'texhash': p[2], 'tluthash': p[3] if len(p) == 5 else None, 'fmt': int(p[-1])}
    except ValueError:
        return None
```

**Listing — 3. repair.py — Straight-Color Separate-Alpha Lower-Tier Derivation (4x → 3x / 2x)** (Python 3 · 185 lines)

```python
#!/usr/bin/env python3
"""Rebuild lower GX texture tiers without alpha-premultiplying their RGB.

Sources are read only. Candidate packs are immutable: masters and unchanged
lower images are hardlinks, never opened for writing. Never edit them in place.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
from io import BytesIO
import json
import os
from pathlib import Path
import re
import shutil
import sys
import time

import numpy as np
from PIL import Image, __version__ as pillow_version

def sha(data):
    return hashlib.sha256(data).hexdigest

def read_image(path):
    before = path.stat
    data = path.read_bytes
    with Image.open(BytesIO(data)) as opened:
        if opened.mode != 'RGBA':
            raise ValueError(f'Expected RGBA master/tier: {path}: {opened.mode}')
        image = opened.copy
    after = path.stat
    if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns):
        raise ValueError(f'Source changed while reading: {path}')
    return image, {'sha256': sha(data), 'bytes': len(data), 'mtime_ns': after.st_mtime_ns}

def resize_channels(master, size, binary):
    """Straight RGB and independent alpha; never resize an RGBA image."""
    rgb = master.convert('RGB').resize(size, Image.Resampling.LANCZOS)
    alpha = master.getchannel('A').resize(size, Image.Resampling.LANCZOS)
    if binary:
        alpha = alpha.point(lambda x: 255 if x >= 128 else 0)
    rgb.putalpha(alpha)
    return rgb

def binary_alpha(image):
    histogram = image.getchannel('A').histogram
    return not any(histogram[1:255])

def hidden_count(image):
    a = np.asarray(image)
    return int(np.count_nonzero((a[:, :, 3] == 0) & np.any(a[:, :, :3] != 0, axis=2)))

def process(job):
    source, destination, name = job
    source = Path(source)
    destination = Path(destination) if destination else None
    m = re.match(r'^tex1_(\d+)x(\d+)_', name)
    if not m:
        raise ValueError(f'Unrecognized texture key: {name}')
    width, height = map(int, m.groups)
    master, metadata = read_image(source / '4x' / name)
    if master.size != (width * 4, height * 4):
        raise ValueError(f'Wrong master dimensions: {name}: {master.size}')
    result = {'name': name, 'master': metadata, 'master_hidden_rgb_pixels': hidden_count(master), 'tiers': {}}
    for tier in (2, 3):
        old, oldmeta = read_image(source / f'{tier}x' / name)
        size = (width * tier, height * tier)
        if old.size != size:
            raise ValueError(f'Wrong lower dimensions: {name}: {old.size}')
        # Infer the existing threshold policy from both the master and lower
        # tier, then REQUIRE exact alpha agreement. This also handles masters
        # whose originally continuous alpha happened to saturate to 0/255.
        binary = binary_alpha(master) and binary_alpha(old)
        repaired = resize_channels(master, size, binary)
        if repaired.getchannel('A').tobytes != old.getchannel('A').tobytes:
            raise ValueError(f'Alpha-policy mismatch; source must be reviewed: {tier}x/{name}')
        changed = repaired.tobytes != old.tobytes
        entry = {'source': oldmeta, 'rgb_changed': changed, 'binary_alpha': binary,
                 'alpha_identical': True, 'old_hidden_rgb_pixels': hidden_count(old),
                 'new_hidden_rgb_pixels': hidden_count(repaired)}
        if changed:
            encoded = BytesIO
            repaired.save(encoded, format='PNG', compress_level=6)
            payload = encoded.getvalue
            entry.update(bytes=len(payload), sha256=sha(payload), storage='new-png')
            if destination:
                # Conservative reserve against concurrent builds. Individual
                # jobs are bounded; at most --workers writes race this check.
                if shutil.disk_usage(destination).free < len(payload) + 2 * 1024**3:
                    raise OSError('Less than 2 GiB reserve; refusing further output')
                with (destination / f'{tier}x' / name).open('xb') as stream:
                    stream.write(payload)
        else:
            entry.update(bytes=oldmeta['bytes'], sha256=oldmeta['sha256'], storage='source-hardlink')
            if destination:
                os.link(source / f'{tier}x' / name, destination / f'{tier}x' / name)
        result['tiers'][str(tier)] = entry
    if destination:
        os.link(source / '4x' / name, destination / '4x' / name)
    return result

def main:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('source', type=Path)
    p.add_argument('--output', type=Path, help='Fresh candidate directory; omit for audit only')
    p.add_argument('--report', required=True, type=Path)
    p.add_argument('--sample', type=int, default=0, help='Deterministic hash-ranked sample, audit only')
    p.add_argument('--workers', type=int, default=4)
    args = p.parse_args
    if args.workers < 1 or args.sample < 0:
        p.error('workers must be positive and sample nonnegative')
    source = args.source.resolve(strict=True)
    if args.report.resolve.is_relative_to(source):
        p.error('Reports must not be written into the source tree')
    if args.report.exists or args.report.with_suffix('.jsonl').exists:
        p.error('Report already exists; choose a fresh report path')
    names = sorted(x.name for x in (source / '4x').glob('*.png'))
    if not names:
        p.error('No PNG masters')
    for tier in (2, 3):
        if set(names) != {x.name for x in (source / f'{tier}x').glob('*.png')}:
            p.error(f'{tier}x filename set differs from 4x')
    if args.output and args.sample:
        p.error('Sampling is audit only')
    total = len(names)
    if args.sample:
        names = sorted(names, key=lambda s: sha(s.encode))[:args.sample]
    destination = args.output.absolute if args.output else None
    if destination:
        if destination.resolve.is_relative_to(source) or source.is_relative_to(destination.resolve):
            p.error('Output and source must be separate trees')
        destination.mkdir(parents=True, exist_ok=False)
        for tier in (2, 3, 4):
            (destination / f'{tier}x').mkdir
        (destination / 'IMMUTABLE-CANDIDATE.txt').write_text(
            '4x masters and pixel-identical lower tiers are hardlinks to the source.\n'
            'Do not edit ANY candidate image in place: replace files with new inodes.\n'
            f'Source: {source}\n', encoding='utf-8')
    args.report.parent.mkdir(parents=True, exist_ok=True)
    started = time.monotonic
    records = []
    with args.report.with_suffix('.jsonl').open('x') as log:
        with ProcessPoolExecutor(max_workers=args.workers) as executor:
            for record in executor.map(process, [(str(source), str(destination) if destination else None, n) for n in names], chunksize=1):
                records.append(record)
                log.write(json.dumps(record, sort_keys=True) + '\n')
                log.flush
                if len(records) % 100 == 0:
                    print(f'{source.name}: {len(records)}/{len(names)}', flush=True)
    tiers = {}
    for tier in ('2', '3'):
        entries = [r['tiers'][tier] for r in records]
        tiers[tier] = {'images': len(entries), 'rgb_changed': sum(e['rgb_changed'] for e in entries),
                       'hidden_rgb_restored_images': sum(e['new_hidden_rgb_pixels'] > e['old_hidden_rgb_pixels'] for e in entries),
                       'source_bytes': sum(e['source']['bytes'] for e in entries),
                       'destination_logical_bytes': sum(e['bytes'] for e in entries),
                       'new_storage_bytes': sum(e['bytes'] for e in entries if e['rgb_changed']),
                       'alpha_identical_images': sum(e['alpha_identical'] for e in entries)}
    summary = {'schema': 1, 'source': str(source), 'destination': str(destination) if destination else None,
               'method': 'independent RGB/L alpha LANCZOS, existing binary threshold 128, exact alpha gate',
               'source_images': total, 'audited_images': len(records), 'tiers': tiers,
               'masters_hidden_rgb_images': sum(r['master_hidden_rgb_pixels'] > 0 for r in records),
               'master_logical_bytes': sum(r['master']['bytes'] for r in records), 'master_new_storage_bytes': 0,
               'estimated_full_new_storage_bytes': round(sum(t['new_storage_bytes'] for t in tiers.values) * total / len(records)),
               'python': sys.version.split[0], 'pillow': pillow_version, 'elapsed_seconds': round(time.monotonic - started, 2)}
    args.report.write_text(json.dumps(summary, indent=2) + '\n')
    if destination:
        metadata = json.loads((source / 'manifest.json').read_text)
        metadata['repair'] = summary
        (destination / 'manifest.json').write_text(json.dumps(metadata, indent=2) + '\n')
        if (source / 'README.txt').exists:
            shutil.copyfile(source / 'README.txt', destination / 'UPSTREAM-README.txt')
    print(json.dumps(summary, indent=2), flush=True)

if __name__ == '__main__':
    main
```

**Listing — 4. gba_tile_split.py — GBA NAGBMAP1 Tile Splitter, LUT Baker & 4×4-Block Hidden-RGB Fill** (Python 3 · 198 lines)

```python
#!/usr/bin/env python3
"""GBA tier -> one texture per unique HD tile, the input form of texpack.py's gba profile for a rule 3.8 tile pack.

A GBA tier is master sheets addressed by a NAGBMAP1 map (renderer/base/native/sagas/agb_assets.cpp open_source). Encoded as
sheets, a sheet's mip levels blend neighbouring tiles, so a loader cannot give each tile its own chain (sheet mip-bleed rule).
This writes every distinct replacement tile as its own PNG and a map that points each entry at it:

  OUT/<N>x/tiles/<hh>/<hash16>.png   one (8*N)^2 RGBA tile, cropped from its sheet as agb_assets.cpp crops it, the entry's
                                     lut_id curve baked in (agb_assets.cpp apply_lut, before any reduction: gba #2374);
                                     deduplicated by the resulting pixels (never by the plain lookup hash)
  OUT/<N>x/map.nagbmap               NAGBMAP1, the same entries in the same order; image = the tile, x = y = 0, lut_id = 0
                                     (baked); flips unchanged (applied at sampling: plain = entry flips, context = display flips)
  OUT/<N>x/split.json                counts and hashes
  OUT/../manifest.json               the pack source's manifest (texpack.py build needs one): game id, the masters list hash,
                                     one row per tier split so far

Hidden RGB (offline codec fix-up): a texel with alpha 0 is never shown (GBA shader: alpha 0 = empty) and has zero
weight in every mip (gecore append_pack_mips weights RGB by alpha) and in the old run-time reduction (agb_compositor.cpp), but its
RGB still costs the block codec: Lanczos ringing divided by a tiny alpha leaves pure red / green / white under alpha 0, and BC7 /
ASTC must fit those beside the real colours. --hidden-rgb nearest (the default) gives every alpha-0 texel the RGB of the nearest
alpha > 0 texel in its own 4x4 block, else in the tile (all zero for a fully transparent tile). Visible texels and every alpha
value stay bit-identical; --hidden-rgb keep leaves the crop as it is.

Nothing is resampled; the sheets and the input map are only read. Usage:
  gba_tile_split.py --map TIER/map.nagbmap --images TIER_IMAGE_ROOT --out OUT/<N>x --game-id ID --title NAME --pack-name STEM --masters-tsv masters-4x.tsv [--jobs N]
"""
import argparse, hashlib, json, os, struct, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ENTRY = struct.Struct('<QQIHHBB6x')

def rep5(c): return (c << 3) | (c >> 2)

def build_lut256(xs, ys):
    """agb_assets.cpp build_lut256: piecewise-linear 8-bit curve through the knots, C integer rounding."""
    n, out = len(xs), []
    for v in range(256):
        if v <= xs[0]: out.append(ys[0]); continue
        if v >= xs[n - 1]: out.append(ys[n - 1]); continue
        k = 0
        while k + 1 < n and xs[k + 1] < v: k += 1
        dx, dy, t = xs[k + 1] - xs[k], ys[k + 1] - ys[k], v - xs[k]
        num = dy * t
        q = (num + dx // 2) // dx if num >= 0 else -((-num + dx // 2) // dx)
        out.append(max(0, min(255, ys[k] + q)))
    return bytes(out)

def lut_id5(dst5): return build_lut256([rep5(i) for i in range(32)], [rep5(d) for d in dst5])

def lut_alttp(src5, dst5): return build_lut256([rep5(s) for s in src5[:26]] + [255], [rep5(d) for d in dst5[:26]] + [255])

ID5 = list(range(32))
BRIGHTEN1 = list(range(1, 32)) + [31]
FS_TMC_DARK = [0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 30, 31]
FS_TMC_BRIGHT = [0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 30, 31, 31, 31]
ALTTP1 = [0, 3, 4, 5, 6, 7, 8, 9, 11, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 31, 31, 31, 31, 31]
ALTTP2 = [0, 0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 27, 28, 29, 29, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31]
LUT256 = [lut_id5(ID5), lut_id5(BRIGHTEN1), lut_id5(FS_TMC_DARK), lut_id5(FS_TMC_BRIGHT), lut_alttp(ALTTP1, ID5), lut_alttp(ALTTP1, ALTTP2)]
# agb_assets.cpp static_asserts (the same knots), so a drift from the runtime table stops here
assert LUT256[1][rep5(20)] == rep5(21) and LUT256[1][rep5(28)] == rep5(29) and LUT256[1][255] == 255
assert LUT256[2][rep5(2)] == 0 and LUT256[2][rep5(27)] == rep5(25) and LUT256[3][rep5(1)] == rep5(4)
assert LUT256[4][rep5(3)] == rep5(1) and LUT256[4][rep5(30)] == rep5(25) and LUT256[4][255] == 255
assert LUT256[5][rep5(3)] == 0 and LUT256[5][rep5(30)] == rep5(30) and LUT256[5][255] == 255

def apply_lut(rgba, lut_id):
    """agb_assets.cpp apply_lut: an id outside the table is identity; alpha-0 texels keep their RGB."""
    if not lut_id or lut_id >= len(LUT256): return rgba
    t = np.frombuffer(LUT256[lut_id], np.uint8)
    out = rgba.copy
    vis = out[..., 3] != 0
    out[..., :3][vis] = t[out[..., :3][vis]]
    return out

def read_map(path):
    data = Path(path).read_bytes
    magic, scale, np_, nc, ni = struct.unpack_from('<8s4I', data)
    if magic != b'NAGBMAP1': sys.exit(f'{path}: not NAGBMAP1')
    at, entries = 24, []
    for _ in range(np_ + nc):
        entries.append(list(ENTRY.unpack_from(data, at))); at += ENTRY.size
    paths = []
    for _ in range(ni):
        n, = struct.unpack_from('<I', data, at); at += 4
        paths.append(data[at:at + n].decode('utf-8')); at += n
    if at != len(data): sys.exit(f'{path}: {len(data) - at} trailing bytes')
    return scale, np_, nc, entries, paths, hashlib.sha256(data).hexdigest

def fill_hidden(tile):
    """alpha-0 texels take the RGB of the nearest alpha > 0 texel of their 4x4 block, else of the tile (squared distance, lowest
    index on a tie); a tile with no visible texel becomes all zero. Alpha and visible texels are untouched."""
    vis = tile[..., 3] != 0
    if vis.all: return tile
    out = tile.copy
    if not vis.any:
        out[...] = 0; return out
    side = tile.shape[0]
    yy, xx = np.mgrid[0:side, 0:side]
    vy, vx = yy[vis], xx[vis]
    hy, hx = yy[~vis], xx[~vis]
    d = (hy[:, None] - vy[None, :]) ** 2 + (hx[:, None] - vx[None, :]) ** 2
    same_block = ((hy[:, None] >> 2) == (vy[None, :] >> 2)) & ((hx[:, None] >> 2) == (vx[None, :] >> 2))
    d = np.where(same_block, d, d + (1 << 20))   # a visible texel of the same block always wins over one outside it
    pick = d.argmin(1)
    out[hy, hx, :3] = tile[vy[pick], vx[pick], :3]
    return out

def crop_sheet(job):
    """Every (x, y, lut) crop of one sheet -> [(entry indices, sha256, rgba bytes)]."""
    root, rel, side, scale, wants, hidden = job
    im = np.asarray(Image.open(Path(root) / rel).convert('RGBA'))
    out = []
    for (x, y, lut), idx in wants.items:
        px, py = x * scale, y * scale
        if py + side > im.shape[0] or px + side > im.shape[1]:
            raise SystemExit(f'{rel}: tile ({x},{y}) outside the {im.shape[1]}x{im.shape[0]} sheet')
        tile = apply_lut(im[py:py + side, px:px + side], lut)
        if not np.isin(tile[..., 3], (0, 255)).all:   # the renderer's compressed-alpha rule rests on this (agb_compositor_shader.h hd_load)
            raise SystemExit(f'{rel}: tile ({x},{y}) has alpha other than 0 / 255')
        if hidden == 'nearest': tile = fill_hidden(tile)
        tile = np.ascontiguousarray(tile)
        b = tile.tobytes
        out.append((idx, hashlib.sha256(b).hexdigest, b))
    return out

def main:
    ap = argparse.ArgumentParser
    ap.add_argument('--map', type=Path, required=True)
    ap.add_argument('--images', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True, help='the tier folder to write, <...>/<N>x (must not exist)')
    ap.add_argument('--game-id', required=True)
    ap.add_argument('--title', required=True, help='the brand-clean game name the launcher shows ("game" in the manifest)')
    ap.add_argument('--pack-name', required=True, help='the pack stem, e.g. SABA-Speedster-Advance-1')
    ap.add_argument('--masters-tsv', type=Path, required=True, help='the 4x masters record the tier was made from')
    ap.add_argument('--hidden-rgb', choices=('nearest', 'keep'), default='nearest', help='RGB under alpha 0 (see above)')
    ap.add_argument('--jobs', type=int, default=os.cpu_count or 4)
    a = ap.parse_args
    scale, np_, nc, entries, paths, map_sha = read_map(a.map)
    if a.out.name != f'{scale}x': sys.exit(f'--out must end in {scale}x (the map scale)')
    if a.out.exists: sys.exit(f'{a.out} exists; write a new folder')
    side = 8 * scale
    per_sheet = {}
    for i, (tile, ctx, image, x, y, flips, lut) in enumerate(entries):
        per_sheet.setdefault(image, {}).setdefault((x, y, lut), []).append(i)
    a.out.mkdir(parents=True)
    tiles, entry_tile, written = {}, [None] * len(entries), 0
    jobs = [(str(a.images), paths[img], side, scale, wants, a.hidden_rgb) for img, wants in sorted(per_sheet.items)]
    with ProcessPoolExecutor(a.jobs) as pool:
        for result in pool.map(crop_sheet, jobs, chunksize=8):
            for idx, h, b in result:
                if h not in tiles:
                    rel = f'tiles/{h[:2]}/{h[:16]}.png'
                    tiles[h] = (len(tiles), rel)
                    dst = a.out / rel
                    dst.parent.mkdir(parents=True, exist_ok=True)
                    Image.frombytes('RGBA', (side, side), b).save(dst, optimize=False)
                    written += 1
                for i in idx: entry_tile[i] = tiles[h][0]
    rels = [None] * len(tiles)
    for h, (n, rel) in tiles.items: rels[n] = rel
    if len(set(r[-20:] for r in rels)) != len(rels): sys.exit('tile name collision on 16 hex digits')
    with open(a.out / 'map.nagbmap', 'wb') as f:
        f.write(struct.pack('<8s4I', b'NAGBMAP1', scale, np_, nc, len(rels)))
        for (tile, ctx, image, x, y, flips, lut), t in zip(entries, entry_tile):
            f.write(ENTRY.pack(tile, ctx, t, 0, 0, flips, 0))
        for rel in rels:
            e = rel.encode; f.write(struct.pack('<I', len(e)) + e)
    lut_entries = sum(1 for e in entries if e[6])
    report = {'tool': 'gba_tile_split.py', 'scale': scale, 'side': side, 'plain': np_, 'contexts': nc, 'source_images': len(paths),
              'source_map_sha256': map_sha, 'unique_tiles': len(rels), 'entries_with_lut': lut_entries, 'hidden_rgb': a.hidden_rgb,
              'map_sha256': hashlib.sha256((a.out / 'map.nagbmap').read_bytes).hexdigest,
              'tile_bytes_rgba8': len(rels) * side * side * 4}
    (a.out / 'split.json').write_text(json.dumps(report, indent=2) + '\n')
    mf = a.out.parent / 'manifest.json'
    man = json.loads(mf.read_text) if mf.exists else {'game': a.title, 'game_id': a.game_id, 'pack': a.pack_name, 'form': 'gba-tiles-v1 (gba_tile_split.py): one texture per unique tile',
                                                          'masters_tsv_sha256': hashlib.sha256(a.masters_tsv.read_bytes).hexdigest, 'tiers': {}}
    if man['game_id'] != a.game_id or man['masters_tsv_sha256'] != hashlib.sha256(a.masters_tsv.read_bytes).hexdigest:
        sys.exit(f'{mf}: another game or masters record')
    man['tiers'][f'{scale}x'] = report
    mf.write_text(json.dumps(man, indent=2) + '\n')
    print(json.dumps(report))

if __name__ == '__main__':
    main
```

**Listing — 5. ps2_fixup.py — Bit-Exact Offline PS2 GS Alpha MSB Clamp, A=0 RGB Restore & Mip Chains** (Python 3 · 83 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""PS2 HD fix-up, done offline: a bit-exact port of the run-time steps of the shared PS2 renderer, so the pack builder can bake them.

Source of truth (read-only, <NIMBUS_ROOT>): renderer/base/graphics/gscore/src/gs_hw.cpp
  hd_fix          :2045-2085  (struct HdJob :2016; the job is set up in select_texture :1872-1874)
  hd_build_mips   :2027-2042
Every integer step below follows those lines; tests/test_ps2_fixup.py checks this port against a C++ build of the SAME function bodies
(tests/hd_fix_ref.cpp, the lines copied verbatim) on random inputs.

Inputs are numpy arrays:
  px    (h, w, 4) uint8   the pack image (straight RGBA, GS alpha scale: 0x80 = opaque), level 0, logical size = key size x tier
  orig  (oh, ow, 4) uint8 the original texture's texels as the renderer decodes them (decode_upload_tex): offline, the extraction's PNG of
                          the key's disc palette (rows in stored order = GS order: GS row-order contract)
Settings (what select_texture gives the job, by game flag):
  msb       0 off, 1 MSB clamp, 2 the original's alpha    (kGs21KeyColours games: 2; others: NIMBUS_PS2_HD_ALPHA_MSB, default 1)
  own_alpha bool   (kGs21KeyColours && GSCORE_BT3_HD_RGB default on: True for SLUS21678 and SLES55605)
  a0        bool   alpha-0 RGB restore (NIMBUS_PS2_HD_A0_RGB default on, but off for a kGs21KeyColours game: job->a0 = hd_a0 && !(kc && bt3_hd_rgb))
"""
import numpy as np

def hd_fix(px, orig, msb, own_alpha, a0):
    """returns (fixed px copy, info dict): info = msb (after the 2 -> 1 decision), changed, a0px, max_alpha, min_alpha"""
    px = np.array(px, dtype=np.uint8, copy=True)
    h, w = px.shape[:2]
    info = {'msb_in': msb, 'msb': msb, 'changed': 0, 'a0px': 0, 'orig_alo': None, 'orig_ahi': None, 'hd_alo': None, 'hd_ahi': None}
    if orig is not None and orig.size:
        oh, ow = orig.shape[:2]
        oa = orig[..., 3].astype(np.int64)
        if msb == 2 and own_alpha:   # :2051-2056
            olo, ohi = int(oa.min), int(oa.max); ha = px[..., 3]; hlo, hhi = int(ha.min), int(ha.max)
            info.update(orig_alo=olo, orig_ahi=ohi, hd_alo=hlo, hd_ahi=hhi)
            if abs(ohi - hhi) <= 8 and abs(olo - hlo) <= 8: msb = 1
        info['msb'] = msb
        x = np.arange(w, dtype=np.int64); y = np.arange(h, dtype=np.int64)
        ox = np.minimum(ow - 1, ((x * 2 + 1) * ow) // (w * 2))                     # :2058 (uint64 division of non-negatives)
        fx = ((x * 2 + 1) * ow * 128) // w - 128                                    # int64; the numerator is positive, so C++ '/' = floor
        x0 = np.maximum(0, fx >> 8); x1 = np.minimum(ow - 1, x0 + (fx >= 0)); wx = np.where(fx < 0, 0, fx & 255)
        oy = np.minimum(oh - 1, ((y * 2 + 1) * oh) // (h * 2))                     # :2060
        fy = ((y * 2 + 1) * oh * 128) // h - 128
        y0 = np.maximum(0, fy >> 8); y1 = np.minimum(oh - 1, np.maximum(0, fy >> 8) + (fy >= 0)); wy = np.where(fy < 0, 0, fy & 255)
        ov = orig[oy[:, None], ox[None, :]]                                         # (h, w, 4): the nearest original texel (centre)
        ova = ov[..., 3].astype(np.int64)
        if a0:   # :2066-2074
            m = ova == 0
            if m.any:
                c00 = orig[y0[:, None], x0[None, :]].astype(np.int64); c10 = orig[y0[:, None], x1[None, :]].astype(np.int64)
                c01 = orig[y1[:, None], x0[None, :]].astype(np.int64); c11 = orig[y1[:, None], x1[None, :]].astype(np.int64)
                WX = wx[None, :, None]; WY = wy[:, None, None]
                top = c00[..., :3] * (256 - WX) + c10[..., :3] * WX; bot = c01[..., :3] * (256 - WX) + c11[..., :3] * WX
                rgb = ((top * (256 - WY) + bot * WY + 32768) >> 16).astype(np.uint8)
                px[..., :3][m] = rgb[m]; info['a0px'] = int(m.sum)
        if msb:   # :2075-2079
            a = px[..., 3].astype(np.int64)
            if msb == 2: na = ova
            else:
                om = ova >= 0x80
                na = np.where(om & (a < 0x80), 0x80, np.where(~om & (a >= 0x80), 0x7F, a))
            info['changed'] = int((na != a).sum); px[..., 3] = na.astype(np.uint8)
    info['max_alpha'] = int(px[..., 3].max); info['min_alpha'] = int(px[..., 3].min)   # :2083
    return px, info

def hd_build_mips(px, msb):
    """levels 1.. of gs_hw.cpp hd_build_mips (:2027-2042): RGB = alpha-weighted mean of the 2x2 (plain mean where all four alpha are 0);
    alpha = the top-left texel's when msb != 0 (the MSB / slot-number rule), else the plain mean. Returns a list of (h, w, 4) uint8."""
    out = []; src = px.astype(np.int64); h, w = src.shape[:2]
    while w > 1 or h > 1:
        nw, nh = max(1, w // 2), max(1, h // 2)
        xs = np.arange(nw); ys = np.arange(nh)
        X0 = np.minimum(2 * xs, w - 1); X1 = np.minimum(2 * xs + 1, w - 1); Y0 = np.minimum(2 * ys, h - 1); Y1 = np.minimum(2 * ys + 1, h - 1)
        q = [src[Y0[:, None], X0[None, :]], src[Y0[:, None], X1[None, :]], src[Y1[:, None], X0[None, :]], src[Y1[:, None], X1[None, :]]]
        a = [t[..., 3] for t in q]; asum = a[0] + a[1] + a[2] + a[3]
        d = np.zeros((nh, nw, 4), dtype=np.int64)
        for ch in range(3):
            c = sum(q[k][..., ch] * a[k] for k in range(4)); cu = sum(q[k][..., ch] for k in range(4))
            d[..., ch] = np.where(asum > 0, (c + asum // 2) // np.maximum(asum, 1), (cu + 2) // 4)
        d[..., 3] = q[0][..., 3] if msb else (asum + 2) // 4
        d = d.astype(np.uint8); out.append(d); src = d.astype(np.int64); w, h = nw, nh
    return out

def append_pack_mips(px):
    """levels 1.. of the PSP rule (PSP mip-chain reference append_pack_mips): RGB alpha-weighted, alpha the plain mean; for comparison only"""
    return hd_build_mips(px, 0)
```

**Listing — 6. texpack.py (Core Contract) — DX10 DDS Validator, 2% RMS Gate, Sidecar Rewriter & PS2 Variant Planner** (Python 3 · 186 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""tools/texpack: the shared Nimbus pack builder (full preload, compressed packs.

generalised by a PROFILE (profiles/<name>.json):
  psp      PSP reference behaviour unchanged: same policy, codec arguments, DDS bytes, journal rows, summary and manifest (tests/test_texpack.py
           runs both on the same inputs and compares). PSP packs (Gundam vs. Gundam NEXT PLUS and the other PSP games).
  ps2-un5  Naruto Shippuden: Ultimate Ninja 5 (SLES55605): the run-time steps of the PS2 renderer's HD path are BAKED here
           (ps2_fixup.py = gs_hw.cpp hd_fix; the codec's PS2 profile = hd_build_mips), palette variants become their own files, the PS2
           header words 60 / 64 / 68 are written, a pack-root ps2-bake.tsv records each bake, the report labels resident sizes "calculated".
Commands:
  build   SOURCES... --output DIR --report DIR --format bc7|astc4 --codec CODEC [--profile NAME] [--jobs N] [--resume] [--tier N]
          (--tier N: only tier N of the sources: a master zip that holds 2x / 3x / 4x gives three one-tier packs, each naming that master)
          [ps2: --orig DIR --keys keys.tsv --images images.tsv [--extra-palettes FILE.jsonl --indices DIR] [--release-name NAME]]
  merge   PACK... --output DIR --report DIR          one multi-tier pack from finished one-tier packs of the same profile and format
          (byte copies, every DDS re-validated; summary = the tiers' summaries)
Contract, journal, strict resume and the quality rule: README.md. Never executes pack data.
"""
import argparse, concurrent.futures, hashlib, io, json, math, os, re, shutil, struct, subprocess, sys, tempfile, threading, time, zipfile
from pathlib import Path, PurePosixPath
HERE = Path(__file__).resolve.parent
sys.path.insert(0, str(HERE))

# PER-TEXTURE QUALITY RULE, unchanged from the GvG builder: the quality check is PER TEXTURE, about 2% RMS against
# the master, colour and alpha each; a texture that fails ships its ORIGINAL pixels in a marked full-mip DDS; one texture never withholds the
# pack. Never tighten this, add a per-pixel or endpoint rule, or make a failure fatal without explicit review.
RMS_MAX = 0.02
PSNR_MIN = -20 * math.log10(RMS_MAX)   # 33.98 dB

def load_profile(name):
    p = Path(name) if name.endswith('.json') else HERE / 'profiles' / (name + '.json')
    prof = json.loads(p.read_text); prof['_file'] = str(p); prof['_sha256'] = hashlib.sha256(p.read_bytes).hexdigest; return prof

def psnr(sse, count): return None if not sse else 10 * math.log10(65025 * count / sse)
def within_rms(sse, pixels, rms_max=RMS_MAX):
    floor = -20 * math.log10(rms_max)   # a profile may carry the owner's own bound ("rms_max"); RMS_MAX otherwise
    rgb = psnr(sum(sse[:3]), pixels * 3); alpha = psnr(sse[3], pixels) if len(sse) > 3 else None
    return (rgb is None or rgb >= floor) and (alpha is None or alpha >= floor)
def digest(path):
    with Path(path).open('rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

def validate(path, fmt, ps2=False):
    """the finished-DDS contract (DX10 DDS validator, plus the PS2 words when ps2); returns the resident payload bytes"""
    b = Path(path).read_bytes
    if len(b) < 148: raise ValueError('truncated DDS')
    u = lambda off: struct.unpack_from('<I', b, off)[0]
    w, h, lw, lh = u(16), u(12), u(44), u(48)
    original = u(128) == 28
    levels = max(w, h).bit_length
    size = sum(max(1, w >> m) * max(1, h >> m) * 4 if original else ((max(1, w >> m) + 3) // 4) * ((max(1, h >> m) + 3) // 4) * 16 for m in range(levels))
    physical = (w == lw and h == lh) if original else (w == (lw + 3) & ~3 and h == (lh + 3) & ~3)
    metadata = (u(40) == 3 and u(56) == 1) if original else (u(40) == 2 and u(56) == 0 and u(128) == {'bc7': 98, 'astc4': 134}[fmt])
    if (original and (not u(8) & 8 or u(20) != w * 4)): raise ValueError('original-pixel DDS pitch is invalid')
    if (u(0) != 0x20534444 or u(4) != 124 or u(76) != 32 or not u(80) & 4 or u(84) != 0x30315844 or u(136) != 0 or u(112) != 0 or u(24) > 1 or not u(8) & 0x20000
            or w > 16384 or h > 16384 or u(36) != 0x5053504e or not metadata or u(28) != levels or not lw or not lh or not physical
            or u(32) > 255 or u(52) > 255 or u(132) != 3 or u(140) != 1 or len(b) != 148 + size):
        raise ValueError('invalid finished DDS contract: ' + str(path))
    if ps2:
        if not u(68) & 1 or u(60) > u(52) or not (u(64) & 0xffff) or not (u(64) >> 16): raise ValueError('invalid PS2 words 60/64/68: ' + str(path))
    elif u(60) or u(64) or u(68): raise ValueError('PSP DDS carries PS2 words: ' + str(path))
    return size

# ------------------------------------------------------------------------------------------------ sources
TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*tex1_[^/]+\.png)$', re.IGNORECASE)
ANY_TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*[^/]+\.png)$', re.IGNORECASE)   # profiles with "path_keys" (GBA sheets: <set>/<hash>.png)
def scan_sources(sources, ap, pattern=None):
    pattern = pattern or TIER_PNG
    entries = {}; source_manifest = []; pack_manifests = []
    for src in sources:
        source_manifest.append({'path': str(src), 'sha256': digest(src) if src.is_file else None})
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                names = [i.filename for i in archive.infolist if not i.is_dir]
                for n in names:
                    if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads(archive.read(n)))
        else:
            if any(p.is_symlink for p in src.rglob('*')): ap.error('source symlinks unsupported')
            names = [p.relative_to(src).as_posix for p in src.rglob('*') if p.is_file]
            for n in names:
                if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads((src / n).read_text))
        for name in names:
            if '..' in PurePosixPath(name).parts or '\\' in name: ap.error('unsafe source name')
            match = pattern.search(name)
            if not match: continue
            rel = match[1]
            if rel in entries: ap.error('duplicate texture path: ' + rel)
            entries[rel] = (src, name)
    return entries, source_manifest, pack_manifests

def read_sidecar(sources, rel):
    """a non-texture file of the sources by its tier-relative name (profile "sidecars", e.g. 2x/map.nagbmap); None when no source has it"""
    for src in sources:
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                hit = [n for n in archive.namelist if n == rel or n.endswith('/' + rel)]
                if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
                if hit: return archive.read(hit[0])
        else:
            hit = [p for p in src.rglob(PurePosixPath(rel).name) if p.is_file and p.as_posix.endswith('/' + rel)]
            if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
            if hit: return hit[0].read_bytes
    return None

def nagbmap_dds(data):
    """a GBA tile map (NAGBMAP1: magic8, scale, plain, context, images u32; 32-byte entries; images x (u32 length, path): agb_assets.cpp open_source)
    with every image path's .png turned into .dds: the same entries naming the finished DDS sheets"""
    if data[:8] != b'NAGBMAP1': raise ValueError('not a NAGBMAP1 map')
    scale, n_plain, n_context, n_images = struct.unpack_from('<4I', data, 8); pos = 24 + 32 * (n_plain + n_context); out = [data[:pos]]
    for _ in range(n_images):
        n, = struct.unpack_from('<I', data, pos); path = data[pos + 4:pos + 4 + n]; pos += 4 + n
        if len(path) != n or not path.lower.endswith(b'.png'): raise ValueError('map image path is not a .png: ' + repr(path[:80]))
        path = path[:-4] + b'.dds'; out.append(struct.pack('<I', len(path)) + path)
    if pos != len(data): raise ValueError('map has bytes after its image table')
    return b''.join(out)
SIDECAR_REWRITE = {'nagbmap-dds': nagbmap_dds}

_zips = threading.local
def read_source(entries, rel):
    src, name = entries[rel]
    if src.is_file:   # one open archive per worker thread: a master zip of 100,000 members (the GBA sheets) is not re-indexed for every texture
        if not hasattr(_zips, 'open'): _zips.open = {}
        if src not in _zips.open: _zips.open[src] = zipfile.ZipFile(src)
        return _zips.open[src].read(name)
    return (src / name).read_bytes

# ------------------------------------------------------------------------------------------------ PS2 bake inputs
def read_tsv(path):
    lines = Path(path).read_text.splitlines; hdr = lines[0].split('\t')
    return [dict(zip(hdr, l.split('\t'))) for l in lines[1:] if l]

def ps2_plan(a, prof, entries, ap):
    """per output: (output rel, source rel, orig spec, variant clut or '', bake clut). orig spec = ('png', name) or ('pal', index-plane, palette)"""
    keys = {r['key']: r for r in read_tsv(a.keys)}
    variants = {}
    import csv
    csv.field_size_limit(10 ** 9)
    with open(a.images, newline='') as f:
        rd = csv.reader(f, delimiter='\t'); hdr = next(rd); ix = {k: i for i, k in enumerate(hdr)}
        for row in rd:
            k, png, full = row[ix['key']], row[ix['png']], row[ix['key_full']]
            if not k or not png or k not in keys: continue
            fc = full.split('_')[3] if full.count('_') == 4 else ''
            variants.setdefault(k, {}).setdefault(png, set).add(fc)
    extra = {}
    if a.extra_palettes:
        for line in Path(a.extra_palettes).read_text.splitlines:
            if not line.strip: continue
            e = json.loads(line); k = e['key']; fc = e['full_clut'].lower; pal = bytes.fromhex(e['palette'])
            if k not in keys: ap.error('extra palette for a key the pack does not have: ' + k)
            need = {'19': 1024, '20': 64}.get(k.rsplit('_', 1)[1])
            if need is None or len(pal) != need or not re.fullmatch(r'[0-9a-f]{16}', fc): ap.error('extra palette: a T8 key takes 256, a T4 key 16 RGBA entries, full_clut 16 hex: ' + k)
            import xxh64
            if xxh64.hexdigest(pal) != fc: ap.error(f'extra palette: full_clut {fc} is not the xxh64 of the palette given ({xxh64.hexdigest(pal)}): {k}')
            import xxh64 as _x; cc = bytearray(pal); cc[3::4] = bytes(len(pal) // 4)
            if _x.hexdigest(bytes(cc)) != k.split('_')[3]: ap.error(f'extra palette: its colours-only hash is not the key\'s CLUT part (rule B): {k}')
            extra.setdefault(k, {})[fc] = pal
    plan = []
    for rel in sorted(entries):
        tier_dir = PurePosixPath(rel).parts[0]; key = PurePosixPath(rel).stem
        if key not in keys: ap.error('a source texture has no keys.tsv row: ' + rel)
        owner = keys[key]['png']; vs = variants.get(key, {})
        owner_cluts = sorted(vs.get(owner, {''}))
        if len(owner_cluts) != 1: ap.error(f'{key}: the owner PNG has {len(owner_cluts)} full CLUT hashes')
        bake = owner_cluts[0]
        out = PurePosixPath(rel).with_suffix('.dds').as_posix
        plan.append((out, rel, ('png', owner), '', bake))
        seen = {bake}
        for png in sorted(vs):
            if png == owner: continue
            for fc in sorted(vs[png]):
                if fc in seen: continue
                seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('png', png), fc, fc))
        for fc in sorted(extra.get(key, {})):
            if fc in seen: continue
            if not a.indices: ap.error('extra palettes need --indices (the index planes of the textures)')
            seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('pal', key, extra[key][fc].hex), fc, fc))
    return plan

def orig_rgba(a, spec, np, Image):
    if spec[0] == 'png':
        return np.asarray(Image.open(a.orig / spec[1]).convert('RGBA'), dtype=np.uint8)
    # the key's index plane (DIR/<key>.idx.png: 8-bit grey, one CLUT index per texel, written by tools/texpack/un5_index_planes.py) + the palette
    idx = np.asarray(Image.open(Path(a.indices) / (spec[1] + '.idx.png')), dtype=np.uint8)
    pal = np.frombuffer(bytes.fromhex(spec[2]), dtype=np.uint8).reshape(-1, 4)
    if int(idx.max) >= len(pal): raise ValueError('index plane names an entry the palette lacks: ' + spec[1])
    return pal[idx]
```

**Listing — 7. Console Profile Contracts (gc / gba / gba-tiles / psp / ps2)** (JSON · 54 lines)

```json
{
  "gc": {
    "name": "gc",
    "console": "gc",
    "policy": "gc-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "alpha_snap": 252,
    "unaligned_original": true,
    "keys_version_optional": true
  },
  "gba": {
    "name": "gba",
    "console": "gba",
    "policy": "gba-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "gba-tiles": {
    "name": "gba-tiles",
    "console": "gba",
    "policy": "gba-tiles-fullmip-original-exceptions-v1-rms3",
    "rms_max": 0.03,
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "psp": {
    "name": "psp",
    "console": "psp",
    "policy": "psp-fullmip-original-exceptions-v3-rms2",
    "max_jobs": 12
  },
  "ps2-un5": {
    "name": "ps2-un5",
    "console": "ps2",
    "policy": "ps2-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 6,
    "fixup": {
      "msb": 2,
      "own_alpha": true,
      "a0": false
    },
    "msb_refine": true
  }
}
```

**Listing — 8. texpack_seal.py — Deterministic Reproducible Pack Sealer (texpack-seal-v2)** (Python 3 · 101 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Seal a finished pack so its zip is REPRODUCIBLE (Nimbus build contract: the same inputs give the same zip sha256 on any machine, any day).

  texpack_seal.py PACK_DIR REPORT_DIR [--journal JOURNAL.jsonl]

1. Every DDS in PACK_DIR is checked against the build journal (REPORT_DIR/textures.jsonl, or --journal): the same file set, every file's
   sha256 equal to its row's output_sha256. Nothing is re-encoded.
2. manifest.json is rewritten without anything that depends on the run rather than on the inputs: build_summary.elapsed_seconds, the
   source archives' local paths (their names and sha256 stay), the "generated" date and "host" copied from the source PNG pack's manifest
   (top level and in source_pack_metadata), a merged pack's merged_from (local folders, the parts' unsealed manifest hashes). The removed values go to REPORT_DIR/seal.json (the run record),
   never into the pack. The manifest gets "sealed": "texpack-seal-v2". Key order is kept (the launcher reads "game" and "keys_version"
   from the first 16 KB), JSON indent 2, a final newline: the same input manifest always gives the same bytes.
3. ps2-bake.tsv (PS2) is written from the journal, one row per DDS sorted by file, no run-dependent field. v2 (2026-11-16): pack_alpha_lo /
   pack_alpha_hi are the BAKED texels' range (what the PS2 preload uses for a draw's alpha bounds); source_alpha_* the upscale before the
   fix-up (the builder's own table had put that range under pack_alpha_*: wrong for the 41 fixed-up textures per tier, 5 of them variants
   whose maximum is 255).
texpack.py (the builder) is not changed by this, so a sealed pack stays resumable by its journal (extra palettes); seal again after a resume.
texpack_dist.py refuses to zip an unsealed pack.
"""
import hashlib, json, sys
from pathlib import Path, PurePosixPath

SEAL = 'texpack-seal-v2'
RUN_KEYS_TOP = ('generated', 'host')

def sha(p):
    with open(p, 'rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

# ps2-bake.tsv, the contract the PS2 preload reads (renderer/base/native/sagas/ps2_pack_preload.hpp: columns file, pack_alpha_lo, pack_alpha_hi
# by name): pack_alpha_lo / pack_alpha_hi = the alpha range of the BAKED texels (the image the codec was given: after the fix-up, before
# compression, level 0; under the MSB mip rule no mip holds another alpha). source_alpha_lo / _hi = the upscaled PNG before the fix-up.
BAKE_COLS = ['file', 'key', 'tier', 'variant_clut', 'bake_clut', 'owner_bake_class', 'msb_in', 'msb_out', 'alpha_changed_texels', 'a0_texels',
             'orig_alpha_lo', 'orig_alpha_hi', 'pack_alpha_lo', 'pack_alpha_hi', 'source_alpha_lo', 'source_alpha_hi', 'decoded_alpha_lo',
             'decoded_alpha_hi', 'storage', 'msb_flips', 'alpha_class', 'msb_flips_uncovered', 'output_sha256']
def bake_table(jrows, dds):
    out = ['\t'.join(BAKE_COLS)]
    for d in dds:
        r = jrows[d]; b = r['bake']
        cls = '-' if b['variant_clut'] else ('msb1-any-palette-keeping-msb' if b['msb_out'] == 1 else 'msb2-exact-for-bake-palette-only' if b['msb_out'] == 2 else 'msb0')
        out.append('\t'.join(str(x) for x in [d, b['key'], r['tier'], b['variant_clut'] or '-', b['bake_clut'] or '-', cls, b['msb_in'], b['msb_out'], b['alpha_changed_texels'],
                                               b['a0_texels'], b['orig_alpha_lo'], b['orig_alpha_hi'], b['baked_alpha_lo'], b['baked_alpha_hi'], b['pack_alpha_lo'], b['pack_alpha_hi'],
                                               r.get('decoded_alpha_min'), r['decoded_alpha_max'], r['storage_format'], r.get('msb_flips'), r.get('alpha_class'), r.get('msb_flips_uncovered'), r['output_sha256']]))
    return '\n'.join(out) + '\n'

def main:
    a = sys.argv[1:]; jpath = None
    if '--journal' in a: i = a.index('--journal'); jpath = Path(a[i + 1]); del a[i:i + 2]
    derivs = []
    while '--derived' in a: i = a.index('--derived'); derivs.append(json.loads(Path(a[i + 1]).read_text)); del a[i:i + 2]   # derive_tiers.py records (2.2 masters rule)
    pack, rep = Path(a[0]), Path(a[1]); jpath = jpath or rep / 'textures.jsonl'
    rows = {}
    for l in jpath.read_text.splitlines:
        if l.strip: r = json.loads(l); rows[r['output']] = r['output_sha256']
    dds = sorted(p.relative_to(pack).as_posix for p in pack.rglob('*.dds'))
    if set(dds) != set(rows): sys.exit(f'DDS set differs from the journal: {len(set(dds) - set(rows))} not in the journal, {len(set(rows) - set(dds))} missing')
    bad = [d for d in dds if sha(pack / d) != rows[d]]
    if bad: sys.exit(f'{len(bad)} DDS differ from their journal rows, e.g. {bad[:3]}')
    bake = pack / 'ps2-bake.tsv'
    if bake.is_file:   # v2: the table is written here from the journal (the builder's own table named the PRE-fix-up range pack_alpha_*)
        jrows = {}
        for l in jpath.read_text.splitlines:
            if l.strip: r = json.loads(l); jrows[r['output']] = r
        if any('bake' not in jrows[d] for d in dds): sys.exit('a DDS has no bake record in the journal: not a PS2 pack')
        bake.write_text(bake_table(jrows, dds))
    mp = pack / 'manifest.json'; m = json.loads(mp.read_text); removed = {}
    for k in RUN_KEYS_TOP:
        if k in m: removed[k] = m.pop(k)
    s = m.get('build_summary') or {}
    if 'elapsed_seconds' in s: removed['build_summary.elapsed_seconds'] = s.pop('elapsed_seconds')
    if 'merged_from' in s: removed['build_summary.merged_from'] = s.pop('merged_from')   # local folders and the parts' unsealed manifest hashes: run record only
    if derivs:   # pack provenance rule: a pack names ONLY its original 4x master; tiers derived from it name the master and carry the derivation record
        mast = {d['master']['sha256']: d['master']['file'] for d in derivs}
        if len(mast) != 1: sys.exit('the derivation records name more than one master')
        msha, mname = next(iter(mast.items)); src = m.get('source_archives') or []
        for x in src:
            if not isinstance(x, dict) or (x.get('sha256') not in (None, msha)): sys.exit(f'source {x} is neither the master nor a derived folder')
        removed['source_archives'] = src; m['source_archives'] = [{'name': mname, 'sha256': msha}]
        m['derivation'] = [{k: v for k, v in d.items if k != 'outputs_list'} for d in derivs]
    elif isinstance(m.get('source_archives'), list) and any('path' in x for x in m['source_archives'] if isinstance(x, dict)):
        removed['source_archives'] = m['source_archives']
        m['source_archives'] = [{'name': x.get('name') or PurePosixPath(str(x.get('path', ''))).name, 'sha256': x.get('sha256')} for x in m['source_archives']]   # a merged pack: a part sealed before the merge already carries its name
    for i, x in enumerate(m.get('source_pack_metadata') or []):
        for k in RUN_KEYS_TOP:
            if isinstance(x, dict) and k in x: removed[f'source_pack_metadata[{i}].{k}'] = x.pop(k)
    s2 = m.get('build_summary') if isinstance(m.get('build_summary'), dict) else {}
    if not (m.get('resident_basis') or s2.get('resident_basis') or s2.get('resident_label')):   # PSP profile (PSP manifest): state the basis (pack verification contract)
        m['resident_basis'] = 'calculated'; added = True
    else: added = False
    m['sealed'] = SEAL
    text = json.dumps(m, indent=2) + '\n'
    if '"game"' not in text[:16384] or ('"keys_version"' not in text[:16384] and 'pack_profile' not in m): sys.exit('the sealed manifest lacks "game" / "keys_version" in its first 16 KB')
    before = sha(mp); mp.write_text(text)
    rec = {'seal': SEAL, 'pack': str(pack), 'added_resident_basis': added, 'manifest_sha256_before': before, 'manifest_sha256_after': sha(mp), 'dds_checked': len(dds), 'removed': removed}
    prev = json.loads((rep / 'seal.json').read_text) if (rep / 'seal.json').is_file else None
    if prev and prev.get('removed') and not removed: rec['removed'] = prev['removed']; rec['note'] = 'already sealed; first seal record kept'
    (rep / 'seal.json').write_text(json.dumps(rec, indent=2) + '\n')
    print(f'sealed {pack}: {len(dds)} DDS equal to the journal; manifest {before[:12]} -> {rec["manifest_sha256_after"][:12]}; removed {sorted(removed)}')

if __name__ == '__main__':
    main
```

**Listing — 9. texpack_dist.py — Reproducible 1980-01-01 Stored ZIP Packager & Byte-Exact Readback** (Python 3 · 54 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""One release zip of a finished pack, in the shape the launcher's pack link reads (launcher/trilogy_mode.inc pack_scan / probe_pack:
a folder with tier folders and manifest.json; the manifest's first "keys_version" and "game" within its first 16 KB).

  texpack_dist.py OUT.zip PACK_DIR ARC_ROOT [--add FILE=ARCNAME ...] [--check-platform linux|windows|android --packrule PATH]
REPRODUCIBLE: the pack must be sealed (texpack_seal.py: no run-dependent field in the files); members sorted by name, all STORED, fixed
time 1980-01-01, mode 0644, create_system 3: the same files give the same zip sha256 on any machine on any day. Written to OUT.zip.part
and renamed. Then the zip is read back: every member's CRC, every DDS byte-equal to the pack folder, and (with --check-platform) the 3.8
gate's pack part run on the zip itself. Prints the zip's size and sha256.
"""
import hashlib, json, os, sys, zipfile
from pathlib import Path

def main:
    a = sys.argv[1:]; adds = []; plat = None; packrule = None
    while '--add' in a: i = a.index('--add'); adds.append(a[i + 1].split('=', 1)); del a[i:i + 2]
    if '--check-platform' in a: i = a.index('--check-platform'); plat = a[i + 1]; del a[i:i + 2]
    if '--packrule' in a: i = a.index('--packrule'); packrule = a[i + 1]; del a[i:i + 2]
    out, pack, root = Path(a[0]), Path(a[1]), a[2]
    if out.exists: sys.exit(f'{out} exists: choose a new name')
    files = sorted(p for p in pack.rglob('*') if p.is_file)
    head = (pack / 'manifest.json').read_bytes[:16384]
    if b'"game"' not in head or (b'"keys_version"' not in head and 'pack_profile' not in json.loads((pack / 'manifest.json').read_text)): sys.exit('manifest.json lacks "game" / "keys_version" in its first 16 KB (the launcher reads only those)')
    if json.loads((pack / 'manifest.json').read_text).get('sealed') != 'texpack-seal-v2': sys.exit('the pack is not sealed: run texpack_seal.py PACK REPORT first (reproducible zips)')
    # REPRODUCIBLE (Nimbus build contract:: members sorted by name, every member STORED (no compressor version can change a byte), fixed time
    # 1980-01-01 00:00:00, fixed mode 0644 regular file, create_system 3, no extra fields: the same files give the same zip on any machine.
    members = sorted([(root + '/' + p.relative_to(pack).as_posix, p) for p in files] + [(root + '/' + arc, Path(src)) for src, arc in adds])
    if len({m[0] for m in members}) != len(members): sys.exit('duplicate member names')
    with zipfile.ZipFile(str(out) + '.part', 'w', allowZip64=True) as z:
        for arc, p in members:
            zi = zipfile.ZipInfo(arc, date_time=(1980, 1, 1, 0, 0, 0)); zi.compress_type = zipfile.ZIP_STORED; zi.create_system = 3; zi.external_attr = 0o100644 << 16
            z.writestr(zi, p.read_bytes)
    os.replace(str(out) + '.part', out)
    with zipfile.ZipFile(out) as z:
        bad = z.testzip
        if bad: sys.exit('CRC error in ' + bad)
        names = set(z.namelist); n = 0
        for p in files:
            arc = root + '/' + p.relative_to(pack).as_posix
            if arc not in names: sys.exit('missing member ' + arc)
            if p.suffix.lower == '.dds':
                if z.read(arc) != p.read_bytes: sys.exit('member differs ' + arc)
                n += 1
    if plat:
        sys.path.insert(0, str(Path(packrule).parent)); import pack_check
        r = pack_check.check_pack(out, plat); print(('ok   ' if r['ok'] else 'FAIL ') + 'pack_check pack part on the zip: ' + '; '.join(r['why']) if r['why'] else 'ok')
    h = hashlib.sha256
    with open(out, 'rb') as f:
        for blk in iter(lambda: f.read(1 << 20), b''): h.update(blk)
    print(f'{out.name}\t{out.stat.st_size}\t{h.hexdigest}\t{len(files) + len(adds)} members, {n} DDS byte-equal to the pack folder, testzip ok')

if __name__ == '__main__':
    main
```

---

<!-- Chapter 7: Sound and Movies -->

*Chapter 7 · Sound & Movies*

# Sound and Movies

A port that looks right and sounds wrong still feels broken. This chapter covers how our ports reproduce each console's audio hardware exactly, in integer arithmetic on virtual time, so sound is identical on a PC and a phone. It shows why audio is part of determinism and of every save state, how the right decoder is chosen by a tool rather than a file name, and how movies stay the game's own while a shared layer swaps in HD frames.

GameCube · DSP mixer · GBA · PWM + PSG · PSP · SAS + codecs · PS2 · SPU2 + IOP · HD Movie Packs · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## Sound Is Part of the Game State

Games wait on their sound. A sequencer advances on the audio clock, a cut-scene waits for a voice line, a streaming loop decides what to load next from how far playback has got. So audio is not something you can play "about right": if the model drifts, the game drifts, and two devices in an online match disagree. Every audio model in this chapter follows four rules:

**Integer arithmetic.** The PS2 sound processor, PSP voices, the GameCube mixer and the disc-stream decoder use only integer arithmetic, with shifts written out so no compiler's handling of negative numbers can change a sample. The PSP's compressed-audio decoders use float, but in a fixed order with contraction off and tables stored as bit patterns, so they are bit-identical everywhere.

**Virtual time.** Nothing reads the host's clock. The PS2's I/O processor runs only from the main CPU's scheduler, at one sample per 6,144 main-CPU cycles (48 kHz). PSP output wakes at exact virtual times at 44.1 kHz. GBA sound is driven by cycle timestamps from the host.

**In every save state.** Every voice, envelope, ring buffer and decoder record is saved and restored. A start state snapshots it all, so **any change to a sound model means remaking every start state**.

**Loud, never silent.** An unsupported microcode, a missing audio component or an unknown format stops the run with a message. A silent fallback once hid a missing component until a digest comparison against another platform exposed it.

*Figure 1 — Exact until the last step: only the device resampler sits outside the deterministic game.*

> Diagram labels: FROM GUEST CODE TO SPEAKER · EXACT UNTIL THE LAST STEP · 01 · GUEST CODE · The game's own sequencer, · streamer and mixer, lifted · 02 · HARDWARE MODEL · Integer, virtual time, · saved in every state · 03 · HOST RING · About 40 ms queued, · a hash of every sample · 04 · DEVICE · Resampled to the device · rate; the only inexact step · Everything up to the host ring is bit-identical on x86-64 and arm64, and the ring's hash proves it.

*Section 02 · GameCube*

## GameCube: the DSP, Modelled Natively

On GameCube the game's own mixers, streaming and music sequencer are recompiled guest code. What the host provides natively is the DSP the game talks to: the mailbox, the microcode the game uploads, the voice mixer that microcode would have run, sample-memory DMA timing, and the decoder for audio streamed straight from the disc.

**Identify the microcode, then serve it.** The game uploads DSP microcode through the mailbox. The host hashes it and looks it up in a catalog of 30 known fingerprints across five families. Only the family our games use is implemented; any other stops the run. Budokai and Sagas upload one 7,872-byte microcode, Budokai 2 another of 7,936 bytes, and both are served by the same mixer.

**The mixer.** 160 samples per command list (5 ms at 32 kHz), 9 buses, ADPCM decode with an 11-bit predictor clamped to ±32,767, a 4-tap polyphase resampler, and a compressor, with a vector path for speed. The list-done mail returns after a fixed number of cycles, as the real DSP's would.

**Disc-streamed audio.** A 32-byte disc frame becomes 28 stereo samples through four ADPCM filters and an explicit floor shift (printed in Section 11). The host reads the disc through a 32 KiB cache.

**Why the worker thread is off.** Mixing on a second thread was tried. Its deadline was in guest cycles, and idle skip advances guest time in bulk, so the CPU thread waited 41,622 times (3.2 s) and lost 9.3% speed. It stays off by default.

*Section 03 · Game Boy Advance*

## Game Boy Advance: PWM, FIFOs and PSG

The GBA's sound is fully native: two 32-byte direct-sound FIFOs fed by DMA when they run low, timer overflows from the host that clock samples out, and the four classic tone channels (two square, wave, noise) advanced by events instead of per sample. The PWM period gives 32,768 Hz by default. The whole state is a 537-byte versioned blob inside the machine snapshot, and loading it checks every field. A host that hands in a time earlier than the last one gets an error, not a guess.

*Section 04 · PSP*

## PSP: Voices, Codecs and a Separate Component

**Output and voices.** Eight output channels plus a second output, on a 44.1 kHz clock with a 16,384-frame ring and exact conversion between nanoseconds and frames. The voice processor runs 32 voices of the console's ADPCM format with linear resampling at a 12-bit fraction. A blocking output wakes at an exact virtual time (printed in Section 11).

**The compressed formats.** Games store music and voices in the console's own compressed audio formats: an older plain one and a newer one. The plain format has a clean-room decoder in the tree. The newer one is decoded by our own synthesis code with a separately built component, which is built per platform on the build machine and never committed to source control.

**A tool decides, not a file name.** Whether a game needs the component is decided by a need tool from two kinds of evidence: the game's code calls the decoder, *and* the disc holds data in that format, searched inside archives too. A game that needs the component and lacks it stops loudly; silence is allowed only by a development switch.

**Measured.** Tag Team: 8,318 of 8,318 streams decode with 0 errors, at most 1 LSB from the reference, about 710× real time on x86 and 284× on the RP5. Another Road: 1,439 of 1,439 streams in the newer format, PCM byte-identical on x86 and arm64.

*Section 05 · PlayStation 2*

## PlayStation 2: SPU2 and the I/O Processor

On PS2 the sound drivers run on the I/O processor as modules loaded from the disc. Those modules are lifted like the main executable, re-linked from the player's own disc and checked by hash when the game loads them. Underneath them sits a native, integer-only model of the sound processor: two cores of 24 voices, 2 MB of sample memory, ADSR envelopes, ADPCM, a 512-entry Gaussian interpolation table, and reverb with a 39-tap half-rate filter. A stats block counts everything the model does not cover, so a gap is visible rather than silent.

| Measured | Result |
|---|---|
| Cross-platform | The same audio hash at all 55 check points on x86, Windows and arm64 |
| Interpolation table | 512 of 512 entries match the published table |
| Cost | The whole audio path is below 0.5% of a fight frame |
| A latch fix | A 42,000-frame Infinite World hash unchanged by the fix to the loop latch |

*Section 06 · Output*

## From the Model to the Speaker

Every console hands its samples to the shared renderer's audio sink: one stream per channel, resampled to the device rate, dropping blocks if more than 150 ms is ever queued. The PS2 and PSP hosts pace their own rings in front of it: about 40 ms queued, capped at 120 ms, silence primed once after a starve. The PS2 ring is drained every 4 ms on its own thread and hashes every sample it outputs, which is how cross-architecture identity is proven.

> **Android in the background**
>
> When the app goes to the background the audio streams are closed, not paused: a paused stream kept the device's audio path awake. On return there is a 10 ms fade-in.

*Section 07 · Full-Motion Video*

## Movies: the Game Plays Them, We Swap the Frames

We never replace a game's movie player. The recompiled game still reads, decodes and times its own movie and plays its own sound. The host only reports **which movie and which frame** is on screen, and the renderer swaps that whole picture for the matching HD frame from a movie pack. If the HD frame is more than two frames behind, the original shows instead, so a slow device never stalls the game.

| Console | On the disc | How the host knows the frame |
|---|---|---|
| [GameCube] | A licensed video format, decoded by the game's own native code | Scans the file table for movie ranges at boot; finds the player's struct in RAM by its width, height and frame count and reads its frame number each field |
| [PSP] | H.264 in the console's movie container, decoded by our system layer with an open-source decoder | A frame shows picture P exactly when it textures from the buffer P was decoded into; nothing is counted or guessed |
| [PS2] | MPEG-2 streams, decoded by the game's own code on the modelled image-processing unit | Frame = the k-th whole picture converted since the movie started, shown when the graphics upload reads its buffer |
| [GBA] | No video | A whole-ROM scan proves it |

To keep save states exact while a movie plays, the PSP layer re-feeds the bytes since the last key frame after a load. On PS2 the movie reports are queued with the picture they belong to, so a report is applied to exactly that picture.

*Section 08 · HD Movies*

## HD Movie Packs

**How a pack is made.** Extract every movie to PNG frames and lossless audio. Upscale 4× with a single model in one pass, then encode twice: AV1 for PC and HEVC for Android. Frame counts must equal the disc's, and RGB PSNR must reach 36 dB on the first, middle and last frames. Smaller cut-scenes can be centred on a full-size black frame first.

**How a pack is linked.** A manifest names the game and each movie with its frames, size and rate. The launcher has one movie slot per game and accepts a pack by the manifest's game id only, never by file name. Desktop takes the AV1 pack, Android the HEVC pack, and each refuses the other.

**The rule.** Every game with movies has HD movies, decoded in hardware on Android, and a game's movies never run below real time on any supported device. Software AV1 cost 79 ms (RP5) and 152 ms (RG Slide) of CPU per frame; hardware HEVC 5.6 and 33.7 ms. That is why Android uses HEVC.

**Android calibration.** At pack load the player decodes one frame two ways and uses the faster path only if both are byte-equal. One handheld's decoder wrote a tiled format the player read as linear, a green strobing picture, until calibration caught it.

| Game | Movies | Frames |
|---|---|---|
| [GC] Sagas | 52 | 57,999 (pack at 2560×1920, AV1 1.30 GB) |
| [PS2] Yu Yu Hakusho Forever | 77 | 83,436 |
| [PS2] Infinite World | 38 | 56,845 |
| [PS2] Ultimate Ninja 5 | 11 | 25,654 |
| [PSP] Ridge Racer 2 | 14 | 39,185 (four language intros share one file: pixel-identical over 1,710 frames) |

*Section 09 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. Five hours of trial and error** *(PSP · Bleach)* Joint-stereo decoding was guessed at for five hours with the references unread. Five bits after the side gain are a tonal count, not padding. Read the format first.

- **2. A codec decided from a file count** *(PSP · Bleach)* The streams were read as the newer format; the need tool said the plain one. Ask the tool.

- **3. A silent fallback** *(PSP · Ridge Racer 2)* Music and voices were silent on Linux and Windows test packages; only a digest mismatch against Android showed it. Missing components now stop loudly.

- **4. Movies hidden inside an archive** *(PSP · Gundam)* The need tool looked only at top-level movie files, so the game released without the audio component and stopped at every movie on desktops. It now scans inside archives.

- **5. A start state made before a sound fix** *(PS2 · Super DBZ)* The loop fix landed, but Quick Play kept repeating words until the start state was remade. Remake every state after any sound change.

- **6. One-shot sounds that looped forever** *(PS2 · SPU2)* The loop latch was cleared at the delayed key-on instead of at the register write.

- **7. No sound effect ever started** *(PSP · voices)* "Played out" alone made every voice look busy; a one-shot end flag must end the voice even when loop is set.

- **8. Real data uses filters the spec doesn't** *(PSP · Ridge Racer 2)* Header bytes written into the voice ring looked like ADPCM filters above 4 and stopped a race after 7m44s. They are now decoded as filter 0 and counted.

- **9. A movie that ended twice too soon** *(GC and PS2)* Players read ahead, so a movie ends 20 fields after its frame number stops, not when disc reads stop. On PS2, the end call once cut the last frame until reports were queued with their pictures.

- **10. HD movies that never showed** *(PSP · Ridge Racer 2)* The PSP entry point was never exported, and every movie name had the wrong extension appended. Names with an extension are now used as they are.

*Section 10 · Bring Your Own Game*

## What You Can Copy Right Away

**Virtual-time output.** A blocking audio output that wakes at an exact virtual time instead of the host clock: deterministic by construction.

**Integer envelopes.** A sound processor's envelope as integer tables and a state machine: identical on every CPU.

**Swap frames, not players.** Let the game play its own movie and report the frame; swap only the picture. The game's timing and sound never change.

**Packs checked by manifest.** Accept a pack by the game id inside it, never by its file name, and refuse the wrong codec for the platform.

*Section 11 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Each listing is a complete Nimbus file, or an excerpt marked with its line numbers. Comments that named internal reviewers or a product were shortened; no code line was changed. Paths are relative to the source tree.

**Listing — 1. runtime/nimbus-psp-hle/src/audio_hle/audio_out.c — Deterministic Virtual-Time Output** (C · 142 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// sceAudio: 8 normal channels (sceAudioChReserve / sceAudioOutputBlocking) and the Output2 channel (index 8).
// Model (deterministic, virtual time): every channel owns a queue of 44.1 kHz stereo frames. A blocking output copies the block into
// the queue at call time (so the guest buffer is free at once, as with the HLE-1 rule), applies the volume, and returns when at most
// `lead_blocks` blocks of this size are still queued. Queues are consumed one frame per output frame (nimbus_psp_audio_advance), so in
// steady state one call takes sample_count/44100 s of virtual time; the first `lead_blocks` calls return at once.
#include "audio_internal.h"

static int valid_count(uint32_t n) { return n >= 64 && n <= AUD_MAX_BLOCK && (n % 64u) == 0; }

static int enqueue_block(NimbusPspCtx* c, NimbusPspAudio* a, AudChan* ch, uint32_t vl, uint32_t vr, uint32_t buf, const char* who, int nonblock) {
  uint32_t n = ch->sample_count;
  uint32_t bytes = n * (ch->mono ? 2u : 4u);
  const uint8_t* src = NULL;
  if (buf) {
    src = aud_ptr(c, buf, bytes);
    if (!src) return aud_stop(c, a, 0, who, "sample buffer 0x%08x (%u bytes) is not guest memory", buf, bytes);
  }
  if (nonblock && ch->qlen + n > AUD_QCAP) { AUD_RET(c, 0); return NIMBUS_PSP_RUN; }   /* non-blocking output into a full queue: the block is dropped (UNVERIFIED) */
  if (ch->qlen + n > AUD_QCAP) return aud_stop(c, a, 1, who, "output queue overflow (%u queued + %u): more than 3 blocks in flight", ch->qlen, n);
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  for (uint32_t i = 0; i < n; i++) {
    int32_t l = 0, r = 0;                                   /* buf == NULL: a silent block (the game does this) */
    if (src) {
      if (ch->mono) { int16_t s = (int16_t)(uint16_t)(src[i * 2] | src[i * 2 + 1] << 8); l = r = s; }
      else {
        l = (int16_t)(uint16_t)(src[i * 4] | src[i * 4 + 1] << 8);
        r = (int16_t)(uint16_t)(src[i * 4 + 2] | src[i * 4 + 3] << 8);
      }
    }
    int64_t pl = ((int64_t)l * vl) / 0x8000, pr = ((int64_t)r * vr) / 0x8000;   /* C division: truncates toward zero, symmetric */
    uint32_t w = (ch->qhead + ch->qlen + i) % AUD_QCAP;
    ch->q[w * 2] = aud_clamp16(pl); ch->q[w * 2 + 1] = aud_clamp16(pr);
  }
  ch->qlen += n;
  uint64_t lead = (uint64_t)a->cfg.lead_blocks * n;
  uint64_t need = ch->qlen > lead ? ch->qlen - lead : 0;
  AUD_RET(c, 0);
  if (!need || nonblock) return NIMBUS_PSP_RUN;
  uint64_t wake = nimbus_psp_audio_frames_to_ns(a->out.frames_out + need);
  return a->cfg.host.sleep_until(a->cfg.host.user, c, wake);
}

/* sceAudioOutput2Reserve(sampleCount) */
int aud_sceAudioOutput2Reserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t n = AUD_A0(c);
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioOutput2Reserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (ch->reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  ch->reserved = 1; ch->mono = 0; ch->sample_count = n; ch->qhead = ch->qlen = 0; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioOutput2Release(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutput2OutputBlocking(vol, buf): vol 0..0x8000 (0x8000 = unity) */
int aud_sceAudioOutput2OutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t vol = AUD_A0(c);
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0x8000u) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A1(c), "sceAudioOutput2OutputBlocking", 0);
}

/* sceAudioChReserve(channel, sampleCount, format): channel -1 = first free; format 0 stereo, 0x10 mono. Returns the channel. */
int aud_sceAudioChReserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudOut* o = &a->out;
  int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c), fmt = AUD_A2(c);
  if (chn < -1 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioChReserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (chn == -1) { for (int i = 0; i < 8; i++) if (!o->ch[i].reserved) { chn = i; break; } if (chn < 0) { AUD_RET(c, AUD_E_NO_CHANNELS); return NIMBUS_PSP_RUN; } }
  else if (o->ch[chn].reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  AudChan* ch = &o->ch[chn];
  memset(ch, 0, offsetof(AudChan, q));
  ch->reserved = 1; ch->mono = fmt == 0x10; ch->sample_count = n; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, chn); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChRelease(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutputBlocking(channel, vol, buf): vol 0..0xFFFF, 0x8000 = unity (both sides) */
int aud_sceAudioOutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vol = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A2(c), "sceAudioOutputBlocking", 0);
}
/* sceAudioChangeChannelVolume(channel, volL, volR) */
int aud_sceAudioChangeChannelVolume(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (AUD_A1(c) > 0xFFFFu || AUD_A2(c) > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  ch->vol_l = AUD_A1(c); ch->vol_r = AUD_A2(c); AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioGetChannelRestLength(channel): frames still queued */
int aud_sceAudioGetChannelRestLength(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  AUD_RET(c, a->out.ch[chn].qlen); return NIMBUS_PSP_RUN;
}
int aud_sceAudioSetChannelDataLen(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioSetChannelDataLen", "sampleCount %u outside 64..%u not supported", n, AUD_MAX_BLOCK);
  a->out.ch[chn].sample_count = n; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChangeChannelConfig(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t fmt = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  a->out.ch[chn].mono = fmt == 0x10; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}

/* sceAudioOutputPannedBlocking(channel, leftVol, rightVol, buf) / sceAudioOutputPanned (same arguments, does not wait): each side
 * 0..0xFFFF, 0x8000 = unity; a mono channel feeds both sides from the one sample. Pan is two independent gains (no extra pan law). */
static int panned(NimbusPspCtx* c, const char* who, int nonblock) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vl = AUD_A1(c), vr = AUD_A2(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vl > 0xFFFFu || vr > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vl, vr, AUD_A3(c), who, nonblock);
}
int aud_sceAudioOutputPannedBlocking(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPannedBlocking", 0); }
int aud_sceAudioOutputPanned(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPanned", 1); }
```

**Listing — 2. runtime/nimbus-ps2-hle/src/ps2_spu2.c lines 330–453 — Integer Envelopes** (C · 124 lines)

```c
/* ------------------------------------------------------------- envelope */
/* psx-spx "SPU Envelope": one engine for ADSR and volume sweeps.
 *   shift = rate>>2; step = (inc ? 7-(rate&3) : -8+(rate&3)) << max(0,11-shift)
 *   cycles = 1 << max(0,shift-11)
 *   exponential increase and level > 0x6000: cycles *= 4
 *   exponential decrease: step = (step*level) >> 15
 *   every `cycles` ticks: level += step, saturate 0..0x7FFF                                       */
/* envelope engine tables, generated from the formula below: step magnitude (<< max(0,11-shift))
 * and cycle count (1 << max(0,shift-11)) per 7-bit rate */
static const int32_t g_env_inc[128] = {
    14336, 12288, 10240, 8192, 7168, 6144, 5120, 4096,
    3584, 3072, 2560, 2048, 1792, 1536, 1280, 1024,
    896, 768, 640, 512, 448, 384, 320, 256,
    224, 192, 160, 128, 112, 96, 80, 64,
    56, 48, 40, 32, 28, 24, 20, 16,
    14, 12, 10, 8, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
};
static const int32_t g_env_dec[128] = {
    -16384, -14336, -12288, -10240, -8192, -7168, -6144, -5120,
    -4096, -3584, -3072, -2560, -2048, -1792, -1536, -1280,
    -1024, -896, -768, -640, -512, -448, -384, -320,
    -256, -224, -192, -160, -128, -112, -96, -80,
    -64, -56, -48, -40, -32, -28, -24, -20,
    -16, -14, -12, -10, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
};
static const uint32_t g_env_cyc[128] = {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 4, 4, 4, 4,
    8, 8, 8, 8, 16, 16, 16, 16,
    32, 32, 32, 32, 64, 64, 64, 64,
    128, 128, 128, 128, 256, 256, 256, 256,
    512, 512, 512, 512, 1024, 1024, 1024, 1024,
    2048, 2048, 2048, 2048, 4096, 4096, 4096, 4096,
    8192, 8192, 8192, 8192, 16384, 16384, 16384, 16384,
    32768, 32768, 32768, 32768, 65536, 65536, 65536, 65536,
    131072, 131072, 131072, 131072, 262144, 262144, 262144, 262144,
    524288, 524288, 524288, 524288, 1048576, 1048576, 1048576, 1048576,
};
static inline int32_t env_advance(int32_t level, uint32_t* cnt, uint32_t rate, int dec, int ex)
{
    uint32_t cyc = g_env_cyc[rate];
    int32_t step = dec ? g_env_dec[rate] : g_env_inc[rate];
    if (ex) {
        if (!dec) {
            if (level > 0x6000) cyc <<= 2;
        } else {
            step = asr(step * level, 15);
        }
    }
    if (++*cnt < cyc) return level;
    *cnt = 0;
    level += step;
    if (level < 0) level = 0;
    if (level > 0x7FFF) level = 0x7FFF;
    return level;
}

static void sweep_write(Ps2Spu2* s, Sweep* w, uint16_t v)
{
    w->reg = v;
    if (!(v & 0x8000u)) {
        int32_t cur = s16((uint32_t)v << 1);  /* fixed volume: 15-bit signed value * 2 */
        int32_t lv = cur < 0 ? -cur : cur;
        w->cur = (int16_t)cur;
        w->level = lv > 0x7FFF ? 0x7FFF : lv;
    } else {
        w->cnt = 0;
        if (v & 0x1000u) s->st.sweep_phase_neg++;
    }
}
static inline void sweep_tick(Sweep* w)
{
    uint32_t r = w->reg;
    if (!(r & 0x8000u)) return;
    w->level = env_advance(w->level, &w->cnt, r & 0x7Fu, (int)((r >> 13) & 1u), (int)((r >> 14) & 1u));
    w->cur = (int16_t)((r & 0x1000u) ? -w->level : w->level);
}

static inline void adsr_tick(Voice* vo)
{
    switch (vo->phase) {
    case PH_ATTACK:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr1 >> 8) & 0x7Fu, 0, (int)(vo->adsr1 >> 15));
        if (vo->env >= 0x7FFF) { vo->phase = PH_DECAY; vo->envcnt = 0; }
        break;
    case PH_DECAY:
        vo->env = env_advance(vo->env, &vo->envcnt, ((vo->adsr1 >> 4) & 0xFu) << 2, 1, 1);
        if (vo->env <= (int32_t)(((vo->adsr1 & 0xFu) + 1u) << 11)) { vo->phase = PH_SUSTAIN; vo->envcnt = 0; }
        break;
    case PH_SUSTAIN:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 >> 6) & 0x7Fu,
                              (int)((vo->adsr2 >> 14) & 1u), (int)(vo->adsr2 >> 15));
        break;
    default: /* release */
        if (vo->env > 0)
            vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 & 0x1Fu) << 2, 1, (int)((vo->adsr2 >> 5) & 1u));
        break;
    }
}
```

**Listing — 3. runtime/nimbus-gcdev/nimbus_gcdev.c lines 1–94 — Disc-Stream ADPCM Decoder** (C · 94 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
#include "nimbus_gcdev.h"

#include <string.h>

/* --- small numeric helpers ------------------------------------------- */

/* Divide by 2^bits rounding toward negative infinity, for either sign.
   Written out so the result does not depend on how a compiler shifts
   negative values. */
static inline __attribute__((always_inline)) int64_t gcdev_shift_down(int64_t value, unsigned bits)
{
    if (value >= 0 || bits == 0u)
        return value >> bits;
    return -(((-value - 1) >> bits) + 1);
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_sample(int64_t value)
{
    if (value > 32767)
        return 32767;
    if (value < -32768)
        return -32768;
    return (int32_t)value;
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_prediction(int64_t value)
{
    if (value > 2097151)
        return 2097151;
    if (value < -2097152)
        return -2097152;
    return (int32_t)value;
}

/* One step of the card serial generator. Inputs and outputs stay in
   unsigned 64-bit arithmetic. */
static uint64_t gcdev_card_step(uint64_t state)
{
    return (state * UINT64_C(0x41C64E6D) + UINT64_C(0x3039)) >> 16;
}

/* --- DTK stream decoding --------------------------------------------- */

static inline __attribute__((always_inline)) int32_t gcdev_prediction(unsigned filter, int32_t newest, int32_t older)
{
    int64_t wide;

    switch (filter) {
    case 1u:
        wide = (int64_t)newest * 60;
        break;
    case 2u:
        wide = (int64_t)newest * 115 - (int64_t)older * 52;
        break;
    case 3u:
        wide = (int64_t)newest * 98 - (int64_t)older * 55;
        break;
    default:
        wide = 0;
        break;
    }
    return gcdev_limit_prediction(gcdev_shift_down(wide + 32, 6u));
}

static inline __attribute__((always_inline)) int16_t gcdev_one_sample(unsigned filter, unsigned shift, unsigned nibble,
                                int32_t *newest, int32_t *older)
{
    int32_t forecast = gcdev_prediction(filter, *newest, *older);
    int32_t placed = (nibble < 8u) ? (int32_t)(nibble << 12)
                                   : (int32_t)(nibble << 12) - 65536;
    int32_t stepped = (int32_t)gcdev_shift_down(placed, shift);
    int32_t current = (int32_t)((int64_t)stepped * 64 + forecast);

    *older = *newest;
    *newest = current;
    return (int16_t)gcdev_limit_sample(gcdev_shift_down(current, 6u));
}

void nimbus_dtk_decode(NimbusDtkHistory *h, const uint8_t frame[32], int16_t out[56])
{
    unsigned left_filter = (unsigned)(frame[0] >> 4);
    unsigned left_shift = (unsigned)(frame[0] & 0x0F);
    unsigned right_filter = (unsigned)(frame[1] >> 4);
    unsigned right_shift = (unsigned)(frame[1] & 0x0F);
    unsigned i;

    for (i = 0u; i < 28u; i++) {
        uint8_t packed = frame[4u + i];
        out[2u * i] = gcdev_one_sample(left_filter, left_shift,
                                       (unsigned)(packed & 0x0F), &h->l1, &h->l2);
        out[2u * i + 1u] = gcdev_one_sample(right_filter, right_shift,
                                            (unsigned)(packed >> 4), &h->r1, &h->r2);
    }
```

**Listing — 4. renderer/base/native/sagas/movie_player.cpp lines 67–119 — Loading a Movie Pack** (C++ · 53 lines)

```cpp
std::size_t MoviePlayer::load_pack(const std::string& dir) {
  std::ifstream f(dir + "/manifest.json");
  if (!f) return 0;
  std::stringstream ss; ss << f.rdbuf(); const std::string j = ss.str();
  if (j.find("nimbus.movies.v1") == std::string::npos) return 0;
  std::size_t p = j.find("\"movies\"");
  while (p != std::string::npos && (p = j.find('{', p)) != std::string::npos) {
    const std::size_t e = j.find('}', p); if (e == std::string::npos) break;
    const std::string name = json_value(j, p, e, "name"), file = json_value(j, p, e, "file");
    if (!name.empty() && !file.empty()) {
      Entry en; en.name = name; en.file = file;
      en.frames = std::uint32_t(std::strtoul(json_value(j, p, e, "frames").c_str(), nullptr, 10));
      en.width = std::uint32_t(std::strtoul(json_value(j, p, e, "width").c_str(), nullptr, 10));
      en.height = std::uint32_t(std::strtoul(json_value(j, p, e, "height").c_str(), nullptr, 10));
      const std::uint32_t fn = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_num").c_str(), nullptr, 10)), fd = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_den").c_str(), nullptr, 10));
      if (fn && fd) { en.fps_num = fn; en.fps_den = fd; }
      // the key is the disc file's basename as the host reports it: an entry name with an extension is used as it is ("RRS2_OP.pmf",
      // "OPENING.PSS"); Sagas' names have none and stand for its disc movie files ("ch01/ch01_1" -> "ch01_1.bik"). (2.2 MOVIE: before, every key got
      // ".bik", so Ridge Racer 2's "RRS2_OP.pmf" became "rrs2_op.pmf.bik" and never matched.)
      const std::size_t slash = name.find_last_of('/');
      const std::string base = lower(slash == std::string::npos ? name : name.substr(slash + 1));
      by_name_[base.find('.') == std::string::npos ? base + ".bik" : base] = en;
    }
    p = e + 1;
  }
  dir_ = dir;
  if (!by_name_.empty() && !worker_.joinable()) worker_ = std::thread([this] { decode_main(); });
  std::fprintf(stderr, "[movies] HD pack %s: %zu movies\n", dir.c_str(), by_name_.size());
  return by_name_.size();
}

void MoviePlayer::set_frame(const char* name, int frame) {
  std::string key = name ? lower(name) : std::string();
  if (!key.empty() && (!by_name_.count(key) || !enabled_.load(std::memory_order_relaxed))) key.clear();  // no HD version (or off): the original shows
  const auto now = std::chrono::steady_clock::now();
  {
    std::lock_guard l(mutex_);
    if (key != want_) {
      report_end_locked(); want_ = key; ready_.clear();
#if !defined(__ANDROID__)
      if (key.empty()) std::vector<Decoded>().swap(spare_);   // 2.4: no movie: the deeper desktop buffer's memory is not kept idle
#endif
    }
    else if (!key.empty() && rep_.last >= 0 && frame < rep_.last) report_end_locked();   // the game went back (a replay): one line per play
    if (!key.empty() && frame >= 0) {
      if (rep_.key.empty()) { rep_.key = key; rep_.first = rep_.last = frame; rep_.t_first = rep_.t_last = now; rep_.first_hd = -1; }
      else if (frame > rep_.last) { rep_.last = frame; rep_.t_last = now; }
    }
    want_frame_ = key.empty() ? -1 : frame;
    showing_ = !key.empty();
  }
  cv_.notify_all();
}
```

**Listing — 5. launcher/tests/movie_pack_test.c — The Launcher's Movie-Slot Rules** (C · 106 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
/* movie_pack_test (2.0 PLUMB, HD movies column): the movie link is a column of the slot table (any game can have a SK_MOV row), and Find My Files recognises a movie pack
 * by its structure and by the game its manifest.json names, never by file or folder names. Synthetic packs only (a few bytes of "video"); zips written by python3.
 * Build with ASan/UBSan like the other launcher tests (build_psp_probe_test.sh). */
#define main launcher_main_unused
#include "../nimbus_launcher.c"
#undef main
#include <assert.h>
#include <stdarg.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void sh(const char* fmt, ...) { char c[4000]; va_list a; va_start(a, fmt); vsnprintf(c, sizeof c, fmt, a); va_end(a); int r = system(c); (void)r; }
static void load_games_fixture(void) {
    ngames = 0; FILE* f = fopen("../games.tsv", "r"); if (!f) f = fopen("games.tsv", "r"); assert(f); char line[512];
    while (ngames < MAXG && fgets(line, sizeof line, f)) { char* t = strtok(line, "\t"); if (!t || line[0] == '#') continue; Game* g = &games[ngames++]; memset(g, 0, sizeof *g); snprintf(g->id, sizeof g->id, "%s", t); }
    fclose(f);
}
static int mslot(const char* json) { return movie_slot_from_manifest(json, strlen(json)); }
static void write_pack(const char* root, const char* manifest) {   /* a folder pack: manifest.json + movies/intro.ivf (2 MB of bytes) */
    char p[1500]; snprintf(p, sizeof p, "%s/movies", root); sh("mkdir -p '%s'", p);
    snprintf(p, sizeof p, "%s/manifest.json", root); FILE* f = fopen(p, "w"); assert(f); fputs(manifest, f); fclose(f);
    snprintf(p, sizeof p, "%s/movies/intro.ivf", root); f = fopen(p, "wb"); assert(f); for (int i = 0; i < 512 * 1024; i++) fputs("DKIF", f); fclose(f);   /* 2 MB: Find ignores packs under 1 MB */
}
static int found_slot(const char* dirname, const char* fname) {   /* what Find offers for one entry: its slot, -1 = nothing */
    find_n = 0; fq_entries = 0; fq_curdepth = 0; find_cb(NULL, dirname, fname); return find_n ? find_it[0].slot : -1;
}
int main(void) {
    load_games_fixture(); CHECK(ngames == 16);
    /* ---- the table: a movie row per game is a row of slot_def, found by game id, not by a hard-coded slot number */
    CHECK(NSLOT == 36 && slot_def[28].kind == SK_MOV && !strcmp(slot_def[28].game, "SLES55605") && slot_def[23].kind == SK_MOV && !strcmp(slot_def[23].game, "UCES00422") && slot_def[6].kind == SK_MOV && !strcmp(slot_def[6].game, "GZEE70"));
    CHECK(movie_slot_of_game("SLPS25499") == 35 && slot_game(35) == 15 && !slot_capsule(35));
    CHECK(movie_slot_of_game("NPJH50107") == 0);   /* GvG merge (owner 2026-11-16: GvG ships 2.2 with HD textures only): no HD MOVIES slot; slots 29 / 30 are its disc and pack */
    CHECK(movie_slot_of_game("UCES00422") == 23 && movie_slot_of_game("GZEE70") == 6 && movie_slot_of_game("ULUS10537") == 0 && movie_slot_of_game("") == 0 && movie_slot_of_game("nonsense") == 0);
    CHECK(slot_game(23) >= 0 && slot_game(6) >= 0 && !slot_capsule(23) && slot_capsule(22));   /* the movie link is on the console file group, never the handheld one */
    /* ---- the manifest rules */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\", \"movies\": []}") == 23);
    CHECK(mslot("{\"schema\":\"nimbus.movies.v1\",\"game\":\"SLPS25499\"}") == 35);
    CHECK(mslot("{\n \"schema\": \"nimbus.movies.v1\",\n \"game\": \"GZEE70\",\n \"model\": {\"name\": \"x\"}\n}") == 6);      /* the shipped Sagas pack has the same two fields */
    CHECK(mslot("{\"game\":\"UCES00422\",\"schema\":\"nimbus.movies.v1\"}") == 23);                                              /* any key order, no spaces */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"movies\": []}") == 0);                                                    /* no game: refused, never guessed */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v2\", \"game\": \"UCES00422\"}") == 0 && mslot("{\"game\": \"UCES00422\"}") == 0);   /* other or no schema */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}") == 0);                                            /* a game with no movie row */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": 5}") == 0 && mslot("") == 0 && mslot("not json") == 0);
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"source\": {\"game\": \"UCES00422\"}}") == 0);                              /* a nested game is not the pack's game */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES004220\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"uces00422\"}") == 0);   /* exact id only */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422") == 0);                                              /* truncated */
    { char big[300]; memset(big, 'A', sizeof big - 1); big[sizeof big - 1] = 0; char j[700]; snprintf(j, sizeof j, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"%s\"}", big); CHECK(mslot(j) == 0); }   /* an over-long value never overflows (ASan) */
    for (size_t n = 0; n < 60; n++) { const char* full = "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}"; CHECK(movie_slot_from_manifest(full, n) == 0 || n >= strlen(full) - 1); }   /* every cut-off is refused or complete */
    /* ---- Find My Files: folders. Names mean nothing: the manifest decides */
    char dir[1100]; snprintf(dir, sizeof dir, "%s/nimbus-movie-test-%d", getenv("TMPDIR") ? getenv("TMPDIR") : "/tmp", (int)getpid()); sh("rm -rf '%s'; mkdir -p '%s'", dir, dir);
    char q[1400], r[1400];
    snprintf(q, sizeof q, "%s/found", dir); sh("mkdir -p '%s'", q);
    snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");
    snprintf(r, sizeof r, "%s/pack-one", q);              write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");   /* a plain name: still ball 23 */
    snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"movies\": []}");       /* the right NAME, no game id: refused */
    snprintf(r, sizeof r, "%s/Sagas-Movies-WrongGame", q);    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}"); /* a Sagas name but another game: refused */
    snprintf(r, sizeof r, "%s/sagas-hd", q);                  write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"GZEE70\"}");   /* Sagas by its manifest: ball 6 as before */
    snprintf(r, sizeof r, "%s/yyh-hd", q);                    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"SLPS25499\"}");
    CHECK(found_slot(q, "RidgeRacer2HD-Movies") == 23);
    CHECK(found_slot(q, "pack-one") == 23);
    CHECK(found_slot(q, "RidgeRacer2-Movies-NoGame") == -1);
    CHECK(found_slot(q, "Sagas-Movies-WrongGame") == -1);
    CHECK(found_slot(q, "sagas-hd") == 6);
    CHECK(found_slot(q, "yyh-hd") == 35);
    /* ---- linking a folder by hand (probe_pack): the manifest must name THIS slot's game, for every game with a movie row */
    { char res[1100], err[300]; snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q);
      CHECK(probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(res, "RidgeRacer2HD-Movies"));
      CHECK(!probe_pack(6, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* an RR2 pack into the Sagas ball */
      snprintf(r, sizeof r, "%s/sagas-hd", q); CHECK(probe_pack(6, r, res, sizeof res, err, sizeof err));
      CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* the Sagas pack into the RR2 ball */
      snprintf(r, sizeof r, "%s/yyh-hd", q); CHECK(probe_pack(35, r, res, sizeof res, err, sizeof err) && !probe_pack(23, r, res, sizeof res, err, sizeof err));
      snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));   /* right name, no game id */
      snprintf(r, sizeof r, "%s/found", dir); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err));   /* a folder holding several packs is not a pack */ }
    /* ---- Find My Files: zips (the manifest is read out of the archive) */
    snprintf(r, sizeof r, "%s/mk.py", dir);
    { FILE* f = fopen(r, "w"); assert(f); fputs("import os, sys, zipfile\n"
        "out, game, prefix, extra = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]\n"
        "z = zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED)\n"
        "m = '{\"schema\": \"nimbus.movies.v1\"' + (', \"game\": \"%s\"' % game if game else '') + '}'\n"
        "z.writestr(prefix + 'manifest.json', m)\n"
        "z.writestr(prefix + 'movies/intro.ivf', os.urandom(1500000))\n"
        "for e in extra: z.writestr(e, b'x' * 16)\n"
        "z.close()\n", f); fclose(f); }
    sh("python3 '%s' '%s/RidgeRacer2HD-Movies-Android-2x-lite-x.zip' UCES00422 ''", r, q);   /* android name: not offered on the desktop (it is the Android pack) */
    sh("python3 '%s' '%s/mv-a.zip' UCES00422 ''", r, q);
    sh("python3 '%s' '%s/mv-b.zip' UCES00422 'RidgeRacer2HD-Movies/'", r, q);                  /* one folder down */
    sh("python3 '%s' '%s/RidgeRacer2-nogame.zip' '' ''", r, q);                                /* right name, no game id: refused */
    sh("python3 '%s' '%s/mv-wrong.zip' ULUS10537 ''", r, q);
    sh("python3 '%s' '%s/mv-sagas.zip' GZEE70 ''", r, q);
    sh("python3 '%s' '%s/mv-deep.zip' UCES00422 'a/b/c/'", r, q);                              /* manifest buried two folders down: not a pack root */
    CHECK(found_slot(q, "mv-a.zip") == 23);
    CHECK(found_slot(q, "mv-b.zip") == 23);
    CHECK(found_slot(q, "RidgeRacer2-nogame.zip") == -1);
    CHECK(found_slot(q, "mv-wrong.zip") == -1);
    CHECK(found_slot(q, "mv-sagas.zip") == 6);
    CHECK(found_slot(q, "mv-deep.zip") == -1);
#ifndef __ANDROID__
    CHECK(found_slot(q, "RidgeRacer2HD-Movies-Android-2x-lite-x.zip") == -1);
#endif
    /* a movie zip is never filed as a texture pack and a texture pack never as a movie: textures stay by name */
    CHECK(slot_for_pack("/x/ridgeracer2hd-pc-3x", 0, 0) == 22 && slot_for_pack("/x/ridgeracer2hd-movies", 1, 0) == 0 && slot_for_pack("/x/sagas", 1, 0) == 0 && slot_for_pack("/x/sagas", 0, 0) == 5);
    sh("rm -rf '%s'", dir);
    if (fails) { fprintf(stderr, "%d of %d check(s) failed\n", fails, checks); return 1; }
    printf("movie packs: %d checks passed (slot table, manifest rules incl. refusals, folders, zips).\n", checks);
    return 0;
}
```

---

*TNRP's Declassified Recomp Survival Guide*

# Part IV · Shipping

Online play across platforms, releases that never break older games, and one engine released as several apps.

---

<!-- Chapter 8: Taking a Recompiled Game Online -->

*Chapter 8 · Online*

# Taking a Recompiled Game Online

A natively recompiled game is deterministic, and that is all online play needs. If every device runs the same code on the same inputs from the same starting state, every device computes the same game, and only the controller inputs have to cross the network. This chapter shows how our ports went online across Linux, Windows and Android: input lockstep for the TNRP console games and GGPO-style rollback for the standalone GBA apps. It covers choosing the design from the game itself, keeping x86-64 and arm64 bit-identical, the netplay identity, Quick Match start states, carrying link cables and ad hoc wireless online, and hunting the desyncs that slip through anyway.

GameCube · lockstep · GBA · rollback · PSP · ad hoc · PS2 · lockstep · Worked Examples From Released Ports · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## Same Code, Same Inputs, Same Game

All four console hosts share one netplay module, written for the project, with no third-party protocol and nothing beyond libc and zstd. Every online button in the launcher starts the game through the same path. The module carries a small set of messages: hello, welcome, refuse, ping, blob, start, input, bye, desync, resync. Each input packet repeats the last 16 fields, so a lost packet costs nothing.

*Figure 1 — Input lockstep with input delay, the design the TNRP console games ship with. The standalone GBA apps run rollback instead (Section 07).*

> Diagram labels: INPUT LOCKSTEP · ONLY THE PADS CROSS THE NETWORK · HOST DEVICE · PORT 0 · Samples its pad at field F · schedules it for field F + D · runs field F only when every · peer's input for F has arrived · JOINER DEVICE · PORT 1 · The same console, the same · core, the same start state, · the same latched pair of pads · → the same frame, bit for bit · INPUT · every field, last 16 repeated · RAM DIGEST · every 60 fields, compared · D comes from the measured round trip. If a digest differs, the host's state is sent and the session resyncs.

> **Rules for online play**
>
> 1. **Determinism first.** Online play is only as good as two devices computing the same frame; everything below exists to keep that true.
> 2. **Refuse a mismatch instead of desyncing on it.** A different disc image, core version or settings is refused at the handshake with a message that says why.
> 3. **The in-game menu never pauses a session**, and speed is locked at 100%.
> 4. **Every start of a fighter lands in the match** through Quick Match, on a start state made by the host and core that ship.
> 5. **Only rendered launcher play counts as proof.** Headless paced runs once passed while a real-time fight never reached a result screen.

*Section 02 · One Size Does Not Fit All*

## Choose the Design From the Game

The right design is the one the game already has for local multiplayer. Carry that over the network and nothing in the game has to change.

| The game has… | Design | How it works | Models |
|---|---|---|---|
| [GC] [PS2] a two-player mode on one console | **Input lockstep** | Both devices run the whole console; the joiner's pad becomes port 1. Input delay D from the measured round trip. | Budokai 2, Ultimate Ninja 5, Yu Yu Hakusho |
| [GBA] 2–4 linked consoles (standalone apps) | **Rollback, GGPO-style** | Each device runs every linked console. Local input is used at once, remote input is predicted, and a wrong prediction rolls back to a snapshot and replays the frames, up to 45 frames for two consoles or 30 for three or four. | Four Swords (TriBA), Sonic Advance 1–3 (SABA), Kirby (KirBA) |
| [GBA] a link-cable mode | **Linked pair on every device** | Each device runs both linked consoles in lockstep per frame; only pads travel. Each player sees and hears the console their own pad drives. | Taiketsu, Supersonic Warriors |
| [PSP] an ad hoc wireless mode | **One console per device** | The game's own ad hoc packets travel over a datagram channel, star-shaped through the session host. A handheld can't run four PSPs, and the game's battle exchange is already input lockstep. | Gundam vs. Gundam (4 seats), Another Road, Bleach |

> **Why not rollback everywhere?**
>
> Rollback needs a snapshot and restore far cheaper than a frame. A GBA pair costs 0.16 ms to save or load, so the standalone apps ship rollback (Section 07). A PSP is far heavier. A Tag Team spike measured a 1.2 ms snapshot, a 0.37 ms restore and 240 forced rollbacks bit-exact, but every real restore pulled the game out of its own ad hoc lockstep, and the handhelds had no budget for it. So the TNRP console games ship lockstep with a well-chosen input delay. Another Road needed no extra delay at all, because the game itself runs up to three ticks ahead and held full speed to about 160 ms of round trip.

*Section 03 · Crossplay*

## Bit-Identical on x86-64 and arm64

A PC and a phone must compute the same frame. Four things threaten that, and each has a fix:

**Floating point.** PS2 and PSP cores build with the same flags (printed in Section 12): no contraction into FMA, no fast-math, standard excess precision. PS2 floats aren't IEEE; they are computed in double and truncated to 23 bits with integer code, so the result is identical everywhere except one ulp on divide and square root.

**Timing.** Devices run in virtual time: the I/O processor's events on the main scheduler, the PSP host field by field. Nothing reads the host's wall clock to decide game behaviour.

**The real-time clock.** The host's clock travels in the handshake, and every console boots with the same clock, whatever its own wall clock says.

**Uninitialised bytes.** Stale host stack bytes leaked into guest RAM through a memory-card directory listing and split x86 from arm64 on Infinite World. After the fix: 36 checkpoints equal on x86-64, arm64 and Windows.

| Evidence | Result |
|---|---|
| [GBA] arm64 vs x86-64 | Same RAM hash over 4,301 frames |
| [PSP] Tag Team | Identical per-field digests on Linux, Windows, RP5 and RG Slide |
| [PSP] Shin Budokai | 100 digests to field 10,000 equal across five configurations |
| [PS2] Infinite World | 36 checkpoints equal on three platforms |
| [PS2] render scale | 205 checkpoints equal at render scale 1 and 4 (pages the game reads back from the GPU are masked) |

*Section 04 · Refuse Early*

## The Netplay Identity

Before a session starts, the devices exchange an identity and refuse to play if anything that changes the game differs. A refusal with a reason is far better than a desync two minutes into a fight.

**What it holds.** - game id and RAM size
- core version (must match)
- core hash: a warning only, since x86 and arm64 binaries differ; the RAM digest decides
- host build and a settings fingerprint (must match)
- the start state's hash (0 = boot from disc)

**What it refuses.** - a different game, RAM size or core version
- different disc images: "NKit or trimmed copy against a full dump"
- different settings
- a host booting from disc against a joiner bringing a state

| Console | What its host folds in |
|---|---|
| [GameCube] | Core hash; a disc fingerprint (header plus file table); a fingerprint of 15 determinism settings; options that would make games differ are refused |
| [PS2] | A source hash over the runtime and host; build, game, executable hash, lift counts and determinism flags; the start state's body hash |
| [PSP] | Machine settings, determinism flags, core version, game, entry, executable hash, ad hoc ABI and delay constants, and the sound component's id only when the game needs it; a fixed netplay-line constant keeps old and new releases compatible |

Two rules came from mistakes. First, an identity that folds in a whole release manifest refuses every older client, so compatibility is a constant that changes only on purpose. Second, anything platform-specific in the identity, such as a component file that differs per OS, splits crossplay: hash what the game sees, not the file that carries it.

*Section 05 · Straight Into the Match*

## Quick Match: Start States & Provided Saves

Nobody wants both players to walk through a title screen and five menus. Every netplay start of a fighter opens on a released **start state** parked at the versus screen, with a fresh session save seeded from a **provided save** that unlocks the roster. The player's own save is never touched.

> **A start state must be**
>
> 1. **Made from boot by the host and core that ship**, with a maker record (hashes of state, host and core). The host refuses a state with a different memory layout, executable or lift.
> 2. **Remade after any change it freezes.** A state snapshots audio, system and timing state, so a sound-model change means remaking every state.
> 3. **Cut before anything half-open.** A PSP state cut while a network connection is being set up breaks that connection on load.
> 4. **Authoritative on the host.** The host's state goes to a joiner that lacks it; loading a state on both sides independently deadlocked.

| Game | Where Quick Match lands |
|---|---|
| [PS2] Yu Yu Hakusho | Duel character select, 1P and 2P in, nobody picked; state at frame 7000 from a 35-line pad script; provided save opens 20 of 20 fighters |
| [PS2] Ultimate Ninja 5 | Versus select; needs a second pad pressing START, so the state maker takes a second pad script; saved at field 4,450 |
| [PSP] Bleach | Free Battle opponent list with the other player listed; host/joiner pair cut at field 6100, packed into one 10.6 MB bundle |
| [PSP] Another Road | Network lobby at field 7300, before any connection; remade four times |
| [GBA] Taiketsu | Character select with the link check passed, frame 3000; the provided save was remade without cheats after rounds ended on the first hit |
| [GC] Budokai | 1P-vs-2P Duel select, plus an unlocked memory card copied to a private session card |

*Section 06 · Cables and Wireless*

## Carrying Local Multiplayer Online

**The GBA link cable.** The multi-player serial mode is implemented natively, and every link-register access is stamped with a cycle and applied in order. Online, each device runs both consoles and only pads travel; the state is sent only to resync. A bug that showed up only on the cable was found by diffing per-transfer traces: identical for 17,172 transfers, then the child repeated its send word.

**PSP ad hoc wireless.** The system layer implements the ad hoc stack and its matching service natively, on top of a "medium": a seeded loopback for tests, or the datagram channel online. MAC addresses come from the seat, so they match on every device. Another Road needed a new reliable-stream layer (data datagrams of at most 1,200 bytes and fast retransmit under 5% loss).

**Split screen.** Budokai Tenkaichi 3's two-player mode splits the screen. Hooks that made the game believe it was not split desynced from the first second. The fix changes only which camera each device *shows*, through three recompiler entry hooks, and the session hashes the fight state instead of all of RAM.

**Lobbies with four seats.** Gundam's lobby aborts when the peer list contains four entries including itself, so the system layer lists only the other consoles. Since 1.7, PSP sessions also resync: snapshots at consistent cuts, then a rollback to the last agreed cut.

*Section 07 · Rollback*

## Rollback, as the Standalone GBA Apps Ship It

TriBA, SABA and KirBA run GGPO-style rollback for 2 to 4 linked consoles. Every device runs every console. Your own input is applied straight away, remote input is predicted from the last one received, and when the real input arrives and differs, the session restores the snapshot of that frame and replays forward to now. That all happens inside one host frame, so the player never waits for the network.

| Setting | Released value | Why |
|---|---|---|
| **Input delay** | Picked from the measured round trip: 1 frame under 35 ms, 2 under 85 ms, 3 under 130 ms, else 4 (capped at 8 if set by hand) | A frame or two of delay removes most rollbacks for almost no felt lag |
| **Prediction window** | 45 frames for two consoles, 30 for three or four (about 750 / 500 ms at 59.73 Hz) | Replaying more consoles costs more per frame |
| **Snapshots** | Fast in-memory slots, prediction + 2 of them; a zstd full state only to resync a peer | Save and load must cost a fraction of a frame |
| **Checksums** | Every 30 frames | Catch a desync within half a second |
| **Time sync** | A device ahead of its peers stretches its frame time by up to 12% | Keeps every device near the same frame so rollbacks stay short |
| **Input** | 2 bytes per player per frame: the GBA's 10 key bits | Small packets; the input ring holds 256 frames |

**What a replay must not do.** While frames are being resimulated, video capture, presentation and audio output are skipped. After a load, audio crossfades so a rollback never clicks. Game results (who won) are snapshotted with the state and restored on rollback, so a predicted KO that never happened is never reported.

**Sampling at the VBlank edge.** A linked pair is run exactly to console 1's next VBlank edge, the same point where a single console stops. So snapshots, digests and states are all taken at one well-defined place in every frame.

**Synctest before the network.** A development mode rolls back on purpose every N frames on one device and checks that the replayed frames hash the same. If save, load or advance is not deterministic, it shows up here before any network is involved.

**Measured: five hours online.** A five-hour online session of the Zelda app ran 1,101,357 frames at delay 1 and prediction 45. It had 854 rollbacks, 5,443 frames resimulated (6.37 on average, 45 at most), saves and loads averaging 0.16 ms, 18,354 checksums compared, and 0 desyncs.

The adapter that connects the GBA machines to the rollback engine, and the delay picker, are printed in Section 12.

*Section 08 · When It Goes Wrong*

## Hunting Desyncs

A desync means two devices disagree on a digest. Most desyncs are not netcode bugs, so **compare the session's inputs first**: disc image, core, save, start state and settings.

**Digests.** A RAM hash every 60 fields. PS2 and PSP use a paged FNV-1a digest over 64 KB pages, and PS2 masks the pages the game reads back from the GPU (printed in Section 12). PSP match digests are range lists keyed by battle tick.

**Make it fail on purpose.** `--np-desync-at N[:ADDR]` flips one guest byte on one device only. A gate or a resync path that has never seen a forced desync proves nothing.

**Resync.** The host's state is sent as a delta: 46.0 MB as 2.15 MB in 316 ms. A full resync took 612 ms on a LAN and about 3 s across the internet. Ultimate Ninja 5 resynced a forced desync at field 9000 in 361 ms, then 23 of 23 digest lines matched.

**Narrow it down.** Tools compare the ad hoc byte streams of two consoles, find memory ranges that agree on both, find ranges that agree early and diverge later, and compare per-frame inputs and random-number counters.

| Case | What the digests said | Cause and fix |
|---|---|---|
| [GC] Sagas co-op | Out of step at field 60 with the same two hashes every run | A compressed disc image on one side, a full dump on the other; the game keeps the file table in RAM. Disc fingerprint added to the identity. |
| [PSP] Shin Budokai | A run that predated the identity rows: void | On the right build only 5 of 2,144 ranges ever differed; pruning them gave 376 of 376 digests equal to field 19,500 |
| [PSP] Another Road | 344–349 ranges differed at every key | Host and joiner heaps are laid out differently; a digest set skipping 364 ranges gave 135 of 135 equal |
| [PSP] Tag Team | A "desync" at frame 3390, x86 vs arm64 | A false positive of the digest set; replaying five live sessions (about 21,000 battle frames) on x86 gave byte-identical digests |

*Section 09 · Worked Example*

## Worked Example: One Day Online

Yu Yu Hakusho Forever (PS2) went from a Quick Match folder to a lobby-verified cross-platform result in one day, 28 November.

| When | What happened |
|---|---|
| **Morning** | Quick Match folder made: start state at frame 7000 from a pad script driving port 1 only; the first version picked a fighter by mistake and was fixed |
| **Win rule** | Found by RAM diffs across fights started from the Quick Match state: a word goes 0 → 1 when the fight ends; the loser is the side whose health is 0.0 (printed in Section 12) |
| **12:17** | First online match through the launcher, laptop hosting on a LAN, RP5 joining by code, fought to a result |
| **Field 11,280** | A pilot-build desync between x86-64 and arm64; resynced from the host in 1.2 s, none after it; the joiner's state is now saved before the host's is loaded, so the next one can be studied |
| **15:34** | First Quick Match through the lobby, handheld to handheld: reached character select with 0 desyncs, but one handheld's uplink lost most packets |
| **19:20** | Full crossplay fight, Windows against the RP5: 12,010 fields, 0 desyncs, input delay adapting between 6 and 12 fields, about 35 ms ping |
| **23:05** | Lobby-verified result on Windows: "State DONE / YOU LOST" |

Lockstep runs at the slower device's pace: a GPU-bound handheld pulled one session to 31–33% speed. Performance on every device is part of online play.

*Section 10 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. Netcode blamed for a disc image** *(GC · Sagas)* Five games' hosts were rolled back for nothing before the compressed image was found. Compare the inputs to the session first.

- **2. A gate that tested the old binary** *(GC · pre-1.0)* A state-layout shift made replays differ in 870 of 6,912 frames, and the gate passed. Pin the binary under test and check the layout.

- **3. An identity that refused every older client** *(PSP · 2.0)* Folding a whole release manifest into the identity made a 2.0 host refuse a 1.9 joiner. A fixed netplay-line constant replaced it.

- **4. A per-platform file in the identity** *(PSP · Another Road, Gundam)* A sound component's file differs per OS, so PC refused phone. Hash what the game sees, and only for games that use it.

- **5. Hosts built before the fix** *(PSP · Gundam hotfix)* A hotfix reused older desktop hosts, so the identity no longer matched Android and Quick Match was cancelled 3 s after hosting. Check every platform's build time.

- **6. Both sides loading the start state** *(GBA · 1.4)* The two devices deadlocked, host at field 3403 and joiner at 5. The host's state is authoritative.

- **7. A state cut mid-handshake** *(PSP · Another Road)* Cut at character select, it broke the half-open connection. It's now cut in the lobby before any connection.

- **8. States made before a sound fix** *(PS2 · Super DBZ)* A state snapshots voice state. Remake every state after an audio change.

- **9. Quick Match landed on the main menu** *(PSP · Gundam)* The states had been made by an older host. Remake them with the host that ships.

- **10. Zero desync lines, nothing compared** *(PSP · Bleach)* A game with no digest profile prints no desyncs because it checks nothing. Make sure a digest is actually compared.

- **11. Leaving was never tested** *(PS2 · Yu Yu Hakusho)* Quit during a wait hit the 30 s timeout, and quitting after the other side's goodbye froze a handheld. Test leaving as carefully as joining.

- **12. Headless proofs, broken real play** *(PSP · Tag Team)* Headless paced runs passed while no real-time online fight reached a result screen. Only rendered launcher play counts.

*Section 11 · Bring Your Own Game*

## What You Can Copy Right Away

**A deterministic test game.** `np_mock.c`: a complete tiny "game" on the public lockstep API, with identity, hashing every N fields, forced desync, resync and leaving. Get your netcode right on it before a real game is involved.

**The determinism flags.** One line of compiler flags that keeps x86-64 and arm64 bit-identical for code that does its own float rounding.

**A paged digest.** FNV-1a over 64 KB pages, with pages the game reads back from the GPU masked, so render scale never looks like a desync.

**A rollback adapter.** Four callbacks (save, load, advance, export) are all a rollback engine needs from a deterministic core, plus a delay picked from the round trip. The GBA adapter and its delay picker are printed in Section 12.

**A start state from a pad script.** The Yu Yu Hakusho state maker and its pad script: boot, drive the menus with one script, save at a fixed frame. Rebuild it whenever the host or core changes.

*Section 12 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Each listing is a complete Nimbus file as the released ports use it, except the excerpts marked with their line numbers: the PS2 win rule and, from the standalone GBA host, the rollback adapter and delay picker. Comments that named internal lanes, seats or logs were shortened; no code line was changed. None of these files contains an address, a key or any server detail. Paths are relative to the tool folder or the source tree.

**Listing — 1. runtime/nimbus-cpu-ps2/determinism.flags — Compiler Flags for Bit-Identical Cores** (Text · 1 lines)

```text
-ffp-contract=off -fno-fast-math -fexcess-precision=standard -fno-math-errno -fwrapv -fno-strict-aliasing -fsigned-char
```

**Listing — 2. host-n6/nimbushost_ps2_digest.h — Paged RAM Digest** (C · 38 lines)

```c
/* Copyright (c) 2026 The Nimbus Project. All rights reserved.
 * Paged digest of the PS2 machine (Nimbus 1.8), same definition as nimbushost_psp_digest.h ("DIGEST v2"):
 * 32 MB main RAM cut into 64 KB pages; page digest = FNV-1a 64 over its 64-bit LE words; RAM digest = FNV-1a 64 over the page
 * digests in address order. Scratchpad (16 KB) and VU memory (64 KB) are one page chain each. Pure function of the bytes. */
#ifndef NIMBUSHOST_PS2_DIGEST_H
#define NIMBUSHOST_PS2_DIGEST_H
#include <stdint.h>
#include <string.h>
static inline uint64_t nps2d_fnv_w64(uint64_t h, const uint8_t* p, size_t n) {
  for (size_t i = 0; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h ^= w; h *= 0x100000001B3ull; }
  return h;
}
/* mask: 64 KB RAM pages left out of the digest (bit set = the page holds pixels the guest read back from the GPU, which differ between GPUs and render
 * scales; the guest only sends them back to the GS). Page digest 0 instead of its contents. mask[8] bit 0: the same for the scratchpad. */
static inline uint64_t nps2d_region(const uint8_t* base, size_t bytes) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (size_t off = 0; off < bytes; off += 0x10000u) {
    size_t n = bytes - off < 0x10000u ? bytes - off : 0x10000u;
    uint64_t pd = nps2d_fnv_w64(0xCBF29CE484222325ull, base + off, n);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
/* r[0] RAM, r[1] SPR, r[2] VU memory */
static inline uint64_t nps2d_ram(const uint8_t* mem, const uint64_t mask[9]) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (uint32_t i = 0; i < 512u; i++) {
    const uint64_t pd = (mask[i >> 6] >> (i & 63u)) & 1u ? 0u : nps2d_fnv_w64(0xCBF29CE484222325ull, mem + (size_t)i * 0x10000u, 0x10000u);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
static inline void nps2d_regions(const uint8_t* mem, uint64_t r[3], const uint64_t mask[9]) {
  r[0] = nps2d_ram(mem, mask);
  r[1] = (mask[8] & 1u) ? 0u : nps2d_region(mem + 0x70000000u, 0x4000u);
  r[2] = nps2d_region(mem + 0x11000000u, 0x10000u);
}
#endif
```

**Listing — 3. host-n6/tests/np4/np_mock.c — A Tiny Deterministic Game for Netcode Tests** (C · 160 lines)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// np_mock: a tiny deterministic "game" driven by Nimbus Netplay (nimbushost_netplay.c) for the N-peer tests.
// Four input channels, a small state (one accumulator per channel + a mixer that couples them, so one wrong pad on one
// channel changes every later hash), the state hash every hash_every fields, a card and rtc_base folded into the start
// state (so the host's card / rtc reaching every joiner is checked), state files for the resync path.
// It uses only the public np_* API, so the same source builds against the v1 sources for the golden trace
// and the v1<->v2 interop tests; the N-peer extras (snapshots for delta resync, slot info) are used when the header
// defines NP_NPEER_API.
//   np_mock --fields N [--seed S] [--ports K] [--pace-us U] [--desync-at F] [--leave-at F] [--quiet] <np args...>
// Prints "MOCK END field F hash H" (H = the state hash after the last field) and "MOCK RESULT ..." lines.
#define _GNU_SOURCE
#include "nimbushost_netplay.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <dlfcn.h>
#include <sys/socket.h>
#include <sys/types.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef int64_t s64;

// ---- packet trace (golden): every datagram this process sends, and in internet mode every plaintext NIMP packet before
// encryption (npnet_wrap), as "S <hex>" / "P <hex>" lines in $NP_TRACE. Linked with -Wl,--wrap=sendto,--wrap=npnet_wrap.
static FILE* trace_f;
static void trace_line(char tag, const void* d, size_t n) {
  if (!trace_f) return; const u8* b = d; fputc(tag, trace_f); fputc(' ', trace_f);
  for (size_t i = 0; i < n; i++) fprintf(trace_f, "%02x", b[i]);
  fputc('\n', trace_f);
}
ssize_t __real_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl);
ssize_t __wrap_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl) {
  trace_line('S', buf, n);
  // test hook: NP4_DROP_BLOBACK_AT=K drops exactly one datagram, the first BLOB_ACK (type 7) of a direct session whose "next" is >= K (K = the chunk count: the FINAL ack)
  { static int drop_at = -2, dropped; if (drop_at == -2) { const char* e = getenv("NP4_DROP_BLOBACK_AT"); drop_at = e ? atoi(e) : -1; }
    if (drop_at >= 0 && !dropped && n >= 16 + 5 && ((const u8*)buf)[5] == 7) { u32 nx; memcpy(&nx, (const u8*)buf + 16 + 1, 4); if ((int)nx >= drop_at) { dropped = 1; fprintf(stderr, "[mock] TEST HOOK: dropped BLOB_ACK next=%u\n", nx); return (ssize_t)n; } } }
  // test hook: NP4_DROP_START_ACKS=K on a JOINER drops its first K START datagrams (type 8: only its START confirms), direct mode
  { static int k = -2, cnt; if (k == -2) { const char* e = getenv("NP4_DROP_START_ACKS"); k = e ? atoi(e) : 0; }
    if (k > 0 && cnt < k && n >= 16 && ((const u8*)buf)[5] == 8) { cnt++; fprintf(stderr, "[mock] TEST HOOK: dropped START confirm %d\n", cnt); return (ssize_t)n; } }
  // test hook (peer_ack window slide): NP4_DROP_INPUT_BURST=START:COUNT drops COUNT consecutive INPUT/INPUTN packets (types 9/13) starting at the START-th sent
  { static int start = -2, count = 0, seen = 0, dropped = 0;
    if (start == -2) { const char* e = getenv("NP4_DROP_INPUT_BURST"); if (!e || sscanf(e, "%d:%d", &start, &count) != 2) { start = -1; count = 0; } }
    if (start >= 0 && n >= 16 && (((const u8*)buf)[5] == 9 || ((const u8*)buf)[5] == 13)) {
      seen++;
      if (seen >= start && dropped < count) {
        dropped++;
        if (dropped == 1 || dropped == count) fprintf(stderr, "[mock] TEST HOOK: dropped INPUT/INPUTN burst %d/%d (seen %d)\n", dropped, count, seen);
        return (ssize_t)n;
      }
    }
  }
  return __real_sendto(fd, buf, n, flags, to, tl);
}
size_t __real_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap);
size_t __wrap_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap) { trace_line('P', plain, n); return __real_npnet_wrap(plain, n, out, cap); }

// ---- the mock game
typedef struct { u64 field; u64 acc[4]; u64 mix; u64 card_h; s64 rtc; u64 present_bits; } Game;
static Game G;
static u64 fnv(const void* d, size_t n, u64 h) { const u8* b = d; for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull; return h; }
static u64 game_hash(void) { const u64 h = fnv(&G, sizeof G, 1469598103934665603ull); return h ? h : 1; }
static u64 rotl(u64 x, int r) { return (x << r) | (x >> (64 - r)); }
static void game_step(u64 field) {
  for (int c = 0; c < 4; c++) {
    u32 hi, lo; int pr; np_pad(c, &hi, &lo, &pr);
    G.acc[c] = (G.acc[c] ^ hi) * 0x100000001B3ull + lo + (u64)pr * 0x9E37u + field;
    G.mix = rotl(G.mix, 7) ^ (G.acc[c] * (u64)(c + 3));
    G.present_bits = (G.present_bits << 1 | (u64)(pr != 0)) ^ (G.present_bits >> 60);
  }
  G.mix ^= np_modes();
  G.field = field + 1;
}
static u64 mix64(u64 x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return x; }
// this device's pad k at field f: buttons change every 3..6 fields, sticks drift; never 0 (bit 0x0080 of the button word set,
// as the EE host does), so "present" survives the v1 encoding
static void local_pad(u64 seed, u64 f, int k, u32* hi, u32* lo) {
  const u64 r = mix64(seed * 0x9E3779B97F4A7C15ull ^ (f / (u64)(3 + k)) * 0xD1B54A32D192ED03ull ^ (u64)k << 56);
  const u32 buttons = (u32)(r & 0x0F7Fu) | 0x0080u;
  *hi = (buttons << 16) | (u32)((r >> 16) & 0xFFFFu); *lo = 0x80800000u | (u32)((r >> 32) & 0xFFFFu);
}
static int save_state(const char* path) { FILE* f = fopen(path, "wb"); if (!f) return 0; const int ok = fwrite(&G, sizeof G, 1, f) == 1; return fclose(f) == 0 && ok; }
static int load_state(const char* path) { FILE* f = fopen(path, "rb"); if (!f) return 0; Game g; const int ok = fread(&g, sizeof g, 1, f) == 1; fclose(f); if (ok) G = g; return ok; }

static volatile sig_atomic_t quit;
static void on_sig(int s) { (void)s; quit = 1; }
static u64 mono_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (u64)t.tv_sec * 1000000u + (u64)t.tv_nsec / 1000u; }

int main(int argc, char** argv) {
  u64 fields = 600, seed = 1, desync_at = 0, leave_at = 0; int ports = 1, pace_us = 0, quiet = 0; const char* tag = "peer";
  setvbuf(stdout, NULL, _IOLBF, 0);
  { const char* t = getenv("NP_TRACE"); if (t && *t) { trace_f = fopen(t, "w"); if (trace_f) setvbuf(trace_f, NULL, _IOFBF, 1 << 16); } }
  for (int i = 1; i < argc; i++) {
    const char* a = argv[i];
    if (!strcmp(a, "--fields") && i + 1 < argc) fields = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--seed") && i + 1 < argc) seed = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--ports") && i + 1 < argc) ports = atoi(argv[++i]);
    else if (!strcmp(a, "--pace-us") && i + 1 < argc) pace_us = atoi(argv[++i]);
    else if (!strcmp(a, "--desync-at") && i + 1 < argc) desync_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--leave-at") && i + 1 < argc) leave_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--tag") && i + 1 < argc) tag = argv[++i];
    else if (!strcmp(a, "--quiet")) quiet = 1;
    else if (!np_parse_arg(argc, argv, &i)) { fprintf(stderr, "np_mock: unknown argument %s\n", a); return 2; }
  }
  if (ports < 1) ports = 1; if (ports > 4) ports = 4;
  signal(SIGINT, on_sig); signal(SIGTERM, on_sig);
  NpIdentity id; memset(&id, 0, sizeof id); memcpy(id.game_id, "MOCK01", 6); snprintf(id.core_version, sizeof id.core_version, "mock-core-1");
  snprintf(id.host_build, sizeof id.host_build, "np_mock"); id.settings_fp = 0x5eed5eed; id.ram_size = sizeof(Game);
  // our own card: different on every device; the session must play on the host's (the joiner's start state hashes it)
  u32 card_size = 8192; u8* own = malloc(card_size); for (u32 i = 0; i < card_size; i++) own[i] = (u8)(mix64(seed * 7919 + i / 64) >> (i % 8 * 8));
  u8* card = own; s64 rtc = 1000 + (s64)seed;
#ifdef NP_NPEER_API
  if (!getenv("NP_MOCK_NO_CONTRACT")) np_npeer_caller_ready();   // this mock saves at the boundary and comes back with the same field
#endif
  if (!np_start(&id, &rtc, &card, &card_size, 1, 0x5u, &quit)) { printf("MOCK RESULT %s start-failed\n", tag); return 3; }
  { const char* e = getenv("NP4_POST_START_STALL_MS"); if (e && atoi(e) > 0) usleep((useconds_t)atoi(e) * 1000u); }   // test hook: a core that spends seconds loading after np_start returns
  { const char* e = getenv("NP4_DIE_AFTER_START_MS"); if (e && atoi(e) > 0) { usleep((useconds_t)atoi(e) * 1000u); fprintf(stderr, "[mock] TEST HOOK: process dies %s ms after np_start (no BYE)\n", e); _exit(7); } }   // test hook: a peer that dies while its core boots
  memset(&G, 0, sizeof G); G.card_h = fnv(card, card_size, 1469598103934665603ull); G.rtc = rtc;
  if (!quiet) fprintf(stderr, "[mock] %s: card %016llx rtc %lld\n", tag, (unsigned long long)G.card_h, (long long)rtc);
  const int he = np_hash_every() > 0 ? np_hash_every() : 60;
  u64 f = 0, resyncs = 0, steps = 0; int rc = NP_RUN; const u64 t_start = mono_us(); u64 next_due = t_start;
  char spath[512]; snprintf(spath, sizeof spath, "/tmp/np_mock-%d.state", (int)getpid());
  while (f < fields && !quit) {
    if (leave_at && f == leave_at) { printf("MOCK RESULT %s left-at %llu\n", tag, (unsigned long long)f); np_close(); free(own); return 0; }
    u32 hi[4], lo[4]; int present[4];
    for (int k = 0; k < 4; k++) { local_pad(seed, f, k, &hi[k], &lo[k]); present[k] = k < ports; }
    if (desync_at && f == desync_at) { G.mix ^= 0xDEADBEEFull; desync_at = 0; fprintf(stderr, "[mock] %s: TEST forced desync at field %llu\n", tag, (unsigned long long)f); }
    const u64 h = f % (u64)he == 0 ? game_hash() : 0;
#ifdef NP_NPEER_API
    if (h && np_snapshot_due(f)) np_snapshot_offer(f, (const uint8_t*)&G, sizeof G);
#endif
    char path[512] = "";
    rc = np_field(f, hi, lo, present, 0x5u, h, &quit, path, sizeof path);
    if (rc == NP_RESYNC) {
      if (!path[0]) {   // host: the state of this boundary is wanted; save it now and come back with the same field
        if (!save_state(spath)) { fprintf(stderr, "[mock] cannot save %s\n", spath); break; }
        np_offer_state(spath); continue;
      }
      if (!load_state(path)) { fprintf(stderr, "[mock] cannot load %s\n", path); break; }
      if (strcmp(path, spath)) unlink(path);
      np_state_loaded(); resyncs++; f = G.field; next_due = mono_us();   // pacing restarts after a load (a rejoin waits seconds)
      fprintf(stderr, "[mock] %s: state loaded, continuing at field %llu (hash %016llx)\n", tag, (unsigned long long)f, (unsigned long long)game_hash());
      continue;
    }
    if (rc != NP_RUN) break;
    game_step(f); f++; steps++;
    if (pace_us) { next_due += (u64)pace_us; const u64 now = mono_us(); if (next_due > now) usleep((useconds_t)(next_due - now)); else if (now - next_due > 20000) next_due = now; }   // more than 20 ms behind (a stall): restart the schedule, do not race to catch up
  }
  const double secs = (double)(mono_us() - t_start) / 1e6;
  char st[300]; np_status(st, sizeof st);
  printf("MOCK END %s field %llu hash %016llx resyncs %llu steps %llu rc %d secs %.2f\n", tag, (unsigned long long)f, (unsigned long long)game_hash(), (unsigned long long)resyncs, (unsigned long long)steps, rc, secs);
  printf("MOCK STATUS %s %s\n", tag, st);
#ifdef NP_NPEER_API
  { NpStats s; np_stats(&s); printf("MOCK STATS %s peers %d slot %d slots %d", tag, s.peers, s.slot, s.slot_count);
    for (int p = 0; p < s.slot_count && p < 4; p++) printf(" [%d %s %s %.1fms]", p, s.peer_names[p], s.peer_states[p], s.peer_ping_ms[p]); printf("\n"); }
#endif
  np_close(); unlink(spath); free(own); if (card != own) free(card);
  if (trace_f) fclose(trace_f);
  return rc == NP_END && f < fields ? 1 : 0;
}
```

**Listing — 4. games/SLPS25499/quick-versus/make-start.sh — Start State From Boot** (Bash · 20 lines)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Rebuilds the Yu Yu Hakusho Forever Quick Match start state (2.4, copy of games/SLES55605/quick-versus/make-start.sh): boots the user's disc with the
# bundled save, drives the menus with charselect.input (port 1 only: Taiman Shoubu > 2-nin de sanka) to the character select with
# "1P" and "2P" both in, nobody picked, and saves an NPS2 state there. Unlike UN5, port 1 alone chooses the 2-player mode, so there is no second pad
# script (the Super DBZ form).
# RE-RUN AFTER ANY CHANGE to the machine layout (Ps2Machine / Ps2Iop / GS / VU1 / IPU structs), the IOP core or the lift (2.2: the core WILL change when the
# character-layer fix lands): the host refuses a state whose layout, ELF or lift differs; Quick Match then falls back to the disc boot with the bundled card
# (loud message) and netplay refuses to start.
# usage: make-start.sh HOST CORE ISO [OUT_DIR]      env QV_AT / QV_FRAMES override the save frame (see README.txt)
set -euo pipefail
D=$(cd "$(dirname "$0")" && pwd); H=$1; C=$2; I=$3; O=${4:-$D}
AT=${QV_AT:-$(cat "$D/save-frame.txt")}; FR=${QV_FRAMES:-$((AT + 10))}
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
"$H" --iso "$I" --core "$C" --memcard "$T/card" --memcard-seed "$D/memcard/BISLPS-25499-sys" --pad-script "$D/charselect.input" \
     --frames "$FR" --save-state "$O/start.nps2" --save-state-at "$AT" ${QV_EXTRA:-} 2>&1 | grep -E "state saved|cannot|HALT|refus" || true
[ -s "$O/start.nps2" ] || { echo "make-start.sh: no state written" >&2; exit 1; }
# shipped copy: same header, body recompressed at zstd -19 --long (the host decompresses any zstd frame)
head -c 144 "$O/start.nps2" > "$T/h"; tail -c +145 "$O/start.nps2" | zstd -q -d -c | zstd -q -19 --long=27 -c > "$T/b"; cat "$T/h" "$T/b" > "$O/start.nps2"
sha256sum "$O/start.nps2"
```

**Listing — 5. games/SLPS25499/quick-versus/charselect.input — The Pad Script It Drives** (Text · 35 lines)

```text
# YYH (SLPS25499) 2P path: owner save, title > continue, Mode Select > Gachinko Fight (5200) > Taiman (5850) > DOWN to 2-nin de sanka (6050) > CIRCLE (6100), announcer skip (6350; the select opens before 6600, so no later press), then hands off: character select with 1P and 2P, nobody picked
# START through logos / opening (2300..3200), title: DOWN to つづきから (3500), CIRCLE (3600), then CIRCLE through notices
0 ffff
600 ffdf
606 ffff
900 ffdf
906 ffff
1200 ffdf
1206 ffff
2300 f7ff
2306 ffff
2600 f7ff
2606 ffff
2900 f7ff
2906 ffff
3200 f7ff
3206 ffff
3500 bfff
3506 ffff
3600 ffdf
3606 ffff
4300 ffdf
4306 ffff
5100 bfff
5106 ffff
5200 ffdf
5206 ffff
5850 ffdf
5856 ffff
6050 bfff
6056 ffff
6100 ffdf
6106 ffff
6350 ffdf
6356 ffff
```

**Listing — 6. tools/ttt/qm_pair.py — Pack Per-Seat States Into One Start File** (Python 3 · 50 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Build a PSP Quick Match startup bundle from same-field native console states.

Legacy usage (byte-identical NQMPAIR1): qm_pair.py HOST JOIN OUT.sgs
Multi-seat usage: qm_pair.py HOST JOIN1 JOIN2 [JOIN3 ... JOIN7] OUT.sgs

States must come from one connected ad-hoc session, captured at the same field
using the existing Tag Team procedure. File order is negotiated network slot
order. The tool packages bytes; a bundle alone does not verify multiplayer.

NQMPAIR1 stays: magic8 | zlenA:u32 | zlenB:u32 | rawA:u64 | rawB:u64 | zA | zB.
NQMSEAT1: magic8 | count:u32 | reserved:u32=0 |
          count * (zlen:u32, reserved:u32=0, raw:u64) | compressed sections.
All integers are little-endian; all mip/texture rules are unrelated to states.
"""
import struct
import subprocess
import sys
from pathlib import Path

def build_bundle(states):
    if not 2 <= len(states) <= 8:
        raise ValueError("A PSP startup bundle needs 2..8 console states")
    raw = [Path(p).read_bytes() for p in states]
    if any(not b or len(b) > 1 << 30 for b in raw):
        raise ValueError("Each console state must contain 1..1GiB of data")
    compressed = [subprocess.run(['zstd', '-19', '-q', '-c', str(p)],
                                check=True, capture_output=True).stdout for p in states]
    if any(Path(path).read_bytes() != body for path, body in zip(states, raw)):
        raise ValueError("A console state changed during compression; capture and seal states first")
    if len(states) == 2:
        a, b = raw; za, zb = compressed
        return b'NQMPAIR1' + struct.pack('<IIQQ', len(za), len(zb), len(a), len(b)) + za + zb
    directory = b''.join(struct.pack('<IIQ', len(z), 0, len(b)) for b, z in zip(raw, compressed))
    return b'NQMSEAT1' + struct.pack('<II', len(states), 0) + directory + b''.join(compressed)

def main(argv):
    if not 3 <= len(argv) <= 9:
        raise SystemExit("usage: qm_pair.py HOST JOIN [JOIN2 ... JOIN7] OUT.sgs")
    *states, destination = map(Path, argv)
    result = build_bundle(states)
    destination.write_bytes(result)
    print(f'{destination}: {len(states)} native console states, {len(result)} bytes, {result[:8].decode()}')

if __name__ == '__main__':
    main(sys.argv[1:])
```

**Listing — 7. host-n6/nimbushost_ps2_np.c lines 338–355 — A Game's Win Rule** (C · 18 lines)

```c
/* Yu Yu Hakusho Forever (2.4, SLPS25499): a Taiman Shoubu fight is one round with several downs (health empties, a count, the fighter may get up with health
 * refilled); it ends when a fighter stays down. u32 at 0x0061ce08 = 0 from boot (also in the quick-versus start state) and through the fight, including the
 * downs a fighter gets up from; 1 from the fight's end through the result and the post-battle menu; 0 again in the next fight. The per-side records are 0xB0
 * apart: f32 health fraction (1.0 full) at 0x001a17c8 (side 0 = port 1, the host) and 0x001a1878 (side 1 = port 2); at the end the loser's is 0.0. The word next
 * to the flag (0x0061ce0c) names the winning CHARACTER, not the side, so it is not used: a mirror match would be undecidable. Found by RAM diffs
 * (tools/nimbus-lifter-ps2/nps2find.py) of a port-1-attacks fight, a port-2-attacks fight and the port-1 fight with the characters swapped, all from the quick-versus
 * state. With the provided save the timer is infinity, so there is no time-up; both or neither health at 0.0 names nobody. */
#define YYH_OVER_ADDR 0x0061ce08u
#define YYH_HEALTH_SIDE0_ADDR 0x001a17c8u
#define YYH_HEALTH_SIDE1_ADDR 0x001a1878u
static int yyh_outcome_poll(Ps2Machine* m) {
  uint32_t o; float h[2]; memcpy(&o, m->M + YYH_OVER_ADDR, 4); memcpy(&h[0], m->M + YYH_HEALTH_SIDE0_ADDR, 4); memcpy(&h[1], m->M + YYH_HEALTH_SIDE1_ADDR, 4);
  if (!oc_armed) { oc_prev[0] = o; oc_armed = 1; return 0; }
  const uint32_t prev = oc_prev[0]; oc_prev[0] = o;
  if (prev != 0 || o != 1) return 0;   /* only 0 -> 1 is a fight end */
  if ((h[0] == 0.0f) == (h[1] == 0.0f)) { fprintf(stderr, "[netplay] fight ended with health %.3f / %.3f: no winner to report\n", h[0], h[1]); return 0; }
  return h[1] == 0.0f ? 1 : 2;
}
```

**Listing — 8. host-n6/nimbushost-agb-native.c (TriBA) lines 699–790 — The GBA Rollback Adapter** (C · 92 lines)

```c
// ---- GBA rollback adapter (fast in-memory slots + zstd NAGP desync export/import)
typedef struct AgbOutcomeSnap {
  Outcome outcome;
  OutcomeBdbe obdbe;
  OutcomeSaba osaba;
} AgbOutcomeSnap;
typedef struct AgbOutcomeFrame {
  int32_t frame;
  unsigned winner;
  uint64_t rel_field;
  uint64_t hash;
} AgbOutcomeFrame;
typedef struct AgbRbCtx {
  NimbusAgbMachine** machines;
  NimbusAgbPair* pair;
  NimbusAgbMachine* viewed;
  Capture* cap;
  int link, ck_every, nslots, faulted;
  size_t slot_cap, full_cap;
  uint8_t** slots;
  size_t* slot_n;
  uint8_t* scratch;
  AgbOutcomeSnap* outcome_snaps;
  AgbOutcomeFrame* outcome_ring;
} AgbRbCtx;
static uint64_t agb_rb_save(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u;
  if (slot < 0 || slot >= c->nslots) return 0;
  c->slot_n[slot] = nimbus_agb_link_snap_save_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_cap);
  if (!c->slot_n[slot]) { fprintf(stderr, "[rb] fast save failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return 0; }
  if (c->outcome_snaps) {
    c->outcome_snaps[slot].outcome = outcome;
    c->outcome_snaps[slot].obdbe = obdbe;
    c->outcome_snaps[slot].osaba = osaba;
  }
  return (c->ck_every > 0 && frame % c->ck_every == 0) ? nimbus_agb_link_fast_digest(c->machines, (unsigned)c->link) : 0;
}
static void agb_rb_load(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u; (void)frame;
  if (slot < 0 || slot >= c->nslots || !c->slot_n[slot]) { c->faulted = 1; return; }
  if (!nimbus_agb_link_snap_load_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_n[slot])) {
    fprintf(stderr, "[rb] fast load failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return;
  }
  if (c->outcome_snaps) {
    const uint64_t keep_end = outcome.end_at;
    outcome = c->outcome_snaps[slot].outcome;
    outcome.end_at = keep_end;
    obdbe = c->outcome_snaps[slot].obdbe;
    osaba = c->outcome_snaps[slot].osaba;
  }
  if (c->cap) { c->cap->open = 0; c->cap->frame_lines = 0; c->cap->frame_bad = 0; c->cap->have_memory = 0; }
  audio_xfade_rem = 64;
}
/* SABA: the cycle of console m's next VBlank edge (line 160), from its LCD's own position. A linked pair is run to that edge and
 * no further, as a single console stops there (nimbus_agb_machine_run_frame): the frame's samples (RAM dumps, digests, state saves,
 * rollback snapshots) are taken at the edge instead of up to 70,224 cycles past it, after the game's VBlank handler has already run.
 * Keys already apply at the edge (line_edges), so play is unchanged; what changes is where a linked frame is sampled. 0 when the edge
 * is not ahead of the console (its devices advance lazily): the caller then keeps its fixed step. */
static uint64_t pair_vblank_edge(NimbusAgbMachine* m) {
  const NimbusGbaLcd* l = &nimbus_agb_machine_mmio(m)->lcd;
  const uint64_t line_start = l->next - (l->hblank ? NIMBUS_GBA_LINE_CLOCKS : NIMBUS_GBA_HBLANK_START);
  unsigned lines = (160u + 228u - l->line) % 228u; if (!lines) lines = 228;
  const uint64_t edge = line_start + (uint64_t)lines * NIMBUS_GBA_LINE_CLOCKS;
  return edge > nimbus_agb_machine_cycles(m) ? edge : 0;
}
static uint64_t pair_until(NimbusAgbMachine* m, uint64_t hi) { const uint64_t e = pair_vblank_edge(m); return e && e < hi + 70224 ? e : hi + 70224; }
static void agb_rb_advance(void* u, const uint8_t* in, int32_t frame, int resim) {
  AgbRbCtx* c = u;
  if (c->faulted) return;
  for (int k = 0; k < c->link; k++) {
    const uint16_t keys = (uint16_t)(((unsigned)in[2 * k] | ((unsigned)in[2 * k + 1] << 8)) & 0x3ffu);
    nimbus_agb_machine_keys(c->machines[k], keys, 0);
  }
  g_resim = resim;
  const uint64_t before = nimbus_agb_machine_frames(c->machines[0]); unsigned guard = 0;
  while (nimbus_agb_machine_frames(c->machines[0]) == before) {
    uint64_t hi = 0;
    for (int k = 0; k < c->link; k++) { const uint64_t x = nimbus_agb_machine_cycles(c->machines[k]); if (x > hi) hi = x; }
    if (!nimbus_agb_pair_run(c->pair, pair_until(c->machines[0], hi))) { c->faulted = 1; break; }
    if (++guard > 64) { fprintf(stderr, "[rb] console 0 made no frame progress\n"); c->faulted = 1; break; }
  }
  g_resim = 0;
  if (!c->faulted && c->outcome_ring && frame >= 0) {
    const uint64_t rel_f = (uint64_t)frame + 1ull;
    const unsigned w = outcome_poll(c->machines[0], rel_f);
    AgbOutcomeFrame* of = &c->outcome_ring[(uint32_t)frame & (RB_RING - 1)];
    of->frame = frame;
    of->winner = w;
    of->rel_field = rel_f;
    of->hash = w ? pair_hash(c->machines) : 0;
  }
}
```

**Listing — 9. host-n6/nimbushost-agb-native.c (TriBA) lines 834–840 — Input Delay From the Round Trip** (C · 7 lines)

```c
static int agb_rb_pick_delay(double rtt_ms) {
  if (rtt_ms < 0) return 2;
  if (rtt_ms < 35.0) return 1;
  if (rtt_ms < 85.0) return 2;
  if (rtt_ms < 130.0) return 3;
  return 4;
}
```

---

<!-- Chapter 9: Shipping Without Breaking Older Games -->

*Chapter 9 · Release*

# Shipping Without Breaking Older Games

Adding the seventeenth game is easy to get wrong. A rule written for the new game can quietly close four old ones, a table can miss the newcomer, or a hotfix can carry a binary built before the fix. This chapter covers how we add a game without moving any released one. It means registering the game in one commit, keeping its behaviour behind its own id, and proving the old games unchanged by playing them. Then comes a release chain that refuses anything it can't tie to the frozen source, and updates that keep every player's saves.

Registration · Isolation · Gates · Updates That Keep Saves · Measured From the Code · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## The Rule: A New Game Moves No Old One

The baseline is not a recording or a test suite. It is the latest released distribution itself. After any change to code that released games run, those games are started through the real launcher, with their HD packs linked, and they must behave exactly as they do in the released build. Everything in this chapter exists to make that check small and to make it pass.

*Figure 1 — The six moves that take a fighting core to a release without breaking the games already released.*

> Diagram labels: FROM A FIGHTING CORE TO A RELEASE THAT BREAKS NOTHING · 01 · REGISTER · Every table, one · commit, checker · 02 · ISOLATE · New behaviour only · behind its game id · 03 · PLAY THE OLD · Released games via · the real launcher · 04 · FREEZE ONCE · One frozen tree, · every input pinned · 05 · GATES · Source, record and · every package · 06 · UPDATE · Installs over the · old app, saves kept · Only the owner decides what a gate is or grants an exception. A lane never loosens a check to get past it.

*Section 02 · Every Table, Once*

## Registration in One Commit

A game is not added by one list. Its id appears in the launcher, the hosts, the renderer, each platform's bootstrap and packager, the release tables, and many tests. The way to find every site is the same each time: **`git grep` the previous game of the same console** and add the new game to every file that names it, in one commit, then run the checker.

### Measured: where Yu Yu Hakusho Forever is named in the tree

| Area | Files | What lives there |
|---|---|---|
| **renderer** | 38 | Boot sets and fast rows, the preload-only list, the precompile registry, input map, first-open and boot records, stutter-gate tables |
| **platform** | 30 | Android: runtime store, launcher scene, accept list, build flags, packager. Windows: bootstrap, game table, compatibility, packager. Linux: bootstrap, runtime store, compatibility registry. Shared: disc identity, release tickets, save allowlist |
| **launcher** | 19 | Game table, slots and seats, Quick Match ids, card art, save vault, plus nine launcher tests |
| **games** | 7 | The game's own folder (environment, host config, intake notes, movies, Quick Match) and the provided-saves list |
| **host** | 5 | PS2 host, graphics glue, netplay rules, disc intake, a pad test |
| **runtime** | 3 | The PS2 system layer, I/O and vector-unit rows for this game |
| **package** | 1 | The Linux packager |

104 files in all, counted with `git grep -l SLPS25499`. The previous PS2 game, Ultimate Ninja 5, has nearly the same counts in the same areas, which is the point: the list of sites is the previous game's list.

> **Worked example: the registration commit**
>
> "Register Yu Yu Hakusho Forever across Nimbus launchers and packages" touched 59 files (+366 / −136): launcher 13 and its tests 11, Android 14, Windows 8, components 3, Linux 2, shared 1, host 2, renderer 3, packager 1, games 1. A Windows row started as "unqualified" until its own proof. Follow-up commits added the first-open registration and boot sets, the approved core hashes, the Linux compatibility row and the stutter-table row. Bleach's commit (44 files) listed in its message what it had run ("the ten older cards' hashes unchanged") and what did not exist yet.

*Section 03 · Ask a Tool*

## The Registration Checkers

Each console has a checker that walks every registration site and prints one row per site: **DONE** (found, or a command passed), **WAIT** (needs a built module or another step), **OPEN** or **SKIP**. Any OPEN row fails it.

**PS2: check_ps2_game.sh ID.** Rows for the launcher, saves, hosts, ticket aliases, packaging, Android, Linux and Windows, the HUD gate, core hashes, renderer and lifter. With `--functional` it runs seven real checks: the launcher probe under address and undefined-behaviour sanitizers, the host identity test, the ticket alias in three languages, the audit tests, the Windows package rows, and a disc-twin check on a real disc prefix. The checker has a test of its own. Printed in Section 12.

**PSP: check_psp_game.sh ID.** Starts with the ten riskiest hard-coded sites, then the launch path. A row stays OPEN while an old refusal string is still present, and accept-lists are checked positively. Consistency rows check that a game the UI can show also has a launch path. Note that the checker's own id list is itself a registration site.

*Section 04 · Containment*

## Keep New Behaviour Behind the New Game's Id

A new game always needs something the old ones didn't: a system call, a renderer behaviour, a timing model. The rule is that the old games never pass through it. Every pattern below appears in the final code:

| Pattern | In the code |
|---|---|
| **A table bound for one game** | The PSP machine binds Bleach's system-call table only when the game id is Bleach; "every other PSP game binds exactly as in 2.2.1/2.2.2" (printed in Section 12) |
| **Per-game renderer rows** | The PS2 stencil rule and behaviour flags are tables keyed by game id; a game without a row gets no new behaviour (printed in Section 12) |
| **Per-game host tables** | PS2 collector, I/O, DMA and VU0 float-mode rows; "a game without a row runs the 2.0 collector exactly" |
| **Its own fast rows, its own fingerprint** | Yu Yu Hakusho's rows live in their own header hashed under their own key, so every other game's boot record stays byte-identical |
| **An explicit list** | The preload-only list: only the games on it take the whole-pack preload route; a game is added only with the owner's word (printed in Section 12) |
| **A register no released game sets** | The DMA memory FIFO is active only while a mode register holds a value no released PS2 game ever sets |
| **Rows for seats and slots** | Seat counts and file slots are table rows in the launcher, not branches in code |

When a change really must be shared, it is written down with the file, what changed, and why the released games stay on the same path, and then the released games are played to prove it.

*Section 05 · Evidence*

## Proving the Released Games Unchanged

**The proof: play them.** The released games of the same console are started through the real launcher, with packs linked, on the real display and a real handheld, and compared with the released distribution. Direct host starts, scripts and logs are quick checks, never the proof.

**The quick check: digests.** `anchors.sh` reruns regression anchors for four PSP and two PS2 games and compares RAM digests, digest series, trap counts and start-state hashes with recorded baselines, printing `equal` or `different` per item. It is a development check run after every shared lifter, runtime or host edit, not a proof.

**Fingerprints that can't move.** When Yu Yu Hakusho got its own rows, the commit recorded that every existing key stayed byte-identical and that a rows edit changes only that game's key. The fingerprint tool strips the marked splices to make that true.

**The gate keeps exceptions off newcomers.** The owner's carried exceptions for older games never cover a new game: rows about the new game are refused by the gate even when an exception exists.

*Section 06 · One Command*

## The Release Chain

A release is one command that runs a fixed chain and stops with the owner's question rather than guessing. It never records an exception itself, refuses a development gate for a final, and a rehearsal can never be resumed as a final. Every build step deletes its outputs first, needs exit 0 and every output present, and removes them on any failure.

| Step | What it refuses |
|---|---|
| **Base and pre-freeze checks** | A release built on anything but the last released base; a changed source file that doesn't compile; scratch inputs newer than the last freeze |
| **Preflight** | Missing machines, tools or free space; a version code or table that doesn't fit |
| **Final cores** | PGO and BOLT without the owner's architecture-frozen words |
| **Freeze** | A freeze script other than the one pinned by the product commit; an input missing from the pinned list or not matching its hash |
| **Source gate** | Anything but PASS, or PASS with the owner's exceptions |
| **Hosts and renderers** | A host carrying a build-machine path; a renderer that isn't the final build, still says "staged dev build", or has the wrong boot fingerprint |
| **Stage check** | Any staged input that is neither byte-identical to the last final nor a recorded output of this freeze |
| **Packaging** | A launcher, bootstrap or component that is not the recorded build; any missing input (nothing is packed) |
| **Signing** | A certificate that is not the release one ("would not install as an update"), or the wrong package name or code |
| **Gates, proofs, final gates, packets** | Any red row; a signed file whose hash changed after signing |

*Section 07 · Fail Closed*

## The Gates and the Owner's Exceptions

The gate reads the frozen tree, the build record and every package, and ends in exactly one verdict:

| Verdict | When |
|---|---|
| **PASS** | Every row passed |
| **PASS WITH OWNER EXCEPTIONS** | Only rows the owner excepted, in his own recorded words |
| **WAIVED (owner)** | A parity rule was waived; never a PASS |
| **INCOMPLETE** | Any row still OPEN; a development run always adds one, so it can never pass |
| **FAIL** | Any failed row |

**What the source gate checks.** The frozen tree matches its manifest. Agreed fixes are present by code pins. Tables agree across launcher, Android, packagers and host. Terms and privacy texts are real. Shaders, rows and first-open are wired. There's no profiling and no interpreter. Packs come from original masters. Provided saves match their hashes. Typed direct submission is used with no FIFO decoders. All sixteen games appear in every table.

**What the package gates check.** The update identity (same package, higher code, release certificate). Every host equals the host built from this freeze. Every file is a recorded output whose source hash equals the frozen tree's, by hash and never by file time. No private strings. Fight proofs and PGO+BOLT cores are present. Start states were made from boot by this build.

> **Exceptions belong to the owner**
>
> Only the owner decides what a gate is or grants an exception, and it is entered in his own recorded words, after the candidate's single freeze. The decisions file's hash goes into the build record; if the file doesn't match, the gate reads no exceptions at all. Rows about a new game can never be excepted. A lane that wants a check loosened stops and asks.

*Section 08 · The Player's Data*

## Updates That Keep Every Save

On Android an uninstall deletes the player's discs, packs and saves. So every release must **install as an update**: the same package name, a strictly higher version code, and the same release certificate. The package gate checks all three, and the signing step refuses any other certificate. A hotfix that changes only the launcher or renderer goes through an audited update builder that refuses any other package, a code that isn't higher, or any change beyond what was declared.

**Where saves live.** - **Linux:** the user's data folder, per game
- **Windows:** the user's local app-data folder
- **Android:** the app's own files, per game

None of them is inside the install, so replacing the program never touches them.

**Provided saves never overwrite yours.** The unlocked single-player mode gets its own copy of the provided save, made once and only if none exists; after that it keeps its own progress. Multiplayer gets a fresh session copy each time, and the player's own save is never written in netplay. Provided saves are hashed inputs, and every package must carry exactly those bytes.

**Settings merge, not replace.** An update adds any missing keys to an existing online-settings profile instead of replacing it, so a player's choices survive.

**States from this build.** Every packaged start state needs a maker record showing it was made from boot by this release's host and core. A state carried from an older build is allowed only by the owner's word, and only when the core is unchanged.

*Section 09 · No Stale Binaries*

## Binaries Carry Their Fixes

A fix in the source means nothing if the final binary was built before it. So the chain ties every binary to the frozen source **by hash, never by time**: each packaged host must equal the host built from this freeze (after the packager's exact strip), each file must be a recorded output whose source hash matches the frozen tree, and a short list of pinned inputs must match exactly.

> **Why it's by hash**
>
> One candidate released a GameCube host built on 7 November, old Windows libraries and pre-BOLT handheld cores, staged from older candidate folders. One release was built on the previous release's candidate instead of its hotfixes, with hand-replaced hosts beside stale twins. One hotfix reused desktop hosts built before the fix, which moved a game's netplay identity and broke online play. All three now fail the gates.

*Section 10 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. A shared rule closed four released games** *(PSP · Gundam, 2.2)* A whole-pack preload barrier written for the new game closed the four older PSP games at their first frame when their packs were linked, and nobody started them. The barrier now applies to preload-only games alone.

- **2. One list in three packagers** *(PSP · Gundam, 2.2)* The new game was missing from the sound-component list in all three packagers and stopped when a movie started. It was fixed only in a hotfix. Hence registration from `git grep`, every site.

- **3. A fighting core that couldn't start** *(PSP · Bleach, 2.3)* Five minutes of fighting headless, and nothing launched from the launcher, because registration never started. Register in one commit, early.

- **4. "Not registered in table X"** *(2.2)* That message stopped the final chain again and again. Hence the checker.

- **5. A freeze run twice** *(2.2)* A restart ran the freeze again and wiped 116 applied exceptions, because a new freeze starts with none. One freeze per candidate; exceptions after it.

- **6. Pack hashes pointing at marker files** *(PSP · Gundam, 2.2)* All five texture hashes in the release table pointed at placeholders. Packs are now sealed and checked by hash.

- **7. The gate tested the old file** *(1.9)* Packaging failed and the gate passed the previous package. Build steps now delete outputs first, and the gate reads payloads out of the package itself.

- **8. A final gated as a development run** *(2.1)* A development run now always leaves an OPEN row, and the chain refuses development mode for a final.

- **9. A username inside a host binary** *(2.2 rehearsal)* A GBA host built with debug info carried the build machine's username. A path check now runs right after the hosts are built (printed in Section 12).

- **10. A full disk that still said OK** *(2.1)* A build machine fell to 0.2 GB and renderers were cut short while staging printed OK. Space floors in preflight and every step.

- **11. One missing header killed a final** *(2.4)* A header missing from the pinned freeze list stopped a candidate at the Linux launchers. Prove the list complete on a scratch frozen copy first.

- **12. One crash hid every later row** *(2.2)* A package missing one member crashed the whole gate, so no later row ran. A missing member is now one FAIL row.

*Section 11 · Bring Your Own Release*

## What You Can Copy Right Away

**Register from the previous game.** `git grep -l PREVIOUS_ID`, add the new id to every file, one commit, then a checker that walks every site.

**Behaviour behind an id.** Tables keyed by game id, so a game without a row runs exactly the old path.

**Delete outputs first.** Every build step removes its outputs before running and on failure, so nothing stale can ever pass for new.

**By hash, never by time.** Tie every final binary to the frozen source by hash, and refuse anything you can't tie.

*Section 12 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

Each listing is a complete Nimbus file as the released releases use it, except the two excerpts marked with their line numbers. Comments that named internal lanes, people, documents or a username were shortened; no code line was changed. None of these files contains a key, a certificate or an address. Paths are relative to the tool folder or the source tree.

**Listing — 1. tools/ttt/check_ps2_game.sh — The PS2 Registration Checker** (Bash · 167 lines)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# check_ps2_game.sh [PS2_ID] [--tree PRODUCT_ROOT] [--functional]: every plumbing site of a PS2 game (1.8 PLUMB, modelled on check_psp_game.sh;
# Per-game constants and launcher limits come from tools/releases/2.3/ps2_games.json; the rows follow the sites Infinite World and Super DBZ went through, plus the rows the twelfth-game checklist
# of the Tenkaichi 3 design programme lists).
# DONE [marker] = a plain grep, DONE [ran] = a command ran and passed (--functional), WAIT = needs a built module / another lane's file (CORE, GS, NET) or a fact that does not exist yet: reported, never counted OPEN here
# (gate22.py source turns every WAIT into an OPEN gate item). OPEN = a site that still lacks the game. Last line: counts. Exit 1 when open>0.
M=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
R=$M/..
P=SLUS21842; FUNC=0; done_n=0; open_n=0; wait_n=0; ran_n=0; skip_n=0
while [ "$#" -gt 0 ]; do
  case "$1" in
    SL[UEP]S[0-9][0-9][0-9][0-9][0-9]) P=$1;;
    --tree) [ "$#" -ge 2 ] && [ -n "$2" ] || { echo 'check_ps2_game: --tree needs a product root' >&2; exit 2; }; R=$2; shift;;
    --functional) FUNC=1;;
    *) echo "check_ps2_game: unknown argument: $1" >&2; exit 2;;
  esac
  shift
done
cd "$R" || exit 2
TAB=${NIMBUS_PS2_GAMES_TABLE:-$M/tools/releases/2.3/ps2_games.json}   # 2.4: a release gate names its own table (gate24 passes tools/releases/2.4/ps2_games.json); default = the 2.3 table, unchanged for the 2.3 / 2.3.5 trees
[ -f "$TAB" ] || { echo "check_ps2_game: no $TAB"; exit 2; }
settings=$(python3 -I - "$TAB" "$P" <<'PY'
import json, os, sys
t = json.load(open(sys.argv[1])); g = t['games'].get(sys.argv[2])
if g is None: print('echo "check_ps2_game: no row for ' + sys.argv[2] + ' in the game table"; exit 2'); sys.exit(0)
c = g['checker']
def q(v): return "'" + str(v).replace("'", "'\\''") + "'"
iso_file = c['iso_file'].replace('$HOME/', os.path.expanduser('~/'), 1) if c['iso_file'].startswith('$HOME/') else c['iso_file']
for k, v in (('ALIAS', c['alias']), ('ELF', c['elf_sha256']), ('ISO', c.get('iso_sha256') or ''), ('PACKHINT', c['pack_hint']), ('CARD', c['card']), ('ENVF', c['env_flag']), ('ISOFILE', iso_file),
             ('IDX', c['index']), ('SLOTD', c['slot_disc']), ('SLOTP', c['slot_pack']), ('SLOTM', c.get('slot_movie', '')), ('BOOTELF', c['boot_elf']), ('SAVEF', c['save_folder']), ('NSLOT', c.get('launcher_nslot', t['launcher_nslot'])), ('NGAMES', c.get('launcher_ngames', t['launcher_ngames']))):
    print('%s=%s' % (k, q(v)))
PY
) || exit 2
eval "$settings"
chk() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
wt() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
fn() { local label=$1; shift
  if [ "$FUNC" != 1 ]; then printf 'SKIP   %-62s (use --functional)\n' "$label"; skip_n=$((skip_n+1)); return; fi
  if "$@" > /tmp/check_ps2_fn.$$ 2>&1; then printf 'DONE   %-62s [ran] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; done_n=$((done_n+1)); ran_n=$((ran_n+1))
  else printf 'OPEN   %-62s [ran, FAILED] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; open_n=$((open_n+1)); fi; rm -f /tmp/check_ps2_fn.$$; }
RS=platform/android/app/src/com/nimbus/crossplay/RuntimeStore.java
echo "== $P (PS2) plumbing sites (constants from $TAB)"
chk "L1  launcher games.tsv row"                         launcher/games.tsv "^$P	"
chk "L2a launcher NSLOT $NSLOT"                           launcher/trilogy_mode.inc "^#define NSLOT $NSLOT([[:blank:]]|$)"
chk "L2b launcher slot_def disc row"                     launcher/trilogy_mode.inc "\{\"$P\", SK_DISC,"
chk "L2c launcher slot_def texture row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_TEX,"
if [ -n "$SLOTM" ]; then
  chk "L2d launcher slot_def movie row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_MOV,"
fi
maxg=$(sed -nE 's@^#define MAXG ([1-9][0-9]*)[[:blank:]]*((/\*|//).*)?$@\1@p' launcher/nimbus_launcher.c 2>/dev/null)
if [[ $maxg =~ ^[0-9]+$ ]] && [ "$maxg" -ge "$NGAMES" ]; then
  printf 'DONE   %-62s %s [marker]\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
else
  printf 'OPEN   %-62s %s\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; open_n=$((open_n+1))
fi
if [ -n "$ENVF" ]; then chk "L4  launcher env gate $ENVF"                        launcher/nimbus_launcher.c "$ENVF"
else   # 2.2: a game with env_flag "" has NO dev gate (owner 2026-11-14): its id must not be in psp_row_enabled
  if ! grep -qE -- "strcmp\(id, \"$P\"\) \? \"NIMBUS_" launcher/nimbus_launcher.c; then printf 'DONE   %-62s %s [marker]\n' "L4  launcher: no dev gate for $P (owner order)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "L4  launcher: $P is hidden behind a dev gate (owner: none)" launcher/nimbus_launcher.c; open_n=$((open_n+1)); fi; fi
chk "L5  PS2 disc header gate (PVD+SYSTEM.CNF+ELF sha)"  launcher/ps2_dbz.inc "$ELF"
chk "L6  gate wired into head_slot / psp_file_probe"      launcher/project_dbz.inc "ps2_id_from_prefix"
chk "L7  Find: slot_for_pack name hint"                  launcher/find_dbz.inc "$PACKHINT"
chk "L8  u_game_tab row"                                 launcher/map_dbz.inc "\"$P\", \"$CARD"
chk "L9  u_plat_tab PS2 colour"                          launcher/map_dbz.inc "\{\"PS2\""
chk "L10 game_platform() -> by the one game table"        launcher/ui17_pages.inc "game_plat_of\(id\)"
chk "L11 Quick Match literal id list (trilogy_mode.inc)" launcher/trilogy_mode.inc "strcmp\(g->id, \"$P\"\)"
# 2.2 (FIX lane, BUGFIX-LOG 2026-11-16 00:15 "THE FILE-SLOT PILLOW PAGE IS RETIRED"): the capsule columns (capsule_colsN) and ball arrays (ball_xN) of that page are
# gone, so a game adds none; L12 / L13 now check they stay gone, and the game's own card row in u_game_tab (L8) carries its emblem and Dragon Ball flag,
# which gate22.py dball_rows / emblem_rows judge for the whole table
nochk() { local label=$1 file=$2 pat=$3
  if [ -e "$file" ] && ! grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker: absent]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
nochk "L12 retired pillow page: no capsule column to add"  launcher/trilogy_mode.inc "capsule_cols[0-9]+\(void\)"
nochk "L13 retired pillow page: no ball position array"    launcher/trilogy_mode.inc "ball_x[0-9]+\[NSLOT\]"
chk "L14 card emblem / last-card test names the table"   launcher/tests/card_emblem_test.c "$P"
chk "S1  save vault help text names the game"            launcher/save_vault.inc "$P"
chk "S2  vault allowlist: card folder $SAVEF"            launcher/vault/save_allowlist.inc "$SAVEF"
chk "S3  common allowlist: card folder $SAVEF"           platform/common/save_allowlist.json "$SAVEF"
chk "S4  save tools: make_world.py"                      "$M/tools/saves/make_world.py" "$P"
chk "S5  save tools: test_allowlist.py"                  "$M/tools/saves/test_allowlist.py" "$P"
chk "S6  save tools: twin_device.sh"                     "$M/tools/saves/twin_device.sh" "$P"
wt  "H1  host identity table (ps2_disc_intake; CORE)"       host-n6/ps2_disc_intake.c "\"$P\""
wt  "H2  host: netplay rule row (oc_rule / win addresses)" host-n6/nimbushost_ps2_np.c "\"$P\""
chk "T1  ticket alias release_ticket.h"                  platform/components/release_ticket.h "\"$P\",\"$ALIAS\""
chk "T2  ticket alias ticket_alias.py"                   "$M/tools/releases/ticket_alias.py" "'$P':'$ALIAS'"
chk "T3  ticket alias ReleaseTicket.java"                platform/android/app/src/com/nimbus/crossplay/ReleaseTicket.java "\"$P\",\"$ALIAS\""
chk "T4  sign_component.py accepts the id"               "$M/tools/releases/sign_component.py" "'$P'"
chk "T5  package_component.py accepts the id"            "$M/tools/releases/package_component.py" "'$P'"
chk "T6  add_psp_core.py accepts the id"                 "$M/tools/releases/add_psp_core.py" "'$P'"
chk "C1  pack_trilogy.py PS2 block (--ps2-host/-core/-graphics)" package/pack_trilogy.py "'$P': '"
chk "C1b pack_trilogy.py NAME_OK lists the id"           package/pack_trilogy.py "NAME_OK.*\|$P[|)]"
chk "C2  audit FORBIDDEN_SHA256 retail ELF"              "$M/tools/releases/audit_psp_package.py" "$ELF"
wt  "C3  audit FORBIDDEN_SHA256 retail ISO (needs the ISO hash)" "$M/tools/releases/audit_psp_package.py" "$ISO"
chk "C4  game_derived.inc.sh PS2 filters"                "$M/tools/ttt/game_derived.inc.sh" "games/$P/core"
chk "C5  game table (ps2_games.json + ps2_table.py)"      "$TAB" "\"$P\""
chk "C6  Windows package.py PS2_GAMES"                   platform/windows/package.py "PS2_GAMES = \(.*'$P'"
chk "C7  Android package.py PS2_GAMES"                   platform/android/package.py "PS2_GAMES=\(.*'$P'"
chk "C8  Android component_pack.py accepts the id"       platform/android/component_pack.py "'$P'"
chk "A1  Android RuntimeStore ids/slots/gate"            $RS "ps2Id"
chk "A1b Android RuntimeStore IDS lists the id"          $RS "IDS=\{[^}]*\"$P\""
chk "A1c Android RuntimeStore slots $SLOTD / $SLOTP"      "$RS" "DISC_SLOT=\{([^,}]*,){$IDX}$SLOTD[,}].*TEXTURE_SLOT=\{([^,}]*,){$IDX}$SLOTP[,}]"
if [ -n "$SLOTM" ]; then
  chk "A1f Android RuntimeStore movie slot $SLOTM"        "$RS" "MOVIE_SLOT=\{([^,}]*,){$IDX}$SLOTM[,}]"
fi
chk "A1d Android RuntimeStore PS2_OURS ELF hash"         $RS "$ELF"
chk "A1e Android RuntimeStore isPs2 / save folder"       $RS "\"$P\".equals\(game\)"
chk "A2  Android launcher_scene.c scene row"             platform/android/launcher_scene.c "$P"
chk "A3  Android android_main.cpp accept list + ps2 host" platform/android/android_main.cpp "game==\"$P\""
chk "A4  Android build.sh PS2 core/host/renderer flags"  platform/android/build.sh "NIMBUS_ANDROID_CORE_$P"
chk "A6  Android release-cores.json placeholder"         platform/android/release-cores.json "\"$P\""
wt  "A7  Android touch / input map tests (GS)"             platform/android/tests/input_map_test.cpp "$P"
chk "B1  Linux bootstrap is_ps2_game"                    platform/linux/bootstrap.cpp "is_ps2_game.*$P"
chk "B1b Linux bootstrap launch_ps2"                     platform/linux/bootstrap.cpp "launch_ps2"
chk "B2  Linux runtime_store.cpp accepts the id"         platform/linux/runtime_store.cpp "$P"
chk "B3  Windows bootstrap is_ps2_game"                  platform/windows/bootstrap.cpp "is_ps2_game.*$P"
chk "B4  Windows games.tsv row"                          platform/windows/games.tsv "^$P	"
chk "B5  generate_compat.py GAMES"                       platform/windows/generate_compat.py "'$P'"
chk "B6  crossplay manifest present"                     "$M/tools/nimbus-crossplay/$P-rp5.json" "\"game\": \"$P\""
chk "B7  Windows qualification-candidates.json row"      platform/windows/qualification-candidates.json "\"game\": \"$P\""
wt  "D1  HUD gate row (boxes are measured on a real fight frame: GS / TEX)" "$M/tools/hud/hud_gate.tsv" "[[:space:]]$P[[:space:]]"
chk "D2  HUD gate hosts (hud_gate_hosts.sh)"             "$M/tools/hud/hud_gate_hosts.sh" "$P\)"
wjson() { local label=$1 file=$2   # 2.2 PLUMB: W1 reads THIS game's row (the 2.1 grep matched any game's hashes: with a second game recorded it would have said DONE for a game without cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, re, sys
f = (json.load(open(sys.argv[1]))['games'].get(sys.argv[2]) or {}).get('final_core_sha256') or {}
sys.exit(0 if all(re.fullmatch(r'[0-9a-f]{64}', str(f.get(k, ''))) for k in ('linux', 'arm64', 'windows')) else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson "W1  release core hashes recorded (ps2_games.json final_core_sha256, all three)" "$TAB"
wjson2() { local label=$1 file=$2   # W2 reads the JSON (the 2.2 grep could never match the multi-line indent-1 file, so W2 WAITed even for approved cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, sys
e = (json.load(open(sys.argv[1]))['cores'].get(sys.argv[2]) or {})
sys.exit(0 if e.get('owner_approved') is True else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson2 "W2  Android arm64 core approved in release-cores" platform/android/release-cores.json
wt  "W3  netplay wired in the PS2 bootstrap (--np-*)"    platform/linux/bootstrap.cpp "np-host"
wt  "G1  renderer registry row (precompile_registry.hpp)" renderer/base/include/nimbus/precompile_registry.hpp "\"$P\""
wt  "G2  stencil rule row (gs_precompile.hpp)"           renderer/base/graphics/gscore/include/gscore/gs_precompile.hpp "\"$P\", StencilRule"
wt  "G3  boot set record"                                renderer/base/precompile/$P/boot-set.json "\"game\""
wt  "G4  gscore_boot.cpp game list"                      renderer/base/graphics/gscore/tools/gscore_boot.cpp "$P"
wt  "G5  stutter gate scripts"                           renderer/base/tests/stutter_gate/gate_scripts.tsv "$P"
wt  "G6  touch gate game row"                            renderer/base/tests/touch_gate/touch_gate.cpp "$P"
wt  "G7  input map row (input_map.hpp)"                  renderer/base/native/sagas/input_map.hpp "$P"
wt  "V1  VU1 sweep row (vu1sweep.py)"                    "$M/tools/nimbus-lifter-ps2/vu1sweep.py" "$P"
wt  "V2  lifter / build_lifted.sh knows the game"        "$M/tools/nimbus-lifter-ps2/build_lifted.sh" "$P"
wt  "V3  fight gate table"                               "$M/tools/nimbus-lifter-ps2/fight_gate.py" "$P"
wt  "G8  game folder games/$P (INTAKE, host.conf)"       games/$P/game.env "."
if [ "$P" = SLPS25499 ]; then export NIMBUS_TEST_REQUIRE_YYH=1; fi
fn  "F1  launcher PS2 probe test (ASan/UBSan)"           bash launcher/tests/build_psp_probe_test.sh ps2_probe_test.c
fn  "F2  host identity table test"                       bash -c 'gcc -I host-n6 "$1" host-n6/ps2_disc_intake.c host-n6/nimbushost_ps2_sha256.c -o /tmp/pit.$$ && /tmp/pit.$$; r=$?; rm -f /tmp/pit.$$; exit $r' _ "$M/tools/ttt/ps2_disc_intake_test.c"
fn  "F3  ticket alias (python + C + Java)"               env NIMBUS_PRODUCT_ROOT="$PWD" bash "$M/tools/ttt/test_ticket_alias.sh"
fn  "F4  audit tests"                                    python3 -I "$M/tools/releases/test_audit_psp_package.py"
fn  "F5  game_derived unit table"                        env RC_UNIT_ONLY=1 bash "$M/tools/ttt/test_rc_merge_gamederived.sh"
fn  "F6  Windows package rows"                           python3 -I platform/windows/tests/test_package_games_rows.py
if [ -f "$ISOFILE" ]; then fn "F7  Python disc twin vs launcher on real prefix"    bash -c 'set -o pipefail; python3 -I platform/components/psp_disc.py --ps2 "$1" | grep "id=$2 ok=1"' _ "$ISOFILE" "$P"
else printf 'SKIP   %-62s (no disc image at %s)\n' "F7  Python disc twin vs launcher on real prefix" "$ISOFILE"; skip_n=$((skip_n+1)); fi
echo "SUMMARY $P: done=$done_n (ran=$ran_n) open=$open_n wait=$wait_n skip=$skip_n"
[ $open_n -eq 0 ]
```

**Listing — 2. renderer/base/include/nimbus/pack_preload_only.hpp — An Explicit Per-Game List** (C++ · 33 lines)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// PARITY 3.8 per game (owner 2026-11-16: for 2.2 twelve games keep loading their legacy packs the way 2.1 does; Ultimate Ninja 5 and Gundam vs. Gundam NEXT
// PLUS "must fully meet 3.8": whole pack preloaded before play, compressed packs; asked how the gate's code check can show that while the console's shared
// code keeps the old route for the others: "Make that check per game").
//
// kPreloadOnlyGames: the games whose session takes ONLY a finished compressed pack, preloaded whole before play. For such a game every function of the old
// route (read / decode / fix up / build mips / upload at a texture's first draw) refuses at its first statement:
//     if (nimbus::packs::preload_only()) return ...;
// and a linked pack that is not a finished compressed pack is refused whole (the originals are drawn). The gate's code check (tools/releases/2.2/packrule22.py)
// reads this list from this file and, for a game in it, treats a function that begins with that refusal as never doing a pack stage for the game.
// Adding a game here makes its old route dead at run time, not only in the check. A game is added only with the owner's word.
#pragma once
#include <atomic>
#include <string_view>

namespace nimbus::packs {
inline constexpr std::string_view kPreloadOnlyGames[] = {
    "SLES55605",   // Naruto Shippuden: Ultimate Ninja 5 (PS2)
    "NPJH50107",   // Gundam vs. Gundam NEXT PLUS (PSP). Owner 2026-11-16 18:40, asked "may I add GvG to the preload-only list? It means
                   // GvG loads only its finished compressed pack, whole, before play, exactly like UN5": "yes". Its route: psp_graphics.cpp prepare_packs at the load barrier.
    "NPHG00087",   // Bleach: Heat the Soul 7 (PSP). Owner 2026-11-20: "2.3 Is adding bleach at full parity"; "Bleach is just brought to full parity".
                   // Rule 3.8 is a parity line, and the approved 2.3 plan (step 4) has the game join this list. The same route as Gundam vs. Gundam.
    "SLPS25499",   // Yu Yu Hakusho Forever (PS2): owner ordered 3.8 preload-only at UN5 parity.
};
inline std::atomic<bool> g_preload_only{false};
// the session's game (the console front end's prepare(game id), once, before any pack is opened)
inline void set_game(std::string_view id) {
  bool on = false;
  for (const auto g : kPreloadOnlyGames) on = on || g == id;
  g_preload_only.store(on, std::memory_order_relaxed);
}
inline bool preload_only() { return g_preload_only.load(std::memory_order_relaxed); }
}  // namespace nimbus::packs
```

**Listing — 3. gscore/include/gscore/gs_precompile.hpp lines 97–123 — Per-Game Renderer Rows** (C++ · 27 lines)

```cpp
struct GameChoice { std::string_view id; StencilRule stencil; };
inline constexpr GameChoice kGameChoices[] = {
    {"SLUS21842", StencilRule::LiveBuffer},   // Dragon Ball Z: Infinite World
    {"SLUS21442", StencilRule::Keep},   // Super Dragon Ball Z
    // 2.1 (GS R1, 2026-11-11): the START rule, chosen as Infinite World's row was: the game draws with DATE through both contexts on one
    // colour buffer (models and HUD), the case LiveBuffer exists for.
    // Not yet measured: confirm or change it from a fight capture replayed under keep / live-buffer.
    {"SLUS21678", StencilRule::LiveBuffer},   // Dragon Ball Z: Budokai Tenkaichi 3
    // 2.2 (2026-11-14): START row only, so the dev host can open a window (no row, no session). Not measured: the rule is chosen per
    // game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers (owner 2026-11-11).
    {"SLES55605", StencilRule::LiveBuffer},   // Naruto Shippuden: Ultimate Ninja 5 (Europe)
    // 2.4: START row only, so the dev host can open a window under its own id (the first runs borrowed
    // Infinite World's LiveBuffer row through NIMBUS_GAME_ID and rendered cleanly to the title). Not measured: the rule is chosen
    // per game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers.
    {"SLPS25499", StencilRule::LiveBuffer},   // Yu Yu Hakusho Forever (Japan)
};
constexpr const GameChoice* game_choice(std::string_view id) { for (const GameChoice& g : kGameChoices) if (g.id == id) return &g; return nullptr; }
struct Gs21Choice { std::string_view id; uint32_t gs21; };
// STUTTER-FP-BEGIN gscore-gs21 (2.4: a game's flags decide its boot set (kGs21NativeRows drops the stencil), so they are part of
// the PS2 boot fingerprint: changing one stales the records; tests/stutter_gate/fingerprint.py, tests/precompile_gate/test_verify_precompile.py)
inline constexpr Gs21Choice kGameGs21[] = {
    {"SLUS21678", uint32_t(kGs21Merge | kGs21AnyScale | kGs21Shuffle | kGs21IndexRead | kGs21WriteSplit | kGs21ReadInside | kGs21KeyColours | kGs21AlphaOnly | kGs21FixCopy | kGs21SubmitThread | kGs21Outline | kGs21Rows | kGs21Fog | kGs21Blur)},   // Dragon Ball Z: Budokai Tenkaichi 3 (kGs21NoDeadDepth measured slower: 2026-11-12 matched runs 37.9 vs 40.3 at 4x)
    {"SLES55605", uint32_t(kGs21Merge | kGs21AnyScale | kGs21KeyColours | kGs21DepthAlias | kGs21RtwContent | kGs21OwnRows | kGs21NativeRows | kGs22NativeGlow)},   // 2.2 Ultimate Ninja 5: the behaviours its own frames called for (w002: merge circuit, display at another scale) + TEX key rule B
    {"SLPS25499", uint32_t(kGs21Merge | kGs21AnyScale | kGs21IndexRead | kGs21NativeRows | kGs24YyhRows)},   // 2.4 YYH: merge/scale A/B, PSMT8H over CT32, UN5 native triangle/submit/early-Z/no-stencil path, own fast rows. Texture key rule A, no kGs21KeyColours.
};
// STUTTER-FP-END gscore-gs21
constexpr uint32_t game_gs21(std::string_view id) { for (const Gs21Choice& g : kGameGs21) if (g.id == id) return g.gs21; return kGs21None; }
```

**Listing — 4. host-n6/nimbushost_psp_machine.c lines 695–701 — Tables Bound for One Game** (C · 7 lines)

```c
  m->tables[n] = nimbus_psp_kernel_hle(); m->table_names[n++] = NIMBUS_PSP_KERNEL_TABLE_NAME;
  m->tables[n] = nimbus_psp_sys_hle(); m->table_names[n++] = "sys(L7a)";
  m->tables[n] = nimbus_psp_sys_ext17_hle(); m->table_names[n++] = "sys-ext(1.7)";   /* NIDs Tag Team does not import */
  m->tables[n] = nimbus_psp_sys_ext20_hle(); m->table_names[n++] = "sys-ext(2.0)";   /* 2.0: NIDs only Ridge Racer 2 imports */
  const int is_bleach = m->cfg.program->game_id && !strcmp(m->cfg.program->game_id, "NPHG00087");   /* 2.3 (owner 2026-11-21): the 2.3 tables bind for Bleach only; every other PSP game binds exactly as in 2.2.1/2.2.2 */
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
  m->tables[n] = nimbus_psp_io_hle(); m->table_names[n++] = "io(L6)";
```

**Listing — 5. tools/releases/2.4/host_paths_check24.py — No Build-Machine Paths in a Host** (Python 3 · 53 lines)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""host_paths_check24.py (2.2, after rehearsal r4): no host the chain builds may carry a build machine's folder name into a package.
Rehearsal r4 failed at the very end, in the Linux package audit (tools/releases/1.8/audit17.py: "HIT <username>" in AZJE70.host / BDBE70.host):
the GBA host, built from source since 2.2 with -g, carried its compile directory. This check gives the same verdict right after the hosts are
built (build_hosts24.sh), on the bytes the packager will ship.

  host_paths_check24.py [--tree TREE] [--raw FILE ...] [--strip-unneeded FILE ...] [--strip-debug FILE ...]

--raw: the file as built (the GBA host: its recipe maps the source root to /build, so it is clean before any strip);
--strip-unneeded / --strip-debug: the file through that `strip`, as package/pack_trilogy.py adds it to the .run.
The forbidden names are read from the tree's audit17.py (its `private` tuple), never typed here, so the two cannot drift.
Prints one "ok" / "FAIL" line per file and HOST-PATHS-OK or HOST-PATHS-FAILED; exit 0 / 1.
"""
import ast, subprocess, sys, tempfile
from pathlib import Path

def private_names(tree):
    src = (Path(tree) / 'tools/releases/1.8/audit17.py').read_text()
    for node in ast.walk(ast.parse(src)):
        if isinstance(node, ast.Assign) and any(isinstance(t, ast.Name) and t.id == 'private' for t in node.targets):
            v = ast.literal_eval(node.value)
            if v and all(isinstance(x, bytes) for x in v): return tuple(v)
    sys.exit('host_paths_check24: no `private` tuple in tools/releases/1.8/audit17.py')

def shipped_bytes(path, how):
    if how == 'raw': return Path(path).read_bytes()
    with tempfile.TemporaryDirectory() as t:   # a temp file: strip cannot write to a pipe
        subprocess.run(['strip', '--' + how, '-o', t + '/h', str(path)], check=True, capture_output=True)
        return Path(t + '/h').read_bytes()

def main(argv):
    tree = Path(__file__).resolve().parents[4]; how = None; jobs = []
    it = iter(argv)
    for a in it:
        if a == '--tree': tree = Path(next(it, '') or sys.exit('--tree TREE'))
        elif a in ('--raw', '--strip-unneeded', '--strip-debug'): how = a[2:]
        elif a.startswith('--') or how is None: sys.exit(__doc__)
        else: jobs.append((how, a))
    if not jobs: sys.exit(__doc__)
    names = private_names(tree); bad = 0
    for how, f in jobs:
        try: d = shipped_bytes(f, how)
        except (OSError, subprocess.CalledProcessError) as e:
            print(f'FAIL {f} ({how}): cannot be read or stripped ({e})'); bad += 1; continue
        hits = [n.decode(errors='replace') for n in names if n in d]
        print(f'{"FAIL" if hits else "ok  "} {f} ({how}): ' + ('carries no build-machine folder name' if not hits else 'carries ' + ', '.join(hits)))
        bad += bool(hits)
    print('HOST-PATHS-OK' if not bad else f'HOST-PATHS-FAILED: {bad} file(s)')
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
```

---

<!-- Chapter 10: From One App to Three -->

*Chapter 10 · Products*

# From One App to Three: Spinning Off Standalone Games

Sometimes a game deserves its own app: its own name and icon, its own Library, its own release schedule. This chapter shows how to spin games off from a multi-game launcher without forking the code. One source tree builds every app. Each app is a row in a table, and a generator turns that row into everything that makes the app distinct. One toolset builds, gates and ships them all. The worked example is three standalone GBA apps built from the same runtime, renderer and launcher as the 16-game app.

One Tree · One Row Per App · Side-by-Side Installs · One Toolset · Measured From the Code · Reusable Reference Code Included

*Section 01 · Engineering First Principles*

## Don't Fork: One Tree, One Row Per App

The obvious way to make a second app is to copy the first and change it. Within a week the copies drift, a fix lands in one and not the others, and every bug has to be fixed three times. Instead, keep one source tree, and make everything that differs between apps **data**: a row per app in one table. A generator reads the selected row at build time and produces the app's name, package id, folders, colours, crest and game list. The runtime, renderer, host and launcher code is the same for every app.

*Figure 1 — Everything that makes an app distinct is a row; everything that makes it work is shared.*

> Diagram labels: ONE SOURCE TREE · ONE ROW PER APP · ONE GENERATOR · APP TABLE · saba · kirba · triba · name, package id, folders, · palette, crest, games · GENERATOR · Java constants, a C header, · the save allowlist; refuses · a bad or missing row · SHARED CODE · Lifter cores, CPU runtime, · devices, renderer, host, · netplay, launcher · THREE APPS · Each its own install, · Library, saves and · release, side by side · The build selects one row (NIMBUS_GBA_APP); a build with no row, an unknown row or a provisional row for a release is refused.

*Section 02 · The Split*

## What Every App Shares, What Each App Owns

**Shared, unchanged across the three apps.** The GBA CPU runtime and devices, the native core module, the audio runtime, the shared renderer, the hosts, the lobby, the launcher, all three platform layers and the packager. A fix to any of them lands once and ships in every app at its next release.

**Owned by each app, all of it data.** Its table row, its icons for each platform, its release records, and per-game data (each game's core recipe, host settings, Quick Match states). The save allowlist is one shared file, but each app is built with only its own rows.

### Identity, per product

|  | TNRP | SABA | KirBA | TriBA |
|---|---|---|---|---|
| **Android application id** | `com.nimbus.crossplay` | `org.nimbusrecomp.saba` | `org.nimbusrecomp.kirba` | `org.nimbusrecomp.azle01` |
| **App title** | Nimbus | SABA by TNRP | KirBA by TNRP | TriBA by TNRP |
| **Linux config folder** | `nimbus` | `nimbus-saba` | `nimbus-kirba` | `nimbus-zelda` |
| **Linux desktop id** | nimbus | saba | kirba | triba |
| **Windows folder** | `Nimbus` | `NimbusSaba` | `NimbusKirba` | `NimbusZelda` |
| **Games** | 16 | 3 | 2 | 2 cartridges (one holds two games) |

The standalone tree is a sibling of the 16-game tree, not a copy kept in step: the GBA host there has grown rollback netplay, recorded start states and up to four linked consoles. That's fine because the two products share a design and a toolset, not a binary.

*Section 03 · Data, Not Branches*

## The App Row and Its Generator

Each row holds the app's name, title and version, its Android version code and package, its config namespace and project folder, its Linux id and Windows folder, its icons, crest and 23-colour palette, the folders it scans for the player's files, a list of brand words it must never display, and its games with their seats and modes. A SABA row is printed in Section 12.

**What the generator writes.** A Java class of constants for Android, a C header of macros and an X-macro game list for the native code, and the app's slice of the save allowlist. All three come from the same row at configure time, so they can't disagree.

**What it refuses.** No app selected, an unknown app, more than 15 games, a game id that isn't six capital letters or digits, seats that aren't a contiguous range of 2 to 4, a preload flag that disagrees with the renderer's preload list, and missing ROM or card hashes. A provisional row can only make a DEV build.

*Section 04 · Coexistence*

## Installing Side by Side

A player can have every app installed at once, so no two apps may share an install, a settings folder or a save. The rule is simple: **every place an app writes is named by its row**.

**Android.** The Java source keeps one package for every app. At packaging time the manifest is renamed to the row's application id, the label and icon are swapped in, and the packager refuses any other id. Each app is therefore its own install, with its own data and its own update path.

**Linux and Windows.** Config, project, cache and desktop ids on Linux, and the install folder and single-instance mutex on Windows, all come from the row. A gate reads the built launcher and bootstrap and fails if they still contain the 16-game app's folder names, or a build machine's home path.

**Saves.** Each game's save lives under its own app's data folder, with extra files for the second to fourth linked consoles. Netplay saves, Quick Match saves and states are never saved into the player's own save.

**Never rename a released app.** One app kept its first-release folder names and Android id on purpose. Renaming them would have orphaned the player's imported games, packs and saves and broken updating in place. Identity is forever once released.

*Section 05 · Presentation*

## Names, Icons and Trademarks

A standalone app shows the player its own name everywhere: window title, menus, file dialogs, cards. Each row names its games with the app's own titles (the Sonic app's cards read "Speedster Advance 1–3"), and carries a pattern of brand words the build must never display. A branding gate scans the built files against that pattern. It exists because the first release candidate of one app was rejected for leftover brand text in its window title, menus and file dialog.

The look is data too: a crest (compass, motion or prism), a 23-colour palette checked for completeness, and card order and launcher slots that follow the row's game order.

*Section 06 · Online*

## A Different Netplay Per Product

The standalone apps run rollback by default; the 16-game app runs lockstep (chapter 8). The choice is negotiated, never assumed:

**Negotiated in the handshake.** A peer that supports rollback advertises a protocol flag. A two-player session uses rollback when both sides set it; a three- or four-player room falls back to lockstep if any peer lacks it. Lockstep can be forced only by a command-line switch, or by a development-only setting that a release build ignores.

**Recorded start states, or no session.** A host refuses to start without a recorded start state for every seat, and a joiner loads the host's state or refuses. Every device starts the match from exactly the same bytes, which rollback depends on.

*Section 07 · Online Infrastructure*

## Keeping Every App Online on One Infrastructure

A spin-off app must not need its own servers. Every app talks to the same lobby, the same relay list and the same rollback room-ticket service as the 16-game app. None of these services is told which app is calling: the lobby protocol has no app field at all. A game is named on the wire by two fixed fields, its disc or cartridge id (8 bytes) and its core's folder name (32 bytes), printed in Section 12. Everything else follows from that.

### Shared, and owned by each app

| Piece | Shared by every app | Kept by each app |
|---|---|---|
| **Lobby** | One protocol, one packet format, one service: public rooms, Quick Match, results, tournaments | Nothing; the app is never named |
| **Relays** | One generated server catalog, built into every app in the same order | Nothing |
| **Rollback rooms** | One room-ticket service on its own protocol | Nothing |
| **Player identity** | The format: a local signing key, no accounts, a first-come tag and a friend code | The key itself, in the app's own data folder |
| **Settings and saves** | The formats and the cloud allowlist rules | Settings, the save vault per game id and the allowlist slice for its own games |

**Who plays whom.** The lobby groups players by game id, core name and protocol version, plus seats and mode for rooms of more than two. Two apps that ship the same game and the same core meet in one pool; anything else that differs splits the pool. Region only picks the nearest relay; it never splits players.

**Two more checks before a match.** The hosts exchange their identities directly and refuse a mismatch, and a room's hello requires the same game id and the same core fingerprint on every side. The lobby only introduces players; it never carries game traffic.

**Adding a game or an app.** No server change and no registration: a new game id forms its own pool the first time someone queues with it. The server keeps seat limits for only a few games; any other game gets the default. A party holds 8 when every member's client supports it, otherwise 4.

**Friends across games.** Friends, presence and parties span every game. Presence carries the game id, so a friend sees what you are playing. A party invite for a game the device does not have says so: "PARTY GAME … IS NOT ON THIS DEVICE".

### Growing the protocol without breaking anyone

Every request carries a version byte, and the version byte is signed, so a request made for one version can't be replayed as another. A version-1 client never sees a room with more than two seats and is never grouped with version-2 queue entries, so the two-player games kept working unchanged when rooms of up to four arrived. New request kinds are additive: an older lobby answers them with "unknown request kind" and the client shows "Friends need a newer lobby" instead of failing. The relay catalog is append-only, because one character of every join code indexes it: reordering it would send old codes to the wrong relay.

*Section 08 · Shipping*

## One Toolset, Many Apps

Every release tool loops over the apps to build (`NIMBUS_GBA_APPS`). The tools written for the first two apps released the third with nothing but a different list.

| Step | What it does, what it refuses |
|---|---|
| **Work root** | Configures a fresh per-app build root for Linux, Windows and Android; never reconfigures an existing one or a frozen cut's |
| **Build-root check** | Refuses any build folder configured from another source tree, and a toolchain whose runtime libraries carry home-folder paths |
| **Renderers** | Rebuilt for every platform after the root check, then the Windows bootstrap that embeds the renderer's hash |
| **DEV cut** | All bundles for all selected apps; refuses a dirty tree and never overwrites a bundle |
| **Candidate cut** | Needs an explicit go, clean trees, every pack folder, clean toolchains and non-provisional rows; runs the gates; writes a receipt naming both product and tool revisions |
| **Gates** | Namespace on every platform, branding, members, packs, local performance |
| **Members check** | Reads every member back out of the finished packages and compares each with its recomputed hash |
| **Publish** | Uploads to a draft release, checks the hosting site's own hash of every asset, then publishes; refuses an already-published tag; adding packs later never replaces a differing asset |

*Section 09 · Worked Example*

## Worked Example: Two Apps in a Week

| When | What happened |
|---|---|
| **29 Nov** | Fast rollback snapshots and the rollback transport land in the standalone tree |
| **30 Nov** | The first standalone app's Alpha 1.0: round 1 rejected for brand text, round 2 published with its builds, checksums and release notes; HD packs added the same day |
| **1 Dec, morning** | The app table: the shell and package catalogs selected from one app profile, two new provisional rows, packs matched by manifest, crest and icon support |
| **1 Dec, 12:09** | The first Sonic Advance game plays from its new Library |
| **6 Dec** | Both new rows promoted to non-provisional Alpha 1.0, version code 100 |
| **7 Dec** | Four candidates in one day; the fourth goes live in the evening, both apps published with the same toolset |
| **8 Dec** | The first app's next version starts on its own branch, and its row joins the table |

The second and third apps took one week from the first row to release, because nothing but data had to be written for them.

*Section 10 · Survival Manual*

## Gotchas That Cost Real Hours

- **1. A build folder from another tree** *(Build roots)* A folder configured from a different checkout quietly builds that checkout. The build-root check now refuses it.

- **2. Home paths inside Windows binaries** *(Toolchain)* A prebuilt Windows toolchain baked its build machine's home path into every launcher and bootstrap. The toolchain is now rebuilt clean and checked.

- **3. Brand text in a candidate** *(First app, round 1)* Leftover brand words in the window title, menus and file dialog got a candidate rejected. Hence the per-row brand pattern and its gate.

- **4. Renaming would orphan saves** *(Identity)* Changing a released app's folders or Android id would lose the player's imports and saves and break updates. Released identity never changes.

- **5. Switching branches under a running build** *(Worktrees)* A renderer was built from the wrong branch because someone switched branches in a worktree a background build was reading.

- **6. Rebuilding inside a frozen cut** *(Cuts)* Never rebuild in a cut's trees, and never retry a cut into a non-empty output folder.

- **7. A save table keyed on the wrong region** *(Sonic Advance)* The save rows used the European id instead of the chosen US one. Game ids come from intake, never from file names.

- **8. A draw nobody detected** *(Sonic Advance 3)* A two-player Quick Match ending on TIME OVER reported no result until two candidates later, when the outcome rule learned to watch the stage's own end state.

- **9. Old cores with a new host** *(Next version, DEV 1)* Unchanged cores with a host that paced before presenting closed at the first frame. Present late, and guard it.

- **10. Each app is a different player** *(Identity)* The identity key lives in each app's own data folder, so a player has one tag and one friend list per app. Say so in the app; the protocol could carry a shared identity, but no launcher uses it yet.

- **11. A pool split by a build** *(Matchmaking)* Game id, core name and protocol version together form the pool. A DEV build with a different core name silently queues alone and never meets a release build.

- **12. One fix, every app** *(Shared services)* A lobby or relay defect reaches every app at once. Test a service change against the oldest released client of every app, not just the newest.

*Section 11 · Bring Your Own Products*

## What You Can Copy Right Away

**A row per product.** Name, package id, folders, palette and games in one table; everything else shared.

**A generator at configure time.** Produce every language's constants from the same row, and refuse a build with no row or a bad one.

**Rename at packaging, not in source.** Keep one source package and give each app its own id when the package is linked.

**No app field on the wire.** Name games, not apps, in the online protocol; any new app is online on day one with no server change.

**Gates that read the binaries.** Check the built files for another app's folders, home paths and brand words, not just the source.

*Section 12 · Complete Reusable Nimbus Toolkit Code*

## Reusable Reference Code (Line-by-Line)

From the standalone tree: the build hook complete, plus four excerpts marked with their line numbers. No code line was changed. Paths are relative to the source tree.

**Listing — 1. platform/common/gba_app.cmake — Select the App at Configure Time** (CMake · 24 lines)

```cmake
# Native projection shared by the Android scene/bootstrap and Windows launcher.
set(NIMBUS_GBA_APP "$ENV{NIMBUS_GBA_APP}" CACHE STRING "Standalone GBA profile (a key of platform/common/gba_apps.json)")
if(NOT NIMBUS_GBA_APP MATCHES "^[a-z0-9]+$")
  message(FATAL_ERROR "Set NIMBUS_GBA_APP to an app of platform/common/gba_apps.json (saba, kirba, triba)")
endif()   # gba_app.py below refuses a key that is not in the table
set(NIMBUS_GBA_PROFILE "${CMAKE_CURRENT_LIST_DIR}/gba_app.py")
set(NIMBUS_TOOL_MIRROR "$ENV{NIMBUS_TOOL_MIRROR}" CACHE PATH "Path to the reviewed tool mirror")
if(NOT NIMBUS_TOOL_MIRROR)
  get_filename_component(NIMBUS_TOOL_MIRROR "${CMAKE_CURRENT_LIST_DIR}/../../third_party" ABSOLUTE)
endif()
set(NIMBUS_STB_INCLUDE "${NIMBUS_TOOL_MIRROR}/third_party/renderer/tracy-6789e7d6f9a65ec98926b602097a33a9676d2606/profiler/src")
set(NIMBUS_GBA_PROFILE_DIR "${CMAKE_CURRENT_BINARY_DIR}/gba-profile")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${NIMBUS_GBA_PROFILE}" "${CMAKE_CURRENT_LIST_DIR}/gba_apps.json"
  "${CMAKE_CURRENT_LIST_DIR}/save_allowlist.json")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" -B "${NIMBUS_GBA_PROFILE}" --app "${NIMBUS_GBA_APP}"
    --header "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h"
  COMMAND_ERROR_IS_FATAL ANY)
file(STRINGS "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h" NIMBUS_GBA_PROVISIONAL
  REGEX "^#define NIMBUS_GBA_PROVISIONAL ")
if(NIMBUS_GBA_PROVISIONAL)
  set(NIMBUS_GBA_CARD_MODE --dev)
endif()
```

**Listing — 2. platform/common/gba_apps.json lines 1–36 — One App's Row** (JSON · 36 lines)

```json
{
  "saba": {
    "name": "SABA",
    "title": "SABA by TNRP",
    "version": "SABA Alpha 1.0",
    "android_version_code": 100,
    "android_package": "org.nimbusrecomp.saba",
    "config": "nimbus-saba",
    "project": "NimbusProjectSaba",
    "linux_id": "saba",
    "linux_icon_png": "platform/linux/saba.png",
    "windows_dir": "NimbusSaba",
    "windows_icon": "platform/windows/saba.ico",
    "android_icon": "platform/android/app/saba-icon.png",
    "card_manifest_sha256": "4001bb7e2747cdc8f1000a43d681fdc4edbeb648404d0b4ad384fc4d5bbf373f",
    "crest": "motion",
    "hero_scrim": [9, 17, 33],
    "palette": {
      "BG0": [9, 17, 33], "BG1": [14, 31, 51], "SURF": [18, 34, 56],
      "SURF2": [25, 48, 76], "LINE": [56, 96, 124], "TEXT": [240, 247, 255],
      "TEXT2": [175, 204, 228], "TEXT3": [125, 159, 187], "KI": [86, 225, 248],
      "KI2": [149, 242, 251], "CYAN": [86, 225, 248], "GREEN": [110, 230, 167],
      "RED": [247, 112, 114], "PURPLE": [174, 155, 242], "GOLD": [255, 198, 96],
      "BG_LOW": [14, 29, 60], "GLOW": [255, 177, 73], "STAR": [212, 244, 255],
      "DEEP0": [5, 12, 25], "DEEP1": [5, 10, 20], "DEEP2": [11, 21, 41],
      "DEEP3": [3, 8, 16], "ICONBG": [25, 54, 80]
    },
    "gba_top": [18, 49, 77], "gba_frame": [86, 225, 248], "gba_glow": [86, 225, 248],
    "scan_folders": ["saba", "asoe", "a2ne", "b3se"],
    "forbidden_brand_pattern": "sonic|(?<![a-z])sega(?![a-z])|nintendo|game[\\s_-]*boy|chao",
    "games": [
      {"id": "ASOE78", "preload_only": true, "title": "Speedster Advance 1", "short": "Speedster 1", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 1, "multiplayer": "VERSUS", "map_colour": [86, 225, 248], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 3, "pack_names": ["asoe78", "speedster-advance-1", "speedster advance 1", "speedster1"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "afc29e3325baf68a1822e88b25fcb59c8bdc29b8cdc48fa21c56defbd60ca020", "card": "ASOE78.jpg", "card_sha256": "fab45052493ceff9e0b87ff0ecfcd42fa7a83387447af7de5a496d9d63b3979d"},
      {"id": "A2NE78", "preload_only": true, "title": "Speedster Advance 2", "short": "Speedster 2", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 2, "multiplayer": "VERSUS", "map_colour": [255, 198, 96], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 2, "pack_names": ["a2ne78", "speedster-advance-2", "speedster advance 2", "speedster2"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f2b7a3329401a02706d87560f61da3e6da2ca42f2b9ae98a86d78e0529cb7260", "card": "A2NE78.jpg", "card_sha256": "6c8b4f0435c26f605662aa88783ebf2b9b64664a74c2b9cee64f5a982619452b"},
      {"id": "B3SE78", "preload_only": true, "title": "Speedster Advance 3", "short": "Speedster 3", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 3, "multiplayer": "VERSUS", "map_colour": [174, 155, 242], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 1, "pack_names": ["b3se78", "speedster-advance-3", "speedster advance 3", "speedster3"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f937fa93b97b14b9fb9fce98844c534f936222d21d1fdb5f1af42292bad32c85", "card": "B3SE78.jpg", "card_sha256": "96027c3f70a3605ef6bb023af1103e61843b093b0b754bbc96bc1e44b2f8fe9f"}
    ]
  },
```

**Listing — 3. platform/common/gba_app.py lines 23–81 — Loading and Checking a Row** (Python 3 · 59 lines)

```python
def load_app(key=None, *, dev=False):
    key = key if key is not None else os.environ.get("NIMBUS_GBA_APP")
    rows = json.loads(TABLE.read_text(encoding="utf-8"))
    if not key:
        raise ValueError(f"Select a GBA app with --app or NIMBUS_GBA_APP: {', '.join(rows)}")
    if key not in rows:
        raise ValueError(f"Unknown GBA app {key!r}; choose {', '.join(rows)}")
    app = dict(rows[key], key=key)
    selected_game = os.environ.get("NIMBUS_GBA_DEV_GAME")
    if (selected_game or app.get("provisional")) and not dev:
        raise ValueError(f"{key}: provisional profile cannot produce or pass a release; use an explicit DEV build")
    if selected_game:
        if not app.get("provisional"):
            raise ValueError(f"{key}: a DEV game subset requires a provisional app")
        app["games"] = [g for g in app["games"] if g["id"] == selected_game]
    games = app["games"]
    ids = [g["id"] for g in games]
    if not 0 < len(ids) <= 15 or len(set(ids)) != len(ids):
        raise ValueError(f"{key}: invalid or repeated game IDs")
    for g in games:
        if app.get("provisional"):
            g.setdefault("subtitle", "32-BIT HANDHELD  " + g["region"])
            g.setdefault("android_subtitle", "SINGLE PLAYER")
            g.setdefault("multiplayer", "VERSUS")
            g.setdefault("solo_party", False)
            g.setdefault("own_local_saves", False)
            g.setdefault("pack_priority", 0)
            g.setdefault("pack_names", [])
            g.setdefault("linux_core_display", None)
            g.setdefault("windows_core_display", None)
        if not re.fullmatch(r"[A-Z0-9]{6}", g["id"]):
            raise ValueError(f"{key}: invalid cartridge ID {g['id']!r}")
        for field in ("online_seats", "local_seats"):
            seats = g[field]
            if seats != list(range(2, max(seats, default=1) + 1)) or len(seats) > 3:
                raise ValueError(f"{g['id']}: {field} must be a contiguous range from 2 through at most 4")
        if type(g.setdefault("preload_only", False)) is not bool:
            raise ValueError(f"{g['id']}: preload_only must be true or false")
        if g["preload_only"] != (g["id"] in preload_only_games()):
            raise ValueError(f"{g['id']}: preload_only in gba_apps.json differs from kPreloadOnlyGames in pack_preload_only.hpp")
        if g["own_local_saves"] and not g["local_seats"]:
            raise ValueError(f"{g['id']}: local save policy without local play")
        if "card" in g and not re.fullmatch(r'[^/"\\\r\n]+\.jpg', g["card"]):
            raise ValueError(f"{g['id']}: invalid card filename")
        for field in ("card_sha256", "rom_sha256"):
            if field == "card_sha256" and app.get("provisional") and "card" not in g:
                continue
            if not re.fullmatch(r"[0-9a-f]{64}", g.get(field, "")):
                raise ValueError(f"{g['id']}: missing or invalid {field}")
    if set(app["palette"]) != set(PALETTE_KEYS):
        raise ValueError(f"{key}: incomplete launcher palette")
    colours = list(app["palette"].values()) + [app[k] for k in ("hero_scrim", "gba_top", "gba_frame", "gba_glow")]
    if any(len(c) != 3 or any(type(v) is not int or not 0 <= v <= 255 for v in c) for c in colours):
        raise ValueError(f"{key}: invalid RGB triplet")
    if not re.fullmatch(r"[a-z0-9-]+", app["linux_id"]) or not re.fullmatch(r"[a-z0-9-]+", app["config"]):
        raise ValueError(f"{key}: invalid Linux namespace")
    app.setdefault("linux_bundle", f"{app['name']}-Template-DEV-Linux.run")
    app.setdefault("android_bundle", f"{app['name']}-Template-DEV.apk")
    return app
```

**Listing — 4. lobby/lobby_proto.h lines 33–42 — How a Game Is Named on the Wire** (C · 10 lines)

```c
#define LP_MAC_WINDOW_MIN 2
#define LP_PID 8
#define LP_PUB 32
#define LP_SIG 64
#define LP_NAME 16                    /* display name, NUL padded */
#define LP_GAME 8                     /* disc id, NUL padded */
#define LP_CORE 32                    /* core folder name, NUL padded */
#define LP_CODE 24                    /* join code text "XXXXX-XXXXX-XXXXX-XXXXX" + NUL */
#define LP_NOTE 32
#define LP_TNAME 24
```

**Listing — 5. lobby/lobby_proto.h lines 106–119 — Rooms of Up to Four Beside Version 1** (C · 14 lines)

```c
#define LP2_SEATS_MAX 4
enum { LR_1V1 = 0, LR_2V2 = 1, LR_FFA = 2 };                          /* room / queue mode */
enum { LK_UNKNOWN = 0, LK_WINNERS = 1, LK_TEAM = 2, LK_DRAW = 3 };     /* v2 outcome kind; winner_mask = bit per seat (0 = host) */
#define LP2_ADVERTISE 102            /* v1 100 | seats u8 | mode u8 */
#define LP2_QUEUE 45                 /* v1 43 | want_seats u8 (2 or 4) | mode u8 */
#define LP2_LIST_ENTRY (LP_LIST_ENTRY + 2)   /* 76: v1 entry (byte 71 = full) | seats u8 | filled u8 */
#define LP2_JOIN_REPLY 50            /* v1 48 | my seat u8 | seats u8 */
#define LP2_QUEUE_REPLY 38           /* v1 34 | want u8 | have u8 | my seat u8 | n u8 */
#define LP2_RESULT 22                /* match u32 | kind u8 | winner_mask u8 | field u64 | hash u64 */
#define LP2_CONFIRM 6                /* match u32 | kind u8 | winner_mask u8 */
#define LP2_MATCH_SEAT (LP_PID + LP_NAME + 1 + 1 + 1 + 1)              /* pid | name | reported | kind | mask | confirm(1 = yes) : 28 */
#define LP2_MATCH_REPLY (1 + 1 + 1 + 1 + LP_CODE + 1 + 1 + 4 + 4 + LP2_SEATS_MAX * LP2_MATCH_SEAT)   /* 149 */
#define LP2_HELLO_REPLY 19           /* v1 15 | rooms u16 (adverts with > 2 seats) | queued_v2 u16 */
static inline int lp_ver_ok(int v) { return v == LP_VERSION || v == LP_VERSION_V2; }
```
