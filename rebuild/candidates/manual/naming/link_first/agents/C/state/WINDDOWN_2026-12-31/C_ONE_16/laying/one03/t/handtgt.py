"""handtgt.py HAND.tsv: is the address of every line that is not the row's own name a target in the row's bytes of Fable.exe (call/jmp or absolute value)?"""
import sys,subprocess,os,re
rows={}
for l in open(sys.argv[1],encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or not re.match('[0-9a-f]{8}$',q[0]): continue
    rows.setdefault(q[0],[]).append(q)
bad=n=0
for a,ls in rows.items():
    t=subprocess.run(['python3',os.environ['L']+'/t/xdis.py',a,'6000'],capture_output=True,text=True).stdout.lower().splitlines()
    vals=set()
    for x in t:
        vals|={int(v,16) for v in re.findall('0x([0-9a-f]+)',x.split(' ',1)[1])}
    for q in ls:
        if q[3]==a: continue
        n+=1
        if int(q[3],16) not in vals: bad+=1; print('NOT A TARGET',a,q[1][:60],q[2][:60],q[3])
print(n,'lines read,',bad,'not a target')
