#!/usr/bin/env python3
"""nonleaf501.py one <tag> <addr>  (under `timeout 900`; lock + precheck as witness501): the R499-2 callee check on NON-LEAF copies.
Compile the row (HEAD source, witness501's rule), then for every other external text COMDAT the object defines (pick-any copies:
`??_GX`, inline members, ...) find that symbol's retail address (the one tracker address whose self / only spelling is the symbol, after
norm()), cut the copy's bytes, grade it against that address's retail bytes (MATCH / RELOCATION_MATCH / DIFFER / NOADDR), resolve its
relocations against retail (reloc_identity.check) and flag every relocation symbol that is not its target's self.
Writes work/<tag>/nl/<addr>.json: {addr, status, copies: [{symbol, retail, grade, pairs, bad}]}.
nonleaf501.py report <tag>: one line per copy (grade, bad callees)."""
import sys, os, json, re, struct, subprocess, collections
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import witness501 as W

def selfmap(recp):
    m = collections.defaultdict(set)
    for t, r in json.load(open(recp)).items():
        # the self / only spelling, plus the RTTI slot name (an rtti_identified ddtor's `??_GX` is known before any row defines it)
        for s in ([r.get("self_leaf")] if r.get("self_leaf") else []) + (r.get("names") or [] if r.get("n_spellings") == 1 else []) + ([r["rtti"]] if r.get("rtti") else []):
            m[W.normsym(s)].add(t)
    return m

def cmd_one(tag, a, recp):
    d = W.wdir(tag); nd = d / "nl"; nd.mkdir(exist_ok=True); out = nd / (a + ".json")
    if W.lock_owner(a) != W.OWNER: out.write_text(json.dumps(dict(addr=a, status="NOLOCK"))); return
    if a not in W.pre_ok(tag): out.write_text(json.dumps(dict(addr=a, status="NOPRECHECK"))); return
    sp = W.row_spec(a); rec = json.load(open(recp)); sm = selfmap(recp); sf = W.selfs(rec)
    import verify_and_land as V, reloc_identity as RI
    if sp["qfe"]: V.use_qfe()
    wd = d / "g" / ("nl_" + a); wd.mkdir(parents=True, exist_ok=True); copies = []
    try:
        st, built, sec = V.parity_of(V.vc71(sp["src"]), a, sp["leaf"], sp["retail"], wd, V.env(), extra=tuple(sp["extra"]))
        obj = wd / (a + ".obj")
        if obj.exists():
            secs, sl = W_coff(obj)
            for i, n, v, sc, typ, scl in sl:
                if scl != 2 or sc <= 0 or not secs[sc - 1]["name"].startswith(".text") or (typ >> 4) != 2: continue
                if n == sp["leaf"] or (sp["leaf"] and sp["leaf"] in n): continue
                ts = sorted(sm.get(W.normsym(n), ()))
                if len(ts) != 1 or ts[0] not in W.cat(): copies.append(dict(symbol=n, retail="-", grade="NOADDR", pairs=[], bad=[])); continue
                t = ts[0]; retail = bytes.fromhex(W.cat()[t][3])
                try:
                    res = V.obj_text(obj, n); cb, csec = res[0], res[1]
                except Exception: copies.append(dict(symbol=n, retail=t, grade="OBJDUMP_ERR", pairs=[], bad=[])); continue
                while len(retail) > len(cb) and retail[-1] in (0xCC, 0x90): retail = retail[:-1]
                rel = V.obj_relocs(obj, csec)
                g = "MATCH" if retail == cb else ("RELOCATION_MATCH" if len(retail) == len(cb) and V.mask(retail, rel) == V.mask(cb, rel) else "DIFFER(%dv%d)" % (len(cb), len(retail)))
                pairs, bad = [], []
                if g in ("MATCH", "RELOCATION_MATCH"):
                    _, _, pr = RI.check(str(W.R), V.OBJDUMP, obj, n, t, retail, built=cb)
                    pairs = [[o, k, s, "%08x" % x] for o, k, s, x in pr]
                    for o, k, s, x in pr:
                        sx = sf.get("%08x" % x, ("", ""))
                        if sx[0] and W.normsym(s) != W.normsym(sx[0]): bad.append("%08x:%s!=%s(%s)" % (x, s[:80], sx[0][:80], sx[1]))
                copies.append(dict(symbol=n, retail=t, grade=g, pairs=pairs, bad=bad))
        out.write_text(json.dumps(dict(addr=a, status=st, copies=copies)))
    finally:
        subprocess.run(["python3", W.CLEAN, str(W.A), str(wd)], capture_output=True)

def W_coff(path):
    """(sections, symbols) of a COFF object: nf.py's reader, without relocation names (only what this tool needs)."""
    d = open(path, "rb").read()
    ns = struct.unpack_from("<H", d, 2)[0]; psym, nsym = struct.unpack_from("<II", d, 8); oh = struct.unpack_from("<H", d, 16)[0]
    strt = d[psym + 18 * nsym:]
    def sname(raw):
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]; return strt[off:strt.index(b"\0", off)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")
    sl = []; i = 0
    while i < nsym:
        o = psym + 18 * i; val, sec, typ, scl, naux = struct.unpack_from("<IhHBB", d, o + 8)
        sl.append((i, sname(d[o:o + 8]), val, sec, typ, scl)); i += 1 + naux
    secs = []
    for k in range(ns):
        o = 20 + oh + 40 * k; nm = d[o:o + 8].rstrip(b"\0").decode("latin1")
        if nm.startswith("/"): off = int(nm[1:]); nm = strt[off:strt.index(b"\0", off)].decode("latin1")
        secs.append(dict(name=nm))
    return secs, sl

def cmd_report(tag):
    for p in sorted((W.A / "work" / tag / "nl").glob("*.json")):
        j = json.loads(p.read_text())
        for c in j.get("copies", []): print("%s\t%s\t%s\t%s\t%s" % (j["addr"], c["symbol"][:90], c["retail"], c["grade"], ";".join(c["bad"]) or "-"))

if __name__ == "__main__":
    if sys.argv[1] == "one": cmd_one(sys.argv[2], sys.argv[3], sys.argv[4])
    elif sys.argv[1] == "report": cmd_report(sys.argv[2])
