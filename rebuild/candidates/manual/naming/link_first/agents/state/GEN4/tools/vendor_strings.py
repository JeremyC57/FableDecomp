#!/usr/bin/env python3
"""vendor_strings.py ADDRLIST... : GEN4 SDK check step (b): ASCII / UTF-16 strings each vendor row's body references (imm32 / disp32 into
non-code sections), searched in the GameCODA SDK tree (headers, sources, .def) and in the SDK .lib symbol names; plus the row's RTTI
vftable classes (vft_slots) looked up as SDK class names. Writes vendor/SDK_CHECK.tsv: address, strings, sdk_string_hits, class, sdk_class."""
import os, sys, re, csv, gzip, subprocess, collections
S = os.environ['S']; W = os.environ['W']; G = S + '/gen4'
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
_argv = sys.argv; sys.argv = [_argv[0], G + '/vendor/mbout']
import match_bytes as mb
sys.argv = _argv
R = mb.Img(os.environ['FABLE_EXE']); CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
exe = open(os.environ['FABLE_EXE'], 'rb').read()
import struct
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; oh = struct.unpack_from('<H', exe, pe + 20)[0]
secs = []
for i in range(ns):
    o = pe + 24 + oh + 40 * i; nm = exe[o:o + 8].rstrip(b'\0').decode(); vs, va, rs, ro = struct.unpack_from('<IIII', exe, o + 8); secs.append((nm, va + 0x400000, vs, rs, ro))
def cstr(va):
    for nm, a, vs, rs, ro in secs:
        if nm != '.text' and a <= va < a + rs:
            off = ro + va - a; e = exe.find(b'\0', off, off + 300); s = exe[off:e] if e > 0 else b''
            if len(s) >= 4 and all(32 <= c < 127 for c in s): return s.decode()
            w = exe[off:off + 300]; ws = w.split(b'\0\0')[0]
            if len(ws) >= 8 and len(ws) % 2 == 0 or len(ws) >= 7:
                try:
                    t = (ws + (b'\0' if len(ws) % 2 else b'')).decode('utf-16le')
                    if len(t) >= 4 and all(32 <= ord(c) < 127 for c in t): return t
                except Exception: pass
    return None
TREE = S + '/sdk/gamecoda/tree'
corpus = []
for dp, dn, fn in os.walk(TREE):
    for f in fn:
        if f.lower().endswith(('.h', '.cpp', '.c', '.def', '.txt', '.inl', '.hpp')):
            try: corpus.append(open(os.path.join(dp, f), errors='replace').read())
            except OSError: pass
corpus = '\n'.join(corpus)
libsyms = set()
for f in os.listdir(TREE + '/CODA/lib/Win32'):
    out = subprocess.run(['llvm-nm', '--defined-only', TREE + '/CODA/lib/Win32/' + f], capture_output=True, text=True).stdout
    for l in out.splitlines():
        q = l.split()
        if len(q) == 3: libsyms.add(q[2])
classes = {re.sub(r'^\?+[0-9A-Z_]?', '', s).split('@')[1] for s in libsyms if s.startswith('?') and '@' in s and len(s.split('@')) > 2}
classes |= set(re.findall(r'\bclass\s+([A-Za-z_]\w+)', corpus))
rows = []
for f in sys.argv[1:]:
    for r in csv.DictReader(open(f), delimiter='\t', quoting=csv.QUOTE_NONE): rows.append(r)
c = collections.Counter()
with open(G + '/vendor/SDK_CHECK.tsv', 'w') as o:
    o.write('address\tself\tstrings\tsdk_string_hits\tvft_classes\tsdk_class_hits\n')
    for r in rows:
        a = r['address']; n = CAT.get(a, 0); strs = []
        if n:
            for ins in mb.MD.disasm(R.code(int(a, 16), n), int(a, 16)):
                for m in re.finditer(r'0x([0-9a-f]{6,8})', ins.op_str):
                    s = cstr(int(m.group(1), 16))
                    if s: strs.append(s)
        hits = [s for s in strs if s in corpus]
        vc = sorted({x.split('@')[0].split('::')[-1] for x in (r.get('vft_slots') or '').split(';') if x})
        ch = [x for x in vc if x in classes]
        st = 'string' if hits else 'class' if ch else 'none'; c[st] += 1
        o.write('\t'.join([a, r.get('self', ''), ' | '.join(strs)[:300], ' | '.join(hits)[:300], ';'.join(vc), ';'.join(ch)]) + '\n')
print(dict(c), 'sdk classes', len(classes), 'lib symbols', len(libsyms))
