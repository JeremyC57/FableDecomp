"""fwonly.py [-w] DIR|FILE.. : lines marked '// FableWin.pdb only' in class headers: does Ego_r have the name too (pdbnames/Ego_r.txt)? -w takes the wrong mark away (comment text only)"""
import sys,re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; E=set(x.strip() for x in open(S+'research/pdbnames/Ego_r.txt',errors='replace')); P={}
for x in E:
    m=re.match(r'\?(\w+)@(\w+)@@',x)
    if m: P.setdefault((m[2],m[1]),[]).append(x)
a=sys.argv[1:]; w='-w' in a; a=[x for x in a if x!='-w']; n=k=0
for p in a:
    for f in ([p] if os.path.isfile(p) else sorted(glob.glob(p+'/**/*.h',recursive=True))):
        t=open(f,encoding='latin-1',newline='').read(); l=t.split('\n'); c=None; ch=0
        for i,x in enumerate(l):
            m=re.match(r'\s*(?:class|struct) (\w+)[^;]*$',x.rstrip('\r'))
            if m: c=m[1]
            if '// FableWin.pdb only' in x and '(' in x.split('//')[0]:
                fn=re.search(r'(~?\w+)\(',x)[1]; q=P.get((c,fn)); n+=1
                if q:
                    k+=1; print('IN BOTH',f.replace(S,''),c,fn,q); ch=1
                    if w: l[i]=re.sub(r'\s*// FableWin\.pdb only(?=\r?$)','',x)
                else: print('fine   ',f.replace(S,'')[-70:],c,fn)
        if ch and w: open(f,'w',encoding='latin-1',newline='').write('\n'.join(l))
print('marks',n,'wrong',k)
