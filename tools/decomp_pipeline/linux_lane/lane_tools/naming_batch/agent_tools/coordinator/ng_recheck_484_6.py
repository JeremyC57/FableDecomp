"""R484-6 recheck: name_gate.py on HEAD (orig/rows, old self) v new (rows/, new self) for the landed self flips of nf482 c1 and nf483 b1/b2.
FAIL lines and `row does not match` count (namegate484 rule). Output: summary.tsv in this folder."""
import os, re, sys, csv, subprocess, collections
sys.path.insert(0, "tools/decomp_pipeline"); sys.argv = ["x"]
import naming_status as ns
ent = ns.landed_rows()
S = os.environ["S"]; OUT = S + "/r28/ng6"
NG = "tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py"
dirs = [S + "/w22/agentNF482/batches/c1", S + "/r28/n483_b1", S + "/r28/n483_b2"]
def fails(t): return [l.strip() for l in t.splitlines() if re.match(r'^\s*FAIL\b', l) or 'row does not match' in l or l.strip() == 'TIMEOUT']
def key(l): return re.sub(r'0x[0-9A-Fa-f]+|\b[0-9a-f]{8}\b', 'X', l)[:160]
out = ["batch\taddress\thead_fail\tnew_fail\tgone\tadded\tverdict"]
for d in dirs:
    acc = {r['address'] for r in csv.DictReader(open(d + "/RESULTS.tsv"), delimiter='\t') if r['verdict'] == "ACCEPT"}
    ren = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:3] for l in open(d + "/selfren.tsv") if l.strip()}
    for a in sorted(acc):
        old, new = ren[a]
        tst = "rebuild/tests/" + ent[a]["TestSource"] if ent[a].get("TestSource") else ""
        res = {}
        for k, src, leaf in (("h", d + "/orig/rows/%s.cpp" % a, old), ("n", "rebuild/src/compiled/" + ent[a]["Source"], new)):
            f = "%s/%s_%s.txt" % (OUT, a, k)
            if not os.path.exists(f):
                cmd = ["python3", NG, a, src, leaf] + (["--test", tst] if tst and os.path.exists(tst) else [])
                try: t = subprocess.run(cmd, capture_output=True, text=True, timeout=900); txt = t.stdout + t.stderr
                except subprocess.TimeoutExpired: txt = "TIMEOUT"
                open(f, "w").write(txt)
            res[k] = fails(open(f).read())
        gh, gn = collections.Counter(map(key, res["h"])), collections.Counter(map(key, res["n"]))
        out.append("\t".join([os.path.basename(d), a, str(len(res["h"])), str(len(res["n"])), " | ".join((gh - gn).elements())[:300],
                              " | ".join((gn - gh).elements())[:300], "NO_WORSE" if len(res["n"]) <= len(res["h"]) else "WORSE"]))
open(OUT + "/summary.tsv", "w").write("\n".join(out) + "\n")
print(collections.Counter(l.split("\t")[-1] for l in out[1:]))
