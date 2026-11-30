#!/usr/bin/env python3
"""laymanual527.py <batch>: R484-1 manual clang record layouts (layout523's clang command line) for rows whose self class is a template
instance: dump every record of the HEAD source (orig/rows) and of the new source (rows/), and pick the self's class (HEAD: the row-local
struct named in the old self; new: the template instance named in the new self, as clang prints it). Writes evidence/layout/manual_<a>_{H,N}.txt
and evidence/layout/LAYOUT_MANUAL.tsv: address, HEAD class / sizeof / the member at +4, new class / sizeof / the member at +4, verdict
(SAME_SIZE_AND_PLUS4: sizeof equal and both put a 4-byte member at +4; else DIFF)."""
import sys, os, re, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; S = os.environ['S']
b = sys.argv[1]; B = f'{W}/batches/{b}'; od = f'{B}/evidence/layout'; os.makedirs(od, exist_ok=True)
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-S', '-emit-llvm', '-o', W + '/work/lay_scratch.ll',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
def dump(p):
    r = subprocess.run(CL + [p], capture_output=True, text=True, timeout=300); return r.stdout + r.stderr
def records(txt):
    out = {}; cur = None
    for l in txt.splitlines():
        m = re.match(r'\s+0 \| (?:struct|class) (.+)$', l)
        if m and cur is None: cur = m.group(1).strip(); body = [l]; continue
        if cur is not None:
            body.append(l)
            if 'nvsize=' in l: out.setdefault(cur, '\n'.join(body)); cur = None
    return out
def pick(recs, names):
    for n in names:
        for k, v in recs.items():
            if k == n: return k, v
    return None, None
def info(v):
    if not v: return '?', '?'
    sz = re.search(r'sizeof=(\d+)', v).group(1)
    m4 = [l for l in v.splitlines() if re.match(r'\s+4 \| ', l)]
    return sz, (m4[0].split('|', 1)[1].strip() if m4 else '-')
rows = open(f'{B}/rows.txt').read().split()
sel = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(f'{B}/selfren.tsv')}
und = lambda s: subprocess.run(['llvm-undname', s], capture_output=True, text=True).stdout
out = open(f'{od}/LAYOUT_MANUAL.tsv', 'w'); out.write('address\thead_class\thead_sizeof\thead_plus4\tnew_class\tnew_sizeof\tnew_plus4\tverdict\n')
for a in rows:
    _, old, new = sel[a]
    th = dump(f'{B}/orig/rows/{a}.cpp'); tn = dump(f'{B}/rows/{a}.cpp')
    open(f'{od}/manual_{a}_H.txt', 'w').write(th); open(f'{od}/manual_{a}_N.txt', 'w').write(tn)
    rh, rn = records(th), records(tn)
    # class names from the demangled selves: `... Class::Method(` ; HEAD local struct name
    def cls(sym):
        d = [x for x in und(sym).splitlines() if '::' in x][-1]
        m = re.search(r'(?:__thiscall|__fastcall|__cdecl|__stdcall) (.+)::[^:(]+\(', d)
        return m.group(1) if m else None
    ch, cn = cls(old), cls(new)
    if cn: cn = cn.replace('> >', '>>') if cn.replace('> >', '>>') in rn else cn
    kh, vh = pick(rh, [ch] if ch else []); kn, vn = pick(rn, [cn, (cn or '').replace(' >', '>')] if cn else [])
    if not kn and cn:
        for k in rn:
            if k.replace(' ', '') == cn.replace(' ', ''): kn, vn = k, rn[k]
    sh, p4h = info(vh); sn, p4n = info(vn)
    v = 'SAME_SIZE_AND_PLUS4' if sh == sn != '?' and p4h != '-' and p4n != '-' else 'DIFF_OR_NODUMP'
    out.write(f'{a}\t{kh}\t{sh}\t{p4h}\t{kn}\t{sn}\t{p4n}\t{v}\n')
