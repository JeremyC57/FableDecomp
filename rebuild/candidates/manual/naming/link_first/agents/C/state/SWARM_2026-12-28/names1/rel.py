from evalx import *
import dem
D=pickle.load(open(HERE+'dec.pkl','rb')); R=pickle.load(open(HERE+'ev_l1.pkl','rb')) if os.path.exists(HERE+'ev_l1.pkl') else {}; perA,G=pickle.load(open(HERE+'an3.pkl','rb')) if os.path.exists(HERE+'an3.pkl') else ({},{})
def good(a):
    r=R.get(a); return r and r['v'] in('NAME_ONLY','SAME') and r['own']=='equal' and not r['left'] and r['selfok']
def rel(o,n):
    a,b=dem.split(o),dem.split(n)
    if not a or not b: return 'unparsed'
    if a['data'] or b['data']: return 'data '+('type only' if a['q'][-1]==b['q'][-1] else 'name')
    m=lambda z:bool(z['acc'])
    if m(a)!=m(b): return 'free<->member'
    t=[]
    if a['q'][-1].split('<')[0]!=b['q'][-1].split('<')[0]: t.append('name')
    elif a['q'][-1]!=b['q'][-1]: t.append('targs')
    if a['q'][:-1]!=b['q'][:-1]: t.append('scope')
    st=lambda x:None if x is None else [re.sub(r'\b(class|struct|enum|union) ','',q) for q in x]
    if a['args']!=b['args']: t.append('keys' if st(a['args'])==st(b['args']) else 'args' if a['args'] and b['args'] and len(a['args'])==len(b['args']) else 'argcount')
    if a['ret']!=b['ret']: t.append('ret')
    if a['cc']!=b['cc']: t.append('cc')
    if (a['acc'],a['virt'],a['const'],a['st'])!=(b['acc'],b['virt'],b['const'],b['st']): t.append('access')
    return '+'.join(t) or 'same?'
if __name__=='__main__':
    c=collections.Counter(); ex=collections.defaultdict(list); names=[]
    todo=[]
    for x,(own,extra) in perA.items():
        w=D[x]['right']
        for a in own:
            if good(a): c['done']+=1; continue
            olds=[s for s,v in BYT[x].items() if a in v and nn(s)!=nn(w)]
            if a==x and nn(P.get(x+'#self',''))!=nn(w): olds.append(P[x+'#self'])
            for o in set(olds): todo.append((x,a,o,w))
    dem.load([q[2] for q in todo]+[q[3] for q in todo])
    for q in todo: 
        k=('home ' if q[0]==q[1] else 'call ')+rel(q[2],q[3]); c[k]+=1; ex[k].append(q)
    for k,v in c.most_common(70): print(v,k)
    pickle.dump(todo,open(HERE+'todo.pkl','wb'))
