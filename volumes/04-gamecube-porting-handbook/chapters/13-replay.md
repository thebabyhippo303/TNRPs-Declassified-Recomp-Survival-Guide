<a id="ch-13"></a>

## 13. Replay the evidence

### 13.01  Your turn at the controls

**Every port in this book can record the pad by video field and play it back. A recorded route is the cheapest evidence another person can check.**

[BEY / README.md  L254-258](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L254-L258)

```
The pad of channel 1 can be recorded and replayed by video field:
`BEY_PAD_RECORD=FILE` writes `FIELD BUTTONS X Y` lines,
`BEY_PAD_REPLAY=FILE` plays them back and then hands the pad back to live
input. A run is deterministic, so a recorded route replays exactly; give
each replay its own empty `--save-dir`. Other switches: `BEY_TRACE_PAD`,
```

A route file is plain text: one line per pad change, with the field, the buttons and the stick. Replay plays it back and then hands the pad back to live input, so a route can carry a run to a scene and leave the rest to you. Each host names its switches after its game, with the same format.

| Port | Record and replay | What the recorded route reached |
| --- | --- | --- |
| Beyblade VForce | `BEY_PAD_RECORD`, `BEY_PAD_REPLAY` | Registration, the hall and a tournament battle |
| Harvest Moon | `HM_PAD_RECORD` | Boot to the module move, then to the second module's link |
| BIONICLE Heroes | `BH_PAD_RECORD`, from a save state | A fight on Piraka Bluff |
| Finding Nemo | `FN_PAD_RECORD`, `FN_PAD_REPLAY` | An empty card to two minutes of Going To School |
| Super Mario Sunshine | `SMS_PAD_SCRIPT` for headless holds | The film skip to the title and file select |

> **Lab 23**  
> Record one route on the port you built in chapter 2, from an empty card to the first scene you chose in chapter 1. Replay it into a second empty save folder. Write down the field at which control returns to you.

