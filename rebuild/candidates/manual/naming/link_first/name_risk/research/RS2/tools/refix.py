"""refix.py: rows whose final pass failed are done again with the final headers (rowfix2 / fnrow), picked again and verified again"""
import os,pickle,glob,subprocess,sys,clp
R=clp.R; P=pickle.load(open(R+'pick.pkl','rb')); bad=[]
for a in P:
    p=R+'ver/'+a+'.pkl'
    if not os.path.exists(p) or not pickle.load(open(p,'rb'))['good']: bad.append((a,P[a][0]))
print(len(bad),bad[:60],flush=True)
import rowfix2,fnrow,verify
for a,k in bad:
    for q in ('fix2',) if k in('fix2','header') else (k,):
        f=R+q+'/'+a+'.pkl'
        if not os.path.exists(f) or q=='del': continue
        try: z=rowfix2.fix(a) if q=='fix2' else fnrow.make(a)
        except Exception as e: z=dict(ok=False,why='script %r'%e,tried=['script %r'%e],notes=[],text='')
        z['crlf']=z.get('crlf',pickle.load(open(f,'rb')).get('crlf')); pickle.dump(z,open(f,'wb')); print(a,q,z['ok'],str(z.get('why') or z.get('tried'))[:140],flush=True)
subprocess.run([sys.executable,'verify.py','pick']); P=pickle.load(open(R+'pick.pkl','rb')); L=sorted(P)
for a,k in bad:
    try: os.remove(R+'ver/'+a+'.pkl')
    except OSError: pass
    if a in P: i=L.index(a); subprocess.run([sys.executable,'verify.py','run',str(i),str(i+1)])
print('refix done',flush=True)
