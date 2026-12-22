#!/usr/bin/env python3
"""check_implibs.py --exe Fable.exe --root <source root> --uses uses.tsv --unresolved unresolved.tsv --coff coff.tsv --rows rows.tsv
                    --libs imports.rsp [--lib <extra .lib or .obj> ...] --out <dir> [--link <link.exe>] [--no-verify]
Which import and C runtime names the libraries resolve, checked against retail. Exit 1 when a check fails.

Scope: the unresolved names of class c_import and c_crt_lib, plus every other unresolved name a library here defines.
A name is resolved only when
  import   its library record names a DLL entry that retail's own import table has, and no use that can be read contradicts it:
           `__imp_X` must hold that entry's slot, a call to `X` must reach a `jmp [that slot]`
  body     a library member defines it, every readable use holds one address, a landed library row sits there, that row claims the
           same member, and lib_verify.py (the only proof of library bytes) says MATCH
  data     as body, without a row: lib_verify's own comparison of the member's initial bytes with retail (none for common blocks)
A name with uses at the library's address and at others keeps the library's meaning and is listed as `resolved, but`; the other uses go
to wrong_uses.tsv (a call that names the wrong function), those in vftables to wrong_slots.tsv (an object's table that says _purecall
where retail has a function: the linker reports neither). A name that only contradicts is refused.
Other unresolved names at the address of a resolved data name are the same variable: data_twins.tsv, for the data generator.
Then the archive search is followed to the end (members pulled in, what they need, what they define twice), and with --link a
small link of one object that refers to every resolved name and every retail import runs; its import table must equal retail's.
Writes names.tsv, wrong_uses.tsv, wrong_slots.tsv, data_twins.tsv, members.tsv to --out."""
import argparse
import collections
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import implib

SCOPE = ("c_import", "c_crt_lib")


class Lib:
    """One archive or loose object. sym: {symbol: member index}, from the archive's own directory (the one the linker searches; it
    decides which of several members with the same common block is taken). A loose object is linked whole."""

    def __init__(self, C, path):
        self.path, self.name, self.sym, self.imp = path, os.path.basename(path), {}, {}
        self.loose = not path.lower().endswith(".lib")
        b = open(path, "rb").read()
        if self.loose:
            self.mem = [C.Member(self.name, 0, b)]
            self.sym = {s.name: 0 for s in self.mem[0].coff().symbols if s.storage == 2 and (s.section != 0 or s.value)}
            return
        self.mem = C.Archive(path).members
        at = {m.offset: i for i, m in enumerate(self.mem)}
        n = struct.unpack_from(">I", b, 68)[0]
        off = struct.unpack_from(">%dI" % n, b, 72)
        q = 72 + 4 * n
        for o in off:
            e = b.index(b"\0", q)
            self.sym.setdefault(b[q:e].decode("latin-1"), at[o])
            q = e + 1
        for i, m in enumerate(self.mem):
            if m.kind == "import":
                self.imp[i] = m.short_import()


