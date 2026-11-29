#!/usr/bin/env python3
"""eclose501.py <xr tag> <pre rec.json> <dry rec.json> <out.tsv>: the R498-2 verdict per `_$E<n>` row computed from the row's FULL compiled
leaf (not from the one-witness table), against the tracker's verdict on the dry run.
  own_done  = the leaf binds >= 1 datum (a data-symbol relocation) and every one sits at an address that is agree_pdb in the DRY run under
              exactly that spelling (norm / ?A0x merged);
  trk_done  = the dry tracker reports the row agree_std (R498-2 done).
  verdict: true_close (own and trk), false_close (trk only: the tracker sees fewer datums than the leaf binds; hold its lines),
           missed (own only), open (neither); leaf class: datum / thunk_only (only `_$E<n>` + `_atexit`) / no_datum_other.
"""
import json, re, sys, collections
sys.path.insert(0, __file__.rsplit("/", 1)[0])
import witness501 as W
xr = W.load_xr(sys.argv[1]); pre = json.load(open(sys.argv[2])); dry = json.load(open(sys.argv[3]))
sf = W.selfs(dry); out = []; c = collections.Counter()
for a, j in sorted(xr.items()):
    ps = j.get("pairs", [])
    ds = [(s, t) for _, _, s, t in ps if W.DATA_SYM.match(s) and t != a]
    if ds: lc = "datum"
    elif ps and all(W.E_THUNK.match(s) or s == "_atexit" for _, _, s, _ in ps): lc = "thunk_only"
    else: lc = "no_datum_other"
    bad = [(s, t, dry.get(t, {}).get("status", "-")) for s, t in ds
           if not (dry.get(t, {}).get("status") == "agree_pdb" and W.normsym(s) == W.normsym(sf.get(t, ("", ""))[0]))]
    own = bool(ds) and not bad
    trk = dry.get(a, {}).get("status") == "agree_std"
    v = "true_close" if own and trk else "false_close" if trk else "missed" if own else "open"
    was = pre.get(a, {}).get("status", "-")
    c[(lc, v)] += 1
    out.append((a, j["status"], lc, v, was, dry.get(a, {}).get("status", "-"), str(len(ds)), ",".join(sorted({st for _, _, st in bad})),
                ";".join("%s=%s:%s" % (t, s[:60], st) for s, t, st in bad)[:600]))
with open(sys.argv[4], "w") as o:
    o.write("addr\tgrade\tleaf_class\tverdict\tstatus_pre\tstatus_dry\tn_datums\tblocking_status\tdatums_not_agree\n")
    for x in out: o.write("\t".join(x) + "\n")
for k, v in sorted(c.items()): print(k, v)
