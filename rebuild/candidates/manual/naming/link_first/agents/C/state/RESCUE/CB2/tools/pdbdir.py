"""pdbdir.py KIT : direction check of every changed binding (caller, target, old name, new name) and own name against the three PDB name sets.
Source: r/KIT/pairs.tsv when the kit was compiled, else R4's plan objects (r2/R4/new/ROW.fin.json) against the census pairs. Prints the cases where the old name is in a PDB and the new one is not (WRONG WAY?), and counts."""
import sys,os,json,pickle,glob,re,csv
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; G='/home/user/FableDecomp/ghidra_out/'
PDB=[]
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    PDB.append({t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'})
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
PDB=[p|set(pdbraw.pub(n)) for p,n in zip(PDB,pdbraw.N)]
sets=lambda n:''.join('RWD'[i] if n in s else '-' for i,s in enumerate(PDB))
P,_m=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))
for K in sys.argv[1:]:
    R=f'{L}/r/{K}/'; rows=open(R+'all.txt').read().split(); C=set(); miss=[]
    src='fin'
    if os.path.exists(R+'pairs.tsv') and '-fin' not in sys.argv:
        src='pairs'
        for r in csv.reader(open(R+'pairs.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
            if len(r)>3 and r[1]!=r[2]: C.add((r[0],r[3],r[1],r[2]))
        for l in open(R+'ren.txt'):
            a,n=l.rstrip('\n').split('=',1); C.add((a,a,P.get(a+'#self') or '',n))
    else:
        for a in rows:
            f=f'{S}/r2/R4/new/{a}.fin.json'
            if not os.path.exists(f): miss.append(a); continue
            j=json.load(open(f)); old={}
            for n,t in P.get(a) or []: old.setdefault(t,set()).add(n)
            new={}
            for n,t in j['calls']: new.setdefault(t,set()).add(n)
            for t in new:
                for n in new[t]-old.get(t,set()):
                    for o in old.get(t,set())-new[t] or {''}: C.add((a,t,o,n))
            if j['new']!=(P.get(a+'#self') or j['old']): C.add((a,a,P.get(a+'#self') or j['old'],j['new']))
    c={}
    for a,t,o,n in sorted(C):
        so,sn=sets(o),sets(n); k=('old in PDB' if so!='---' else 'old not')+' / '+('new in PDB' if sn!='---' else 'new not'); c[k]=c.get(k,0)+1
        if so!='---' and sn=='---': print('WRONG WAY?',K,a,'->',t,so,o[:170],'=>',n[:170],'| home',(P.get(t+'#self') or '')[:120])
        elif so!='---' and sn!='---': print('both',K,a,'->',t,so,o[:150],'=>',sn,n[:150],'| home',(P.get(t+'#self') or '')[:120])
        elif sn=='---' and n==(P.get(t+'#self') or '') and a!=t: print('home not PDB',K,a,'->',t,o[:120],'=>',n[:150])
    print('==',K,src,len(rows),'rows',len(C),'changes',c,'no plan object',miss)