def wpath(p):
    return "Z:" + os.path.abspath(p).replace("/", "\\") if os.name != "nt" else p


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "uses", "unresolved", "coff", "rows", "libs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--lib", action="append", default=[])
    ap.add_argument("--link")
    ap.add_argument("--no-verify", action="store_true")
    a = ap.parse_args()
    os.environ["FABLE_EXE"] = a.exe
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    import coff_lib as C
    import lib_verify as LV
    pe = L.PE(a.exe)
    os.makedirs(a.out, exist_ok=True)
    fails = []
    libs = [Lib(C, p) for p in [x for x in open(a.libs).read().splitlines() if x] + a.lib]

    def find(s):
        for l in libs:
            if s in l.sym:
                return l, l.sym[s]
        return None, None

    # ---- retail's table <-> the libraries, both ways
    slot_of = {(d.lower(), n): s for s, (d, n) in pe.iat.items()}
    recs = collections.defaultdict(list)
    made = set()
    for l in libs:
        for i, r in l.imp.items():
            k = (r.dll.lower(), r.export_name)
            if k in slot_of:
                recs[k].append((l, r))
            elif os.path.dirname(l.path) == os.path.dirname(a.libs):
                made.add((l.name, r.symbol))
    missing = sorted(k for k in slot_of if k not in recs)
    twice = sorted(k for k, v in recs.items() if len({r.symbol for _, r in v}) > 1 or len({l.path for l, _ in v}) > 1)
    print(f"retail imports {len(slot_of)}; without a library record {len(missing)}; with two records {len(twice)}; "
          f"records in made libraries that retail does not import {len(made)}")
    for k in missing + twice + sorted(made):
        fails.append(f"table: {k}")
    # ---- uses
    cls = dict(l.split("\t")[1::-1] for l in open(a.unresolved, encoding="utf-8").read().splitlines()[1:])
    names = sorted(s for s, c in cls.items() if c in SCOPE or find(s)[0])
    T, blind = collections.defaultdict(lambda: collections.defaultdict(list)), collections.Counter()
    for l in open(a.uses, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if q[3] == "none":
            blind[q[0]] += int(q[7])
        elif q[6].startswith("?"):
            blind[q[0]] += 1
        else:
            T[q[0]][int(q[6], 16)].append(q)
    # ---- landed library rows: address -> (member, symbol). CRT source that landed as compiled C++ (`// Library:` rows) has its claim
    # in library_signatures.tsv only; vendor source that landed as compiled C++ carries a `// Vendor-proof:` line
    orc = lambda n: [l.split("\t") for l in open(f"{a.root}/rebuild/oracles/{n}", encoding="utf-8").read().splitlines()[1:]]
    vendor, claim = {q[0] for q in orc("vendor_signatures.tsv")}, {}
    for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", open(f"{a.root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(), re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
        if kv.get("Grade") == "toolchain_library" or kv.get("Address") in vendor:
            c = LV.parse_claim(open(f"{a.root}/rebuild/src/compiled/{kv['Source']}", encoding="utf-8", errors="replace").read())
            if c:
                claim[int(kv["Address"], 16)] = c
    for q in orc("library_signatures.tsv"):
        claim.setdefault(int(q[0], 16), dict(lib=q[2].split("/")[-1], member=q[3], symbol=q[4], length=int(q[1])))
    orel = collections.defaultdict(set)           # C runtime name -> addresses in the relocation evidence of the landed CRT rows
    for q in orc("library_signatures.tsv"):
        for s, t in re.findall(r"\+[0-9a-f]+:[A-Z0-9]+:(\S+)=0x([0-9A-F]{8})\[", q[15]):
            orel[s].add(int(t, 16))
    thunks = collections.defaultdict(list)
    for t, c in claim.items():
        if pe.thunk(t):
            thunks[c["symbol"]].append(t)
    res, wrong, verify, lvpe = [], [], set(), None

    def desc(t):
        if t in pe.iat:
            return "slot of %s!%s" % pe.iat[t]
        s = pe.thunk(t)
        return "thunk of %s!%s" % pe.iat[s] if s else "%08x %s" % (t, claim[t]["symbol"] if t in claim else pe.region(t) or "absolute")

    for s in names:
        l, i = find(s)
        uses = T.get(s, {})
        n = sum(len(v) for v in uses.values())
        if l is None:
            t = sorted(uses)
            v = [x for x in t if x in claim] or [x for x, c in claim.items() if c["symbol"] == s]
            why = "no library here defines it" + (f"; retail has {claim[v[0]]['lib']}({claim[v[0]]['member']}) at {v[0]:08x}" if len(v) == 1 else "")
            res.append((s, cls[s], "refused", why, "", n, blind[s], " ".join(desc(x) for x in t)))
            continue
        m = l.mem[i]
        where = f"{l.name}({m.name})"
        if i in l.imp:
            r = l.imp[i]
            slot = slot_of.get((r.dll.lower(), r.export_name))
            good = [t for t in uses if (t if s.startswith("__imp_") else pe.thunk(t)) == slot] if slot else []
            bad = [t for t in uses if t not in good]
            if slot is None or (bad and not good):
                if os.path.dirname(l.path) == os.path.dirname(a.libs):
                    fails.append(f"made library {l.name} contradicts retail: {s}")
                why = (f"retail does not import {r.dll}!{r.export_name}" if slot is None else "every readable use contradicts it")
                res.append((s, cls[s], "refused", why, where, n, blind[s], "retail holds " + (", ".join(desc(t) for t in uses) or "nothing readable")))
                continue
            if len(thunks.get(s, ())) > 1 and not s.startswith("__imp_"):
                res.append((s, cls[s], "refused", "landed thunk rows at %s all claim this name" % " and ".join("%08x" % t for t in sorted(thunks[s])),
                            where, n, blind[s], "its uses reach " + ", ".join("%08x" % t for t in sorted(uses))))
                continue
            for t in bad:
                wrong += [(s, desc(t)) + tuple(q[1:]) for q in uses[t]]
            res.append((s, cls[s], "resolved", "import", where, n, blind[s], "%s!%s slot %08x" % (r.dll, r.export_name, slot)))
            continue
        obj = m.coff()
        sy = next(x for x in obj.symbols if x.name == s and x.storage in (2, 105))
        if len(uses) > 1:
            res.append((s, cls[s], "refused", "several addresses", where, n, blind[s], ", ".join(desc(t) for t in uses)))
            continue
        t = next(iter(uses), None)
        if sy.section == -1:
            ok = t is None or t == sy.value
            res.append((s, cls[s], "resolved" if ok else "refused", "absolute symbol", where, n, blind[s], "value %x" % sy.value))
        elif sy.section > 0 and obj.sections[sy.section - 1]["ch"] & 0x20:
            c = claim.get(t)
            stem = lambda x: re.split(r"[/\\]", x)[-1].rsplit(".", 1)[0]
            if t is None or not c or (stem(c["member"]) != stem(m.name) if l.loose else c["member"] != m.name):
                res.append((s, cls[s], "refused", "no landed library row of this member at its address", where, n, blind[s], desc(t) if t else ""))
            else:
                verify.add(t)
                res.append((s, cls[s], "resolved", "body", where, n, blind[s], "%08x" % t))
        else:
            lvpe = lvpe or LV.LS.PE(a.exe)
            v = None if t is None or sy.section == 0 else LV.defined_bytes_match(lvpe, None, obj, s, t)
            st = "refused" if v is False or t is None or orel.get(s, {t}) != {t} else "resolved"
            res.append((s, cls[s], st, "data, " + ("" if s not in orel else "same address in library_signatures.tsv, " if orel[s] == {t} else
                                                   "OTHER address in library_signatures.tsv, ") + {True: "first bytes equal retail", False: "bytes differ from retail", None: "common block (no bytes to compare)"}[v],
                        where, n, blind[s], "%08x" % t if t else ""))
    # ---- lib_verify, the one proof of library bytes
    if verify and not a.no_verify:
        r = subprocess.run([sys.executable, f"{a.root}/tools/decomp_pipeline/libsig/lib_verify.py"] + ["%08x" % t for t in sorted(verify)],
                           capture_output=True, text=True)
        good = {int(x, 16) for x in re.findall(r"^([0-9a-f]{8}) MATCH ", r.stdout, re.M)}
        bad = verify - good
        print(f"lib_verify: {len(verify) - len(bad)} of {len(verify)} bodies MATCH")
        open(f"{a.out}/lib_verify.log", "w").write(r.stdout + r.stderr)
        res = [x if x[3] != "body" or int(x[7], 16) not in bad else x[:2] + ("refused", "lib_verify MISMATCH") + x[4:] for x in res]
        fails += [f"lib_verify: {t:08x}" for t in sorted(bad)]
    # ---- follow the archive search to the end
    drop = {p for k, (kind, inc) in L.read_rows(a.rows).items() if kind == "fat" for p in inc}
    have = collections.defaultdict(set)
    for l in open(a.coff, encoding="utf-8", errors="replace"):
        q = l.rstrip("\n").split("\t")
        if q[1] in "DC" and q[0] not in drop:
            have[q[2]].add((q[0], q[4]))
    refused = {x[0] for x in res if x[2] == "refused"}
    todo = collections.deque(sorted(s for s in cls if s not in have and s not in refused))
    by_objs = set()                                # names a pulled member takes from the game's objects
    seen, pulled, need = set(todo), {}, collections.defaultdict(set)
    for l in libs:
        if l.loose:
            todo.appendleft(next(iter(l.sym)))      # a loose object is in the link whether or not something needs it
    while todo:
        s = todo.popleft()
        l, i = find(s)
        if l is None or (l.path, i) in pulled:
            continue
        pulled[(l.path, i)] = (l, i, s)
        if i in l.imp:
            continue
        for y in l.mem[i].coff().symbols:
            if y.storage in (2, 105) and y.section == 0 and not y.value and y.name in have:
                by_objs.add(y.name)
            elif y.storage in (2, 105) and y.section == 0 and not y.value and y.name not in seen:
                seen.add(y.name)
                need[y.name].add(l.mem[i].name)
                todo.append(y.name)
    mt, extra, clash, lost = [], [], [], []
    for (p, i), (l, i, s) in sorted(pulled.items()):
        if i in l.imp:
            r = l.imp[i]
            if (r.dll.lower(), r.export_name) not in slot_of:
                extra.append((s, r.dll, r.export_name, " ".join(sorted(need.get(s, ())))))
            continue
        if ".idata$" in "".join(x["name"] for x in l.mem[i].coff().sections):
            continue
        o = l.mem[i].coff()
        dup = []
        for y in o.symbols:
            if y.storage == 2 and y.section > 0 and y.name in have:
                sel = o.comdat_selection(y.section) if o.sections[y.section - 1]["ch"] & 0x1000 else 0
                if not (sel in (2, 3, 4) and all(k in "234" for _, k in have[y.name])):
                    dup.append(y.name)
        clash += [(x, l.mem[i].name) for x in dup]
        mt.append((l.name, l.mem[i].name, s, " ".join(dup)))
    lost = sorted(s for s in need if s not in have and find(s)[0] is None)
    print(f"members pulled in: {len(mt)} with code or data, {len(pulled) - len(mt)} import records and library frames; "
          f"imports beyond retail's table {len(extra)}; defined twice (member and object) {len(clash)}; needed by a member and nowhere defined {len(lost)}")
    for x in extra:
        print("  beyond retail:", *x)
        fails.append("beyond retail: " + x[0])
    for x in clash:
        print("  defined twice:", *x, "(objects " + " ".join(sorted(o for o, _ in have[x[0]])[:4]) + ")")
    twin = {o for s, _ in clash for o, _ in have[s]}
    lib_defs = {y.name for l, i, _ in pulled.values() if i not in l.imp for y in l.mem[i].coff().symbols if y.storage == 2 and (y.section > 0 or y.value)}
    own = collections.defaultdict(set)
    for s, v in have.items():
        for o, _ in v:
            if o in twin:
                own[o].add(s)
    whole = sorted(o for o in twin if own[o] <= lib_defs and int(o, 16) in claim)
    part = sorted(twin - set(whole))
    if twin:
        print(f"  objects the library member replaces completely (leave them out of the link): {' '.join(whole) or 'none'}"
              + (f"; objects that define more than the member or have no library claim: {' '.join(part)}" if part else ""))
    for x in lost:
        print("  still missing:", x, "needed by", " ".join(sorted(need[x])))
    # ---- output
    with open(f"{a.out}/names.tsv", "w", encoding="utf-8") as f:
        f.write("symbol\tclass\tresult\thow_or_reason\tlibrary_member\treadable_uses\tunreadable_uses\tretail\n")
        f.writelines("\t".join(map(str, x)) + "\n" for x in res)
    slots = [x for x in wrong if x[8].startswith("??_7")]
    wrong = [x for x in wrong if not x[8].startswith("??_7")]
    for n, lst in (("wrong_uses", wrong), ("wrong_slots", slots)):
        with open(f"{a.out}/{n}.tsv", "w", encoding="utf-8") as f:
            f.write("symbol\tretail_holds\tobject\trow\tkind\tuse\treloc\ttarget\tplace\n")
            f.writelines("\t".join(x) + "\n" for x in lst)
    at = {int(x[7], 16): x[0] for x in res if x[2] == "resolved" and x[3].startswith("data") and x[7]}
    twins = sorted((at[t], "%08x" % t, s, cls.get(s, "")) for s, u in T.items() if s not in at.values() for t in u if t in at)
    with open(f"{a.out}/data_twins.tsv", "w", encoding="utf-8") as f:
        f.write("library_name\taddress\tother_name\tclass\n")
        f.writelines("\t".join(x) + "\n" for x in twins)
    with open(f"{a.out}/members.tsv", "w", encoding="utf-8") as f:
        f.write("library\tmember\tpulled_for\tdefined_twice\n")
        f.writelines("\t".join(x) + "\n" for x in mt)
    for g, sel in (("c_import", ("c_import",)), ("c_crt_lib", ("c_crt_lib",)), ("other classes", None)):
        r = [x for x in res if (x[1] in sel if sel else x[1] not in SCOPE)]
        print(f"{g}: names {len(r)}, resolved {sum(x[2] == 'resolved' for x in r)}, refused {sum(x[2] == 'refused' for x in r)}; "
              f"resolved without a readable use {sum(x[2] == 'resolved' and not x[5] for x in r)}")
    print(f"readable uses that agree: {sum(x[5] for x in res if x[2] == 'resolved') - len(wrong) - len(slots)}; wrong uses: {len(wrong)}; "
          f"vftable slots that say _purecall where retail has a function: {len(slots)} in {len({(x[2], x[8]) for x in slots})} object tables")
    many = sorted({x[0] for x in wrong + slots})
    print(f"resolved names with a second retail address in some use: {len(many)}: " + ", ".join(f"{s} ({len(T[s])})" for s in many))
    print(f"other unresolved names at the address of a resolved data name: {len(twins)}")
    quiet = sorted(x[0] for x in res if x[2] == "refused" and x[4])
    print(f"refused, but a library defines them, so the linker will not report them: {len(quiet)}: " + " ".join(quiet))
    # ---- the small link
    if a.link:
        syms = {x[0] for x in res if x[2] == "resolved"} | {"__imp_" + recs[k][0][1].symbol for k in recs}
        syms = sorted(syms)
        data = b"\0" * 4 * len(syms)
        ob = implib._coff([(".data", data, [(4 * i, i, 6) for i in range(len(syms))], 0xC0300040)], [(s, 0, 0, 2) for s in syms]
                          + [(s, 1, 0, 2) for s in sorted(by_objs - set(syms))])   # the game's objects are not in this link: stand-ins for what they define
        open(f"{a.out}/probe.obj", "wb").write(ob)
        open(f"{a.out}/probe.rsp", "w").write("\n".join(['"%s"' % wpath(p) for p in [f"{a.out}/probe.obj"] + [l.path for l in libs]]) + "\n")
        env = {k: v for k, v in os.environ.items() if k not in ("LINK", "LIB")}
        cmd = [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/OPT:NOREF", "/OUT:" + wpath(f"{a.out}/probe.dll"), "@" + wpath(f"{a.out}/probe.rsp")]
        if os.path.exists(f"{a.out}/probe.dll"):
            os.unlink(f"{a.out}/probe.dll")
        r = subprocess.run(([os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []) + cmd, capture_output=True, text=True, errors="replace", env=env)
        msg = [x for x in (r.stdout + r.stderr).splitlines() if "LNK" in x]
        print(f"probe link: {len(syms)} names, rc {r.returncode}, {len(msg)} linker messages")
        for x in msg[:20]:
            print("  ", x.strip()[:200])
        if r.returncode or not os.path.exists(f"{a.out}/probe.dll"):
            fails.append("probe link failed")
        else:
            ours = {(d.lower(), n) for d, n in L.PE(f"{a.out}/probe.dll").iat.values()}
            print(f"probe import table: {len(ours)} entries; not in retail {len(ours - set(slot_of))}; retail entries missing {len(set(slot_of) - ours)}")
            fails += [f"probe: {k}" for k in sorted(ours ^ set(slot_of))]
            for x in ("dll", "lib", "exp"):
                if os.path.exists(f"{a.out}/probe.{x}"):
                    os.unlink(f"{a.out}/probe.{x}")
    print("CHECK " + ("FAILED: " + "; ".join(fails[:12]) if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
