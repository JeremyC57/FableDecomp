# alcheck.py OBJ.. : every function of the object that has a home: equal to Fable.exe or not, and its section alignment
import subprocess,os,re,sys
L=os.environ['L']+'/'; S='/tmp/claude-0/s/912842151751/scratchpad/'; SS={}
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); SS.setdefault(q[1],q[0])
for k in '1234':
    for l in open(L+'r/C_AISTATE_%s/new_names.tsv'%k):
        q=l.split()
        if len(q)>1: SS[q[1]]=q[0]
for o in sys.argv[1:]:
    a=os.path.basename(o)[:8]; t=subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout
    h=subprocess.run(['llvm-readobj','--sections',o],capture_output=True,text=True).stdout
    al={m[1]:1<<(((int(m[2],16)>>20)&15)-1) for m in re.finditer(r'Number: (\d+)\n(?:(?!Number:).*\n)*?\s*Characteristics \[ \(0x(\w+)\)',h) if (int(m[2],16)>>20)&15}
    for m in re.finditer(r'\(sec +(\d+)\)\(fl 0x00\)\(ty +20\)\(scl +2\) \(nx 0\) 0x0+ (\S+)',t):
        n=m[2]
        if m[1]=='0' or n not in SS: continue
        r=subprocess.run(['python3',L+'tools/eqretail.py',o,SS[n],'^'+re.escape(n)],capture_output=True,text=True,cwd=S+'wt_cb2_g').stdout
        print(a,SS[n],n[:64],'EQ' if re.search(r'\d EQ\b',r) else 'NEQ','align',al.get(m[1]),'<-- own' if SS[n]==a else '')
