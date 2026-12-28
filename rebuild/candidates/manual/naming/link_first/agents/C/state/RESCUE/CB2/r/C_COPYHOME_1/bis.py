import subprocess,re,os
R=os.environ['L']+'/r/C_COPYHOME_1'
j=open(R+'/v/j1.cpp',encoding='latin-1').read(); c=open(R+'/v/f5.cpp',encoding='latin-1').read()
dj=re.findall(r'^#define (FABLE_RETAIL_\w+)',j,re.M); dc=[d for d in re.findall(r'^#define (FABLE_RETAIL_\w+)',c,re.M) if d not in dj]
def run(ds,n='k'):
    open(f'{R}/v/{n}.cpp','w',encoding='latin-1').write(''.join('#define %s\n'%d for d in ds)+j)
    o=f'{R}/v/{n}.obj'
    if os.path.exists(o): os.remove(o)
    out=subprocess.run(['bash',R+'/i.sh',n],capture_output=True,text=True).stdout
    if not os.path.exists(o): return None,out[:300]
    m={l.split()[-2]:int(l.split()[-1]) for l in out.split('\n') if l.startswith(n+' ')}
    return m['00809d60'],m['0080a850']
print(len(dc)); print('all',run(dc))
for d in dc: 
    r=run([d]); 
    if r!=(0,0): print(d,r)
