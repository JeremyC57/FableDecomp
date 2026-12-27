"""srcrebase.py KIT FOLDER [OLD=NEW...]: for every row source that a kit of k/KIT/base.lst edits too, KIT.patch's part becomes the difference from the text after those kits.
Edited rows: the new text is FOLDER/src/ADDR.cpp. Unwind rows: the text after the base kits with each OLD replaced by NEW. Run after mkkit.sh, again after each run of it."""
import os,re,sys,glob,subprocess,difflib
L=os.environ['L']; K,F=sys.argv[1:3]; sub=[x.split('=',1) for x in sys.argv[3:]]; H=glob.glob(L+'/v12/kt/head_*')[0]
sp=lambda p:[x for x in re.split(r'(?m)^(?=diff --git )',open(p,encoding='latin-1',newline='').read())]
nm=lambda x:(re.match(r'diff --git a/(rebuild/src/\S+) ',x) or [None,None])[1]
p=L+'/k/%s.patch'%K; parts=sp(p); base={}
for k in open(L+'/k/%s/base.lst'%K).read().split():
    for x in sp(L+'/k/%s.patch'%k):
        if nm(x): base.setdefault(nm(x),[]).append((k,x))
tmp=L+'/pm/sr'; os.makedirs(tmp,exist_ok=True)
for i,x in enumerate(parts):
    n=nm(x)
    if not n or n not in base: continue
    a=n[-12:-4]; T=tmp+'/f'; open(T,'wb').write(open(H+'/'+n,'rb').read())
    for k,b in base[n]:
        open(tmp+'/p','w',encoding='latin-1',newline='').write(b); r=subprocess.run(['patch','-s','--no-backup-if-mismatch',T,tmp+'/p'],capture_output=True,text=True); assert r.returncode==0,(n,k,r.stdout)
    o=open(T,encoding='latin-1',newline='').read(); s=L+'/v12/%s/src/%s.cpp'%(F,a)
    if os.path.exists(s): t=open(s,encoding='latin-1',newline='').read()
    else:
        t=o
        for u,v in sub: t=t.replace(u,v) if a.startswith('01') else t
    ls=lambda z:[y for y in re.split(r'(?<=\n)',z) if y]
    d=''.join(y if y.endswith('\n') else y+'\n\\ No newline at end of file\n' for y in difflib.unified_diff(ls(o),ls(t),'a/'+n,'b/'+n)); parts[i]='diff --git a/%s b/%s\n'%(n,n)+d if d else ''
    print(a,'base',[k for k,_ in base[n]],'-',sum(l[0]=='-' for l in d.split('\n')[2:] if l),'+',sum(l[0]=='+' for l in d.split('\n')[2:] if l),'SAME TEXT' if not d else '')
open(p,'w',encoding='latin-1',newline='').write(''.join(parts))
