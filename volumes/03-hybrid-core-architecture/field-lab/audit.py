"""Run anywhere with Python 3.10+ and the adjacent tables."""
import csv
import math
from collections import Counter, defaultdict
from pathlib import Path
from statistics import mean

HERE = Path(__file__).resolve().parent
def table(name):
    with (HERE / (name + ".tsv")).open(encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))

def require(ok, reason):
    if not ok:
        raise SystemExit("FAIL " + reason)

a = table("builds")
b = table("identities")
require(Counter(x["family"] for x in a) == {"Generator":38, "LLVM":166},
        "attempt families")
require(len(set((x["family"],x["build"]) for x in a)) == 204,
        "attempt identifiers")
require(len({x["sha256"] for x in b}) == len(b) == 103, "output IDs")
require(Counter(x["evidence"] for x in b) ==
        {"ELF + symbols":85, "Link log":18}, "output evidence")
prefixes = {x["sha256"][:12] for x in b}
require(all(not x["sha_prefix"] or x["sha_prefix"] in prefixes for x in a),
        "unknown output reference")
print("Build attempts",len(a),"  Distinct output hashes",len(b))
print("Evidence on attempts",dict(Counter(x["evidence"] for x in a)))

gaps = table("gaps")
sizes = [int(r["end_exclusive"],16) - int(r["start_inclusive"],16)
         for r in gaps]
require(sizes == [int(r["bytes"]) for r in gaps], "gap sizes")
require(len(gaps)==8 and sum(sizes)==660, "gap count")
print("Mapped functions + gap ranges",9961+len(gaps))
print("Mapped bytes + gap bytes",3161132+sum(sizes))

sites = {(r["record"],r["kind"]):int(r["rows"]) for r in table("sites")}
hooks = sum(n for (name,k),n in sites.items()
            if name=="DGX_SITES" and k!="note")
calls = sum(n for (name,k),n in sites.items() if name=="C18H_SITES")
require((hooks,calls)==(297,79838), "site counts")
print("Hook entries",hooks,"  Rewritten calls",calls)

trials = defaultdict(list)
early = table("early-trials")
require(len(early)==16, "early trial count")
for r in early:
    fps = 1000*int(r["frames"])/float(r["interval_ms"])
    require(math.isclose(fps,float(r["fps"]),abs_tol=0.000002), "early fps")
    trials[r["arm"],r["scale"],r["rate"]].append(fps)
for key,values in sorted(trials.items()):
    require(len(values)==2,"paired runs")
    print("Oct 20",*key,round(mean(values),3))
race = defaultdict(list)
for r in table("race-17"):
    race[r["arm"],r["scale"]].append(float(r["game_fps"]))
for key,values in sorted(race.items()):
    require(len(values)==3,"race rounds")
    print("Oct 24",*key,round(mean(values),2))

for r in table("saved-windows"):
    if r["arm"]=="c19bb":
        print("Oct 29",r["run"],r["window"],r["mean_fps"],"fps")
layout = table("layout")
v3 = next(r for r in layout if r["core"]=="c19b-bolt")
require(int(v3["profiles"])==15 and int(v3["samples"])==945916,
        "BOLT sample inventory")
print("PASS   Table consistency only. No guest code ran.")
