#!/usr/bin/env python3
"""NF498: readiness screens for streams B (rtti_identified), E (split_fixable T3) and A2 (T2), name-level like the T1 screens.
usage: screen_be.py <rec.json> <T3_AUDIT.tsv> <out.tsv>
Per address, first that applies:
  t3_live        a live (not stale) T3 line names it
  lock / claim   a live lane lock or an open claim
  emits_vtable   (B) the RTTI name is a deleting destructor ??_G / ??_E: the compiler emits it from the vftable TU, so the fix makes a
                 vtable appear (R487-1: land the class move alone, book the flip as T3)
  self_madeup    the self spelling's class / scope is made up (in no PDB set): a class move onto the real class (header port)
  class_move     the self spelling's class is a real class but not the target's class (wrong class: identity / class move)
  binder_madeup  (E) a wrong-spelling caller names a made-up scope / type
  data_target    the target is a vftable / RTTI / data symbol
  member_rename  same class, other member name or signature: the in-place self respell (scripted unit_fix shape)"""
import sys, os, re, json, glob, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
import ns498 as ns
from fam_base import R, t3_mentions, stream_of
rec = json.load(open(A[1])); aud = {int(l.split("\t")[0]): l.split("\t")[3] for l in open(A[2]).read().splitlines()[1:]}
q, men = t3_mentions()
S = os.environ.get("S", "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad")
locks = {d.split("/")[-2] for d in glob.glob(S + "/w22/nflocks/*/owner") if open(d).read().strip() not in ("", "released")}
pdbset = ns.pdb_names(); pdbtypes = set()
for sym in pdbset:
    pdbtypes |= set(re.findall(r"(?:V|U|W4)([A-Za-z_]\w*)@", sym))
    m = re.match(r"^\?{1,2}[^@]*@((?:[A-Za-z_]\w*@)+)@", sym)
    if m: pdbtypes |= set(m.group(1).split("@"))
def scope(sym):
    if sym.startswith("??_") : rest = sym[4:]
    elif sym.startswith("??$"): m = re.match(r"^\?\?\$[^@]*@(?:[^@]*@)*?@(.*)", sym); rest = ""
    elif sym.startswith("??"): rest = sym[3:]
    else:
        m = re.match(r"^\?[^@]*@(.*)$", sym); rest = m.group(1) if m else ""
    m = re.match(r"^((?:[A-Za-z_]\w*@)+)@", rest)
    return [x for x in m.group(1).split("@") if x] if m else []
def madeup_ids(sym):
    ids = set(re.findall(r"(?:V|U|W4)([A-Za-z_]\w*)@", sym)) | set(scope(sym))
    return sorted(i for i in ids if i not in pdbtypes and i not in ("std", "_STL"))
out = []; cnt = collections.defaultdict(collections.Counter)
for t, r in sorted(rec.items()):
    s = stream_of(t, r) if r["status"] in ("rtti_identified", "split_fixable") else ""
    if s not in ("B", "E", "A2"): continue
    target = r["rtti"] if s == "B" else r["pdb_spelling"]
    selfs = r.get("self_leaf") or ""
    live = [i for i, _ in men.get(t, []) if aud.get(i, "live") not in ("stale",)]
    others = [n for n in r.get("names", []) if n != target]
    if live: b = "t3_live"
    elif t in locks: b = "lock"
    elif s == "B" and target[:4] in ("??_G", "??_E"): b = "emits_vtable"
    elif selfs and selfs != target and madeup_ids(selfs) and set(madeup_ids(selfs)) & set(scope(selfs)): b = "self_madeup"
    elif selfs and selfs != target and scope(selfs) and scope(target) and scope(selfs)[0] != scope(target)[0]: b = "class_move"
    elif target.startswith(("??_7", "??_R")) or re.match(r"^\?[^?@][^@]*@(?:[^@]+@)*@[0-4]", target): b = "data_target"
    elif s != "B" and any(madeup_ids(o) for o in others if o != selfs): b = "binder_madeup"
    else: b = "member_rename"
    cnt[s][b] += 1
    out.append((t, s, b, target, selfs, r["klass"]))
with open(A[3], "w") as o:
    o.write("target\tstream\tscreen\ttarget_symbol\tself_spelling\tklass\n")
    for x in out: o.write("\t".join(x) + "\n")
for s in sorted(cnt): print(s, sum(cnt[s].values()), dict(cnt[s].most_common()))
