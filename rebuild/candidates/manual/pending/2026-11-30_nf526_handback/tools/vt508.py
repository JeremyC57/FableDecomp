#!/usr/bin/env python3
"""vt508.py <obj HEAD> <obj new> <table symbol> <retail vftable va> [...more symbol va pairs]: the R507-2 probe-table gate on a row's own
emitted `??_7X@@6B@` COMDATs. Slot k = relocation at offset 4k of the table's section (the table is the COMDAT's own section). Retail slots
from rebuild/manifest/rtti-vtables-full.tsv; the expected symbol at a retail slot is the tracker's self (work/trk_base0/rec.json self_leaf)
of the slot's function, `__purecall` for 0x00BFEA08. Verdicts per slot HEAD and new: RETAIL (symbol = expected), DIFF, MISSING (table
shorter than retail), EXTRA. A slot relocated to a COFF weak external (class 105, e.g. the `??_E` VC7.1 writes
into a vftable) is read through to its default symbol (`??_E -> ??_G` when the TU has no vector deleting destructor), shown as `E->G`. Prints one line per slot and a table verdict ALL_RETAIL / NOT_RETAIL, plus the slots that changed HEAD v new."""
import sys, os, json, csv, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, W + "/tools"); import nf
oh, on = sys.argv[1:3]; pairs = list(zip(sys.argv[3::2], sys.argv[4::2]))
REC = json.load(open(f"{W}/work/trk_base0/rec.json"))
VT = collections.defaultdict(dict)
for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/manifest/rtti-vtables-full.tsv"), delimiter="\t"):
    VT[r["vtable_va"].lower()][int(r["slot"])] = r["func_va"].lower()
import struct
def weak(obj):
    d = open(obj, 'rb').read(); psym, nsym = struct.unpack_from('<II', d, 8); strt = d[psym + 18 * nsym:]; nm = {}; w = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; naux = d[o + 17]
        nm[i] = (strt[struct.unpack_from('<I', raw, 4)[0]:].split(b'\0', 1)[0] if raw[:4] == b'\0\0\0\0' else raw.rstrip(b'\0')).decode('latin1')
        if d[o + 16] == 105 and naux: w[nm[i]] = struct.unpack_from('<I', d, o + 18)[0]
        i += 1 + naux
    return {k: nm[v] for k, v in w.items()}
def table(obj, sym):
    WK = weak(obj)
    secs, sl = nf.coff(obj)
    for i, nm, v, sec, t, scl in sl:
        if nm == sym and sec > 0:
            s = secs[sec - 1]; n = (len(s["data"]) - v) // 4
            rel = {off - v: s2 for off, s2, typ in s["rel"]}
            return [WK.get(rel.get(4 * k), rel.get(4 * k, "<none>")) for k in range(n)]
    return None
def exp(fva):
    if fva == "00bfea08": return "__purecall"
    return (REC.get(fva) or {}).get("self_leaf") or "?"
ok_all = True
for sym, va in pairs:
    va = va.lower(); rs = VT[va]; th, tn = table(oh, sym), table(on, sym)
    print(f"# {sym} retail {va} slots {len(rs)} HEAD {len(th) if th else 'absent'} new {len(tn) if tn else 'absent'}")
    for k in range(max(len(rs), len(th or []), len(tn or []))):
        e = exp(rs[k]) if k in rs else None
        def v(t):
            if t is None or k >= len(t): return "MISSING" if e else "-"
            if e is None: return "EXTRA"
            return "RETAIL" if t[k] == e else "DIFF"
        vh, vn = v(th), v(tn)
        if vn != "RETAIL": ok_all = False
        print(f"slot {k}\tretail {rs.get(k, '-')}\texpected {e}\tHEAD {th[k] if th and k < len(th) else '-'} {vh}\tnew {tn[k] if tn and k < len(tn) else '-'} {vn}\t{'CHANGED' if (th or [None]*99)[k:k+1] != (tn or [None]*99)[k:k+1] else ''}")
print("ALL_RETAIL" if ok_all else "NOT_RETAIL")
