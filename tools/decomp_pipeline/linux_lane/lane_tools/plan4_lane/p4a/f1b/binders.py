import sys,re,os
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
rows=sys.argv[1].split(',')
info={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p4a/c7/f1sel_info.tsv')}
ent=CP.catalog('.')
P,miss=CP.pairs('.',S+'/census/cache',ent=ent)
B=CP.binders(P)
ss={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.count('\t')>=2}
print('# miss',len(miss), [m for m in miss if m in rows])
for a in rows:
    src=open('rebuild/src/compiled/'+ent[a]['Source']).read()
    m=re.search(r'^// Leaf: (\S+)',src,re.M); leaf=m.group(1) if m else '-'
    old=ss.get(a,'-'); self_=P.get(a+'#self','-')
    bs=sorted(set(r for (sym,t),rs in B.items() if sym in (old,leaf,self_) for r in rs if r!=a))
    tgt=sorted(set(t for (sym,t),rs in B.items() if sym in (old,leaf,self_)))
    print('\t'.join([a,info[a][1],'leaf='+leaf,'ss='+old,'cself='+str(self_),'hint='+info[a][3],'binders='+','.join(bs),'tgts='+','.join(tgt)]))