**Source**  [BEY / README.md  L245-260](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L245-L260) · [FN / README.md  L266-270](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/README.md#L266-L270) · [HM / docs/STATUS.md  L86-92](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L86-L92) · [SMS / README.md  L195-199](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L195-L199)

### 13.02  What makes a replay exact

**A route replays exactly only when nothing in the run depends on the renderer's timing or on files left by an earlier run.**

[BEY / README.md  L262-264](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L262-L264)

```
Performance switches: `BEY_DET_SYNC=0` raises GPU draw-done / token
interrupts when the renderer reports them instead of at the emulated point
that published them (faster, but replays are no longer exact);
```

Three things can break an exact replay, and the hosts name each one. GPU draw-done and token interrupts are raised at the emulated point that published them. Raising them when the renderer reports instead is faster, and the replay is no longer exact. Depth peeks answered from the renderer's snapshot depend on its timing too, so Super Mario Sunshine can answer them with zero for exact runs. And every replay needs its own empty save folder, because a card left by an earlier run changes the menus the route walks through.

[SMS / README.md  L199-203](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L199-L203)

```
runs. Give each replay its own empty `--save-dir`. `SMS_EFB_PEEK=0` answers
depth peeks with 0 instead of the renderer's snapshot, which is not
deterministic; use it for exact replays. `SMS_DET_SYNC=0` raises GPU
draw-done / token interrupts when the renderer reports them instead of at the
emulated point (faster, not exact).
```

> **List what your run reads from outside**  
> For one replay, list everything the guest reads that does not come from the disc or the route: the card, the clock, the renderer's answers. Each one is either fixed for the replay or a reason it can drift.

**Source**  [BEY / README.md  L262-273](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L262-L273) · [SMS / README.md  L195-203](https://github.com/thebabyhippo303/SMS-GC-TNRP-RT/blob/7b3e34d82ea206be35c640db86fc70fd41f6abbf/README.md#L195-L203)

### 13.03  When a route stops replaying

**A route belongs to the host revision it was recorded on. Fixing the host's timing can change what the same inputs do.**

The first port's tournament route stopped replaying after the ARAM fix from chapter 4, and had to be recorded again. An older route of the same port shows the other half of the problem: recorded before deterministic GPU sync, it replays the same way every time, yet in the battle it no longer reproduces the run that was played. Falsebound Kingdom's route drifted and stopped on the battle briefing; the rest of that run was driven by hand. Harvest Moon found a quieter cause:

[HM / docs/STATUS.md  L154-156](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L154-L156)

```
- Route replays are exact while the renderer's shader cache is warm; with a cold
  cache, compile stalls moved the title inputs and the replay started a New
  Game. Replays for checks run with the cache warm.
```

With a cold shader cache, compile stalls on the first run moved the title inputs, and the replay started a New Game. Runs for checks now start with the cache warm.

> **Date your routes**  
> Keep the host commit and the renderer version next to each route file. When a host change lands, replay every route once and note which still reach their scene.

**Source**  [HM / docs/STATUS.md  L150-156](https://github.com/thebabyhippo303/Harvest-Moon-AWL-GC-RECOMP/blob/d04c7f27bde2c9b5e787e9214450e7dd8f0cccb1/docs/STATUS.md#L150-L156) · [BEY / README.md  L159-163](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L159-L163)

### 13.04  Short routes from save states

**A route from boot to a fight can take many minutes. A save state at the level's start makes the route that matters short.**

[FN / docs/STATUS.md  L105-107](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L105-L107)

```
- 01:18 save states: `--load-state` of the level-start state (field 10249)
  went straight into the level at 60 FPS; F5 at field 11395, swam to the
  sand, F7 back by the anemone, play went on.
```

The later ports save the machine with F5 and load it with F7, or start from a file with `--load-state`. BIONICLE Heroes recorded its fight from the level-start state, and Cars made states at the start line and mid-race. A state belongs to one lifted core: the host refuses a state made by another lift, another state version or another game. So a state and a route are kept together with the core that made them.

**Source**  [FN / docs/STATUS.md  L105-107](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L105-L107) · [BW / host/gc_host.cpp  L3540-3556](https://github.com/thebabyhippo303/Batallion-Wars-recomp/blob/4ac944bd4e265c1506dda34ea1c96609250886db/host/gc_host.cpp#L3540-L3556) · [BH / docs/STATUS.md  L57-61](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L57-L61)

### 13.05  Compare two runs by their pictures

**Two runs are the same when every game picture comes at the same field with the same draw count. A screenshot that looks the same is weaker evidence.**

[BEY / README.md  L266-267](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L266-L267)

```
`BEY_FRAME_LOG=FILE` writes one line per game
picture (field, monotonic ns, REL module, draws) for frame-time statistics;
```

The frame log writes one line per game picture: the field, a time, the active REL module and the draw count. Two replays of one route should give identical lines apart from the time. BIONICLE Heroes and Finding Nemo compared their replays this way and found them identical to the live run. BIONICLE Heroes also names the one exception: the first picture after a state load carries a draw count from the load itself, so it is left out of the comparison.

> **Lab 24**  
> Replay one route twice with the frame log on. Compare the two logs with the time column removed. If any line differs, find the first one, and look at what the game read just before it.

**Source**  [BEY / README.md  L266-268](https://github.com/thebabyhippo303/Beyblade-GC-Ember1.1-Template/blob/40764e244c500f00869a930c88f89001448006df/README.md#L266-L268) · [BH / docs/STATUS.md  L61-64](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L61-L64) · [FN / docs/STATUS.md  L96-97](https://github.com/thebabyhippo303/Finding-Nemo-Recomp-Bringup/blob/df08f3b046d79e1248882ca0ff4c555ae35b4eee/docs/STATUS.md#L96-L97)

### 13.06  Read a run without fooling yourself

**Each record in this book says how a run was started and on which renderer. Those two facts decide what the run can prove.**

[FBK / docs/STATUS.md  L39-44](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L39-L44)

```
  run was started straight from the host, on a local development build of
  Eye of Providence (HEAD `ffd4dc9`, not a release).
- 18:37 won again from the launcher (**PLAY**; `fbk-gc` a child of the
  launcher), still on the development renderer.
- 18:49 won again from the launcher on the **Eye of Providence 0.1.3
  release** that `scripts/build_eop.sh` downloads (pinned SHA-256): load the
```

The first win in Falsebound Kingdom came from a run started straight from the host, on a development build of the renderer. It counted for the clock and proved nothing about the path a player takes. The same battle was then won from the launcher's PLAY button on the renderer release that setup downloads. The records keep these apart everywhere: quick tests are marked as quick tests, a run on an unreleased renderer says so, and timing taken on a busy machine is marked as not clean.

> **Three questions for every run**  
> How was it started: from the launcher, or straight from the host? Which renderer: a release that setup downloads, or a local build? What else was the machine doing? Write the three answers next to the result before you draw any conclusion from it.

**Source**  [FBK / docs/STATUS.md  L33-48](https://github.com/thebabyhippo303/Yu-Gi-Oh-The-Falsebound-Kingdom-Timed-Bring-Up/blob/524ee7ce2a33b12a33fadabcaebdfb6243ca6bf0/docs/STATUS.md#L33-L48) · [BH / docs/STATUS.md  L70-70](https://github.com/thebabyhippo303/Bionicle-heros-recomp/blob/4203621d4a0958fb5726905dd888c7bd5145bcd1/docs/STATUS.md#L70-L70)
