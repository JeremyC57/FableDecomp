#!/usr/bin/env python3
"""Function-level partition of retail Fable.exe .text, independent of the manifest (owner request 2026-12-04:
"properly separate by functions rather than rows, so we know clearly what is complete and what isn't").

The manifest (rebuild/manifest/functions.tsv) is a list of rows: some rows are not function starts (jump targets,
catch blocks), some functions have no row, and some rows span several functions. This tool finds the functions
from the retail image alone, then lays the landed catalog rows over them as a byte map.

Function starts, by evidence (no manifest or catalog row is used as evidence):
  entry       the PE entry point
  call        target of a `call rel32` in code reached by the descent
  data        pointer in .rdata / .data (vtables, callback tables), excluding C++ EH and SEH tables
  code_ptr    `push imm32` / `mov r/m, imm32` of a .text address in reached code
  tailcall    target of a `jmp` the descent classifies as a tail call
  eh          unwind funclet (FuncInfo unwind map) or __ehhandler thunk (`mov eax, FuncInfo ; jmp`)
  padding     first byte after int3 / filler padding, in bytes no descent reached
  orphan      first unreached non-filler byte with no padding before it (weak)
Bodies come from tools/decomp_pipeline/linux_lane/lane_tools/bounds/extent.py (recursive descent incl. jump tables,
catch blocks, SEH scopes). A candidate start that lies inside another function's reached body is dropped as interior
unless it has call / data / code_ptr evidence; then it is kept and listed as a conflict.

Each unit's span is [start, end of reached code or table) clipped at the next start. Completeness is the share of
the span covered by landed catalog rows (rebuild/oracles/auto-re-candidates.tsv row lengths), split by the
dashboard's own grades (tools/landed_metrics.py compute_sets: genuine vs landed-but-not-genuine).

    python3 tools/function_partition.py [--out DIR] [--commit-dir rebuild/manifest/function_partition]

Writes DIR/FUNCTIONS.tsv (every unit; several MB, not committed) and, into --commit-dir, SUMMARY.md plus the
exception lists (INCOMPLETE, NO_ROW, ROW_NOT_START, CONFLICTS, UNEXPLAINED, CALIBRATION). No retail bytes are written.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import csv
import os
import pickle
import re
import struct
import sys
import time

import numpy as np

csv.field_size_limit(sys.maxsize)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "decomp_pipeline", "linux_lane", "lane_tools", "bounds"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import extent  # noqa: E402

EH_MAGIC = (0x19930520, 0x19930521, 0x19930522)
FILL = (0xCC, 0x90)
STRONG = ("entry", "call", "data", "code_ptr", "eh")


def log(*a):
    print(time.strftime("%H:%M:%S"), *a, file=sys.stderr, flush=True)


class Partition:
    def __init__(self):
        self.E = E = extent.Exe(starts=set())
        self.tlo, self.thi, self.text = E.tlo, E.thi, E.text
        self.n = len(self.text)
        self.raw_call = E.call_src
        self.data_abs = collections.defaultdict(list)
        for t, refs in E.abs_src.items():
            for sec, s in refs:
                if sec != ".text":
                    self.data_abs[t].append((sec, s))
        self.parse_eh()
        self.ev = collections.defaultdict(set)      # start -> evidence kinds

    # ---- C++ EH tables (FuncInfo) and __ehhandler thunks, from the image
    def parse_eh(self):
        E = self.E
        self.catch, self.unwind, self.funcinfo = set(), {}, set()
        for name, v, vs, raw, rs in E.secs:
            if name not in (".rdata", ".data"):
                continue
            b = E.d[raw:raw + rs]
            for o in range(0, len(b) - 20, 4):
                magic = struct.unpack_from("<I", b, o)[0]
                if magic not in EH_MAGIC:
                    continue
                fi = v + o
                maxs, pun, ntry, ptry = struct.unpack_from("<4I", b, o + 4)
                if not (0 <= maxs < 4096 and ntry < 256): continue
                acts = []
                ok = True
                if maxs:
                    for k in range(maxs):
                        e = E.read(pun + 8 * k, 8)
                        if len(e) < 8: ok = False; break
                        to, act = struct.unpack("<iI", e)
                        if act and not (self.tlo <= act < self.thi): ok = False; break
                        if act: acts.append(act)
                if not ok: continue
                hs = []
                for i in range(ntry):
                    e = E.read(ptry + 20 * i, 20)
                    if len(e) < 20: ok = False; break
                    lo, hi, ch, nc, pha = struct.unpack("<iiiiI", e)
                    if not (0 <= nc < 64): ok = False; break
                    for j in range(nc):
                        hb = E.read(pha + 16 * j, 16)
                        if len(hb) == 16:
                            h = struct.unpack("<4I", hb)[3]
                            if self.tlo <= h < self.thi: hs.append(h)
                if not ok: continue
                self.funcinfo.add(fi)
                self.catch.update(hs)
                for a in acts: self.unwind[a] = fi
        # thunks: mov eax, FuncInfo ; jmp rel32
        self.thunk = {}
        t = self.text
        for m in re.finditer(rb"\xb8(....)\xe9", t, re.S):
            fi = struct.unpack("<I", m.group(1))[0]
            if fi in self.funcinfo:
                self.thunk[self.tlo + m.start()] = fi
        self.eh_targets = set(self.catch) | set(self.unwind) | set(self.thunk)
        log("EH: FuncInfo %d, catch blocks %d, unwind funclets %d, thunks %d" %
            (len(self.funcinfo), len(self.catch), len(self.unwind), len(self.thunk)))

    # ---- one descent round over the current start set
    def set_starts(self, S, call_src):
        E = self.E
        E.starts = S; E.sstarts = sorted(S)
        E.call_src = call_src
        E._scans = {}
        E._noreturn()

    def scan_all(self, S):
        E = self.E
        out = {}
        for a in sorted(S):
            r = E._scan(a)
            out[a] = r
        return out

    def reached_refs(self, scans):
        """call targets, tail calls, code pointers and SEH handlers from reached code only."""
        E = self.E
        calls = collections.defaultdict(list); ptrs = collections.defaultdict(list); tails = set(); seh = set()
        for f, r in scans.items():
            for a in r["seen"]:
                ins = E.cache.get(a)
                if not ins: continue
                _, sz, mn, op = ins
                if mn == "call" and op.startswith("0x"):
                    calls[int(op, 16)].append(a)
                elif mn in ("push", "mov"):
                    # the immediate operand only (`push 0x..` / `mov r/m, 0x..`), never a memory address
                    imm = op if mn == "push" else op.rsplit(", ", 1)[-1]
                    if re.fullmatch(r"0x[0-9a-f]+", imm):
                        v = int(imm, 16)
                        if self.tlo <= v < self.thi:
                            ptrs[v].append((f, a, mn))
            for t in r["flags"].get("tailcall", ()):
                if self.tlo <= t < self.thi: tails.add(t)
            for h in r["flags"].get("seh_scope", ()):
                seh.add(h)
            for h in r["flags"].get("eh_continuation", ()):
                seh.add(h)
        return calls, ptrs, tails, seh

    def reached_bitmap(self, scans):
        B = np.zeros(self.n, dtype=np.uint8)
        for f, r in scans.items():
            for a, sz in r["seen"].items():
                B[a - self.tlo:a - self.tlo + sz] = 1
            for v, l in r["tables"]:
                if self.tlo <= v < self.thi:
                    B[v - self.tlo:v - self.tlo + l] = 1
        return B

    def skip_fill(self, o, end):
        t = self.text
        while o < end:
            for f in extent.FILLSEQ:
                if t.startswith(f, o): o += len(f); break
            else:
                return o
        return o

    def padding_candidates(self, B, S, scans):
        """Walk every unreached run that lies outside all reached spans: skip VC7.1 filler (int3, nop and the
        multi-byte lea/mov fillers), take the next byte as a candidate, scan it, mark what it reaches, repeat.
        Tier `padding` when filler or a terminator precedes the candidate, else `orphan`; a candidate that does not
        decode ends the walk of its run (the rest stays unexplained)."""
        E, t, tlo = self.E, self.text, self.tlo
        B = B.copy()
        spans = sorted((f, f + r["extent"]) for f, r in scans.items())
        sst = [s for s, e in spans]
        idx = np.nonzero(B == 0)[0]
        if not len(idx): return {}
        brk = np.nonzero(np.diff(idx) != 1)[0]
        los = np.concatenate(([idx[0]], idx[brk + 1])); his = np.concatenate((idx[brk], [idx[-1]])) + 1
        out = {}
        for lo, hi in zip(los.tolist(), his.tolist()):
            j = bisect.bisect_right(sst, tlo + lo) - 1
            if j >= 0 and tlo + lo < spans[j][1]:
                continue                      # unreached bytes inside a function's own span: dead code, stays in it
            o = lo
            while o < hi:
                o = self.skip_fill(o, hi)
                if o >= hi: break
                va = tlo + o
                if va in S or va in self.bad_cache:
                    break
                r = E._scan(va)
                if r["ninsn"] == 0 or (r["flags"].get("bad_decode") and r["ninsn"] < 2):
                    self.bad_cache.add(va); break
                prev = t[o - 1] if o else 0xCC
                out[va] = "padding" if (prev in FILL or E.after_terminator(va) or o > lo) else "orphan"
                for a, sz in r["seen"].items():
                    if tlo <= a < tlo + self.n: B[a - tlo:a - tlo + sz] = 1
                o2 = o + max(1, r["extent"])
                while o2 < hi and B[o2]: o2 += 1
                o = o2
        return out

    def run(self, max_rounds=40, padding=True):
        E = self.E
        entry = 0x00401067
        seeds = {entry: {"entry"}}
        for t, refs in self.data_abs.items():
            if t in self.eh_targets: continue
            seeds.setdefault(t, set()).add("data")
        for a in self.unwind: seeds.setdefault(a, set()).add("eh")
        for a in self.thunk: seeds.setdefault(a, set()).add("eh")
        self.ev = collections.defaultdict(set, {k: set(v) for k, v in seeds.items()})
        S = set(seeds)
        call_src = self.raw_call
        bad = set()          # candidates that do not decode as code
        self.bad_cache = bad
        dropped = {}         # start -> (container, reason)
        self.conflicts = []
        for rnd in range(max_rounds):
            self.set_starts(S, call_src)
            t0 = time.time()
            scans = self.scan_all(S)
            calls, ptrs, tails, seh = self.reached_refs(scans)
            call_src = collections.defaultdict(list, calls)
            log("round %d: %d starts scanned in %.0fs" % (rnd, len(S), time.time() - t0))
            new = set()
            for t in calls:
                if self.tlo <= t < self.thi:
                    self.ev[t].add("call"); new.add(t)
            for t, refs in ptrs.items():
                if t in self.eh_targets or t in seh: continue
                self.ev[t].add("code_ptr"); new.add(t)
            for t in tails:
                self.ev[t].add("tailcall")
                if t not in dropped: new.add(t)   # a dropped start returns only with call / code_ptr evidence
            for t in list(new):
                if t in dropped and not (self.ev[t] & {"call", "code_ptr"}): new.discard(t)
                elif t in dropped: del dropped[t]
            # interior resolution: a start reached inside another start's body
            owner = {}
            for f, r in scans.items():
                for a in r["seen"]:
                    if a != f: owner.setdefault(a, f)
            covered = self.reached_bitmap({f: r for f, r in scans.items()})
            drop = set()
            for x in S | new:
                ev = self.ev.get(x, set())
                inside = owner.get(x)
                strad = False
                if inside is None and covered[x - self.tlo]:
                    strad = True
                if inside is None and not strad:
                    continue
                if ev & {"entry", "call", "data", "code_ptr"} and not (x in self.catch or x in seh):
                    if inside is not None:
                        self.conflicts.append((x, inside, ",".join(sorted(ev))))
                    continue
                if "eh" in ev and (x in self.unwind or x in self.thunk):
                    continue
                drop.add(x); dropped[x] = (inside, "straddle" if strad else "reached")
            for r in scans.values():
                if r["ninsn"] == 0 or (r["flags"].get("bad_decode") and r["ninsn"] < 2):
                    bad.add(r["start"])
            S2 = (S | new) - drop - bad
            if S2 == S and not padding:
                self.scans, self.S, self.bad, self.dropped, self.seh = scans, S, bad, dropped, seh
                self.conflicts = sorted(set(self.conflicts))
                return
            if S2 == S:
                B = self.reached_bitmap(scans)
                pc = self.padding_candidates(B, S, scans)
                pc = {k: v for k, v in pc.items() if k not in bad and k not in dropped}
                if not pc:
                    self.scans, self.S, self.bad, self.dropped, self.seh = scans, S, bad, dropped, seh
                    self.conflicts = sorted(set(self.conflicts))
                    return
                for k, v in pc.items(): self.ev[k].add(v)
                S2 = S | set(pc)
                log("  + %d padding/orphan candidates" % len(pc))
            else:
                log("  +%d new, -%d interior, -%d undecodable" % (len(S2 - S), len(drop & S), len(bad & S)))
            S = S2
        self.scans, self.S, self.bad, self.dropped, self.seh = scans, S, bad, dropped, seh
        self.conflicts = sorted(set(self.conflicts))
        log("stopped after %d rounds without a fixpoint" % max_rounds)


def kind_of(P, a):
    b = P.text[a - P.tlo:a - P.tlo + 6]
    if b[:2] == b"\xff\x25": return "import_thunk"
    if a in P.unwind: return "eh_funclet"
    if a in P.thunk: return "eh_thunk"
    return "function"


def tier_of(ev):
    if ev & set(STRONG): return "strong"
    if ev & {"tailcall", "padding"}: return "medium"
    return "weak"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.environ.get("PARTITION_OUT", "/tmp/function_partition"))
    ap.add_argument("--commit-dir", default=os.path.join(ROOT, "rebuild", "manifest", "function_partition"))
    ap.add_argument("--sets-cache", default=None, help="pickle of landed_metrics.compute_sets() to reuse")
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True); os.makedirs(a.commit_dir, exist_ok=True)

    # landed sets (the dashboard's own definitions)
    if a.sets_cache and os.path.exists(a.sets_cache):
        sets = pickle.load(open(a.sets_cache, "rb"))
    else:
        import landed_metrics
        sets = landed_metrics.compute_sets()
        if a.sets_cache: pickle.dump(sets, open(a.sets_cache, "wb"))
    catalog, genuine, kinds = sets["catalog"], sets["genuine"], sets["kinds"]

    P = Partition()
    P.run()
    E, tlo, n = P.E, P.tlo, P.n
    S = sorted(P.S)

    # manifest rows and catalog names
    man = {}
    for r in csv.DictReader(open(os.path.join(ROOT, "rebuild/manifest/functions.tsv"), encoding="utf-8-sig"), delimiter="\t"):
        try: man[int(r["address"], 16)] = (r.get("module", ""), r.get("name", ""), r.get("agent_source", ""))
        except ValueError: pass
    catname, catlen_bytes = {}, {}
    for r in csv.DictReader(open(os.path.join(ROOT, "rebuild/oracles/auto-re-candidates.tsv"), encoding="utf-8-sig"), delimiter="\t"):
        x = int(r["address"], 16); catname[x] = r["name"]; catlen_bytes[x] = len(r["bytes"]) // 2
    len_mismatch = [x for x in catlen_bytes if catalog.get("%08x" % x) != catlen_bytes[x]]

    # byte maps: landed genuine / landed other
    G = np.zeros(n, dtype=np.uint8); L = np.zeros(n, dtype=np.uint8)
    for ah, ln in catalog.items():
        x = int(ah, 16) - tlo
        if not (0 <= x < n): continue
        L[x:x + ln] = 1
        if ah in genuine: G[x:x + ln] = 1

    # spans
    units = []
    for i, s in enumerate(S):
        r = P.scans.get(s)
        nxt = S[i + 1] if i + 1 < len(S) else tlo + n
        end_reached = s + (r["extent"] if r else 1)
        end = min(max(end_reached, s + 1), nxt)
        units.append([s, end, nxt, end_reached > nxt])

    # byte accounting
    acct = collections.Counter()
    cls = np.zeros(n, dtype=np.uint8)   # 1 function 2 eh 3 import thunk 4 padding 5 unexplained
    for s, end, nxt, over in units:
        k = kind_of(P, s)
        c = 2 if k.startswith("eh") else 3 if k == "import_thunk" else 1
        cls[s - tlo:end - tlo] = c
        gap = P.text[end - tlo:nxt - tlo]
        if gap:
            isf = np.isin(np.frombuffer(gap, dtype=np.uint8), FILL)
            cls[end - tlo:nxt - tlo] = np.where(isf, 4, 5)
    if S and S[0] > tlo:
        g = np.frombuffer(P.text[:S[0] - tlo], dtype=np.uint8)
        cls[:S[0] - tlo] = np.where(np.isin(g, FILL), 4, 5)
    names = {1: "function code (incl. inline tables)", 2: "EH funclets and __ehhandler thunks", 3: "import thunks",
             4: "padding between units", 5: "unexplained (unreached, not padding)"}
    for c in range(1, 6): acct[names[c]] = int((cls == c).sum())
    assert sum(acct.values()) == n, (sum(acct.values()), n)

    # parent of each EH unit: the function whose prologue pushes the thunk of the same FuncInfo
    fi_parent = {}
    for th, fi in P.thunk.items():
        for sec, src in E.abs_src.get(th, ()):
            if sec == ".text" and P.text[src - 1 - tlo] == 0x68:
                j = bisect.bisect_right(S, src) - 1
                if j >= 0: fi_parent[fi] = S[j]

    # per-unit rows
    starts_set = set(S)
    rows_inside = collections.defaultdict(list)
    for x in man:
        if x in starts_set: continue
        j = bisect.bisect_right(S, x) - 1
        if j >= 0: rows_inside[S[j]].append(x)
    out_rows = []
    stat = collections.Counter(); stat_bytes = collections.Counter()
    for (s, end, nxt, over) in units:
        k = kind_of(P, s)
        ev = P.ev.get(s, set())
        sz = end - s
        g = int(G[s - tlo:end - tlo].sum()); l = int(L[s - tlo:end - tlo].sum())
        if g == sz: st = "COMPLETE"
        elif l == sz: st = "COMPLETE_NONGENUINE"
        elif l: st = "PARTIAL"
        else: st = "MISSING"
        parent = ""
        if k == "eh_funclet": parent = fi_parent.get(P.unwind[s], "")
        elif k == "eh_thunk": parent = fi_parent.get(P.thunk[s], "")
        m = man.get(s)
        nm = (m[0] + "::" + m[1]) if m and m[0] not in ("", "_global") else (m[1] if m else catname.get(s, ""))
        inside = [x for x in rows_inside.get(s, []) if x < end]
        r = P.scans.get(s, {})
        out_rows.append(dict(start="%08x" % s, end="%08x" % end, size=sz, kind=k, tier=tier_of(ev),
                             evidence=",".join(sorted(ev)), status=st, genuine_bytes=g, landed_bytes=l,
                             manifest_row="yes" if m else "no", catalog_len=catalog.get("%08x" % s, ""),
                             rows_inside=" ".join("%08x" % x for x in inside[:8]) + (" ..." if len(inside) > 8 else ""),
                             parent=("%08x" % parent) if parent != "" else "", overruns_next="yes" if over else "",
                             name=nm))
        stat[(k, st)] += 1; stat_bytes[(k, st)] += sz
    cols = list(out_rows[0].keys())
    with open(os.path.join(a.out, "FUNCTIONS.tsv"), "w", encoding="utf-8") as f:
        f.write("\t".join(cols) + "\n")
        for r in out_rows: f.write("\t".join(str(r[c]) for c in cols) + "\n")

    def dump(fn, rows, cols):
        with open(os.path.join(a.commit_dir, fn), "w", encoding="utf-8") as f:
            f.write("\t".join(cols) + "\n")
            for r in rows: f.write("\t".join(str(r[c]) for c in cols) + "\n")

    U = {int(r["start"], 16): r for r in out_rows}
    short = ["start", "end", "size", "kind", "tier", "evidence", "status", "genuine_bytes", "landed_bytes", "manifest_row", "parent", "name"]
    dump("INCOMPLETE.tsv", [r for r in out_rows if r["status"] not in ("COMPLETE",)], short)
    dump("NO_ROW.tsv", [r for r in out_rows if r["manifest_row"] == "no"], short)
    # manifest rows that are not unit starts
    rns = []
    for x in sorted(man):
        if x in starts_set: continue
        j = bisect.bisect_right(S, x) - 1
        host = S[j] if j >= 0 else None
        hr = U.get(host)
        where = "before first unit"
        if not (tlo <= x < tlo + n):
            where = "outside .text"; hr = None
        elif hr:
            hend = int(hr["end"], 16)
            where = ("inside %s %s" % (hr["start"], hr["kind"])) if x < hend else (
                "padding after %s" % hr["start"] if cls[x - tlo] == 4 else "unexplained bytes after %s" % hr["start"])
        why = P.dropped.get(x)
        rns.append(dict(address="%08x" % x, module=man[x][0], name=man[x][1], source=man[x][2],
                        landed="yes" if ("%08x" % x) in catalog else "no", where=where,
                        host_name=hr["name"] if hr else "", host_status=hr["status"] if hr else "",
                        dropped_as=(why[1] if why else ("undecodable" if x in P.bad else ""))))
    dump("ROW_NOT_START.tsv", rns, ["address", "module", "name", "source", "landed", "where", "host_name", "host_status", "dropped_as"])
    dump("CONFLICTS.tsv", [dict(start="%08x" % x, reached_inside="%08x" % f, evidence=e) for x, f, e in P.conflicts],
         ["start", "reached_inside", "evidence"])
    # unexplained regions
    ur = []
    idx = np.nonzero(cls == 5)[0]
    if len(idx):
        brk = np.nonzero(np.diff(idx) != 1)[0]
        lo = np.concatenate(([idx[0]], idx[brk + 1])); hi = np.concatenate((idx[brk], [idx[-1]]))
        for o, p in zip(lo.tolist(), hi.tolist()):
            ur.append(dict(start="%08x" % (tlo + o), size=p - o + 1,
                           landed_bytes=int(L[o:p + 1].sum()), manifest_rows=sum(1 for x in man if tlo + o <= x <= tlo + p)))
    dump("UNEXPLAINED.tsv", ur, ["start", "size", "landed_bytes", "manifest_rows"])
    # calibration: landed rows that start a unit, catalog length vs span
    cal = []; agree = 0; tot = 0
    for r in out_rows:
        if r["catalog_len"] == "": continue
        tot += 1
        cl, sz = int(r["catalog_len"]), int(r["size"])
        nxt_gap = 0
        if cl == sz: agree += 1; continue
        cal.append(dict(start=r["start"], catalog_len=cl, span=sz, diff=cl - sz, kind=r["kind"], status=r["status"], name=r["name"]))
    dump("CALIBRATION.tsv", cal, ["start", "catalog_len", "span", "diff", "kind", "status", "name"])

    # known answers
    def has(x): return x in starts_set
    interior31 = [l.split("\t")[0] for l in open(os.path.join(ROOT, "rebuild/candidates/manual/BOUNDS_FIX.tsv"), encoding="utf-8")
                  if "\tinterior-2026-12-04\t" in l]
    ka = {}
    ka["BOUNDS_FIX MIDSTART/PHANTOM rows found as non-starts"] = None
    bf = list(csv.DictReader(open(os.path.join(ROOT, "rebuild/candidates/manual/BOUNDS_FIX.tsv"), encoding="utf-8"), delimiter="\t"))
    mid = [int(r["address"], 16) for r in bf if r["class"] in ("MIDSTART", "PHANTOM")]
    ka["BOUNDS_FIX MIDSTART/PHANTOM rows found as non-starts"] = "%d of %d" % (sum(1 for x in mid if not has(x)), len(mid))
    gaps = [x for x in range(0x00564D80, 0x00565030) if has(x)] + [x for x in range(0x00A465E0, 0x00A46680) if has(x)]
    ka["starts found in the two hidden-helper gaps (expected 35)"] = str(len(gaps))
    ul = [int(l.split("\t")[0], 16) for l in open(os.path.join(ROOT, "rebuild/candidates/manual/pending/never_attempted/UNLISTED_STARTS.tsv")).readlines()[1:]]
    ka["never_attempted UNLISTED_STARTS found as starts"] = "%d of %d" % (sum(1 for x in ul if has(x)), len(ul))
    ov = [int(r["address"], 16) for r in bf if r["class"] == "OVERLONG" and "several" in r["evidence"]]
    ka["BOUNDS_FIX 'several functions' OVERLONG rows split into >1 unit"] = "%d of %d" % (
        sum(1 for x in ov if x in U and int(U[x]["size"]) < (catalog.get("%08x" % x) or 0)), len(ov))

    # summary
    funcs = [r for r in out_rows if r["kind"] == "function"]
    L_ = []
    w = L_.append
    w("# Function partition of retail Fable.exe .text\n")
    w("Generated by `tools/function_partition.py` from the retail image alone (no manifest or catalog row is used as a start).")
    w("Landed coverage uses the dashboard's own grades (`tools/landed_metrics.py` `compute_sets`). Regenerate; never hand-edit.\n")
    w("## Byte accounting of .text (%d bytes)\n" % n)
    w("| bucket | bytes |\n| --- | ---: |")
    for k, v in acct.items(): w("| %s | %d |" % (k, v))
    w("| **total** | **%d** |\n" % sum(acct.values()))
    w("## Units by kind and status\n")
    w("| kind | status | units | bytes |\n| --- | --- | ---: | ---: |")
    for (k, st), c in sorted(stat.items()): w("| %s | %s | %d | %d |" % (k, st, c, stat_bytes[(k, st)]))
    w("")
    tc = collections.Counter(r["tier"] for r in funcs)
    w("Functions by start evidence tier: " + ", ".join("%s %d" % kv for kv in sorted(tc.items())) + ".\n")
    w("## Against the manifest\n")
    w("- manifest rows: %d; rows at a unit start: %d; rows that are not a unit start: %d (`ROW_NOT_START.tsv`)" % (
        len(man), sum(1 for x in man if x in starts_set), len(rns)))
    w("- units with no manifest row: %d (`NO_ROW.tsv`), of them functions: %d" % (
        sum(1 for r in out_rows if r["manifest_row"] == "no"), sum(1 for r in funcs if r["manifest_row"] == "no")))
    w("- conflicts (start with call/data evidence reached inside another body): %d (`CONFLICTS.tsv`)" % len(P.conflicts))
    w("- catalog rows whose `length` differs from their hex bytes: %d" % len(len_mismatch))
    w("")
    w("## Calibration\n")
    w("- landed rows that start a unit: %d; catalog length equals span: %d (%.2f%%); the rest are in `CALIBRATION.tsv`" % (
        tot, agree, 100.0 * agree / max(tot, 1)))
    for k, v in ka.items(): w("- %s: %s" % (k, v))
    w("")
    open(os.path.join(a.commit_dir, "SUMMARY.md"), "w", encoding="utf-8").write("\n".join(L_) + "\n")
    print("\n".join(L_))


if __name__ == "__main__":
    main()
