"""putout.py: puts the result of the two steps into out/src/<row>.cpp and out/hdr/engine/, and the changed headers into the check tree vt (never into a shared file)"""
import os,pickle,glob,shutil
S=os.environ['S']; R=S+'/research/RS2/work/'; O=S+'/out/'; shutil.rmtree(O,ignore_errors=True); os.makedirs(O+'src'); os.makedirs(O+'hdr/engine'); I=S+'/vt/rebuild/include/engine/'; H=S+'/wt_gen/rebuild/include/engine/'
how={}
for p in sorted(glob.glob(R+'fix2/*.pkl')):
    a=os.path.basename(p)[:8]; z=pickle.load(open(p,'rb')); q=R+f'fix3/{a}.pkl'; y=pickle.load(open(q,'rb')) if os.path.exists(q) else {'ok':False}
    v=R+f'fix4/{a}.pkl'
    if y['ok']: how[a]=('header',y); t=y['text']
    elif os.path.exists(v): t=pickle.load(open(v,'rb')); how[a]=('thin',t); t=t['text']
    elif z['ok']: how[a]=('own class',z); t=z['text']
    else: continue
    open(O+f'src/{a}.cpp','w',encoding='utf-8',errors='surrogateescape',newline='').write(t.replace('\r\n','\n'))
for p in sorted(glob.glob(R+'fix5/*.pkl')):                  # constructor and destructor in one file (pair.py)
    a=os.path.basename(p)[:8]; z=pickle.load(open(p,'rb')); how[a]=(z['how'],z); open(O+f'src/{a}.cpp','w',encoding='utf-8',errors='surrogateescape',newline='').write(z['text'])
for p in sorted(glob.glob(S+'/handsrc/*.cpp')):              # sources written by hand for this run (homes with their real name, rows that the program cannot do)
    a=os.path.basename(p)[:8]; how[a]=('hand',{}); shutil.copy(p,O+f'src/{a}.cpp')
import ct
for a in how:                                                # thin rows include the constructor's file of the tree
    d=ct.path(a).replace(ct.W+'/',S+'/vt/')
    if os.path.exists(d): os.remove(d)
    shutil.copy(O+f'src/{a}.cpp',d)
import prune; KH=prune.keep([O+f'src/{a}.cpp' for a in how],R+'ov/engine',H); print('headers not needed:',' '.join(sorted(set(os.listdir(R+'ov/engine'))-KH)) or 'none')
for f in sorted(KH):
    shutil.copy(R+'ov/engine/'+f,O+'hdr/engine/'+f); d=I+f
    if os.path.exists(d): os.remove(d)                    # the tree's files are links: remove, then write
    shutil.copy(R+'ov/engine/'+f,d)
open(O+'rows.txt','w').write('\n'.join(sorted(how))+'\n'); print(len(how),'rows',{k:sum(h[0]==k for h in how.values()) for k in ('header','thin','own class','hand')})
