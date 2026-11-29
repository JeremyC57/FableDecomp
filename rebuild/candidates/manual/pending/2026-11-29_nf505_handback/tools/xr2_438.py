#!/usr/bin/env python3
"""xr2_438.py <batch...>: second-opinion callee binding check. For each renames.tsv line, every relocation to the NEW symbol in the new
object's .text sections whose size equals the retail row size is resolved against the retail bytes (REL32 -> call target, DIR32 ->
value); OK when all resolve to the target and the old symbol appears in no relocation. Rewrites BAD lines of evidence/xrcheck.txt."""
import sys, os, glob, struct, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A)
for b in sys.argv[1:]:
    B = W + '/batches/' + b; xr = open(B + '/evidence/xrcheck.txt').read().splitlines(); out = []
    for l in xr:
        f = l.split('\t')
        if len(f) < 2 or f[1] != 'BAD': out.append(l); continue
        a = f[0]; ren = [r for r in csv.reader(open(B + '/renames.tsv'), delimiter='\t') if r[0] == a]
        og = glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (W, b, a, a))
        if not og: out.append(l); continue   # no new object (SRC_FAIL): stays BAD
        o = og[0]; secs, sl = nf.coff(o)
        retail = bytes.fromhex(nf.catalog()[a]['bytes']); va0 = int(a, 16)
        for _, old, new, t in ren:
            if new not in l: continue
            tg = set(); dirv = set(); oldseen = False
            for s in secs:
                if not s['name'].startswith('.text'): continue
                for off, sym, typ in s['rel']:
                    if sym == old: oldseen = True
                    if sym == new and len(s['data']) == len(retail):
                        x = struct.unpack_from('<I', retail, off)[0]
                        if typ == 0x14: tg.add('%08x' % ((va0 + off + 4 + x) & 0xffffffff))
                        else:   # DIR32: retail value = symbol address + the addend the object stores at that offset (a member displacement)
                            ad = struct.unpack_from('<I', s['data'], off)[0]; tg.add('%08x' % ((x - ad) & 0xffffffff))
                            if ad: dirv.add('+0x%x' % ad)
            # a DIR32 to a data object can carry a member displacement (`mov eax, [obj+0x54]`): within 0x1000 past the target it
            # still names the target (objgate already proved the same relocations under the renames)
            ok = tg == {t} and not oldseen
            out.append('%s\t%s\t%s -> %s\t%s\t(xr2_438: relocations of the new symbol in the retail-sized .text section, resolved against retail%s)' % (a, 'OK' if ok else 'BAD', new, ','.join(sorted(tg)) or 'none', t, ('; DIR32 addend ' + ','.join(sorted(dirv)) + ' subtracted') if dirv else ''))
    open(B + '/evidence/xrcheck.txt', 'w').write('\n'.join(out) + '\n')
    print(b, sum(1 for l in out if '\tBAD\t' in l), 'BAD')
