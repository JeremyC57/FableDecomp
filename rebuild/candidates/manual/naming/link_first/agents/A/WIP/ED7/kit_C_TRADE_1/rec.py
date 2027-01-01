"""rec.py ROW : records the logs of the cases of tests/ROW.cpp on u.obj into tests/ROW.cpp; out of the second run only the places where something ends are kept"""
import os,re,sys,subprocess
K=os.environ['L']+'/kit_C_TRADE_1/'; a=sys.argv[1]; p=K+'tests/%s.cpp'%a; t=open(p).read()
Q=lambda s:'"'+s.replace('\\','\\\\').replace('"','\\"')+'"'
def lit(s):
    o=[]; 
    while len(s)>200: k=s.rfind(' ',0,200)+1 or 200; o.append(Q(s[:k])); s=s[k:]
    return '\n        '.join(o+[Q(s)])
g=t
while '@LOG@' in g: g=g.replace('@LOG@','"", ""',1)
open(p,'w').write(g); r=subprocess.run(['bash',K+'rt.sh',a],env=dict(os.environ,OUT='9000000',N='100'),capture_output=True,text=True); out=open(K+'tt/w_%s/out.txt'%a).read(); open(p,'w').write(t)
first=dict(re.findall(r'case (\d+) ran\n(.*)$',out,re.M)); second=dict(re.findall(r'^case (\d+) without other holders ran\n(.*)$',out,re.M)); bad=[l for l in out.split('\n') if re.match(a+r'[ :]',l)]
n=t.count('@LOG@'); print(a,'cases',n,'logs',len(first),len(second),'notes',len(bad)); [print(l[:700]) for l in bad[:6]]
if len(first)!=n or len(second)!=n: print(out[:600],out[-900:]); sys.exit(1)
for i in range(n):
    f,s=first[str(i)],second[str(i)]; w=f.split(' '); z=s.split(' '); ends=''; x=y=pos=0
    while y<len(z):
        if x<len(w) and z[y]==w[x] : pos+=len(w[x])+1; x+=1; y+=1; continue
        assert z[y]=='ends',(a,i,z[y-3:y+4],w[x-3:x+4]); ends+='%d %s|'%(pos,z[y+1]); y+=2
    assert x==len(w); t=t.replace('@LOG@',(lit(f) if len(f)<200 else lit(f))+', '+Q(ends),1)
os.makedirs(K+'rec',exist_ok=True); open(K+'rec/%s.cpp'%a,'w').write(t)
