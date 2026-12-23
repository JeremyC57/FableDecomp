"""tally.py: one status per input entry from plan.tsv, result.json, fold.json, thin.json, classdel.json -> tmp/tally.json"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
def load(n): return json.load(open(T+'/tmp/%s.json'%n)) if os.path.exists(T+'/tmp/%s.json'%n) else {}
def tally():
    E=entries(); cl=claims(); bp=bplan(); PL=tsv(T+'/tmp/plan.tsv'); RES=load('result'); FO=load('fold'); TH=load('thin'); CD=load('classdel'); D={int(r['i']):r for r in tsv(T+'/tmp/decide.tsv')}
    thin={h:(v[0],'thin') for h,v in TH.items() if v[0]}; thin.update({h:(v[0],'classdel') for h,v in CD.items() if v[0]})
    ED=C.defaultdict(list)
    for r in PL:
        i=int(r['i']); a=r['row']; how='hand'; why=r['why']; q=RES.get(a,{}); f=FO.get(a,{})
        if held(cl,a) or a in bp: how='B'
        elif a in thin: how='thin'
        elif q.get('text') and r['i'] in q.get('done',[]) and all(b[0]!=r['i'] for b in q.get('bad',[])): how='respell'
        elif f.get('verdict')=='PROVEN' and r['i'] in f['ids']: how='header'
        elif r['state']=='auto':
            b=[b for b in q.get('bad',[]) if b[0]==r['i']]; why='tried: '+(b[0][1]+' '+b[0][2] if b else q.get('verdict','not run')+' '+q.get('note',''))
        elif f: why=r['why']+' / '+f.get('note','')
        ED[i].append(dict(row=a,side=r['side'],how=how,why=re.sub(r'\s+',' ',re.sub(r'[zZ]:\\\S*\\','',why))[:260],X=r['X'],N=r['N']))
    st={}
    for i in range(len(E)):
        L=ED[i]; mine=[e for e in L if e['how']!='B']
        st[i]='for_others' if not mine else 'hand' if any(e['how']=='hand' for e in mine) else 'auto'
    return E,D,ED,st,thin
if __name__=='__main__':
    E,D,ED,st,thin=tally(); print(C.Counter(st.values()),'edits',C.Counter(e['how'] for L in ED.values() for e in L),'thin',len(thin))
    h=C.Counter()
    for i,L in ED.items():
        if st[i]=='hand': h[re.sub(r'[\w:~<>*, ]*_00[0-9a-f]{6}\w*|\b[CS][A-Z]\w+|\b\d+\b|<.*','#',next(e['why'] for e in L if e['how']=='hand'))[:80]]+=1
    for x,v in h.most_common(60): print(v,x)
