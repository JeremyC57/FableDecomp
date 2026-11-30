import csv,sys,os
W='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/'
pool=[l.rstrip('\n').split('\t') for l in open(W+'agentNF551/POOL.tsv')][1:]
info={a:{} for a,_,_ in pool}
def load(path,keycol,hdr=True,tag=None,cols=None):
    rows=[l.rstrip('\n').split('\t') for l in open(path)]
    h=rows[0] if hdr else None
    for r in rows[1 if hdr else 0:]:
        a=r[keycol].lower().replace('0x','')
        if a in info:
            if h: d={h[i]:r[i] for i in range(min(len(h),len(r)))}
            else: d={i:r[i] for i in range(len(r))}
            info[a][tag]=d
load(W+'agentNF549/screen/pool0.tsv',0,False,'pool0')
load(W+'agentNF547/screen/pre_item1.tsv',0,True,'pi1')
load(W+'agentNF547/screen/pre_item3.tsv',0,True,'pi3')
load(W+'agentNF545/screen/item1_screen2.tsv',0,True,'s2')
load(W+'agentNF542/screen/SCREEN_RANKED.tsv',1,True,'sr')
load(W+'agentNF545/screen/nodecl_followups.tsv',0,False,'nodecl')
out=open(W+'agentNF551/screen/joined.tsv','w')
out.write('addr\tklass\tstatus\tsrc\tdiffclass\tscore\tverdict\tself\tpdb_target\tsource\tother_definers\textra\n')
for a,k,s in pool:
    d=info[a]; srcs=','.join(sorted(d))
    dc=sc=v=self=pt=src=od=ex=''
    for t in ('sr','s2','pi1','pi3'):
        if t in d:
            x=d[t]; dc=dc or x.get('diffclass',''); v=v or x.get('verdict',''); self=self or x.get('self',''); pt=pt or x.get('pdb_target',''); src=src or x.get('source',''); od=od or x.get('other_definers','')
    if 'sr' in d: sc=d['sr'].get('rank_score',''); ex=d['sr'].get('why','')
    if 'pool0' in d:
        x=d['pool0']; dc=dc or x[2]; ex+=' |pool0 macro='+x[3]+' src='+x[4]; pt=pt or x[5]
    if 'nodecl' in d: v='NODECL:'+d['nodecl'][2]
    out.write('\t'.join([a,k,s,srcs,dc,sc,v,self,pt,src,od,ex])+'\n')
