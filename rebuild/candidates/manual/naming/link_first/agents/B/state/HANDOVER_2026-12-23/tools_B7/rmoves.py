# rmoves.py KDIR : fill __NM__ / __MOVES__ of KDIR/README.md from KDIR/MOVES.tsv
import sys
D=sys.argv[1]+'/'; r=open(D+'README.md').read(); M=[l.split('\t') for l in open(D+'MOVES.tsv').read().split('\n')[1:] if l]; g={}
for a,f,t in M: g.setdefault((f,t),[]).append('0x'+a.upper())
s='\n'+'\n'.join('- %s to %s: %s.'%(f,t,', '.join(v)) for (f,t),v in g.items()); bad=[x for x in M if x[2].startswith('split') or x[2] in('standin','unmeasured')]
print('moves',len(M),'worse?',bad); assert '__NM__' in r
r=r.replace('__NM__',str(len(M))).replace(' __MOVES__',s+('' if bad else '\nNothing gets worse.')); open(D+'README.md','w').write(r)
