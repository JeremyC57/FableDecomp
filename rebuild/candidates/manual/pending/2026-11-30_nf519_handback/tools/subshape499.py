#!/usr/bin/env python3
"""subshape499.py <PRESCREEN.tsv> <out.tsv>: split the pre-screen `shape` holds (rename / other / c_symbol / compiler) into what they are.
  methods_standin   the self's scope is a stand-in alias of the target class (`XMethods`, `X_Retail`, `X_<hex>`): access_fix --alias shape
  template_spelling the target is a template instance (`??$` / `<...>` in the name) and the self spells it as a plain name (`X_float`, `X_<addr>`)
  scope_missing     the target's qualified name ends with the self's (a namespace / outer class missing)
  scope_extra       the self's qualified name ends with the target's (a stand-in namespace / outer class added)
  wrong_class       a free / member self named for ANOTHER class than the target's (identity conflict: a class move or a wrong label; screen miss)
  flatten_renamed   a free `Class_Other` self of the target's class with another member name
  member_renamed    same scope, another member name (identity, R497-1)
  special           operator / ctor / dtor / compiler name / C symbol
  unparsed          anything else"""
import sys, re, csv, collections
rows = list(csv.DictReader(open(sys.argv[1]), delimiter="\t"))
sh = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(sys.argv[1].replace("PRESCREEN.tsv", "shape.tsv")).read().splitlines()[1:]}
def qual(d):
    m = re.search(r"(?:__thiscall|__cdecl|__stdcall|__fastcall) (.*?)\(", d)
    return m.group(1) if m else ""
def split(q):
    out, d, cur, i = [], 0, "", 0
    while i < len(q):
        c = q[i]
        if c == "<": d += 1
        elif c == ">": d -= 1
        if d == 0 and q.startswith("::", i): out.append(cur); cur = ""; i += 2; continue
        cur += c; i += 1
    return out + [cur]
STAND = re.compile(r"(Methods|_Retail|_[0-9a-fA-F]{6,8}|Native)$")
cnt = collections.Counter(); out = []
for r in rows:
    if r["verdict"] != "shape": continue
    s = sh.get(r["target"]); tu, su = (s[7], s[8]) if s and len(s) > 8 else ("", "")
    k = "unparsed"
    if r["shape"] in ("c_symbol", "compiler"): k = "special"
    else:
        qa, qb = split(qual(tu)), split(qual(su))
        meth = re.sub(r"<.*", "", qa[-1]); cls = qa[-2] if len(qa) > 1 else ""; cls0 = re.sub(r"<.*", "", cls)
        sc = qb[-2] if len(qb) > 1 else ""; sm = qb[-1]
        if not qa[0] or not qb[0]: k = "unparsed"
        elif "operator" in qa[-1] or "operator" in sm or qa[-1].startswith("~") or meth == cls0: k = "special"
        elif sc and cls and STAND.search(sc) and STAND.sub("", sc).replace("Methods", "") in (cls0, cls0 + "") or (sc.endswith("Methods") and sc[:-7] == cls0):
            k = "methods_standin"
        elif ("<" in qual(tu) and "<" not in qual(su)) or (qa[-1].count("<") and sm.startswith(meth + "_")):
            k = "template_spelling"
        elif len(qa) > len(qb) and qa[-len(qb):] == qb: k = "scope_missing"
        elif len(qb) > len(qa) and qb[-len(qa):] == qa: k = "scope_extra"
        elif len(qb) == 1 and "_" in sm:
            c2 = sm.split("_")[0]
            k = "flatten_renamed" if c2 == cls0 else "wrong_class"
        elif sc and cls and re.sub(r"<.*", "", sc) != cls0 and qb[:-1] != qa[:-1]: k = "wrong_class"
        elif qb[:-1] == qa[:-1]: k = "member_renamed"
    cnt[k] += 1; out.append((r["target"], r["shape"], k, qual(su)[:90], qual(tu)[:90]))
open(sys.argv[2], "w").write("target\tshape\tsubshape\tself_qual\ttarget_qual\n" + "".join("\t".join(x) + "\n" for x in out))
print(dict(cnt.most_common()))
