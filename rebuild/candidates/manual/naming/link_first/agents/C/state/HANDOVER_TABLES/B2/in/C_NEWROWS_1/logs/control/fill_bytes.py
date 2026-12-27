"""fill_bytes.py OBJDIR TREE EXE [OUT]: the `bytes` column of NEW_ROWS.tsv for the two new functions, from our own compiled objects OBJDIR/ADDRESS.obj.
The code comes from the function's section, each call and data field from rebuild/oracles (reloc_bindings.tsv, self_symbols.tsv) of TREE. EXE is only compared with:
the script says equal or not and never writes or prints a byte. It stops, and writes nothing, when a relocation has no address or more than one in the tables,
when the length is wrong, or when one byte differs."""
import struct, sys
ROWS = [('00778de0', '?Create@CTCDNavigationSeed@@SIPAVCThing@@JABVC3DVector@@@Z', 94), ('0082cfd0', '?ConstructFromParams@CThingBuilding@@QAE_NJABVC3DVector@@JABVCCharString@@@Z', 36)]
def bindings(tree):
    b = {}
    for f, name, address in (('reloc_bindings', 0, 1), ('self_symbols', 1, 0)):
        for l in open(f'{tree}/rebuild/oracles/{f}.tsv', encoding='utf-8', errors='replace').read().splitlines():
            q = l.split('\t')
            if len(q) > 1: b.setdefault(q[name], set()).add(q[address].lower())
    return b
def read(path):
    d = open(path, 'rb').read(); _, ns, _, ps, n, oh, _ = struct.unpack_from('<HHIIIHH', d); st = ps + 18 * n; sy = {}; i = 0
    name = lambda b: d[st + struct.unpack('<I', b[4:])[0]:].split(b'\0')[0].decode('latin1') if b[:4] == b'\0' * 4 else b.rstrip(b'\0').decode('latin1')
    sec = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + oh + 40 * k) for k in range(ns)]
    while i < n:
        b, v, sn, _, _, ax = struct.unpack_from('<8sIhHBB', d, ps + 18 * i); sy[i] = (name(b), v, sn); i += 1 + ax
    return d, sec, sy
def filled(path, address, symbol, table):
    d, sec, sy = read(path); at = [x[2] for x in sy.values() if x[0] == symbol and x[2] > 0 and x[1] == 0]
    if len(at) != 1: sys.exit(f'STOP {address}: the object does not define {symbol} once')
    s = sec[at[0] - 1]; b = bytearray(d[s[4]:s[4] + s[3]]); fields = []
    for k in range(s[7]):
        r, i, t = struct.unpack_from('<IIH', d, s[5] + 10 * k); n = sy[i][0]; where = table.get(n, set())
        if len(where) != 1: sys.exit(f'STOP {address}: {len(where)} addresses in the tables for {n}')
        if t not in (6, 0x14): sys.exit(f'STOP {address}: relocation type {t:#x}')
        to = int(min(where), 16); x = struct.unpack_from('<I', b, r)[0]; struct.pack_into('<I', b, r, (x + to - (int(address, 16) + r + 4 if t == 0x14 else 0)) & 0xffffffff)
        fields.append((r, 'call' if t == 0x14 else 'data', n, min(where)))
    return bytes(b), fields
def retail(exe, address, n):
    d = open(exe, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; k = struct.unpack_from('<H', d, pe + 6)[0]; o = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    r = int(address, 16) - struct.unpack_from('<I', d, pe + 52)[0]
    for i in range(k):
        _, _, va, rs, ro = struct.unpack_from('<8sIIII', d, o + 40 * i)
        if va <= r < va + rs: return d[ro + r - va:ro + r - va + n]
def main(objects, tree, exe, out=None):
    table = bindings(tree); lines = []
    for a, s, n in ROWS:
        b, fields = filled(f'{objects}/{a}.obj', a, s, table)
        if len(b) != n: sys.exit(f'STOP {a}: {len(b)} bytes for {n}')
        if b != retail(exe, a, n): sys.exit(f'STOP {a}: not equal to Fable.exe')
        lines.append(f'{a}\t{b.hex()}\n'); print(a, n, 'bytes, equal to Fable.exe in every byte, call and data fields included')
        for r, kind, name, to in fields: print(f'   +{r:#04x} {kind} {name} 0x{to}')
    if out: open(out, 'w').write(''.join(lines))
if __name__ == '__main__': main(*sys.argv[1:])
