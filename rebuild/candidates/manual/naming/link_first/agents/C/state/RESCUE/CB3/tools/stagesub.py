# stagesub.py KIT ROW EDITS.py : EDITS.py holds E=[(old,new),..]; applies them to the row source in in/, b/ and the kit's stage and keeps FILES.tsv (sha1, lines) true
import sys,hashlib,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/'; K,r,ef=sys.argv[1:4]; d={}; exec(open(ef).read(),d); E=d['E']; h=lambda b: hashlib.sha1(b).hexdigest()
def sub(t,p):
    for a,x in E: assert t.count(a)==1,(p,t.count(a),a[:80]); t=t.replace(a,x)
    return t
W=[]
for D in (L+'../../codex_review/kits/'+K,L+'b/'+K):
    F=D+'/FILES.tsv'; ls=open(F,newline='').read().split('\n'); n=0
    for i,l in enumerate(ls):
        c=l.split('\t')
        if c[0].startswith('rebuild/src/compiled/') and c[0].endswith('_'+r+'.cpp'):
            p=D+'/'+c[3]; b=open(p,'rb').read(); assert h(b)==c[1],p; cr=b'\r\n' in b; k=[len(b.splitlines()),b.count(b'\n')].index(int(c[2]))
            b=sub(b.decode().replace('\r\n','\n'),p).encode(); b=b.replace(b'\n',b'\r\n') if cr else b; c[1]=h(b); c[2]=str([len(b.splitlines()),b.count(b'\n')][k]); ls[i]='\t'.join(c); W.append((p,b)); n+=1
    assert n==1; W.append((F,'\n'.join(ls).encode()))
p=L+f'in/{K}/src/{r}.cpp'
if os.path.exists(p): W.append((p,sub(open(p).read(),p).encode()))
for p,b in W: open(p,'wb').write(b)
print('written',len(W))
