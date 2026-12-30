"""all.py [ROW..]: compile src/ROW.cpp, compare the row's own function (name from // Leaf:) with Fable.exe"""
import sys,os,re,subprocess
L=os.environ['L']; B=L+'/x24/'; sys.path.insert(0,L+'/x5'); import fn
FL=dict(l.rstrip('\n').split('\t') for l in open(B+'flags.tsv')) if os.path.exists(B+'flags.tsv') else {}
NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); R=sys.argv[1:] or sorted(f[:8] for f in os.listdir(B+'src'))
for r in R:
    t=open(B+f'src/{r}.cpp').read(); s=NM.get(r) or re.search(r'^// Leaf: *(\S+)',t,re.M).group(1); o=B+f'obj/n/{r}.obj'
    x=subprocess.run(['bash',B+'cc.sh',B+f'src/{r}.cpp',o]+FL.get(r,'/O2 /Oy').split(),capture_output=True,text=True).stdout
    if not os.path.exists(o): print(r,'NO OBJECT',x[:400]); continue
    q=subprocess.run(['python3',L+'/x5/fn.py',o,r,s],capture_output=True,text=True).stdout.split('|')[0].strip().split('\n')[-1]
    print(r,q[9:],s[:110],('warn '+x[:150]) if 'warning' in x else '')
