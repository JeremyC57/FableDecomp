"""selfwas.py KIT...: comment lines 'the self was' in the added lines of k/KIT.patch against the row's Leaf line, HEAD's self and the kit label"""
import os,re,sys,subprocess
L=os.environ['L']; S=os.environ['S']; base=os.environ.get('BASEREF','origin/FullDecomp-C')
old={}
for l in subprocess.run(['git','-C',S+'/wt_coord','show',base+':rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True,errors='replace').stdout.split('\n'):
    q=l.split('\t')
    if len(q)>1: old.setdefault(q[0],set()).add(q[1])
for k in sys.argv[1:]:
    n=same=wrong=lab=0; hand={}
    for l in open(L+'/k/%s/HAND.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[3].lower().replace('0x','')==q[0].lower(): hand.setdefault(q[0],set()).add(q[1])
    for p in re.split(r'(?m)^(?=diff --git )',open(L+'/k/%s.patch'%k,encoding='latin-1').read()):
        m=re.match(r'diff --git a/(\S+)',p)
        if not m or not m[1].endswith('.cpp') or 'rebuild/src' not in m[1]: continue
        a=m[1][-12:-4]; add=[x[1:] for x in p.split('\n') if x[:1]=='+' and x[:3]!='+++']; ctx=[x[1:] for x in p.split('\n') if x[:1] in '+ ' and x[:3]!='+++']
        leaf=[x.split('Leaf:')[1].split()[0].strip('"') for x in ctx if x.startswith('// Leaf:') and x.split('Leaf:')[1].split()]
        for x in add:
            for q in re.findall(r'the self was (\S+)',x):
                q=q.rstrip('.,;'); n+=1
                if leaf and q==leaf[0]: same+=1; print(k,a,'SAME AS LEAF',q[:100])
                elif q not in old.get(a,set())|hand.get(a,set()): wrong+=1; print(k,a,'NOT HEAD\'S SELF',q[:90],'HEAD',list(old.get(a,['-']))[0][:90])
            for q in re.findall(r'\(kit ((?:C|R[0-9])_\w+)',x):
                if q!=k: lab+=1; print(k,a,'LABEL',q,x[:110])
    print(k,'self-was lines',n,'same as leaf',same,'not HEAD self',wrong,'other kit label',lab)
