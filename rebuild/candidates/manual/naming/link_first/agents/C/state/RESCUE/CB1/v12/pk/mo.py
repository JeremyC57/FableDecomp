import os,io,contextlib,re,glob
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/kits.py').read())
W=os.environ['W']; H=glob.glob(L+'/v12/kt/head_*')[0]
hd={}
for h in glob.glob(H+'/rebuild/include/**/*.h',recursive=True):
    for m in re.finditer(r'^(?:struct|class) (\w+)[^;]*$',open(h,encoding='latin-1').read(),re.M): hd.setdefault(m[1],[]).append(h.split('/include/')[1])
import subprocess
fs={x[-12:-4]:x for x in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
pre=set().union(*[kits[k] for k in('C_ATMOS_1','C_BANK_CLASS_1','C_EVENT_LISTS_1','C_SYSTEM_LIST_1')])
rowt={}
for t,n,f,w in AF:
    for r in w&pk: rowt.setdefault(r,[]).append((t,n,f))
mk=[];yes=[]
for r in sorted(rowt):
    if r in pre: continue
    s=open(H+'/'+fs[r],encoding='latin-1').read(); 
    k=re.findall(r'^(?:struct|class) (\w+)[^;]*$',re.sub(r'//.*','',s),re.M)
    if 'MakeOne' in s or 'EmitV' in s:
        mk.append(r); c=[x for x in k if x in hd]; print(r,rowt[r][0][:3],k,[ (x,hd[x][:2]) for x in c]); 
        if c: yes.append(r)
print(len(mk),len(yes)); print(len([r for r in rowt if r not in pre]))
