<a id="ch-14"></a>

## 14. Start your own port

### 14.01  Give the next person a head start

**You have a disc, the public tools and ten examples. The first decision is which host to copy. Write that decision down before you change anything.**

![Cars / launcher](images/cars/launcher.png)

*A launcher is part of the handoff. A new player can choose the disc, set up, change the renderer's settings and press PLAY without knowing the shell commands the author used.*

Every port in this book copied the newest host that was working at the time, not the oldest or the closest in genre. Copy the newest one, then use the other nine as references for specific problems. Read the SDK dates, the microcode and the disc layout of your game first. They tell you which chapters to open.

**Need modules that load at run time?**  Read Beyblade for one fixed address, Falsebound Kingdom for slots per battle, and Harvest Moon for a module that imports another and a module that moves.

**Need sound?**  Read Beyblade for AX and MusyX, Super Mario Sunshine for a microcode that is not AX, and Dino Thunder for the rule that a microcode is accepted only by its fingerprint.

**Need movies?**  Read Dino Thunder, Finding Nemo and Cars for frames the CPU writes into the XFB.

**Source**  [CARS / README.md  L21-44](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/README.md#L21-L44) · [DSK / README.md](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/README.md)

### 14.02  A brief another person can use

**Write down the deliverable, the material available at the start and the first action a player must be able to perform.**

The following is a new exercise for this book. Give it to a developer or a coding agent. Fill the brackets for your own project. A reader should be able to start with the brief and finish by handing the port to someone else.

**A reusable port brief**

```text
Target [disc edition, region and revision] on [machine and operating system].
Start from [template repository and revision] and name what you copy.
The first visible goal is [scene and player action].
The player supplies [their own disc and nothing else].
Keep the lifter and the renderer at pinned public revisions.
Every unknown address, register, microcode or command is a loud stop.
Keep the disc, the lifted code, the cores and the saves out of the tree.
Mark the first lift, first boot, first picture and first input separately.
Record a route to the goal and the host revision it was recorded on.
Return the launcher path, the route, the observed result
and the first thing that was not verified.
```

#### Decide what to time

Record a start event and a finish event. "The lift compiled", "the title appeared", "a player won the first battle" and "the save was found on a second start" are useful milestones with very different costs. Falsebound Kingdom timed to the first battle won. Its record also shows what the clock left out: the launcher run on the release renderer came after.

> **When the brief changes**  
> If someone supplies an extra reference or a working host halfway through, add that fact to the run notes with its time. It tells the next person which work can be skipped.

**Source**  [FBK / docs/STATUS.md  L3-5](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L3-L5) · [FBK / docs/STATUS.md  L33-48](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L33-L48)

### 14.03  Ask the disc first

**Most of the decisions in this book were answered by the disc before the first boot. Ask it these questions in this order.**

| Question | Where it mattered | Check first |
| --- | --- | --- |
| Game ID, revision and the SHA-256 of `main.dol`? | Every port's disc check; Harvest Moon's maker code | The magic word at `0x1C`, not the shape of the ID |
| REL modules, and which imports which? | Beyblade, Falsebound Kingdom, Harvest Moon | The REL headers' import tables |
| An ELF or a map on the disc? | Finding Nemo, Cars | Convert it and compare it with `main.dol` |
| The OS kernel's revision and date? | Darkened Skye | The strings "Revision" and "built" |
| The date of each SDK library? | Cars | GX, OS, AX and DVD may all differ |
| Which DSP microcode is uploaded? | Sunshine, Dino Thunder, Battalion Wars | Its length and hash at the boot ROM's upload |
| How are the movies decoded? | Dino Thunder, Finding Nemo, Cars | Whether frames come from GX or from the CPU |

> **Lab 25**  
> Answer the seven questions for your disc before the first lift. Keep the answers in your STATUS file with the tool and command that gave each one.

**Source**  [HM / host/gc_disc.cpp  L45-54](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/host/gc_disc.cpp#L45-L54) · [CARS / docs/STATUS.md  L12-25](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L12-L25) · [DSK / docs/STATUS.md  L18-21](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L18-L21) · [DT / host/gc_host.cpp  L1408-1418](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1408-L1418)

### 14.04  Draw the line around a change

**A fact about one disc, a fix to the host and a renderer feature belong in different places. The earlier ports show where each kind went.**

| Observation | First home for the change | Regression check |
| --- | --- | --- |
| A different vertex-count register in `GXBegin` | The lift profile | The word-for-word GX proof |
| A stripped `_exit` left as a zero word | `known_stops` in the lift profile | The lift refuses if the word changes |
| A module linked at several addresses | The profile's `images`, and one core per address in the host | A loud stop names any new address |
| A new DSP microcode | The host's fingerprint list | Dumped parameter blocks against the frame's offsets |
| A wrong register half or device block | The host, then every host copied from it | One recorded route per port, replayed |
| A frame written by the CPU | A renderer release, pinned by every port | A frame-by-frame check for flashed frames |
| A reference that differs from the game | An opt-in tool option that names the difference | The tool's old output on every old input, byte for byte |

**Source**  [LIFT / README.md  L61-62](https://github.com/thebabyhippo303/Nimbus-Lifter/blob/70c9e2c9b58d974e8929e955878f051981de7795/README.md#L61-L62) · [DSK / docs/STATUS.md  L47-66](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L47-L66) · [DT / README.md  L252-272](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/README.md#L252-L272)

### 14.05  Compare the ten lift records

**The lift records show the size of the job each disc set, before any boot.**

| Port | Functions lifted | Images in the core | Known stop |
| --- | --- | --- | --- |
| Beyblade VForce | 2,345 | `menu.rel` (533), `battle.rel` (377) | none |
| Super Mario Sunshine | 13,141 | none | none |
| Falsebound Kingdom | 2,786 | five battle modules, by slot | none |
| Harvest Moon | 12,191 | `wlp1` at two addresses (1,355 at the first), `wlp2` (889) | none |
| Dino Thunder | 11,297 | none | none |
| BIONICLE Heroes | 8,008 | none | `8022299C` |
| Battalion Wars | 13,748 | none | `801447C0` |
| Finding Nemo | 5,759 | none | `8006F1C4` (`_exit`) |
| Cars | 13,674 | none | none |
| Darkened Skye | 4,215 | none | `800F4D50` (`_exit`) |

A large executable is not a hard port by itself. Sunshine and Cars were among the largest, and their first lifts ran clean. The small ones brought modules, slots or an old SDK. Read the record for what the lift had to be told, not only for how much it produced.

> **Lab 26**  
> Add your port as an eleventh row. Fill in each column from your lift's own record, not from memory.

**Source**  [BEY / PROVENANCE.md  L30-37](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/PROVENANCE.md#L30-L37) · [SMS / README.md  L73-76](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L73-L76) · [FBK / README.md  L234-234](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/README.md#L234-L234) · [HM / docs/STATUS.md  L37-38](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L37-L38) · [DT / docs/STATUS.md  L27-28](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/docs/STATUS.md#L27-L28) · [BH / docs/STATUS.md  L21-29](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L21-L29) · [BW / README.md  L242-242](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/README.md#L242-L242) · [FN / docs/STATUS.md  L46-50](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L46-L50) · [CARS / docs/STATUS.md  L55-65](https://github.com/thebabyhippo303/Cars-Recomp-GC-Bringup/blob/840c12ca1c5f553860c94926a25551c9e885ef09/docs/STATUS.md#L55-L65) · [DSK / docs/STATUS.md  L78-99](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L78-L99)

### 14.06  A result worth handing over

**A port is ready to hand over when someone else can repeat the result from the launcher, and the record says plainly what was not checked.**

**A launcher run on a release renderer**  Start the game from PLAY, with the renderer release that setup downloads. Name the release in the record. A direct host start or a local renderer build is a quick test and is marked as one.

**A route and its revision**  Keep the route that reaches the scene, the host commit it was recorded on and the renderer version. Replay it once after every host change.

**The open list**  Write what was not verified in the same place as what was: the sound not listened to, the save not continued, the fight not won, the other platforms not built. The ports in this book keep these items in their STATUS files and READMEs, next to what was verified.

**Corrections as corrections**  When a record turns out wrong, add a correction that says what it replaces and leave the wrong line visible. Finding Nemo's ELF comparison and Darkened Skye's renderer line are both kept that way.

**Source**  [FN / docs/STATUS.md  L21-32](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L21-L32) · [DSK / docs/STATUS.md  L100-100](https://github.com/thebabyhippo303/Darkened-Sky-Recomp-Bring-Up/blob/88dfc99ca86d01b7851383b93e0ac6dc58112136/docs/STATUS.md#L100-L100) · [BEY / docs/STATUS.md  L234-244](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/docs/STATUS.md#L234-L244)

### 14.07  Field notes for the first five checks

**These are the checks that stopped the earlier ports first. Run them in this order on a new disc.**

**1. The loader**  Clear the DOL's bss before copying its sections, and write the apploader's boot block field by field. Compare the arena line the OS prints with a reference boot.

**2. The device map**  Log one access to each device block the game polls. Check the 16-bit halves of every 32-bit register the host serves as halves.

**3. The microcode**  Hash the DSP program at its upload and accept it only by that hash. Dump its parameter blocks before you trust any offset.

**4. The GX proof**  Prove `GXBegin` word for word against a named game, record the count register and the `__GXData` slot, and write down what the proof did not check.

**5. The first wait**  When the game waits forever, find what it waits on: a status bit, a FIFO breakpoint, an interrupt register, a voice that never ends. Model that, and nothing more.

> **Lab 27**  
> Take your port through the five checks and record each result with its date and the host commit. Hand the record to someone else with the brief from 14.02, and let them run the launcher path without help.

**Source**  [BEY / host/gc_disc.cpp  L162-187](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_disc.cpp#L162-L187) · [BEY / host/gc_host.cpp  L102-106](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/host/gc_host.cpp#L102-L106) · [DT / host/gc_host.cpp  L1408-1418](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L1408-L1418) · [SMS / lift/dgx.json  L1-16](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/lift/dgx.json#L1-L16) · [DT / host/gc_host.cpp  L2010-2021](https://github.com/thebabyhippo303/Power-Ranger-s-Dino-Thunder---TNRP-Timed-Bring-Up/blob/3a36255827326582b562814682e7b3568a209427/host/gc_host.cpp#L2010-L2021)
