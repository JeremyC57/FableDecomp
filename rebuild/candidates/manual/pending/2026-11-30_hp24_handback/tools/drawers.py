#!/usr/bin/env python3
"""drawers.py <cat.tsv> <out.tsv>: per drawer class, every landed row source (catalog) whose text names the class: address, module,
local model (class/struct X ... {), header include, CDrawBase branch macros, DeleteData/Reset/CCountedPointer<X> mention, Leaf line."""
import re, sys, os
R = '/home/user/FableDecomp/rebuild/src/compiled/'
D = ['CDraw2DText','CDrawAbilityButtons','CDrawGuildSeal','CDrawHealth','CDrawMeleeActionButtonEffects','CDrawMiniMap','CDrawPerceivers',
     'CDrawQuestInfo','CDrawQuickAccessIcons','CDrawSpiritTargetingCursor','CDrawStamina']
HDR = {'CDrawMiniMap': 'engine/CDrawMiniMap.h'}
cat = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
out = open(sys.argv[2], 'w')
out.write('drawer\taddress\tmodule\tlocal_model\tincludes_header\tcdrawbase_macros\tcp_x\tleaf\tsource\n')
txt = {}
for c in cat:
    if len(c) < 3: continue
    p = R + c[2]
    if c[2] and os.path.exists(p): txt[c[0]] = (c, open(p, encoding='latin-1').read())
for d in D:
    h = HDR.get(d, 'engine/NPlayerGui_%s.h' % d)
    for a, (c, t) in sorted(txt.items()):
        if not re.search(r'\b%s\b' % d, t): continue
        lm = re.search(r'(class|struct)\s+%s\b[^;{]*\{' % d, t)
        body = ''
        if lm:
            i = lm.end(); depth = 1; j = i
            while j < len(t) and depth:
                depth += {'{': 1, '}': -1}.get(t[j], 0); j += 1
            body = ' '.join(t[lm.start():j].split())[:90]
        inc = 'y' if ('"%s"' % h) in t else 'n'
        mac = ','.join(sorted(set(m.replace('FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_', '') for m in re.findall(r'#define\s+(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_\w+)', t)))) or '-'
        cpx = 'y' if re.search(r'CCountedPointer\s*<\s*(NPlayerGui::)?%s\s*>' % d, t) else 'n'
        lf = re.search(r'//\s*Leaf:\s*(\S+)', t)
        out.write('\t'.join([d, a, c[1], body or '-', inc, mac, cpx, lf.group(1)[:80] if lf else '-', c[2]]) + '\n')
