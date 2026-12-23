"""refs.py ADDR... : places in Fable.exe that hold an address as a 4-byte word, or call / jump to it (E8 / E9)"""
import os, struct, sys
d = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n, = struct.unpack_from('<H', d, pe + 6); op, = struct.unpack_from('<H', d, pe + 20)
SE = [struct.unpack_from('<8sIIII', d, pe + 24 + op + 40 * i) for i in range(n)]
for a in sys.argv[1:]:
    v = int(a, 16); w = struct.pack('<I', v); print('==', a)
    for nm, vs, va, rs, rp in SE:
        s = d[rp:rp + rs]; i = s.find(w)
        while i >= 0: print('  word at %08x %s' % (0x400000 + va + i, nm.rstrip(b'\0').decode())); i = s.find(w, i + 1)
        if nm.startswith(b'.text'):
            for i in range(len(s) - 5):
                if s[i] in (0xe8, 0xe9) and (0x400000 + va + i + 5 + struct.unpack_from('<i', s, i + 1)[0]) == v: print('  %s at %08x' % ('call' if s[i] == 0xe8 else 'jmp', 0x400000 + va + i))
