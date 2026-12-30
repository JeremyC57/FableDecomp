"""tables.py: BASE, LABELS, MANIFEST_RELABEL, CATALOG_EDITS (flags kept, Module), DESCRIPTIVE, EXPECTED_ADD of in/C_NCURE_6; after n17/hand.py"""
import re,os,glob,hashlib
S='SCRATCH'; L=S+'/lanes/CB3/'; I=L+'in/C_NCURE_6/'; H=S+'/wt_cb3_t/'; T=H+'rebuild/oracles/'; rows=open(I+'rows.txt').read().split(); w=lambda f,t: open(I+f,'w').write(t)
h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest()
w('BASE.tsv',''.join('/rebuild/include/engine/%s\t%s\n'%(b,h(H+'rebuild/include/engine/'+b)) for b in sorted(os.listdir(I+'hdr')))+''.join('%s\t%s\n'%(r,h(glob.glob(H+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0])) for r in rows))
RP={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:3] for l in open(L+'nc6/rawpdb.tsv')}; LF={r:RP[r][1] for r in rows}
man={l.split('\t')[0]:l.split('\t')[1:3] for l in open(H+'rebuild/manifest/functions.tsv',errors='replace')}
ps=open(H+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); mod=lambda r:re.search(r"Module = '([^']*)'",re.search(r"Address = '%s'.*?\n    \}"%r,ps,re.S)[0])[1]
NM={'005c1121':('std','fill'),'0063fd40':('CThingSearchTools','GetAllThingsInRoughArea'),'0064a639':('NPlayerGui::CDrawGuildSeal','Draw'),'00656677':('CThing','PeekTC<CTCBattleCharge const>'),'00660dd8':('CThing','GetTC<CTCVillageMember>'),'0066a1e0':('CThingSearchTools','ForEachInRoughArea'),'0079a610':('CTCSummonSpell','GetResetCreatureManaCost'),'007e2780':('CTCFineDialogue','Reset')}
C=[l for l in open(I+'CATALOG_EDITS.tsv').read().split('\n')[1:] if l and l.split('\t')[1]!='Module'];M=[];LB=[]
for r,(m,n) in sorted(NM.items()):
    if mod(r)!=m: C.append('%s\tModule\t%s\t%s'%(r,mod(r),m))
    if man[r]!=[n,m]: M.append('%s\t%s\t%s\t%s\t%s\n'%(r,m,n,man[r][0],man[r][1]))
    LB.append('%s\t%s::%s\tpdb:%s\n'%(r,m,n,RP[r][0]))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew\n'+''.join(l+'\n' for l in sorted(C))); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join(M)); w('LABELS.tsv','address\tname\tevidence\n'+''.join(LB))
# ---- forecast
rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,errors='replace')]
st={q[0]:q[3] for q in rd(L+'nc6/trk/NAMES.tsv')}; hd={q[0]:q[1] for q in rd(T+'descriptive_names.tsv') if len(q)>1}; self_={}
for q in rd(T+'self_symbols.tsv'): self_.setdefault(q[0],[]).append(q[1])
n=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s); P=set()
for f in('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for q in rd(H+'ghidra_out/'+f+'.tsv'): P.update(n(x) for x in q if x.startswith('?'))
B={}
for q in rd(T+'reloc_bindings.tsv'):
    if len(q)>2: B.setdefault(q[1],[]).append((q[0],q[2]))
E={}; HN=rd(I+'HAND.tsv')[1:]; new={}
for q in HN: new.setdefault(q[3],set()).add(q[2])
D=[]
for t in sorted(set(new)|set(rows)):
    if not re.fullmatch('[0-9a-f]{8}',t): print('TARGET?',t,new[t]); continue
    if t>='01200000' and t<'01210000' or t>='01230000': print('data',t,sorted(x[:90] for x in new[t])); continue
    names={n(LF[t])} if t in rows else {n(x) for x in self_.get(t,[])}; out={n(a) for a,x in B.get(t,[]) if x not in rows}; kit={n(x) for x in new.get(t,())}
    allv=names|out|kit; good=len(allv)==1; x=next(iter(kit or names))
    v=None
    if good: v='agree_pdb' if x in P or (t in rows and RP[t][0]) else 'agree_descriptive' if n(hd.get(t,''))==x else 'agree_std' if '@std@@' in x else '?'
    if v!=st.get(t) or t in new: print(t,'IN ' if t in rows else 'out',st.get(t),'->',v,'' if good else 'names: '+' || '.join(sorted(q[:80] for q in allv)),x[:110])
    if v and v!=st.get(t): E[t]=v
w('EXPECTED_ADD.tsv',''.join('%s\t%s\t%s\n'%(a,st.get(a,'-'),v) for a,v in sorted(E.items())))
print(len(C),'catalog',len(M),'relabel',len(LB),'labels',len(E),'moves')
