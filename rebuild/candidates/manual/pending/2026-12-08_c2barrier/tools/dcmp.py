"""dcmp.py <retail.dis> <ours.dis> [--slots] : diff two capstone listings with relocation operands masked;
   --slots also masks [esp+N] displacements (what is left then is not a frame-slot difference). Prints hunk counts and hunks."""
import sys, re, difflib
a = [l.rstrip("\n") for l in open(sys.argv[1]) if l.strip()]; b = [l.rstrip("\n") for l in open(sys.argv[2]) if l.strip()]
slots = "--slots" in sys.argv
def norm(l):
    p = l.split(None, 2); t = p[2] if len(p) > 2 else ''
    if t.startswith('call'): return 'call REL'
    if t.startswith('j'): return 'J ' + t.split()[0]
    t = re.sub(r'0x[0-9a-f]{6,}', 'REL', t)
    t = re.sub(r'\[(e[a-z]{2})\*4\]', r'[\1*4 + REL]', t)
    t = re.sub(r'(mov|push|cmp) (.*, )?0$', r'\1 \2REL', t)
    t = re.sub(r'ptr \[0\]', 'ptr [REL]', t)
    if slots: t = re.sub(r'esp( \+ 0x[0-9a-f]+)?\]', 'esp+N]', t)
    if t.startswith(('lea esp', 'lea ebx, [ebx]', 'mov edi, edi', 'lea ecx, [ecx]', 'nop', 'lea esi, [esi]', 'lea edi, [edi]', 'lea esp, [esp')) and '+' not in t: return 'PAD'
    return t
na = [norm(x) for x in a]; nb = [norm(x) for x in b]
na2 = [x for x in na if x != 'PAD']; nb2 = [x for x in nb if x != 'PAD']
ia = [i for i, x in enumerate(na) if x != 'PAD']; ib = [i for i, x in enumerate(nb) if x != 'PAD']
h = 0; out = []
for op, a1, a2, b1, b2 in difflib.SequenceMatcher(None, na2, nb2, autojunk=False).get_opcodes():
    if op == 'equal': continue
    h += 1; out.append('@@')
    out += ['  R ' + a[ia[k]] for k in range(a1, a2)] + ['  O ' + b[ib[k]] for k in range(b1, b2)]
print('hunks', h, 'lines', len(a), len(b)); print("\n".join(out[:int(sys.argv[sys.argv.index('--n') + 1]) if '--n' in sys.argv else 80]))
