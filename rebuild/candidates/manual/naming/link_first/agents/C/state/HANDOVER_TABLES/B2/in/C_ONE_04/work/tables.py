#!/usr/bin/env python3
"""tables.py: the table files of a kit, written from the objects as they are at the head (last step before the build; run it again after every new head).
Use (after `source env1.sh`):  python3 -B tables.py KIT ROWS.txt STAGE OUT
   KIT       kit name (its addresses are read from ADDR.tsv)     ROWS.txt  the rows of the kit      STAGE  folder with rebuild/src/compiled/.. and rebuild/include/.. (the texts to land)
Writes in OUT: KIT.tsv, HAND.tsv (own name, every call, data, __ehhandler$ and __unwind names that change; target read in Fable.exe), DESCRIPTIVE.tsv (names no PDB set has),
   LINES_GONE.tsv (lines of reloc_bindings.tsv that must go: other spellings of the kit's addresses), ANON.tsv (?A0x names, for nameshere.py), MODEL_ROWS.tsv (rows whose object
   differs from HEAD's in symbol names only: the ones that may keep their test, for MODEL_TESTS.tsv), OTHER.tsv (addresses outside the kit whose name would change: must be empty).
Ends `TABLES ok` or names what is wrong. It reads only."""
import sys
from grade import *
import dem
def rdc(f,i):
    return {x[i] for x in (l.rstrip('\n').split('\t') for l in open(W+'ghidra_out/'+f,encoding='latin1')) if len(x)>i}
def main(kit,rows,stage,out):
    AD=[r for r in rd(HERE+'ADDR.tsv') if r['kit']==kit]; WT={r['address']:r['name that stays'] for r in AD if ' ' not in r['address']}
    H=head(rows); f=os.environ.get('SUMS'); N=pickle.load(open(f,'rb')) if f else new(stage,rows)
    os.makedirs(out,exist_ok=True); hand=[]; bind=collections.defaultdict(set); selfs=[]; model=[]; other=[]; bad=[]; anon=set(); now=collections.defaultdict(set)
    R=evaluate([a for a in rows if a in N],H,N,WT)
    for a in rows:
        if a not in N or a not in R: bad.append((a,'no text in the stage')); continue
        h,n,r=H[a],N[a],R[a]
        if n['secs'] is None: bad.append((a,'no object')); continue
        g=grade(a,h,n,r,WT); 
        if not g[0]: bad.append((a,g[1]))
        if r['v'] in('NAME_ONLY','SAME'): model.append(a)
        hs=selfname(a,h,[P.get(a+'#self','')]) or ''; me=r['self'] or ''; f1,f2=func(h,hs),func(n,me)
        if nn(hs)!=nn(me): hand.append((a,hs,me,a)); selfs.append((a,me)); now[a].add(me)
        if not f1 or not f2: bad.append((a,'own function not read')); continue
        o1={q[0]:q for q in retail(a,f1)[1]}; o2={q[0]:q for q in retail(a,f2)[1]}
        if set(o1)!=set(o2): bad.append((a,'places differ')); continue
        for k in sorted(o2):
            s1,s2,t=o1[k][1],o2[k][1],o2[k][2]
            if s1==s2 or s2[:1]=='$' and s1[:1]=='$' or s2.startswith('??_C@'): continue
            if s2.startswith('__real@'):                  # a literal in place of a named variable: a HAND line, no name of an address
                if (a,s1,s2,t) not in hand and not s1.startswith('__real@'): hand.append((a,s1,s2,t))
                continue
            q=(a,s1,s2,t)
            if q not in hand: hand.append(q)
            now[t].add(s2)
            if t in WT:
                if nn(WT[t])!=nn(s2): bad.append((a,'%s is %s'%(t,s2)))
                bind[(t,s2)].add(a)
            elif s2.startswith(('__ehhandler$','__unwind')): bind[(t,s2)].add(a)
            elif nn(s1)==nn(s2): pass                        # only the number of the unnamed namespace: ANON.tsv
            else: other.append((a,s1,s2,t))
            if s2.startswith('__ehhandler$'): hand[-1]=(a,s1,s2,'-'); bind.pop((t,s2),None)     # a handler's name: no line for its address
            if '?A0x' in s2: anon.add((t,s2))
    w=lambda nme,hd,L: open(out+'/'+nme,'w').write('\n'.join(['\t'.join(hd)]+['\t'.join(map(str,x)) for x in L])+'\n')
    w('HAND.tsv',('owner','old','new','target'),hand)
    w('KIT.tsv','address family kind side route target_spelling owner_rows flags'.split(),[(a,kit,'self','self','hand_port',s,a,'') for a,s in selfs]+[(t,kit,'binder','binder','hand_port',s,','.join(sorted(v)),'') for (t,s),v in sorted(bind.items())])
    pdb=rdc('egor_pdb_names.tsv',PC['egor_pdb_names.tsv'])|rdc('fablewin_pdb_names.tsv',PC['fablewin_pdb_names.tsv'])|rdc('egod_pdb_names.tsv',PC['egod_pdb_names.tsv'])|rdc('egod_carved_names.tsv',PC['egod_carved_names.tsv'])
    have={l.split('\t')[0]+'\t'+l.split('\t')[1] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}; ev={r['address']:r['evidence'] for r in AD}
    w('DESCRIPTIVE.tsv','action address symbol basis note'.split(),[('add',t,s,'LOOK: '+('one-source:caller-binding' if 'caller' in ev.get(t,'') else 'best-evidence:header-template-instance' if '?$' in s else 'best-evidence'),ev.get(t,'')) for t in sorted(now) for s in now[t] if s not in pdb and t+'\t'+s not in have and t in WT and s[:1]=='?'])
    gone=[l.rstrip('\n').split('\t')[:3] for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1')]
    w('LINES_GONE.tsv',('symbol','target','address'),[x for x in gone if len(x)>2 and x[1].lower().replace('0x','').zfill(8) in WT and nn(x[0])!=nn(WT[x[1].lower().replace('0x','').zfill(8)])])
    w('ANON.tsv',('address','name'),sorted(anon)); w('MODEL_ROWS.tsv',('address',),[(a,) for a in model]); w('OTHER.tsv',('owner','old','new','target'),other)
    print(kit,'rows',len(rows),'hand lines',len(hand),'self',len(selfs),'names only',len(model),'other',len(other),'bad',len(bad)); [print('  BAD',*b) for b in bad[:40]]; print('TABLES ok' if not bad and not other else 'TABLES NOT CLEAN')
PC={}
for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin1'):
        x=l.rstrip('\n').split('\t'); i=[k for k,q in enumerate(x) if q[:1]=='?']
        if i: PC[f]=i[0]; break
if __name__=='__main__': main(sys.argv[1],open(sys.argv[2]).read().split(),sys.argv[3],sys.argv[4])
