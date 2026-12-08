#!/usr/bin/env python3
"""g.py <addr> <size> '<leaf>' <src.cpp>... [--flags ...] [--lines N] [--save]
Plain-compile grade against retail bytes read from $FABLE_EXE (no oracle TSV needed). Work dir: $A/q/<addr>.
Same compile + compare as lane_tools/q.py (verify_and_land.parity_of); diff printing as fast/fg.py."""
import sys, os, struct, re, difflib
from pathlib import Path
ROOT = os.environ["FABLE_ROOT"]
sys.path.insert(0, ROOT + "/tools/decomp_pipeline")
import verify_and_land as V
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
def exe_bytes(va, n):
    d = open(os.environ["FABLE_EXE"], "rb").read()
    pe = struct.unpack_from("<I", d, 0x3c)[0]; ns = struct.unpack_from("<H", d, pe + 6)[0]
    oh = struct.unpack_from("<H", d, pe + 20)[0]; base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    st = pe + 24 + oh
    for i in range(ns):
        vs, rva, rs, ro = struct.unpack_from("<4I", d, st + 40 * i + 8)
        if rva <= va - base < rva + max(vs, rs): return d[ro + va - base - rva: ro + va - base - rva + n]
    raise SystemExit("va not mapped")
def norm(l, ours):
    p = l.split(None, 2); by, t = (p[1] if len(p) > 1 else ''), (p[2] if len(p) > 2 else '')
    if t.startswith('call 0x') and by.startswith('e8'): return 'call REL'
    if t.startswith('j'): return 'J ' + t.split()[0]
    if ours and '00000000' in by: t = re.sub(r'(?<![0-9a-fx])0(?![0-9a-fx])', 'REL', t)
    t = re.sub(r'0x([0-9a-f]+)', lambda m: 'REL' if int(m.group(1), 16) >= 0x400000 else m.group(0), t)
    t = re.sub(r'\[(0x[0-9a-f]+|\d+|REL)\]', '[REL]', t); t = re.sub(r'\[(0x[0-9a-f]+|\d+|REL) \+ ', '[REL + ', t)
    return t
def main():
    a = sys.argv[1:]; flags = []; lines = 40; save = False
    if '--save' in a: a.remove('--save'); save = True
    if '--lines' in a: i = a.index('--lines'); lines = int(a[i+1]); del a[i:i+2]
    if '--flags' in a: i = a.index('--flags'); flags = a[i+1:]; a = a[:i]
    addr = a[0].lower().replace("0x", ""); size = int(a[1], 0); leaf = a[2]
    retail = exe_bytes(int(addr, 16), size)
    work = Path(os.environ["A"]) / "q" / addr; work.mkdir(parents=True, exist_ok=True)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    dis = lambda b: [f"{i.address:08x}  {i.bytes.hex():22} {i.mnemonic} {i.op_str}" for i in md.disasm(b, int(addr, 16))]
    R = dis(retail)
    for s in a[3:]:
        st, built, sec = V.parity_of(V.vc71(Path(s).read_text(encoding="utf-8")), addr, leaf, retail, work, V.env(), extra=tuple(flags))
        if st == "SRC_FAIL":
            cp = V.cl(["/nologo", "/c"] + V.BASE_FLAGS + flags + [f"/Fo{work/(addr+'.obj')}", str(work/(addr+'.cpp'))], V.env())
            print(addr, os.path.basename(s), st); print(cp.stdout[-1500:]); continue
        O = dis(built or b""); text = []; hunks = 0
        na = [norm(x, False) for x in R]; nb = [norm(x, True) for x in O]
        for op, a1, a2, b1, b2 in difflib.SequenceMatcher(None, na, nb, autojunk=False).get_opcodes():
            if op == 'equal': continue
            hunks += 1; text.append(f'@@ {op}')
            text += ['  R ' + R[k] for k in range(a1, a2)] + ['  O ' + O[k] for k in range(b1, b2)]
        print(addr, os.path.basename(s), st, f"hunks={hunks}", "flags=", flags)
        if save:
            Path(str(s) + ".dis").write_text("\n".join(O) + "\n"); Path(str(s) + ".diff").write_text("\n".join(text) + "\n")
            if not (work / "retail.dis").exists(): (work / "retail.dis").write_text("\n".join(R) + "\n")
        with open(os.path.join(os.environ["A"], "ATTEMPTS.log"), "a") as f: f.write(f"{addr} {s} {st} hunks={hunks} {' '.join(flags)}\n")
        if not st.startswith(("MATCH", "RELOC")): print("\n".join(text[:lines]))
main()
