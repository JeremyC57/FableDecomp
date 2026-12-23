# RESIDUAL_OK lines for two old names whose text hits the builder could not answer (stale census entries); proof: logs/residual_get.txt
import sys
D=sys.argv[1]+'/'; rows=[l.split() for l in open('/opt/fable_lane/p9_b4/x/tg/out.txt')]
assert len(rows)==23 and all(r[1]!='NOOBJ' for r in rows)
X={'?Get@T@@QAEHHHHHHHHH@Z':'0x00CA8590','?Get@T@@QAEHHH@Z':'0x00CA8EC0'}
assert not any(s in r[2:] for r in rows for s in X)
t=open(D+'RESIDUAL_OK.tsv').read()
for s,a in X.items():
    if s+'\t' not in t: t+=s+'\tthe text census greps `T::Get`, which also matches 23 other landed rows and 1 test; the objects of all 23, compiled from FullDecomp fa48c665c6, do not contain this symbol (logs/residual_get.txt), and reloc_bindings.tsv has no line for it, so no row binds it at '+a+'\n'
open(D+'RESIDUAL_OK.tsv','w').write(t)
L=open(D+'LEFT.tsv').read().split('\n'); open(D+'LEFT.tsv','w').write('\n'.join(l for l in L if not (l[:8] in('00ca8590','00ca8ec0') and 'residual text hit' in l)))
open(D+'logs/residual_get.txt','w').write('# landed rows outside the kit whose source has the text T::Get, compiled from FullDecomp fa48c665c6: address, number of symbols Get@T@@ in the object, the symbols\n'+''.join(' '.join(r)+'\n' for r in rows))
