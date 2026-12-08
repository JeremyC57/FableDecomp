# nfix.py: NAME_FIXES lines for the STANDIN slots of triage.tsv not already in BEH7's NAME_FIXES: per slot address, the landed stand-in
# spelling and the PDB-set spelling(s) `?<Method>@<C>@@...` for the class C of the row's RTTI chain whose retail vftable first holds that address.
import os,re,sys
A=os.environ['A']; S=os.environ['S']; W=os.environ['W']
exec(open(A+'/tools/vtdiff.py').read().split('sv={')[0])
have={l.split('\t')[0] for l in open(S+'/w23/agentBEH7/NAME_FIXES.tsv')}
sets={}
for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv'),('Ego_d','egod_carved_names.tsv')):
    for l in open(W+'/ghidra_out/'+f,errors='replace'):
        if l.startswith('#'): continue
        p=l.rstrip('\n').split('\t'); n=p[0] if k=='Ego_d' else (p[1] if len(p)>1 else '')
        if n.startswith('?') and 'CAIStateGroup' in n: sets.setdefault(n,set()).add(k)
out=[]; seen=set()
for l in open(A+'/triage.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[3]!='STANDIN': continue
    chain=[x if x.startswith('CAIStateGroup') else 'CAIStateGroup_'+x for x in p[4].split('>')]
    for it in p[6].split(' '):
        q=it.split(':',3)
        if len(q)<4 or q[1]!='STANDIN': continue
        k,ad,sp=q[0],q[2],q[3]
        if ad in have or ad in seen: continue
        seen.add(ad)
        m=re.match(r'\?(?:\w+?_)?(\w+)@',sp) if sp.startswith('?') else None
        meth=re.match(r'\?(\w+)@',sp).group(1) if sp.startswith('?') else ''
        meth=meth.split('_')[-1] if meth.startswith(('CAIStateGroup','?')) else meth
        cands=[n for n in sets if any(n.startswith(f'?{meth}@{c}@@') for c in chain)]
        # the most-derived chain class whose name matches
        pick=None
        for c in chain:
            cc=[n for n in cands if n.startswith(f'?{meth}@{c}@@')]
            if cc: pick=cc; break
        src=' + '.join(sorted(set().union(*[sets[n] for n in pick]))) if pick else ''
        out.append(f'{ad}\t{sp}\t{";".join(pick) if pick else "UNRESOLVED"}\t{src or "no PDB-set spelling found for method "+meth+" on "+">".join(chain)}\tBEH8 triage (row {p[0]} {p[1]} slot {k})')
open(A+'/NAME_FIXES.tsv','w').write('address\twrong_landed_spelling\tright_spelling\tsources\tfound_by\n'+'\n'.join(out)+'\n')
print(len(out),'lines;',sum('UNRESOLVED' in x for x in out),'unresolved')
