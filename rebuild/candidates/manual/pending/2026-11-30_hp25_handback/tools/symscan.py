#!/usr/bin/env python3
"""symscan.py <objdir> <addrs.txt> <out.tsv>: for each object, the defined external/COMDAT function symbols of the drawer destructor
family (??1CDrawX@NPlayerGui, ??_GCDrawX@NPlayerGui, DeleteData<CDrawX>), per drawer. Reads COFF symbol tables with llvm-nm."""
import sys, subprocess, re
D = ['2DText','AbilityButtons','GuildSeal','Health','MeleeActionButtonEffects','MiniMap','Perceivers','QuestInfo','QuickAccessIcons',
     'SpiritTargetingCursor','Stamina']
od, af, out = sys.argv[1:4]; o = open(out, 'w'); o.write('address\tdrawer\tkind\tsymbol\n')
for a in open(af).read().split():
    try: r = subprocess.run(['llvm-nm', '--defined-only', f'{od}/{a}.obj'], capture_output=True, text=True).stdout
    except Exception: continue
    for l in r.splitlines():
        p = l.split()
        if len(p) < 3: continue
        s = p[-1]
        for d in D:
            c = 'CDraw%s@NPlayerGui@@' % d
            k = '??1' if s.startswith('??1' + c) else '??_G' if s.startswith('??_G' + c) else 'DeleteData' if s.startswith('?DeleteData@?$CCountedPointer@V' + c) else None
            if k: o.write(f'{a}\t{d}\t{k}\t{s}\n')
