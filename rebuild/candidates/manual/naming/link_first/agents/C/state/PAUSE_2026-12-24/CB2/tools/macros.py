# macros.py K.. : FABLE_RETAIL_ macros that a patch's rows define and that neither origin/FullDecomp's headers nor the patch's own header edits read; with the kit(s) whose patch has them
import re,subprocess,os,sys,glob
L=os.environ['L']; W=L+'/../../wt_cb2'
o=subprocess.run(['git','-C',W,'grep','-ohE','FABLE_(RETAIL|FORCE)_[A-Z0-9_]+','origin/FullDecomp','--','rebuild/include'],capture_output=True,text=True).stdout; O=set(o.split())
def adds(k):
    H=set(); R={}; f=''
    for l in open(L+'/%s.patch'%k,errors='replace'):
        if l.startswith('+++'): f=l[6:].strip()
        elif l.startswith('+'):
            for m in re.findall(r'FABLE_(?:RETAIL|FORCE)_[A-Z0-9_]+',l):
                if '/include/' in f: H.add(m)
                elif 'define' in l: R.setdefault(m,set()).add(f[-12:-4])
    return H,R
A={k:adds(k) for k in 'pman iprim1 res iprim2 comp2 psc1 bank2 snc ip3'.split()}
for k in sys.argv[1:]:
    H,R=A[k]
    for m,r in sorted(R.items()):
        if m not in O and m not in H: print(k,m,' '.join(sorted(r)),'IN:',[j for j in A if m in A[j][0]])
