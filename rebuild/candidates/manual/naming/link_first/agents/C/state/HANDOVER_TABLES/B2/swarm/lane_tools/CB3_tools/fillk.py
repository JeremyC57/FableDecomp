# fillk.py KIT DRAFT OUT: the kit's own facts for a draft: HDRLINE (includers), MOVESLINE (tracker), SAMELINE + SAMETABLE (identical landed copies of new names)
import os,re,sys,collections
K,D,O=sys.argv[1:4]; L=os.environ['L']+'/'; t=open(D).read(); B=L+'b/'+K+'/'
rows=set(open(L+'in/'+K+'/rows.txt').read().split()); b=open(L+K+'.build.log').read()
h=re.search(r'--headers: (\d+) includers of (\d+) headers, (\d+) differ',b)
if h:
    p=B+'_work/EQUIV.tsv'; d={l.split('\t')[0].lower() for l in open(p).read().splitlines() if l.strip() and not l.startswith(('address','#'))} if os.path.exists(p) else set()
    out=sorted(d-rows); print('differ',len(d),'outside',out); assert not out
    t=t.replace('HDRLINE',f'{int(h[1]):,} landed rows see '+('them' if 'switches' in t else 'it')+f', and the {len(d)} whose preprocessed text changes are all in this kit.')
M=[l.split('\t') for l in open(B+'EXPECTED_MOVES.tsv').read().splitlines()[1:]]; g=collections.defaultdict(list)
for a,x,y in M: g[(x,y)].append('0x'+a.upper())
s=f'{len(M)} predicted moves'+(': '+'; '.join(f'`{x}` to `{y}` {" ".join(v)}' for (x,y),v in sorted(g.items())) if M else ''); t=t.replace('MOVESLINE',s)
p=L+'keep_'+K+'/SAME_COPIES.txt'; S=collections.defaultdict(list)
for l in (open(p) if os.path.exists(p) else ()):
    m=re.match(r'SAME\s+(0x\w+) new self \(.*?\) v (0x\w+) \(.*?\): (\S+) \[(.*)\]',l)
    if m: S[(m[1],m[3])].append((m[2],m[4]))
allid=all('IDENTICAL' in z[1] for v in S.values() for z in v); n=len({z[0] for v in S.values() for z in v}); print('same',n,allid)
if S:
    assert allid; t=t.replace('SAMELINE',f'{n} objects hold one already, for {len(S)} of the names. Each copy equals the row (`comdat_cmp`, gate step 6b). The other names stand in no other landed object.')
    t=t.replace('SAMETABLE','| Row | New name | Objects with the same function |\n|---|---|---|\n'+'\n'.join(f'| {a} | `{x}` | {", ".join(z[0] for z in v)} |' for (a,x),v in S.items()))
else: t=t.replace('SAMELINE','None.').replace('SAMETABLE\n','')
open(O,'w').write(t)
