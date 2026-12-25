"""batch2.py <from> <to>: rowfix on the rows [from,to) of the list; work/fix2/<addr>.pkl. TODO in work/todo.txt restricts the list"""
import sys,os,pickle,rowfix2 as F
rows=sorted(o for o,z in F.EM.items() if any(v!='right' for v in z.values()))
p=F.R+'todo.txt'
if os.path.exists(p): s=set(open(p).read().split()); rows=[r for r in rows if r in s]
if __name__=='__main__':
    os.makedirs(F.R+'fix2',exist_ok=True); k=0
    for o in rows[int(sys.argv[1]):int(sys.argv[2])]:
        q=F.R+'fix2/'+o+'.pkl'
        if os.path.exists(q) and not os.environ.get('REDO'):
            z=pickle.load(open(q,'rb'))
            if z['ok']: k+=1; continue
        z=F.fix(o); pickle.dump(z,open(F.R+'fix2/'+o+'.pkl','wb')); k+=z['ok']
    print(sys.argv[1],k,flush=True)
