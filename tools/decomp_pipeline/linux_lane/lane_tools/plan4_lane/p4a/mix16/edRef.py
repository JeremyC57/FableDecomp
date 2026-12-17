#!/usr/bin/env python3
# edRef.py ADDR METHOD LEAF [NOTE] : the self CPersistTraits<..>::METHOD's pointer parameters -> references (decl and definition), with
#   pointer aliases at the top of the body (no code change); a trailing `const` on the member goes.
import re, glob, sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'; NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
a, M, leaf = sys.argv[1:4]; extra = sys.argv[4] if len(sys.argv) > 4 else ''
f = glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]; t = open(f).read()
def conv(params, alias):
    out = []; al = []
    for p in params.split(','):
        p = p.strip(); m = re.match(r'^(.*?)\s*\*\s*(\w+)$', p)
        if not m: out.append(p); continue
        ty, nm = m.groups()
        if alias: out.append(f'{ty}& {nm}_'); al.append(f'    {ty}* {nm} = &{nm}_;\n')
        else: out.append(f'{ty}& {nm}')
    return ', '.join(out), ''.join(al)
# declaration (inside the class): `void M(...);` or `... const;`
dm = re.search(r'(\n\s+void %s\()([^)]*)\)( const)?;' % M, t)
np, _ = conv(dm.group(2), False)
t = t[:dm.start()] + dm.group(1) + np + ');' + t[dm.end():]
# definition
fm = re.search(r'(void CPersistTraits<[^\n]*>::%s\()([^)]*)\)( const)?\n\{\n' % M, t)
np, al = conv(fm.group(2), True)
t = t[:fm.start()] + fm.group(1) + np + ')\n{\n' + al + t[fm.end():]
note = (f'// Naming (PLAN5 P4A_MIX16): the PDB spelling (Ego_r.pdb / FableWin.pdb: every parameter by reference{extra}); the body keeps its pointer\n'
        f'//   names as aliases (no code change).\n')
if '// Leaf:' in t:
    t = re.sub(r'// Leaf:[^\n]*\n', f'// Leaf: {leaf}\n' + note, t, count=1)
else:
    i = t.index('\n') + 1; t = t[:i] + f'// Leaf: {leaf}\n' + note + t[i:]
open(NEW + '/' + f.split('/')[-1], 'w').write(t); print(a, 'ok')
