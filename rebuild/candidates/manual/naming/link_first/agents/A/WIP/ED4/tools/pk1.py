"""pk1.py ADDR... : every text function that $L/try/ADDR.obj defines and that has a home in self_symbols.tsv or reloc_bindings.tsv, compared with retail at that home (dcmp.py)"""
import os,sys,subprocess
L=os.environ['L']; W=os.environ['W']; own={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and not q[1].startswith('_$'): own.setdefault(q[1],q[0])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and not q[0].startswith('_$') and len(q[1])==8: own.setdefault(q[0],q[1])
for a in sys.argv[1:]:
    o='%s/try/%s.obj'%(L,a); n=b=0
    for l in subprocess.run(['llvm-nm','--defined-only',o],capture_output=True,text=True).stdout.splitlines():
        q=l.split()
        if len(q)<3 or q[1] not in 'Tt' or q[2] not in own or own[q[2]]==a: continue
        r=subprocess.run(['python3',L+'/tools/dcmp.py',o,q[2],own[q[2]]],capture_output=True,text=True).stdout.split('\n')[0]; n+=1
        if 'EQUAL' not in r or 'NOT' in r: b+=1; print(a,'NEQ',own[q[2]],q[2][:150],'|',r[-60:])
    print(a,n,'copies with a home,',b,'differ')
