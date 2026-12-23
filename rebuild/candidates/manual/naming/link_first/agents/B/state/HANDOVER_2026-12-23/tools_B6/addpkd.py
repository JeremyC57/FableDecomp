"""addpkd.py kNN < 'ADDR SYMBOL EMITTER' lines (tab): pkd.tsv lines, the `// Pick-any:` note in thin/ADDR.cpp, and the README's Debt paragraph"""
import sys,re
P='LANEROOT/p9_b6/'+sys.argv[1]+'/'; D=[l.rstrip('\n').split('\t')[:3] for l in sys.stdin if l.count('\t')>1 and not l.startswith('NONE')]
p=P+'pkd.tsv'; t=open(p).read(); 
for a,s,e in D:
    l=f'{a}\t{s}\t{e}\n'
    if f'{a}\t{s}\t' in t: print('there',a); continue
    t=t.rstrip('\n')+'\n'+l; f=P+f'thin/{a}.cpp'; L=open(f).read().split('\n')
    i=next(n for n,x in enumerate(L) if x.startswith('#') or (x and not x.startswith('//') and not x.startswith('/*') and not x.startswith(' *')))
    L.insert(i,f"// Pick-any: {s} -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x{e.upper()}'s copy; a shared header emits it."); open(f,'w').write('\n'.join(L))
open(p,'w').write(t); r=P+'README.md'; x=open(r).read(); a='**Debt.** None.'
if a in x: x=x.replace(a,f"**Debt.** {len(D)} PK_DEBT.tsv lines, for copies from shared headers that nothing refers to and that a landed row holds with the same bytes: "+'; '.join(f"0x{a_.upper()} `{s[:60]+('...' if len(s)>60 else '')}` (as 0x{e.upper()})" for a_,s,e in D)+'.'); open(r,'w').write(x)
else: print('README Debt paragraph: by hand')
