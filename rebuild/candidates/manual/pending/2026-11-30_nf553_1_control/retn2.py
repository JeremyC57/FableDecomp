#!/usr/bin/env python3
"""retn.py: NF553-1 non-circular control. For each CGameScriptInterface slot (cgsi_slots_aligned.tsv), compare the retail
target's `ret N` with the slot label's thiscall argument bytes. Output: slot, addr, retN, labelN, verdict, label."""
import sys, subprocess, re, collections
sys.path.insert(0, "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF549/tools")
import pe
R = "/home/user/FableDecomp/"
EXE = "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe"
size = {}
for l in open(R + "ghidra_out/naming_stragglers/Fable.exe.signatures.tsv"):
    f = l.rstrip("\n").split("\t")
    try: size[f[0]] = int(f[3])
    except: pass
ssz = {}
for l in open(R + "ghidra_out/struct_layouts_egor.tsv"):
    if l.startswith("@STRUCT"):
        f = l.split("\t"); ssz[f[1]] = int(f[2])
MODE = sys.argv[1] if len(sys.argv) > 1 else "cgsi"
if MODE == "cgsi":
    slots = [l.rstrip("\n").split("\t") for l in open(R + "ghidra_out/cgsi_slots_aligned.tsv") if not l.startswith("#")]
else:  # any: a TSV of address <tab> mangled on stdin-named file
    slots = []
    for l in open(MODE):
        f = l.rstrip("\n").split("\t")
        if len(f) < 2 or not f[1].startswith("?"): continue
        slots.append([f[2] if len(f) > 2 else "-", f[0].lower().replace("0x", "").zfill(8), "-", f[1]])
labels = [s[3] for s in slots]
dem = subprocess.run(["llvm-undname"], input="\n".join(labels) + "\n", capture_output=True, text=True).stdout
dm = {}
cur = None
for line in dem.splitlines():
    if line.startswith("?"): cur = line.strip()
    elif cur is not None and line.strip():
        dm.setdefault(cur, line.strip())
def split_top(s):
    out, d, b = [], 0, ""
    for ch in s:
        if ch in "<(": d += 1
        if ch in ">)": d -= 1
        if ch == "," and d == 0: out.append(b.strip()); b = ""
        else: b += ch
    if b.strip(): out.append(b.strip())
    return out
def tsize(t):
    t = t.strip()
    if t.endswith("*") or t.endswith("&") or "(__" in t or t.endswith("const") and ("*" in t or "&" in t): return 4
    t2 = re.sub(r"\b(const|volatile)\b", "", t).strip()
    if t2 in ("double", "long double", "__int64", "unsigned __int64"): return 8
    if t2.startswith("enum ") or t2 in ("bool","char","signed char","unsigned char","short","unsigned short","int","unsigned int",
        "long","unsigned long","float","wchar_t"): return 4
    m = re.match(r"(class|struct|union) (.+)$", t2)
    if m:
        n = m.group(2).split("::")[-1]
        n = m.group(2) if m.group(2) in ssz else n
        if n in ssz: return (ssz[n] + 3) & ~3
        return None
    return None
def label_n(mang):
    d = dm.get(mang)
    if not d: return None, "undemangled"
    m = re.search(r"\((.*)\)\s*(const)?\s*$", d)
    if not m: return None, "noparams"
    ps = m.group(1)
    tot = 0
    if ps not in ("void", ""):
        for p in split_top(ps):
            if p == "...": return None, "varargs"
            s = tsize(p)
            if s is None: return None, "unk:" + p
            tot += s
    # hidden return pointer for class-by-value returns
    pre = d.split("(")[0]
    if re.search(r"\b(class|struct|union) [\w:<>, ]+ __thiscall", pre) and not re.search(r"[*&] __thiscall", pre): tot += 4
    return tot, ""
def ret_n(a, depth=0, via=None):
    va = int(a, 16); n = size.get(a, 0) or 0x400
    rs = set(); end = va + n
    ins = pe.dis(EXE, va, n)
    for ad, mn, op, sz in ins:
        if mn == "ret": rs.add(int(op, 16) if op else 0)
    ins = [i for i in ins if i[1] not in ("int3", "nop")]
    # stop at the first unconditional jmp/ret: bytes after it belong to padding or the next function
    for k, i in enumerate(ins):
        if i[1] in ("jmp", "ret"): ins = ins[:k + 1]; break
    if not rs and depth < 3 and ins:
        ad, mn, op, sz = ins[-1]
        if mn == "jmp" and re.fullmatch(r"0x[0-9a-f]+", op):
            t = int(op, 16)
            if not (va <= t < end):
                if via is not None: via.append("%08x" % t)
                return ret_n("%08x" % t, depth + 1, via)
    return rs
out = sys.stdout
out.write("slot\taddr\tretN\tlabelN\tverdict\tlabel\n")
for s in slots:
    slot, a, meth, mang = s[0], s[1], s[2], s[3]
    if not mang.startswith("?"):
        out.write(f"{slot}\t{a}\t-\t-\tskip\t{mang}\n"); continue
    via = []; rs = ret_n(a, 0, via); ln, why = label_n(mang)
    if ln is None: v = "unknown(" + why + ")"
    elif not rs: v = "noret"
    elif len(rs) > 1: v = "multiret" if ln in rs else "MISMATCH"
    else: v = "match" if ln in rs else "MISMATCH"
    out.write(f"{slot}\t{a}\t{','.join(map(str,sorted(rs)))}\t{ln if ln is not None else '-'}\t{v}\t{mang}\t{'>'.join(via)}\n")
