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
  code_ptr    `push imm32` / `mov r/m, imm32` / `test r32, imm32` of a .text address in reached code (the last is
              boost::scoped_ptr's safe-bool: `neg r ; sbb r,r ; test r, offset get`)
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

    def plausible_data_target(self, t, refs):
        """A dword in .rdata/.data whose value falls in .text is taken as a code pointer only when its target has
        a function-start shape: not int3/nop, and right after padding or a terminator (ret, ret n, jmp). Vtable and
        callback targets always are. Text in data (ASCII "ade\\0" = 0x00656461, UTF-16 "Aa" = 0x00610041) and flags
        such as 0x01000000 that fall in the .text range are not: 2,076 such values once split landed functions."""
        if self.text[t - self.tlo] in FILL: return False
        return self.text[t - self.tlo - 1] in FILL or self.E.after_terminator(t)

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
                elif mn in ("push", "mov") or (mn == "test" and re.match(r"e[a-z]{2}, ", op)):
                    # the immediate operand only (`push 0x..` / `mov r/m, 0x..` / `test r32, 0x..`), never a memory address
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

    def edges(self):
        """f -> set of unit starts f references (call, tail call, validated code pointer) in the final scans."""
        E, S = self.E, self.S
        out = {}
        for f, r in self.scans.items():
            tg = set()
            for a in r["seen"]:
                ins = E.cache.get(a)
                if not ins: continue
                _, sz, mn, op = ins
                imm = op if mn in ("call", "push") else (op.rsplit(", ", 1)[-1] if mn in ("mov", "test") else "")
                if (mn in ("call", "push", "mov") or (mn == "test" and re.match(r"e[a-z]{2}, ", op))) and re.fullmatch(r"0x[0-9a-f]+", imm):
                    v = int(imm, 16)
                    if v in S and v != f: tg.add(v)
            for v in r["flags"].get("tailcall", ()):
                if v in S and v != f: tg.add(v)
            out[f] = tg
        return out

    def roots(self):
        """entry, plausible data pointers (vtables, callback tables), EH funclets and thunks."""
        R = {0x00401067} & self.S
        # a data dword naming a start is a root when the target has a start shape, or when the dword sits in a table
        # (a neighbouring dword also points into .text): vtable slots whose target follows `ret n` (byte 00) or an
        # inline table fail the shape test but are real roots (CFrontendGameComponent::Run 0x00496CF0)
        tab = {s for refs in self.data_abs.values() for _, s in refs}
        for t, refs in self.data_abs.items():
            if t in self.S and t not in self.eh_targets and (
                    self.plausible_data_target(t, refs) or any(s - 4 in tab or s + 4 in tab for _, s in refs)):
                R.add(t)
        R |= (set(self.unwind) | set(self.thunk)) & self.S
        return R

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
            if t in self.eh_targets or not self.plausible_data_target(t, refs): continue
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
                b = self.text[t - self.tlo]
                if b in FILL or not (self.text[t - self.tlo - 1] in FILL or E.after_terminator(t)):
                    continue                  # an immediate that is a flag/count, not a code address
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
            insn_starts = set()
            for r in scans.values(): insn_starts.update(r["seen"])
            drop = set()
            for x in S | new:
                ev = self.ev.get(x, set())
                inside = owner.get(x)
                strad = False
                if inside is None and covered[x - self.tlo] and x not in insn_starts:
                    strad = True              # mid-instruction of some other scan (its own first insn is a start)
                if inside is None and not strad:
                    continue
                if strad and x not in self.unwind and x not in self.thunk:
                    drop.add(x); dropped[x] = (None, "straddle"); continue   # mid-instruction: never a start
                if ev & {"entry", "call", "data", "code_ptr"} and not (x in self.catch or x in seh):
                    if inside is not None:
                        self.conflicts.append((x, inside, ",".join(sorted(ev))))
                    continue
                if "eh" in ev and (x in self.unwind or x in self.thunk):
                    continue
                drop.add(x); dropped[x] = (inside, "straddle" if strad else "reached")
            for r in scans.values():
                if r["ninsn"] == 0 or (r["flags"].get("bad_decode") and r["ninsn"] < 2) or self.text[r["start"] - self.tlo] == 0xCC:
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

    ed = P.edges(); roots = P.roots()
    pickle.dump(dict(S=S, units=units, cls=cls, out_rows=out_rows, edges=ed, roots=roots, conflicts=P.conflicts,
                     dropped=P.dropped, bad=P.bad, man=man, catalog=catalog, genuine=genuine, tlo=tlo, n=n,
                     unwind=P.unwind, thunk=P.thunk, fi_parent=fi_parent, ev=dict(P.ev)),
                open(os.path.join(a.out, "state.pkl"), "wb"))
    report(a, P, S, units, cls, out_rows, ed, roots, man, catalog, L, acct, len_mismatch)


def runs_of(mask):
    idx = np.nonzero(mask)[0]
    if not len(idx): return []
    brk = np.nonzero(np.diff(idx) != 1)[0]
    lo = np.concatenate(([idx[0]], idx[brk + 1])); hi = np.concatenate((idx[brk], [idx[-1]])) + 1
    return list(zip(lo.tolist(), hi.tolist()))


def report(a, P, S, units, cls, out_rows, ed, roots, man, catalog, L, acct, len_mismatch):
    import hashlib
    tlo, n, text = P.tlo, P.n, P.text
    U = {int(r["start"], 16): r for r in out_rows}
    starts_set = set(S)

    # referenced = reachable from the roots (entry, plausible data pointers, EH units) over call / tail-call /
    # code-pointer edges of the final scans; everything else was found only by the padding walk (or is reached
    # only from such code)
    ref = set(roots); stack = list(roots)
    while stack:
        f = stack.pop()
        for g in ed.get(f, ()):
            if g not in ref: ref.add(g); stack.append(g)
    for r in out_rows:
        r["referenced"] = "yes" if int(r["start"], 16) in ref else "no"
    # EH units take their parent's status (they are emitted by the parent's translation unit)
    for r in out_rows:
        if r["kind"] in ("eh_funclet", "eh_thunk") and r["parent"]:
            pr = U.get(int(r["parent"], 16))
            r["parent_status"] = pr["status"] if pr else ""
        else:
            r["parent_status"] = ""

    # second sources for unlisted functions
    gaps = []
    for g in csv.DictReader(open(os.path.join(ROOT, "rebuild/manifest/manifest-gaps.tsv"), encoding="utf-8"), delimiter="\t"):
        try: x = int(g["gap_addr"], 16); gaps.append((x, x + int(g["gap_len"])))
        except (KeyError, ValueError): pass
    gaps.sort(); ga = [x for x, _ in gaps]
    labels = set()
    import glob
    for p in glob.glob(os.path.join(ROOT, "ghidra_out", "labels_*.tsv")):
        for line in open(p, encoding="utf-8", errors="replace"):
            try: labels.add(int(line.split("\t", 1)[0], 16))
            except ValueError: pass

    def ingap(x):
        j = bisect.bisect_right(ga, x) - 1
        return j >= 0 and gaps[j][0] <= x < gaps[j][1]

    # byte-identical landed twin (same retail bytes as a COMPLETE function)
    def body(r):
        s = int(r["start"], 16); return text[s - tlo:s - tlo + int(r["size"])]
    twin = {}
    for r in out_rows:
        if r["kind"] == "function" and r["status"] == "COMPLETE":
            twin.setdefault(hashlib.md5(body(r)).digest(), r["start"])

    def dump(fn, rows, cols):
        with open(os.path.join(a.commit_dir, fn), "w", encoding="utf-8") as f:
            f.write("\t".join(cols) + "\n")
            for r in rows: f.write("\t".join(str(r.get(c, "")) for c in cols) + "\n")

    funcs = [r for r in out_rows if r["kind"] == "function"]
    # 1. referenced functions that are not complete: the list that matters for a working game
    inc_ref = []
    for r in funcs:
        if r["referenced"] == "yes" and r["status"] != "COMPLETE":
            x = int(r["start"], 16)
            r2 = dict(r); r2["in_manifest_gaps"] = "yes" if ingap(x) else ""; r2["in_ghidra_labels"] = "yes" if x in labels else ""
            inc_ref.append(r2)
    dump("REFERENCED_INCOMPLETE.tsv", inc_ref, ["start", "size", "status", "evidence", "manifest_row", "in_manifest_gaps",
                                                "in_ghidra_labels", "genuine_bytes", "landed_bytes", "name"])
    # 2. unreferenced functions that are not complete, sharded (compact)
    inc_un = []
    for r in funcs:
        if r["referenced"] == "no" and r["status"] != "COMPLETE":
            inc_un.append(dict(start=r["start"], size=r["size"], status=r["status"], manifest_row=r["manifest_row"],
                               identical_to_landed=twin.get(hashlib.md5(body(r)).digest(), "")))
    for old in [f for f in os.listdir(a.commit_dir) if f.startswith("UNREFERENCED_INCOMPLETE_")]:
        os.remove(os.path.join(a.commit_dir, old))
    shard, cur, size_ = 0, [], 0
    ucols = ["start", "size", "status", "manifest_row", "identical_to_landed"]
    for r in inc_un:
        line = sum(len(str(r[c])) + 1 for c in ucols)
        if size_ + line > 380_000:
            dump("UNREFERENCED_INCOMPLETE_%02d.tsv" % shard, cur, ucols); shard += 1; cur, size_ = [], 0
        cur.append(r); size_ += line
    if cur: dump("UNREFERENCED_INCOMPLETE_%02d.tsv" % shard, cur, ucols); shard += 1
    # 3. manifest rows that are not unit starts
    rns = []
    for x in sorted(man):
        if x in starts_set: continue
        j = bisect.bisect_right(S, x) - 1
        hr = U.get(S[j]) if j >= 0 else None
        if not (tlo <= x < tlo + n): where = "outside .text"; hr = None
        elif hr is None: where = "before first unit"
        else:
            where = ("inside %s (%s)" % (hr["start"], hr["kind"])) if x < int(hr["end"], 16) else (
                "padding after %s" % hr["start"] if cls[x - tlo] == 4 else "unexplained bytes after %s" % hr["start"])
        why = P.dropped.get(x)
        rns.append(dict(address="%08x" % x, module=man[x][0], name=man[x][1], source=man[x][2],
                        landed="yes" if ("%08x" % x) in catalog else "no", where=where,
                        host_name=hr["name"] if hr else "", host_status=hr["status"] if hr else "",
                        dropped_as=(why[1] if why else ("undecodable" if x in P.bad else ""))))
    dump("ROW_NOT_START.tsv", rns, ["address", "module", "name", "source", "landed", "where", "host_name", "host_status", "dropped_as"])
    dump("CONFLICTS.tsv", [dict(start="%08x" % x, reached_inside="%08x" % f, evidence=e) for x, f, e in P.conflicts],
         ["start", "reached_inside", "evidence"])
    # 4. error bar: unit starts strictly inside a landed row that is itself a unit start (a landed row is one
    #    compiled function matched over its whole length, so each is a false split or a real multi-function row)
    rows = sorted((int(k, 16), l) for k, l in catalog.items()); ra = [x for x, _ in rows]
    inside = []
    for r in funcs:
        x = int(r["start"], 16); j = bisect.bisect_right(ra, x) - 1
        while j >= 0 and rows[j][0] + rows[j][1] > x:
            if rows[j][0] < x and rows[j][0] in U:
                inside.append(dict(start=r["start"], tier=r["tier"], evidence=r["evidence"], landed_row="%08x" % rows[j][0],
                                   row_len=rows[j][1], row_name=U[rows[j][0]]["name"])); break
            j -= 1
    dump("STARTS_INSIDE_LANDED.tsv", inside, ["start", "tier", "evidence", "landed_row", "row_len", "row_name"])
    # 5. calibration and unexplained bytes
    cal = []; agree = tot = 0
    for r in out_rows:
        if r["catalog_len"] == "": continue
        tot += 1; cl, sz = int(r["catalog_len"]), int(r["size"])
        if cl == sz: agree += 1; continue
        cal.append(dict(start=r["start"], catalog_len=cl, span=sz, diff=cl - sz, kind=r["kind"], status=r["status"], name=r["name"]))
    dump("CALIBRATION.tsv", cal, ["start", "catalog_len", "span", "diff", "kind", "status", "name"])
    ur = [dict(start="%08x" % (tlo + lo), size=hi - lo, landed_bytes=int(L[lo:hi].sum())) for lo, hi in runs_of(cls == 5)]
    dump("UNEXPLAINED.tsv", ur, ["start", "size", "landed_bytes"])
    pad = runs_of(cls == 4)
    for old in ("INCOMPLETE.tsv", "NO_ROW.tsv"):
        if os.path.exists(os.path.join(a.commit_dir, old)): os.remove(os.path.join(a.commit_dir, old))

    # known answers
    bf = list(csv.DictReader(open(os.path.join(ROOT, "rebuild/candidates/manual/BOUNDS_FIX.tsv"), encoding="utf-8"), delimiter="\t"))
    ka = []
    mid = [int(r["address"], 16) for r in bf if r["class"] in ("MIDSTART", "PHANTOM")]
    ka.append(("BOUNDS_FIX MIDSTART/PHANTOM rows found as non-starts", "%d of %d" % (sum(1 for x in mid if x not in starts_set), len(mid))))
    hid = [x for x in S if 0x00564D80 <= x < 0x00565030 or 0x00A465E0 <= x < 0x00A46680]
    ka.append(("starts in the two hidden-helper gaps found 2026-12-04 (expected 35)", str(len(hid))))
    ul = [int(l.split("\t")[0], 16) for l in open(os.path.join(ROOT, "rebuild/candidates/manual/pending/never_attempted/UNLISTED_STARTS.tsv")).readlines()[1:]]
    ka.append(("never_attempted UNLISTED_STARTS found as starts", "%d of %d" % (sum(1 for x in ul if x in starts_set), len(ul))))
    ov = [(int(r["address"], 16), int(r["length"])) for r in bf if r["class"] == "OVERLONG" and "several" in r["evidence"]]
    ka.append(("BOUNDS_FIX 'several functions' OVERLONG rows: more than one unit inside the original row length",
               "%d of %d" % (sum(1 for x, l in ov if sum(1 for s in S if x <= s < x + l) > 1), len(ov))))

    # summary
    def tab(rows_):
        c = collections.Counter(); b = collections.Counter()
        for r in rows_: c[r["status"]] += 1; b[r["status"]] += int(r["size"])
        return c, b
    L_ = []; w = L_.append
    w("# Function partition of retail Fable.exe .text\n")
    w("Generated by `tools/function_partition.py` from the retail image alone: no manifest or catalog row is used as a start.")
    w("Landed coverage uses the dashboard's own grades (`tools/landed_metrics.py` `compute_sets`). Regenerate; never hand-edit.")
    w("The dashboard, manifest and catalog are not changed by this tool.\n")
    w("## Functions\n")
    w("**Referenced** = reachable from the entry point, a code pointer in data (vtables, callback tables) or the EH tables, over")
    w("calls, tail calls and code pointers. **Unreferenced** = found only by walking the bytes after padding (or reached only from")
    w("such code): the linker kept them although nothing points at them (the image carries a CodeView PDB record, so it was")
    w("linked with /DEBUG; /OPT:NOREF and no identical-COMDAT folding fit, a hypothesis).\n")
    w("| population | status | functions | bytes |\n| --- | --- | ---: | ---: |")
    for pop, rr in (("referenced", [r for r in funcs if r["referenced"] == "yes"]), ("unreferenced", [r for r in funcs if r["referenced"] == "no"])):
        c, b = tab(rr)
        for st in ("COMPLETE", "COMPLETE_NONGENUINE", "PARTIAL", "MISSING"):
            if c[st]: w("| %s | %s | %d | %d |" % (pop, st, c[st], b[st]))
        w("| %s | **all** | **%d** | **%d** |" % (pop, sum(c.values()), sum(b.values())))
        w("| %s | complete | %d (%.1f%%) | %d (%.1f%%) |" % (pop, c["COMPLETE"], 100.0 * c["COMPLETE"] / max(sum(c.values()), 1),
                                                            b["COMPLETE"], 100.0 * b["COMPLETE"] / max(sum(b.values()), 1)))
    c, b = tab(funcs)
    w("| all | complete | %d (%.1f%%) | %d (%.1f%%) |" % (c["COMPLETE"], 100.0 * c["COMPLETE"] / len(funcs),
                                                        b["COMPLETE"], 100.0 * b["COMPLETE"] / max(sum(b.values()), 1)))
    w("")
    twins = sum(1 for r in inc_un if r["identical_to_landed"])
    w("- Unreferenced incomplete functions byte-identical to a landed function: %d of %d (same bytes, not necessarily the" % (twins, len(inc_un)))
    w("  same source function). Listed in `UNREFERENCED_INCOMPLETE_*.tsv` (%d shards)." % shard)
    rm = [r for r in inc_ref]
    w("- Referenced incomplete functions: %d (`REFERENCED_INCOMPLETE.tsv`). With a manifest row: %d. Without one: %d, of which"
      % (len(rm), sum(1 for r in rm if r["manifest_row"] == "yes"), sum(1 for r in rm if r["manifest_row"] == "no")))
    w("  %d are in `manifest-gaps.tsv` or a Ghidra labels file (second source) and %d are found only by this scan." % (
        sum(1 for r in rm if r["manifest_row"] == "no" and (r["in_manifest_gaps"] or r["in_ghidra_labels"])),
        sum(1 for r in rm if r["manifest_row"] == "no" and not (r["in_manifest_gaps"] or r["in_ghidra_labels"]))))
    oth = collections.Counter((r["kind"], r["status"]) for r in out_rows if r["kind"] != "function")
    thp = collections.Counter(r["parent_status"] or "no parent found" for r in out_rows if r["kind"] == "eh_thunk")
    th_un = sum(1 for r in out_rows if r["kind"] == "eh_thunk" and r["status"] != "COMPLETE")
    w("- Other units (own bytes): " + "; ".join("%s %s %d" % (k, s, v) for (k, s), v in sorted(oth.items())) + ".")
    w("- EH thunks (10 bytes, `mov eax, FuncInfo ; jmp __CxxFrameHandler`, emitted with their parent): %d are covered by no" % th_un)
    w("  landed row, so those bytes are verified by nothing; by parent status: " +
      "; ".join("%s %d" % kv for kv in sorted(thp.items())) + ". Incomplete non-function units: `OTHER_INCOMPLETE.tsv`.\n")
    dump("OTHER_INCOMPLETE.tsv", [r for r in out_rows if r["kind"] != "function" and r["status"] != "COMPLETE"],
         ["start", "size", "kind", "status", "parent", "parent_status", "name"])
    w("## Byte accounting of .text (%d bytes)\n" % n)
    w("| bucket | bytes |\n| --- | ---: |")
    for k, v in acct.items(): w("| %s | %d |" % (k, v))
    w("| **total** | **%d** |\n" % sum(acct.values()))
    big = sorted([(hi - lo, lo) for lo, hi in pad if hi - lo >= 256], reverse=True)
    w("Padding: %d bytes in %d alignment runs of 15 bytes or less; %s." % (
        sum(hi - lo for lo, hi in pad if hi - lo <= 15), sum(1 for lo, hi in pad if hi - lo <= 15),
        ", ".join("%d bytes of int3 at 0x%08X" % (s, tlo + lo) for s, lo in big)))
    w("Unexplained: %d bytes in %d runs (`UNEXPLAINED.tsv`); %d of them are covered by landed rows (code the scan did not reach,"
      % (sum(r["size"] for r in ur), len(ur), sum(r["landed_bytes"] for r in ur)))
    w("mostly hand-written MMX / table code); the rest is data kept in .text.\n")
    w("## Against the manifest\n")
    w("- manifest rows: %d; at a unit start: %d; not a unit start: %d (`ROW_NOT_START.tsv`)" % (
        len(man), sum(1 for x in man if x in starts_set), len(rns)))
    w("- functions with no manifest row: %d (referenced %d, unreferenced %d)" % (
        sum(1 for r in funcs if r["manifest_row"] == "no"), sum(1 for r in funcs if r["manifest_row"] == "no" and r["referenced"] == "yes"),
        sum(1 for r in funcs if r["manifest_row"] == "no" and r["referenced"] == "no")))
    w("- catalog rows whose `length` differs from their hex bytes: %d\n" % len(len_mismatch))
    w("## Calibration (error bar)\n")
    w("- landed rows that start a unit: %d; catalog length equals the scanned span: %d (%.2f%%); the rest in `CALIBRATION.tsv`" % (
        tot, agree, 100.0 * agree / max(tot, 1)))
    ti = collections.Counter(r["tier"] for r in inside)
    w("- unit starts strictly inside a landed row (false splits or real multi-function rows): %d (%s) of %d functions (`STARTS_INSIDE_LANDED.tsv`)"
      % (len(inside), ", ".join("%s %d" % kv for kv in sorted(ti.items())), len(funcs)))
    w("- conflicts (a start with call / data evidence reached inside another body): %d (`CONFLICTS.tsv`)" % len(P.conflicts))
    dnr = [r for r in funcs if r["referenced"] == "no" and int(r["start"], 16) in P.data_abs]
    w("- unreferenced functions whose address is still a dword in .rdata/.data (not taken as a root): %d (%d bytes)" % (
        len(dnr), sum(int(r["size"]) for r in dnr)))
    for k, v in ka: w("- %s: %s" % (k, v))
    w("")
    open(os.path.join(a.commit_dir, "SUMMARY.md"), "w", encoding="utf-8").write("\n".join(L_) + "\n")
    print("\n".join(L_))
    with open(os.path.join(a.out, "FUNCTIONS.tsv"), "w", encoding="utf-8") as f:
        cols = list(out_rows[0].keys())
        f.write("\t".join(cols) + "\n")
        for r in out_rows: f.write("\t".join(str(r.get(c, "")) for c in cols) + "\n")


if __name__ == "__main__":
    main()
