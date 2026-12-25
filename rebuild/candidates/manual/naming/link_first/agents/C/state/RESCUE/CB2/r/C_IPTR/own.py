"""own.py KIT : the row's own function in r/KIT/e/ROW.obj: when the object does not define the name the row has at HEAD, the function that equals Fable.exe at the row's address gives the new name"""
import sys,os,re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; W=L+'../../wt_cb2_h/'; K=sys.argv[1]; R=L+'r/%s/'%K
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
o=[]
for a in open(R+'in.txt').read().split():
    ob=R+'e/%s.obj'%a
    if not os.path.exists(ob): print(a,'no object'); continue
    t=subprocess.run(['llvm-objdump','-t',ob],capture_output=True,text=True).stdout; D=re.findall(r'\(sec +[1-9]\d*\).*\(ty +20\).* (\S+)$',t,re.M)
    s=SS.get(a) or (re.search(r'(?m)^// Leaf: *(\S+)',open(L+'r/C_IPFAM/head/%s.cpp'%a,encoding='latin-1').read()) or [0,''])[1]
    if s in D: continue
    if not s.startswith('?'):
        c=[d for d in D if re.search(r'\?%s@'%re.escape(s),d)]
        if len(c)==1: print(a,'leaf only',s,c[0]); continue
    hit=[]
    for d in D:
        r=subprocess.run(['python3',L+'tools/eqretail.py',ob,a,re.escape(d)],capture_output=True,text=True).stdout.split('\n')[0]
        if ' EQ ' in r and r.startswith(d+' '): hit.append(d)
    print(a,'OLD',s,'NEW',hit); 
    if len(hit)==1: o.append('\t'.join((a,s,hit[0],a)))
open(R+'own.tsv','w').write('\n'.join(o)+'\n'*bool(o))
