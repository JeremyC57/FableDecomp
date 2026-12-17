#!/usr/bin/env python3
# edP2.py ADDR CXXT LEAF VALTYPE [PRE] : __stdcall free stand-in TransferBinaryIn_<addr> -> CPersistTraits<T>::TransferBinaryIn(CMemoryDataInputStream&, T&)
#   VALTYPE: the local value type of the body (long / SPersistValue4); PRE: text put before the traits class (type declarations)
import re, glob, sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'; NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
a, T, leaf, V = sys.argv[1:5]; pre = sys.argv[5] if len(sys.argv) > 5 else ''
f = glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]; t = open(f).read()
m = re.search(r'void __stdcall TransferBinaryIn_%s\(CMemoryDataInputStream\* stream, (\w+)\* out\)\n\{\n' % a, t)
assert m and m.group(1) == V, (a, m and m.group(1))
rep = (pre + 'template <class T> class CPersistTraits {                // the traits object (this in ecx) is never read\npublic:\n    T DefaultVal;\n'
       '    void TransferBinaryIn(CMemoryDataInputStream& stream, T& out);\n};\n\n'
       f'template <> void CPersistTraits<{T}>::TransferBinaryIn(CMemoryDataInputStream& stream_, {T}& out_)\n{{\n'
       f'    CMemoryDataInputStream* stream = &stream_;\n    {V}* out = ({V}*)&out_;\n')
t = t[:m.start()] + rep + t[m.end():]
note = (f'// Leaf: {leaf}\n'
        f'// Naming (PLAN5 P4A_MIX16): the PDB member (FableWin.pdb; the callers bind it), a thiscall member of the traits object with the stream and\n'
        f'//   the value by reference; was the free __stdcall stand-in ?TransferBinaryIn_{a}@@YGX.. (same bytes: ecx is never read, ret 8).\n')
i = t.index('\n') + 1
t = t[:i] + note + t[i:]
open(NEW + '/' + f.split('/')[-1], 'w').write(t); print(a, 'ok')
