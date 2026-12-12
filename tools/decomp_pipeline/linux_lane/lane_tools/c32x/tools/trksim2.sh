#!/bin/bash
# trksim2.sh <workdir|-> <out.tsv> [addr...]: tracker dry run (naming_status --dump-rec) in a shadow of the worktree, against the
# baseline $A/trk/rec.json (tools/headrec.sh). Each <addr> of <workdir>/payload.json is added as a catalog row (ps1 block + its source
# with the // Leaf: line; a row already in the catalog has its source replaced in place), with its self symbol and every table line its
# witness pairs derive (<workdir>/pairs/<addr>.tsv: symbol target witness, minus lines already in the table).
# With no <addr> (workdir `-`), only the options below apply (an in-place group: RESPELL + SSFIX + TABCHG ...).
# Output <out.tsv>: address old new pdb_spelling fix spellings_new, one line per status (or spelling count) move = the run's increment.
# Options (environment):
#   RESPELL=<file of rel=src lines>   replace landed sources (an in-place run's rows: rebuild/src/compiled/<Source>=<row file>)
#   TABCHG=<TABLE_CHANGES files, ':'-separated>  apply delete / replace ("OLD -> NEW") / add / rewitness lines, as apply_table does
#   TABDROP=<file of exact reloc_bindings lines>  drop those lines first
#   SSFIX=<file of full self_symbols lines>       replace the self_symbols lines of those addresses (in-place leaf respells)
#   DESC=<DESCRIPTIVE_NAMES.tsv> add descriptive lines; DESCDROP=<file of exact descriptive_names lines> drop them
#   OVL="rel=src ..."  extra shadow overlays (e.g. a changed rebuild/oracles/auto-re-candidates.tsv for CATALOG_CHANGES)
#   TAG=<name> names the scratch dirs (parallel sims need distinct tags)
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh
[ $# -ge 2 ] || { sed -n 2,17p "$0"; exit 2; }
[ -s $A/trk/rec.json ] || { echo "no baseline: run tools/headrec.sh first"; exit 1; }
K=$( [ "$1" = - ] && echo - || realpath $1); OUT=$(realpath -m $2); shift 2; T=${TAG:-x}; SH=$A/work/shadow_sim_$T; ST=$A/work/simstage_$T; rm -rf $ST; mkdir -p $ST
python3 - $K $ST "$@" <<'PY'
import sys, json, os, re
K, ST = sys.argv[1:3]; addrs = sys.argv[3:]; W = os.environ["W"]
pay = {e["address"]: e for e in json.load(open(K + "/payload.json"))["result"]["authored"]} if addrs else {}
ps = open(W + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
tab = open(W + "/rebuild/oracles/reloc_bindings.tsv").read()
if os.environ.get("TABDROP"):
    drop = set(l for l in open(os.environ["TABDROP"]).read().splitlines() if l.strip()); n0 = tab.count("\n")
    tab = "".join(l + "\n" for l in tab.splitlines() if l not in drop); print(n0 - tab.count("\n"), "table lines dropped")
if os.environ.get("TABCHG"):
    # apply_table's rules (work/tabsim.py): a (symbol, target) pair may have several witness lines; delete / replace / rewitness act on
    # all of them, and a replace with an empty witness keeps each line's own witness
    from collections import defaultdict
    L = tab.splitlines(); idx = defaultdict(list); n = 0
    for i, l in enumerate(L): idx[tuple(l.split("\t")[:2])].append(i)
    for f in os.environ["TABCHG"].split(":"):
        if not f: continue
        for l in open(f).read().splitlines()[1:]:
            x = l.split("\t")
            if len(x) < 3: continue
            act, sym, tg = x[0], x[1], x[2].lower().replace("0x", ""); w = x[3].lower().replace("0x", "").split("->")[-1].strip() if len(x) > 3 else ""
            if act == "delete" and idx.get((sym, tg)):
                for i in idx.pop((sym, tg)): L[i] = None
                n += 1
            elif act == "replace":
                old, new = [q.strip() for q in sym.split(" -> ")]
                if idx.get((old, tg)):
                    for i in idx[(old, tg)]: L[i] = f"{new}\t{tg}\t{w or L[i].split(chr(9))[2]}"
                    idx[(new, tg)] += idx.pop((old, tg)); n += 1
            elif act == "add" and not idx.get((sym, tg)): L.append(f"{sym}\t{tg}\t{w}"); idx[(sym, tg)].append(len(L) - 1); n += 1
            elif act == "rewitness" and idx.get((sym, tg)):
                for i in idx[(sym, tg)]: L[i] = f"{sym}\t{tg}\t{w}"
                n += 1
    tab = "".join(l + "\n" for l in L if l is not None); print(n, "table changes applied")
have = set(tuple(l.split("\t")[:2]) for l in tab.splitlines())
ss = open(W + "/rebuild/oracles/self_symbols.tsv").read()
blocks = ""; adds = []; sl = []; inplace = []
for a in addrs:
    e = pay[a]; rel = f"{a[:2]}/{a[2:4]}/C32SIM_{a}.cpp"; os.makedirs(os.path.dirname(f"{ST}/src/{rel}"), exist_ok=True)
    open(f"{ST}/src/{rel}", "w").write(e["source_cpp"])
    m = re.search(r"Address = '" + a + r"'\s*\n\s*Module = '[^']*'\s*\n\s*Source = '([^']*)'", ps.replace("\r", ""))
    if m: inplace.append(f"rebuild/src/compiled/{m.group(1)}={ST}/src/{rel}")
    else: blocks += f"    [pscustomobject]@{{\n        Address = '{a}'\n        Module = '{e['module']}'\n        Source = '{rel}'\n        TestSource = 'x'\n        PassPattern = '{a}_TEST PASS'\n    }}\n"
    p = f"{K}/pairs/{a}.tsv"
    if os.path.exists(p):
        for l in open(p).read().splitlines()[1:]:
            s, t, w = l.split("\t")[:3]
            if (s, t) not in have: adds.append(f"{s}\t{t}\t{w}"); have.add((s, t))
    sl.append(f"{a}\t{e['leaf']}\tRELOCATION_MATCH\t{e['leaf']}")
i = ps.index("    [pscustomobject]@{")
open(ST + "/ps1", "w", encoding="utf-8-sig").write(ps[:i] + blocks + ps[i:])
open(ST + "/tab", "w").write(tab.rstrip("\n") + "\n" + "".join(x + "\n" for x in adds))
mine = [x for x in addrs if any(("_" + x + ".cpp=") in y for y in inplace)]
ss = "\n".join(l for l in ss.rstrip("\n").split("\n") if l.split("\t")[0] not in mine)
if os.environ.get("SSFIX"):
    fx = {l.split("\t")[0]: l for l in open(os.environ["SSFIX"]).read().splitlines() if l.strip()}
    ss = "\n".join(fx.pop(l.split("\t")[0], l) for l in ss.rstrip("\n").split("\n")) + "".join("\n" + v for v in fx.values()); print("SSFIX applied")
open(ST + "/ss", "w").write(ss.rstrip("\n") + "\n" + "".join(x + "\n" for x in sl))
open(ST + "/files", "w").write("\n".join([f"rebuild/src/compiled/{a[:2]}/{a[2:4]}/C32SIM_{a}.cpp={ST}/src/{a[:2]}/{a[2:4]}/C32SIM_{a}.cpp" for a in addrs if a not in mine] + inplace) + "\n")
print(len(inplace), "in-place sources;", len(adds), "table adds")
PY
[ -n "$DESC$DESCDROP" ] && { if [ -n "$DESCDROP" ]; then grep -v -F -x -f $DESCDROP $W/rebuild/oracles/descriptive_names.tsv; else cat $W/rebuild/oracles/descriptive_names.tsv; fi; [ -n "$DESC" ] && tail -n +2 $DESC; } > $ST/desc
python3 $C/tools/mkshadow.py $SH $W $( [ -n "$DESC$DESCDROP" ] && echo rebuild/oracles/descriptive_names.tsv=$ST/desc ) rebuild/build_candidates.ps1=$ST/ps1 rebuild/oracles/reloc_bindings.tsv=$ST/tab rebuild/oracles/self_symbols.tsv=$ST/ss $(cat $ST/files) ${RESPELL:+$(cat $RESPELL)} ${OVL:-}
(cd $SH && FABLE_ROOT=$SH python3 tools/decomp_pipeline/naming_status.py --out $A/work/trk_sim_$T --dump-rec $A/work/trk_sim_$T.json > $A/work/trksim_$T.log 2>&1) || echo "naming_status rc=$? (see $A/work/trksim_$T.log)"
python3 - $A/trk/rec.json $A/work/trk_sim_$T.json $OUT <<'PY'
import json, sys
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2])); out = ["address\told\tnew\tpdb_spelling\tfix\tspellings_new"]
for k in sorted(set(a) | set(b)):
    x = a.get(k, {}).get("status"); y = b.get(k, {}).get("status")
    if x != y or a.get(k, {}).get("n_spellings") != b.get(k, {}).get("n_spellings"):
        r = b.get(k, {}); out.append(f"{k}\t{x or '-'}\t{y or '-'}\t{r.get('pdb_spelling', '')}\t{r.get('fix', '')}\t{r.get('spellings', '')}")
open(sys.argv[3], "w").write("\n".join(out) + "\n"); print("\n".join(l[:200] for l in out))
PY
cd $A; rm -rf $SH $ST $A/work/trk_sim_$T $A/work/trk_sim_$T.json
