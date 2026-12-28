"""gen1.py: candidates from finished texts of others: every patch of the library that has a part for the file; both sides of the conflict files. -> eng/cand1.pkl {file: [(origin, text)]}"""
from patches import *
import pickle,wdata,os
WR,SRC,_=wdata.load();SV=pickle.load(open(ORD+'eng/survey.pkl','rb'));BROKEN={a for a,r in SV.items() if not isinstance(r,dict) or r['own']=='DIFFERENT'}
IX=pickle.load(open(ORD+'eng/libidx.pkl','rb'))
H=C.defaultdict(list)
for l in open(ORD+'HOW.tsv',errors='surrogateescape').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2] in('how','check','not applicable') and '/src/' in q[0]:H[q[0]].append(q)
def side(t,k):
    """conflict text with one side taken: 0 = W draft, 1 = other, 2 = other only where the draft side is empty of code"""
    return re.sub(r'<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n?',lambda m:m[1+k],t,flags=re.S)
def main():
    O={};n=C.Counter()
    for f in sorted(H):
        p=ORD+'ready/'+f
        if not os.path.exists(p):continue
        now=rd(p).replace('\r\n','\n');b=(bt(f) or '').replace('\r\n','\n');Z=[];seen={now}
        def add(o,t):
            if t is not None and t not in seen and '<<<<<<<' not in t:seen.add(t);Z.append((o,t));n[o.split(':')[0]]+=1
        m=ORD+'ready_merge/'+f
        if os.path.exists(m):
            t=rd(m).replace('\r\n','\n');add('merge: the prepared change where both change a line',side(t,1))
        for q in sorted(IX.get(f,()),key=lambda q:('RESCUE' in q,q)):
            h=parts(q)[f];nm='patch: '+q.replace(S,'').replace(W,'')
            z=patch(b,h) if b else patch('',h)
            if z is None:
                add(nm+' (on the finished text)',patch(now,h));continue
            if z==b:continue
            y,c=merge3(now,b,z)
            if not c:add(nm,y)
            else:add(nm+' (its side where both change a line)',side(y,1))
            add(nm+' (its text alone)',z)
        if fa(f) in BROKEN:
            for o,x in(('the text without the line edits',rd(SRC[f]['path']).replace('\r\n','\n') if f in SRC else (wt(f) or '').replace('\r\n','\n')),):add(o,x)
        if Z:O[f]=Z[:9]+[z for z in Z[9:] if z[0].startswith('the text')]
    pickle.dump(O,open(ORD+'eng/cand1.pkl','wb'));print(len(O),'files with candidates',sum(map(len,O.values())),dict(n))
if __name__=='__main__':main()
