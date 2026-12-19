import sys, struct, os
E = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', E, 0x3c)[0]; ns = struct.unpack_from('<H', E, pe + 6)[0]; so = pe + 24 + struct.unpack_from('<H', E, pe + 20)[0]
def off(va):
    rva = va - 0x400000
    for i in range(ns):
        v, a, sz, raw = struct.unpack_from('<IIII', E, so + 40 * i + 8)
        if a <= rva < a + max(v, sz): return raw + rva - a
def dw(va, n): o = off(va); return struct.unpack_from('<%dI' % n, E, o)
def by(va, n): o = off(va); return E[o:o + n]
if __name__ == '__main__':
    m = sys.argv[1]
    if m == 'dw': print(' '.join('%08x' % x for x in dw(int(sys.argv[2], 16), int(sys.argv[3]))))
    else: print(by(int(sys.argv[2], 16), int(sys.argv[3])).hex())
