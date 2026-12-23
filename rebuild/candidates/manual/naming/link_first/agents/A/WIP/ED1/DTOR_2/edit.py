"""edit.py ROOT : definition classes whose deleting destructor calls the base's destructor: RS3's text (CIVCountedPointeeBase model) plus RS5's destructor line"""
import os,re,subprocess,sys,glob
S=os.environ['S']; root=sys.argv[1]; K=os.environ['KEEP']+'/DTOR_2/'; W='00454d9e 00454df4 00454f32 00455cd1 00455da3 0045604d 004560e1 00456f71 00457073 004570d3 00457178 00457716 00457776 00457973 00458033 004581f8 00458c19 00459102 00459a6f 00459bb6 004de8c2 004e1195 006e7630'.split()
R=[]
for a in W:
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
    if subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',f]).returncode: print('changed',a); continue
    p=S+'/research/RS3/rows/'+os.path.basename(f); src=p if os.path.exists(p) else f; how='RS3' if src==p else 'HEAD'
    t=open(src,encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
    d=open(glob.glob(S+'/research/RS5/patches/%s*.diff'%a)[0],encoding='utf-8',errors='surrogateescape').read()
    add=[l[1:] for l in d.split('\n') if l.startswith('+') and not l.startswith('+++')]; rem=[l for l in d.split('\n') if l.startswith('-') and not l.startswith('---')]
    m=re.search(r'virtual (~\w+)\(\)',' '.join(add)); c=m[1][1:]
    if '~'+c+'()' in t: how+=' has it'
    else:
        x=re.search(r'(?m)^[^\n]*\b%s\(\)( : [^\n]*)?;[^\n]*\n'%c,t)
        if rem or len(add)>1 or not x: how+=' LOOK add=%d rem=%d'%(len(add),len(rem))
        if x: t=t[:x.end()]+'    public: virtual ~%s();   // its own function in retail\n'%c+t[x.end():]
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t); R.append(a); print(a,how,c)
open(K+'rows.txt','w').write('\n'.join(R)+'\n')
