"""gates.py: the two header rules of the landing on each proven text (hdr_gate.py warnings gained over W's text; local_models.py STOP / REVIEW), and the ASM / volatile words.
Row texts only; the gate itself is not run. -> tmp/gates.json {row: [stops, reviews]}   --test: two deliberate cases"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
os.chdir(W); K=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.path.insert(0,K)
import hdr_gate as HG, local_models as LM
ent=CP.catalog(W)
HD={os.path.basename(p)[:-2] for p in glob.glob(W+'/rebuild/include/engine/*.h')}; HN=C.defaultdict(list)
for h in HD:
    for i,c in enumerate(h):
        if c=='_': HN[h[i+1:]].append(h)
IX=LM.header_index()
def gate(a,new,old=None):
    p=src(ent,a); old=old if old is not None else open(p,encoding='latin1').read().replace('\r\n','\n'); rel=os.path.relpath(p,W); mod=ent[a].get('Module','')
    st=sorted(HG.warnings(new,rel,mod)-HG.warnings(old,rel,mod)); rv=[]
    for c in sorted(LM.models(new)-LM.models(old)):
        if c in HD or c in HN: st.append('new local model of %s, header engine/%s.h'%(c,c if c in HD else HN[c][0]))
        else: rv.append(c+(' (also in %s)'%IX[c][0] if IX.get(c) else ''))
    c=lambda t: len(re.findall(r'\b(__asm|_emit|naked|volatile)\b',re.sub(r'//.*','',t)))
    if c(new)>c(old): st.append('asm or volatile word gained')
    return st,rv
if __name__=='__main__':
    R=json.load(open(T+'/tmp/result.json')); a='00af6ed0' if R.get('00af6ed0',{}).get('text') else next(x for x in R if R[x].get('text'))
    if sys.argv[1:]==['--test']:
        o=open(src(ent,a),encoding='latin1').read()
        assert any('CEngineScene' in x for x in gate(a,o+'\nclass CEngineScene { public: int a; };\n')[0]); assert gate(a,o+'\nvolatile int q;\n')[0]; assert gate(a,o)==([],[]); print('gates.py: 3 deliberate cases right'); sys.exit()
    TX={x:r['text'] for x,r in R.items() if r.get('text')}
    F=json.load(open(T+'/tmp/fold.json')); TX.update({x:r['text'] for x,r in F.items() if r.get('text') and r['verdict']=='PROVEN'})
    G={x:gate(x,t) for x,t in TX.items()}; json.dump(G,open(T+'/tmp/gates.json','w'),indent=0)
    print(len(G),'rows; with a stop',sum(bool(g[0]) for g in G.values()),'only review',sum(bool(g[1]) and not g[0] for g in G.values()))
