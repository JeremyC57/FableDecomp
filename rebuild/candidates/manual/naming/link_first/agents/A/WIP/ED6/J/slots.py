# complete text of copy (left) and Fable.exe (right): branch targets and names left out, then one-to-one renaming of stack slots
import sys,re,subprocess,os,collections
t=subprocess.run([sys.executable,'-B','w/T7/side.py',sys.argv[1],sys.argv[2]],capture_output=True,text=True,env=dict(os.environ,NI='2000')).stdout.split('\n')
L=[];R=[]
for l in t:
    if '|' not in l[56:62] or l.startswith(('  -- ','=====')): continue
    a,b=l[:58].strip(),l[59:].strip()
    def n(s):
        s=s.split(' ',1)[1] if ' ' in s else s
        op=s.split(' ')[0]
        if op[0]=='j' or op=='call': return op
        s=re.split(r' \?| \$| L0| _',s)[0].rstrip()
        return re.sub(r'(?<![\w-])0(?= |$)','0',s)
    if a: L.append((a,n(a)))
    if b: R.append((b,n(b)))
print(len(L),len(R),'instructions'); M=collections.defaultdict(collections.Counter); bad=0
for (a,x),(b,y) in zip(L,R):
    sx,sy=re.findall(r'\[ebp - (\w+)\]',x),re.findall(r'\[ebp - (\w+)\]',y)
    for p,q in zip(sx,sy): M[p][q]+=1
    if re.sub(r'\[ebp - \w+\]','S',x)!=re.sub(r'\[ebp - \w+\]','S',y): bad+=1; print('   ',a[:60].ljust(60),'|',b[:60])
print('other lines',bad); print({k:dict(v) for k,v in M.items() if list(v)!=[k]})
