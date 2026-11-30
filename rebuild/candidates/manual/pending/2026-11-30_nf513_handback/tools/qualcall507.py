#!/usr/bin/env python3
"""qualcall507.py (NF507, F506-1 / F505-4): the qualified-call screen for a caller-model Q -> U edit. A caller may declare the base member
`virtual` in its local model only when EVERY call of that member in the caller's text is qualified by the base class (`Base::meth(...)`,
optionally namespace-qualified): VC7.1 compiles a qualified call as a direct call whether or not the member is virtual, so the bytes
cannot move. Any other use (`meth(...)` bare, `->meth(`, `.meth(`, `this->meth(`, a qualified call through another class) is a refusal:
it would become a dispatch. Declarations at class-body level and out-of-line definitions (`T X::meth(...) [const] {`) are not calls.
screen(src, cls, meth) -> (ok, calls, refusals). `python3 qualcall507.py --selftest <row.cpp> <cls> <meth>` runs the planted control:
the row as is must pass, and each planted variant (the first qualified call made bare / `this->` / `p->`) must be refused."""
import re, sys
def strip(src):
    """comments and string / char literals blanked to spaces (offsets kept)"""
    out, i, n = list(src), 0, len(src)
    while i < n:
        c = src[i]
        if src.startswith("//", i):
            j = src.find("\n", i); j = n if j < 0 else j
            for k in range(i, j): out[k] = " "
            i = j
        elif src.startswith("/*", i):
            j = src.find("*/", i + 2); j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n": out[k] = " "
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            for k in range(i + 1, min(j, n)): out[k] = " "
            i = j + 1
        else: i += 1
    return "".join(out)
def class_levels(t):
    """set of brace depths positions: returns a list `decl[i]` = True when offset i is at the top level of a class / struct body"""
    decl = [False] * (len(t) + 1); stack = []   # stack of 'C' (class body) / 'B' (other block)
    for m in re.finditer(r'\b(?:class|struct|union)\s+[\w:]+[^;{()]*\{|[{}]', t):
        pass
    i = 0; heads = {m.end() - 1 for m in re.finditer(r'\b(?:class|struct|union)(?:\s+[\w:]+)?\s*(?::[^;{()]*)?\{', t)}
    for i, ch in enumerate(t):
        if ch == "{": stack.append("C" if i in heads else "B")
        elif ch == "}" and stack: stack.pop()
        decl[i] = bool(stack) and stack[-1] == "C"
    return decl
def screen(src, cls, meth):
    t = strip(src); decl = class_levels(t); calls, bad = [], []
    for m in re.finditer(r'(?<![\w~])' + re.escape(meth) + r'\s*\(', t):
        s = m.start(); line = src.count("\n", 0, s) + 1
        # matching close paren, then what follows
        k = t.index("(", s) + 1; d = 1
        while d and k < len(t):
            d += {"(": 1, ")": -1}.get(t[k], 0); k += 1
        after = t[k:k + 80]
        is_def = re.match(r'\s*(?:const\s*)?(?:throw\s*\([^)]*\)\s*)?\{', after) is not None
        q = re.search(r'((?:\w+\s*::\s*)+)$', t[max(0, s - 200):s])
        quals = [x.strip() for x in q.group(1).split("::") if x.strip()] if q else []
        pre = t[max(0, s - 200):s - (len(q.group(1)) if q else 0)].rstrip()
        if decl[s] and not quals:
            continue                                   # a declaration (or inline definition) at class-body level
        if is_def and quals:
            continue                                   # an out-of-line definition X::meth(...) {
        if is_def and not quals and re.search(r'\b(?:void|bool|int|long|float|char|short|unsigned|double|\w+\s*[*&])\s*$', pre):
            continue                                   # a free function of that name (not a member call)
        if quals and quals[-1] == cls and not pre.endswith(("->", ".")):
            calls.append((line, "::".join(quals) + "::" + meth)); continue
        bad.append((line, ("::".join(quals) + "::" if quals else "") + meth + ("  [after " + pre[-6:].strip() + "]" if pre.endswith(("->", ".")) else "")))
    return (not bad and bool(calls)), calls, bad
if __name__ == "__main__":
    if sys.argv[1] == "--selftest":
        p, cls, meth = sys.argv[2:5]; src = open(p, encoding="utf-8", errors="replace").read()
        ok, c, b = screen(src, cls, meth); print("ROW", "PASS" if ok else "REFUSE", c, b)
        res = [ok]
        m = re.search(r'(?:\w+\s*::\s*)*' + re.escape(cls) + r'\s*::\s*' + re.escape(meth) + r'\s*\((?![^{;]*\)\s*(?:const\s*)?\{)', src)
        pos = None
        for mm in re.finditer(r'(?:\w+\s*::\s*)*' + re.escape(cls) + r'\s*::\s*' + re.escape(meth) + r'\s*\(', src):
            ok2, c2, _ = screen(src[:mm.start()] + "\x00" * 0 + src[mm.start():], cls, meth)
            line = src.count("\n", 0, mm.start()) + 1
            if any(l == line for l, _ in c): pos = mm; break
        for tag, rep in (("bare", meth + "("), ("this->", "this->" + meth + "("), ("p->", "((" + cls + "*)this)->" + meth + "(")):
            planted = src[:pos.start()] + rep + src[pos.end():]
            ok2, c2, b2 = screen(planted, cls, meth); print("PLANT", tag, "REFUSE" if not ok2 else "PASS(!)", b2)
            res.append(not ok2)
        print("SELFTEST", "OK" if all(res) else "FAIL")
    else:
        ok, c, b = screen(open(sys.argv[1], encoding="utf-8", errors="replace").read(), sys.argv[2], sys.argv[3]); print("PASS" if ok else "REFUSE", c, b)
