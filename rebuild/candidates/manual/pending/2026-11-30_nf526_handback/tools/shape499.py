#!/usr/bin/env python3
"""NF499: classify SCREEN_BE.tsv member_rename targets by the SHAPE of the self respell (old self spelling -> PDB target).
usage: python3 shape499.py <SCREEN_BE.tsv> <out.tsv> [stream ...]   (default stream E)
Shapes (first that applies):
  c_symbol    either side is not a C++ mangled name (`_atexit` / `__onexit`): CRT / C identity, not a member rename
  compiler    either side is a compiler special name (??_H / ??_I / ??_G / ??_E / `$E`): identity / emission, not a member rename
  access      same qualified name, same parameter list: differs only by access / virtual / static / const / return / convention
  retype      same qualified name, other parameter list (R489-3 self-retype route)
  flatten     self is a free `<Class>_<Method>` / `<Method>` fastcall whose first parameter is the class pointer, target is Class::Method
              (flatten_pilot.py route)
  rename      same scope, another member name (identity: a binder spelling is never a name source, R497-1)
  other       anything else (scope differs after demangling, a template argument differs, ...)"""
import sys, re, subprocess, collections
A = sys.argv
streams = set(A[3:]) or {"E"}
rows = [l.split("\t") for l in open(A[1]).read().splitlines()[1:]]
rows = [r for r in rows if r[1] in streams and r[2] == "member_rename"]
syms = sorted({x for r in rows for x in (r[3], r[4]) if x})
und = {}
p = subprocess.run(["llvm-undname"], input="\n".join(syms) + "\n", capture_output=True, text=True)
out = [l for l in p.stdout.split("\n")]
# llvm-undname echoes each input then prints the demangled line and a blank
i = 0
for s in syms:
    while i < len(out) and out[i] != s: i += 1
    und[s] = out[i + 1] if i + 1 < len(out) else ""
    i += 2
ACC = r"(?:(public|protected|private): )?"
def parse(d):
    """-> dict(acc, static, virtual, ret, cc, qual, params, const) from llvm-undname text (best effort)"""
    m = re.match(r"^" + ACC + r"(static )?(virtual )?(.*?)(__thiscall|__cdecl|__stdcall|__fastcall) (.*?)\((.*)\)( const)?( volatile)?$", d)
    if not m:
        m2 = re.match(r"^" + ACC + r"(static )?(virtual )?(__thiscall|__cdecl|__stdcall|__fastcall) (.*?)\((.*)\)( const)?$", d)
        if not m2: return None
        return dict(acc=m2.group(1) or "", static=bool(m2.group(2)), virtual=bool(m2.group(3)), ret="", cc=m2.group(4),
                    qual=m2.group(5).strip(), params=m2.group(6), const=bool(m2.group(7)))
    return dict(acc=m.group(1) or "", static=bool(m.group(2)), virtual=bool(m.group(3)), ret=m.group(4).strip(), cc=m.group(5),
                qual=m.group(6).strip(), params=m.group(7), const=bool(m.group(8)))
def split_qual(q):
    depth, parts, cur = 0, [], ""
    k = 0
    while k < len(q):
        c = q[k]
        if c == "<": depth += 1
        elif c == ">": depth -= 1
        if depth == 0 and q.startswith("::", k): parts.append(cur); cur = ""; k += 2; continue
        cur += c; k += 1
    parts.append(cur); return parts
def shape(t, s):
    if not t.startswith("?") or not s.startswith("?"): return "c_symbol", ""
    if re.match(r"^\?\?_[A-Z]", t) or re.match(r"^\?\?_[A-Z]", s) or s.startswith("?$E") or t.startswith("?$E"): return "compiler", ""
    a, b = parse(und.get(t, "")), parse(und.get(s, ""))
    if not a or not b: return "other", "undname"
    if a["qual"] == b["qual"]:
        if a["params"] == b["params"]:
            d = [k for k in ("acc", "static", "virtual", "ret", "cc", "const") if a[k] != b[k]]
            return "access", ",".join(d)
        return "retype", ("ret," if a["ret"] != b["ret"] else "") + ("const," if a["const"] != b["const"] else "")
    qa, qb = split_qual(a["qual"]), split_qual(b["qual"])
    meth = qa[-1]; cls = qa[-2] if len(qa) > 1 else ""
    if len(qb) == 1 and cls and (qb[0] in (f"{cls}_{meth}", meth) or qb[0].endswith("_" + meth)) and b["cc"] == "__fastcall":
        return "flatten", ""
    if qa[:-1] == qb[:-1]: return "rename", f"{qb[-1]} -> {meth}"
    return "other", f"{b['qual']} -> {a['qual']}"
cnt = collections.Counter(); sub = collections.Counter()
with open(A[2], "w") as o:
    o.write("target\tstream\tshape\tdetail\ttarget_symbol\tself_spelling\tklass\ttarget_und\tself_und\n")
    for r in rows:
        sh, det = shape(r[3], r[4])
        cnt[sh] += 1; sub[(sh, det)] += 1
        o.write("\t".join([r[0], r[1], sh, det, r[3], r[4], r[5] if len(r) > 5 else "", und.get(r[3], ""), und.get(r[4], "")]) + "\n")
print(dict(cnt.most_common()))
for (sh, det), n in sub.most_common(25): print(n, sh, det[:100])
