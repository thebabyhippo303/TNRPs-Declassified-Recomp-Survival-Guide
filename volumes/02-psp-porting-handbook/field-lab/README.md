# TNRP Declassified · The PSP Porting Handbook | Field lab

These are controller timings for the native Linux templates. They contain no game data. Use a built checkout, your own matching ISO and a fresh test save. Each route is plain text.

For the four entries below, use Bash. Set LAB to the absolute path of this directory. Set DISC to the absolute path of the ISO for the current project. Run from the corresponding repository root. Each command prints the new test folder. Log output can contain private file names, so keep it local.

## Ultimate Ninja Impact / uni-dash

[Source revision d6352f821](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/tree/d6352f82107cbd6380ff92b16af9f1977e1d9429)

```bash
unset ISO
run=$(mktemp -d)
printf '%s\n' "$run"
route=$(cat "$LAB/uni-dash.route")
scripts/run.sh "$DISC" --headless --no-hud \
  --scale 2 --frames 22907 --route "$route" \
  --memstick "$run/stick" --log "$run/run.log" \
  --shots 13840,19720,21335 --shot-dir "$run/shots"
tail -n 4 "$run/run.log"
```

## Ultimate Ninja Impact / uni-jump

[Source revision d6352f821](https://github.com/thebabyhippo303/UNI-PSP-RECOMP-DEEPSEEK1217/tree/d6352f82107cbd6380ff92b16af9f1977e1d9429)

```bash
unset ISO
run=$(mktemp -d)
printf '%s\n' "$run"
route=$(cat "$LAB/uni-jump.route")
scripts/run.sh "$DISC" --headless --no-hud \
  --scale 2 --frames 22201 --route "$route" \
  --memstick "$run/stick" --log "$run/run.log" \
  --shots 20791 --shot-dir "$run/shots"
tail -n 4 "$run/run.log"
```

## Ben 10 / ben-catacombs

[Source revision 254a0c16f](https://github.com/thebabyhippo303/Ben10-UA-DSF1217/tree/254a0c16f5e4429fc147fd628ad45deee9a8ece7)

```bash
unset ISO
run=$(mktemp -d)
printf '%s\n' "$run"
route=$(cat "$LAB/ben-catacombs.route")
scripts/run.sh "$DISC" --headless --no-hud \
  --scale 2 --frames 7547 --route "$route" \
  --memstick "$run/stick" --log "$run/run.log" \
  --shots 5950,6076,6916,7168 --shot-dir "$run/shots"
tail -n 4 "$run/run.log"
```

## OutRun 2006 / outrun-stage1

[Source revision c882a3b8c](https://github.com/thebabyhippo303/Outrun-06-PSP-RECOMP-SONNET5.5/tree/c882a3b8cf205b5d217680972368c636de024ba7)

```bash
unset ISO
run=$(mktemp -d)
printf '%s\n' "$run"
route=$(cat "$LAB/outrun-stage1.route")
OUTRUN_AUDIO_DEVICE=null scripts/run.sh "$DISC" --headless --no-hud \
  --scale 2 --frames 6201 --route "$route" \
  --memstick "$run/stick" --log "$run/run.log" \
  --shots 3800,3940,4400,5400 --shot-dir "$run/shots"
tail -n 4 "$run/run.log"
```

## Reading the result

Check the final field count, the number of refused submissions and the graphics decoder counters. Open the PNGs. The hashes in [checkpoints.tsv](checkpoints.tsv) identify the published PNGs. Different driver, library or PNG encoding versions can change a hash. A visual comparison should include the HUD, pose and nearby geometry. A screenshot proves one field. It cannot establish how an entire title plays.

Preserve the reference timings. Make a named copy for any timing experiment. If the game presents an unexpected save dialog, stop and inspect the state before continuing.

## Built-in routes

- [Ratatouille smoke test](https://github.com/thebabyhippo303/Ratatouille-PSP-Recomp-Ember1.1/blob/2121b15abe791fec5ef60ffe3fc14e0cc90ae7b6/tests/replay.py) uses its own input file and isolated save. Run `python3 tests/replay.py "$DISC"`.
- [Wonder Adventure story replay](https://github.com/thebabyhippo303/HXH-WONDR-ADV-PSP-RECOMP-ASTRA-6.3/blob/4881e0261c6a77a202b6637d93f64db2b349929a/tests/replay.py) includes fights and a weighted switch. Run `python3 tests/replay.py "$DISC" --crate`. Its separate Practice, movie and benchmark programs exercise different behavior.

The lab only uses ordinary controller inputs. Original game files stay with the player. See the five repositories for the source and its license.
