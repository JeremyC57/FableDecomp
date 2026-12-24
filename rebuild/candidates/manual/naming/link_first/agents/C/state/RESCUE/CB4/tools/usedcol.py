# usedcol.py KIT: 4th column "Used (open work) in" in README's table of differing copies: rows where a section of the same object refers to the copy (usedcp.py)
import subprocess,sys,os,re,ast,collections
K=sys.argv[1]; D=os.environ['KITS']+'/'+K+'/README.md'; U=collections.defaultdict(list); n=u=0
for l in subprocess.run(['python3',os.environ['L']+'/tools/usedcp.py',K],capture_output=True,text=True).stdout.splitlines():
    a,x=l.rsplit(' <- ',1); r,s=a.split(' ',1); n+=1
    if ast.literal_eval(x): U[s].append('0x'+r.upper()); u+=1
t=open(D).read(); i=t.index('## Copies that differ'); j=t.index('\n## ',i+5); b=t[i:j]
b=b.replace('| Copy | Landed function | Rows |\n|---|---|---|','| Copy | Landed function | Rows | Used (open work) in |\n|---|---|---|---|')
b=re.sub(r'^(\| `(\S+)` \| 0x\w+ \| \d+: [^|]*\|)$',lambda m:m[1]+' '+(' '.join(U.get(m[2],[])) or 'none')+' |',b,flags=re.M)
b=b.replace('what they do differently was not run.','what they do differently was not run. None of them is used: no class table and no function of the same object refers to one.') if u==0 else b.replace('what they do differently was not run.',f'what they do differently was not run. {u} of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other {n-u}.')
open(D,'w').write(t[:i]+b+t[j:]); print(K,n,'copies',u,'used')
