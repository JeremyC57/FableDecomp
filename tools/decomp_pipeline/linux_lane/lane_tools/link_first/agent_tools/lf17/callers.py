# callers.py ADDR... : E8/E9 rel32 callers and absolute dword refs of each address in Fable.exe (.text scan, naive)
import sys, struct, os
exe = os.environ['FABLE_EXE']; d = open(exe, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
secs = []
for i in range(ns):
    o = pe + 24 + oh + 40 * i; name = d[o:o+8].rstrip(b'\0'); vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 8); secs.append((name, va + 0x400000, rs, ro))
tgts = {int(a, 16) for a in sys.argv[1:]}; res = {t: [] for t in tgts}
for name, va, rs, ro in secs:
    b = d[ro:ro+rs]
    for i in range(len(b) - 4):
        v = struct.unpack_from('<I', b, i)[0]
        if v in tgts: res[v].append('abs@%08x(%s)' % (va + i, name.decode()))
        if name == b'.text' and i >= 1 and b[i-1] in (0xE8, 0xE9):
            t = (va + i + 4 + struct.unpack_from('<i', b, i)[0]) & 0xffffffff
            if t in tgts: res[t].append('%s@%08x' % ('call' if b[i-1] == 0xE8 else 'jmp', va + i - 1))
for t in sorted(res): print('%08x' % t, ' '.join(res[t][:20]) or '-')
