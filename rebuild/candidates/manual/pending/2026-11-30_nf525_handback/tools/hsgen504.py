#!/usr/bin/env python3
"""hsgen504.py <b> <REFS.tsv> <PRESCREEN.tsv>: NF504 last item (coordinator 2026-11-29): NF503's 6 HEADER_SCOPE rows with the landed opt-in
FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE (engine/CParticleEmitter.h declares the class inside namespace NParticleEngine, with a
using-declaration). Defining a landed opt-in before an existing include is route B (R483-3 / R490-1). Per row, no hand edit:
  - `#define FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE` goes right before the row's first `#include "engine/CParticleEmitter.h"`;
  - the `// Leaf:` line becomes the PDB spelling; a Naming note is appended.
Units (gen499 rule, compiled census): every census caller of the old spelling is a unit row; a caller that does not include
engine/CParticleEmitter.h, or is a thin / T3 / locked row, holds its unit. The scope moves every CParticleEmitter symbol of the TU; the
objgate's UND / DEF delta is read after the grade and each extra respelled symbol must be a PDB name (R480-5 list, R502-2).
Writes batches/<b>/ in gen499 form (rows, orig, renames, selfren, UNITS.tsv_in, route) and work/refscan_<b>_syms.txt."""
import os, re, sys, csv, shutil, collections
R = "/home/user/FableDecomp"; W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); S = os.environ["S"]
b, refsp, prep = sys.argv[1:4]; B = f"{W}/batches/{b}"; M = "FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE"
sys.path.insert(0, f"{W}/tools"); import lgen504 as LG   # noqa: E402  (catalog, screen)
ent = LG.cat(); why = LG.screen(ent)
refs = {r["symbol"]: r for r in csv.DictReader(open(refsp), delimiter="\t")}
pre = [r for r in csv.DictReader(open(prep), delimiter="\t") if r["verdict"] == "READY"]
for d in ("rows", "orig/rows", "orig/tests", "tests", "evidence", "head"): os.makedirs(f"{B}/{d}", exist_ok=True)
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"engine/CParticleEmitter\.h"', re.M)
def edit(a, old, new, role):
    s = open(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", encoding="utf-8").read()
    if M in s: return None, "already defines the opt-in"
    m = INC.search(s)
    if not m: return None, "does not include engine/CParticleEmitter.h"
    s = s[:m.start()] + f"#define {M}   // NF504: engine/CParticleEmitter.h's NParticleEngine-scope opt-in (R483-3 / R490-1)\n" + s[m.start():]
    if role == "self":
        lm = re.search(r"^// Leaf:\s*(\S+)\s*$", s, re.M)
        if not lm or lm.group(1) != old: return None, f"Leaf line {lm.group(1) if lm else None} is not the old self"
        s = s[:lm.start()] + f"// Leaf: {new}" + s[lm.end():]
    s = s.rstrip("\n") + (f"\n// Naming (NF504, R503-5 follow-up): the class comes from engine/CParticleEmitter.h under {M}, inside namespace\n"
                          f"//   NParticleEngine as both PDB sets spell it ({new}; was {old}).\n")
    return s, ""
rows, ren, sren, un, led = [], [], [], [], []
for r in pre:
    t, old, new = r["target"], r["old"], r["new"]
    x = refs.get(old)
    if not x or x["status"] not in ("REFS", "NONE") or x.get("locked_not_compiled"): led.append((t, "HOLD", f"census {x and x['status']}")); continue
    cs = sorted({c for c in x["addresses"].split(",") if c and c != t})
    held = [(c, why(c)) for c in cs if why(c)]
    if held: led.append((t, "HOLD", "caller screen: " + "; ".join(f"{c} {' '.join(w)}" for c, w in held))); continue
    gen = {}; bad = ""
    for a, role in [(t, "self")] + [(c, "caller") for c in cs]:
        s, e = edit(a, old, new, role)
        if s is None: bad = f"{role} {a}: {e}"; break
        gen[a] = (s, role)
    if bad: led.append((t, "HOLD", bad)); continue
    for a, (s, role) in gen.items():
        open(f"{B}/rows/{a}.cpp", "w", encoding="utf-8").write(s); shutil.copy(f"{R}/rebuild/src/compiled/{ent[a]['Source']}", f"{B}/orig/rows/{a}.cpp")
        if ent[a].get("TestSource") and os.path.exists(f"{R}/rebuild/tests/{ent[a]['TestSource']}"):
            shutil.copy(f"{R}/rebuild/tests/{ent[a]['TestSource']}", f"{B}/orig/tests/{a}_test.cpp")
        rows.append(a); ren.append((a, old, new, t)); un.append((a, t))
        if role == "self": sren.append((a, old, new))
    led.append((t, "READY", ",".join(cs)))
open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rows))
open(f"{B}/renames.tsv", "w").write("".join("\t".join(x) + "\n" for x in ren))
open(f"{B}/selfren.tsv", "w").write("".join("\t".join(x) + "\n" for x in sren))
open(f"{B}/UNITS.tsv_in", "w").write("".join("\t".join(x) + "\n" for x in un))
open(f"{B}/route.txt", "w").write(f"NF504 header-scope route: the landed opt-in {M} defined before the row's existing include (R483-3 / R490-1); the self and every census caller of its old spelling as one unit")
with open(f"{W}/work/refscan_{b}_syms.txt", "w") as o:
    for a, old, new in sren: o.write(old + "\t" + ",".join(x for x, u in un if u == a) + "\n" + new + "\n")
open(f"{B}/evidence/LEDGER.tsv", "w").write("target\tverdict\tdetail\n" + "".join("\t".join(x) + "\n" for x in led))
print(b, "rows", len(rows), collections.Counter(x[1] for x in led)); [print(" ", *x) for x in led]
