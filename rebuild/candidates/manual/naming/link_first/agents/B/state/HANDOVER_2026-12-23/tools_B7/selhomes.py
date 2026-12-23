"""selhomes.py KDIR.. : rows whose own function goes from a strong definition (hh/) to pick-any (no/); compared with the README's "Homes:" list"""
import sys,re,subprocess
B='LANEROOT/p9_b7/'; NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
S=dict(l.rstrip('\n').split('\t')[:2] for l in open(B+'wt2/rebuild/oracles/self_symbols.tsv') if '\t' in l)
def sel(p,name):
    t=subprocess.run(['llvm-readobj','--symbols',p],capture_output=True,text=True).stdout; m=c=n=None; Q={}
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): c=l[6:]
        elif l.startswith('Section: '):
            n=l.split('(')[-1].rstrip(')')
            if NA(c)==NA(name) and n!='0' and m is None: m=n
        elif l.startswith('Selection: '): Q[n]=l[11:]
    return None if m is None else ('any' if 'Any' in Q.get(m,'') else 'strong')
for k in sys.argv[1:]:
    K=B+k+'/'; H={}
    for l in open(K+'HAND.tsv').read().rstrip('\n').split('\n')[1:]:
        q=l.split('\t')
        if q[0]==q[3]: H.setdefault(q[0],[]).append(q)
    out=[]
    for a in open(K+'A.txt').read().split():
        L=H.get(a) or ([[a,S[a],S[a],a]] if a in S else [])
        if not L:
            m=re.search(r'^// Leaf:[ \t]*(\S+)',open(K+'p/%s.cpp'%a).read(),re.M); L=[[a,m[1],m[1],a]] if m else []
            if not L: print('? no name for',k,a)
        for q in L:
            h,n=sel(K+'hh/%s.obj'%a,q[1]),sel(K+'no/%s.obj'%a,q[2])
            if h=='strong' and n=='any': out.append(a)
            if h is None or n is None: print('?',k,a,h,n,q[1][:60])
    r=open(K+'README.md').read(); m=re.search(r'Homes: ([0-9A-Fx, ]*?) ?\((\d+)\)',r); R=[x.lower()[2:] for x in re.findall(r'0x[0-9A-F]{8}',m[1])] if m else []
    print(k,len(set(out)),'homes strong->any; README',len(R),'| not in README:',' '.join(sorted(set(out)-set(R))),'| only in README:',' '.join(sorted(set(R)-set(out))))
