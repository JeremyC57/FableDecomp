import os,re,sys,subprocess
src=open(os.environ['L']+'/nc/access.py').read().split("print('pdb keys'")[0]; exec(src)
for s in ['??0CShaderResource@@QAE@XZ']: print('control',s,'->',pdb.get(key(s)))
# every compared name of the kit with its letter turned to another access of the same kind must be found as wrong
n=miss=0
for a in open(KD+'rows.txt').read().split():
    for l in subprocess.run(['llvm-nm',KD+'_work/obj/%s.new.obj'%a],capture_output=True,text=True).stdout.splitlines():
        s=l.split()[-1]; k=key(s)
        if k and k in pdb and s in pdb[k]:
            i=int(re.search(r'#(\d)',k)[1]); 
            for c in G[i]:
                t=re.sub(r'#\d',lambda m:c,k,count=1)
                if t not in pdb[k]: n+=1; miss+= key(t)!=k
print('turned letters',n,'not noticed',miss)
