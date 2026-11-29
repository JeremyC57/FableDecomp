#!/usr/bin/env python3
"""einitev503.py <batch...>: per proposed einit_thunks.tsv line (batches/<b>/EINIT_THUNKS.tsv), the re-derivation the coordinator asked
for (2026-11-29): (1) the compiled NEW owner object's `_$E1` is exactly 12 bytes, `push offset _$E2 ; call _atexit ; pop ecx ; ret` (opcodes
68 / E8 / 59 / C3 checked, relocations `_$E2` dir32 at +1 and `_atexit` REL32 at +6, nothing else); (2) the retail relocation names that
exact thunk address (vland's `RELOC_NAME` / `RELOC_CONFLICT: _$E2 -> <thunk> here` line for the owner, and the retail push operand = the line's thunk); (3) the
line's row_sha1 = sha1 over the raw bytes of the file that lands (batches/<b>/rows/<owner>.cpp). Writes batches/<b>/EINIT_EVIDENCE.tsv."""
import sys, os, re, hashlib, struct
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, W + "/tools"); import nf
out_all = []
for b in sys.argv[1:]:
    B = f"{W}/batches/{b}"; V = f"{W}/work/th_{b}"; out = ["row\tthunk\trow_sha1\tE1_shape\tretail_names_thunk\tsha1_matches_landing_file\tverdict"]
    for l in open(f"{B}/EINIT_THUNKS.tsv").read().splitlines()[1:]:
        own, th, sha = l.split("\t")[:3]
        o = f"{V}/pn/wd/{own[:2]}/{own[2:4]}/{own}/{own}.obj"; secs, sl = nf.coff(o)
        hit = [(v, s_) for i, n, v, s_, typ, scl in sl if n == "_$E1" and s_ > 0]; v, s_ = hit[0]; sec = secs[s_ - 1]; d = sec["data"][v:v + 12]
        rel = sorted((off - v, s2, typ) for off, s2, typ in sec["rel"])
        shape = len(sec["data"]) - v >= 12 and d[0] == 0x68 and d[5] == 0xE8 and d[10] == 0x59 and d[11] == 0xC3 and rel == [(1, "_$E2", 6), (6, "_atexit", 20)]
        rb = bytes.fromhex(nf.catalog()[own]["bytes"]); push = struct.unpack_from("<I", rb, 1)[0] if rb[:1] == b"\x68" else None
        vl = open(f"{V}/pn/vland.log", errors="replace").read()
        m = re.search(r"^" + own + r"\s+WARN RELOC_(NAME|CONFLICT): _\$E2 -> " + th + r"\b", vl, re.M); rn = bool(m) and push == int(th, 16)
        sm = hashlib.sha1(open(f"{B}/rows/{own}.cpp", "rb").read()).hexdigest() == sha
        out.append("\t".join([own, th, sha, "push _$E2; call _atexit; pop ecx; ret (12 B; relocs _$E2 dir32 +1, _atexit REL32 +6)" if shape else "OTHER", "yes (vland RELOC_%s _$E2 -> 0x%s, the retail target reloc_identity reads; retail push operand = 0x%s)" % (m.group(1), th.upper(), th.upper()) if rn else "NO", "yes" if sm else "NO", "OK" if shape and rn and sm else "FAIL"]))
    open(f"{B}/EINIT_EVIDENCE.tsv", "w").write("\n".join(out) + "\n"); out_all += out[1:] if out_all else out
print("\n".join(out_all))
