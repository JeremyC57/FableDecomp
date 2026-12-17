#!/usr/bin/env python3
# edP1.py ADDR NEWT LEAF : Reader-pointer const self -> the PDB's reference form TransferBinaryIn(CMemoryDataInputStream&, T&)
import re, glob, sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'; NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
a, newt, leaf = sys.argv[1:4]
f = glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]; t = open(f).read()
t, k1 = re.subn(r'void TransferBinaryIn\(CMemoryDataInputStreamReader\* stream, T\* out\) const;',
                'void TransferBinaryIn(CMemoryDataInputStream& stream, T& out);', t, count=1)
m = re.search(r'template <> void CPersistTraits<([^>]+)>::TransferBinaryIn\(CMemoryDataInputStreamReader\* stream, \1\* out\) const\n\{\n', t)
old_t = m.group(1)
t = t[:m.start()] + (f'template <> void CPersistTraits<{newt}>::TransferBinaryIn(CMemoryDataInputStream& stream_, {newt}& out_)\n{{\n'
     f'    CMemoryDataInputStreamReader* stream = static_cast<CMemoryDataInputStreamReader*>(&stream_);   // the inline Read\n'
     f'    {newt}* out = &out_;\n') + t[m.end():]
if newt != old_t:
    t = t.replace(f'*out = ({old_t})value;', f'*out = ({newt})value;')
note = (f'// Leaf: {leaf}\n'
        f'// Naming (PLAN5 P4A_MIX16): the PDB spelling (Ego_r.pdb / FableWin.pdb): the stream and the value by reference, not const;\n'
        f'//   was ?TransferBinaryIn@?$CPersistTraits@..@@QBEXPAUCMemoryDataInputStreamReader@@PA..@Z (stand-in stream class and pointers).\n')
i = t.index('\n') + 1
if '// Leaf:' not in t: t = t[:i] + note + t[i:]
open(NEW + '/' + f.split('/')[-1], 'w').write(t); print(a, k1, old_t, '->', newt)
