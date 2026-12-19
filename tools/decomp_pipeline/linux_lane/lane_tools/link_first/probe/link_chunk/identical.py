"""identical.py: retail functions whose bytes (rel32 call / jmp targets made absolute, trailing int3 / nop padding cut) equal another
retail function's: a caller's type model can match either, so a caller spelling at such a target is not proof. Writes identical.json"""
import struct, csv, hashlib, json, os, collections
EXE = os.environ['FABLE_EXE']; ROOT = os.environ['FABLE_ROOT']; LC = os.environ['LC']
b = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', b, 0x3c)[0]; nsec = struct.unpack_from('<H', b, pe + 6)[0]; osz = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]; secs = []
for i in range(nsec):
    o = pe + 24 + osz + 40 * i; nm, vs, va, rs, rp = struct.unpack_from('<8sIIII', b, o); secs.append((va + base, vs, rp))
def off(v):
    for va, vs, rp in secs:
        if va <= v < va + vs: return rp + v - va
starts = sorted(int(r['address'], 16) for r in csv.DictReader(open(ROOT + '/rebuild/manifest/functions.tsv'), delimiter='\t'))
H = collections.defaultdict(list)
for i, s in enumerate(starts):
    e = starts[i + 1] if i + 1 < len(starts) else s + 16
    if e - s > 0x4000: continue
    o = off(s)
    if o is None: continue
    x = bytearray(b[o:o + (e - s)])
    for k in range(len(x) - 1):          # the body ends at the first ret followed by int3 padding (the manifest misses small neighbours)
        if (x[k] == 0xc3 and x[k + 1] == 0xcc) or (k + 3 < len(x) and x[k] == 0xc2 and x[k + 3] == 0xcc):
            x = x[:k + (1 if x[k] == 0xc3 else 3)]; break
    while x and x[-1] in (0xcc, 0x90): x.pop()
    if len(x) < 6: continue
    j = 0
    while j < len(x) - 4:
        if x[j] in (0xe8, 0xe9):
            t = (s + j + 5 + struct.unpack_from('<i', x, j + 1)[0]) & 0xffffffff; x[j + 1:j + 5] = struct.pack('<I', t); j += 5
        else: j += 1
    H[hashlib.sha1(bytes(x)).hexdigest()].append('%08x' % s)
dup = {a: g for g in H.values() if len(g) > 1 for a in g}
json.dump(dup, open(LC + '/identical.json', 'w')); print('functions', len(starts), 'in identical groups', len(dup), 'groups', sum(1 for g in H.values() if len(g) > 1))
