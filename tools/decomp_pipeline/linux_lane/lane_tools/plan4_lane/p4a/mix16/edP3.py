#!/usr/bin/env python3
# edP3.py ADDR OLDT NEWT LEAF : TransferOut(const T*) const -> the PDB's TransferOut(CPersistContext&, CCharString&, const T&)
import re, glob, sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'; NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
a, ot, nt, leaf = sys.argv[1:5]
f = glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]; t = open(f).read()
o1 = '    void TransferOut(CPersistContext& context, CCharString& out, const T* value) const;'
o2 = f'template <> void CPersistTraits<{ot}>::TransferOut(CPersistContext& context, CCharString& out, const {ot}* value) const\n{{\n    long copy = *value;'
assert t.count(o1) == 1 and t.count(o2) == 1
t = t.replace(o1, '    void TransferOut(CPersistContext& context, CCharString& out, const T& value);')
t = t.replace(o2, f'template <> void CPersistTraits<{nt}>::TransferOut(CPersistContext& context, CCharString& out, const {nt}& value)\n{{\n    long copy = value;')
if ot != nt: t = re.sub(r'enum %s \{[^\n]*\};\n' % ot, '', t)
note = (f'// Leaf: {leaf}\n'
        f'// Naming (PLAN5 P4A_MIX16): the PDB spelling (the value by const reference, not a const member; the caller binds it)'
        + (f'; the instance is CPersistTraits<{nt}> (was {ot})' if ot != nt else '') + '.\n')
i = t.index('\n') + 1
t = t[:i] + note + t[i:]
open(NEW + '/' + f.split('/')[-1], 'w').write(t); print(a, 'ok')
