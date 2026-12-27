# cover.py: which existing switches of each class header already give the retail class; best landed includer; what is missing
import json,re,subprocess,sys,collections,os,pickle
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; L=S+'lanes/CB2/r/AIS/'
def pp(t,D,keep=None):
    """text of t that is active under the macro set D (only conditionals; #define inside t honoured)"""
    D=set(D); out=[]; st=[]   # st: [active_parent, taken, active]
    def ev(e):
        e=re.sub(r'/\*.*?\*/|//.*','',e); e=re.sub(r'defined\s*\(?\s*(\w+)\s*\)?',lambda m:' True ' if m.group(1) in D else ' False ',e); e=e.replace('&&',' and ').replace('||',' or '); e=re.sub(r'!(?!=)',' not ',e)
        e=re.sub(r'\b(?!True|False|and|or|not)[A-Za-z_]\w*','0',e)
        try: return bool(eval(e))
        except Exception: return False
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif|define|undef)\b\s*(.*)',l); act=all(x[2] for x in st)
        if not m:
            if act: out.append(l)
            continue
        k,a=m.groups(); w=a.split()[0].split('(')[0] if a.split() else ''
        if k in('ifdef','ifndef','if'):
            v=(w in D) if k=='ifdef' else (w not in D) if k=='ifndef' else ev(a); st.append([act,v,v])
        elif k=='elif': v=(not st[-1][1]) and ev(a); st[-1][2]=v; st[-1][1]|=v
        elif k=='else': st[-1][2]=not st[-1][1]; st[-1][1]=True
        elif k=='endif': st.pop()
        elif act:
            if k=='define': D.add(w)
            else: D.discard(w)
            out.append(l)
    return '\n'.join(out)
def nc(t): return re.sub(r'//.*|/\*.*?\*/','',t)
if __name__=='__main__':
    J=json.load(open(L+'need.json')); fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split()
    g=subprocess.run(['git','grep','-l','engine/CAIStateGroup','--','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split(); inc=collections.defaultdict(list); T={}
    for f in g:
        t=open(W+f,errors='replace').read(); T[f]=t
        for c in re.findall(r'#include "engine/(CAIStateGroup\w*)\.h"',t): inc[c].append(f)
    R={}
    for c,r in J.items():
        if not r['hdr']: R[c]=None; continue
        h=open(W+'rebuild/include/engine/%s.h'%c,errors='replace').read(); own=[m[0] for m in r['virt'] if not m[0].startswith('~')]; best=None
        hm=set(re.findall(r'\bFABLE_\w+',h)); cand=[(f,set(re.findall(r'#define (FABLE_\w+)',T[f]))) for f in inc[c]]
        U=set(re.findall(r'FABLE_RETAIL_\w+',h)); cand.append(('ALL',U))
        for f,D in cand:
            a=nc(pp(h,D)); m=re.search(r'\bclass %s\b[^;{]*:[^;{]*\{(.*)'%c,a,re.S)
            if not m: continue
            b=m.group(1); hv=[v for v in own if re.search(r'\bvirtual\b[^;]*\b%s\s*\('%v,b)]; hm_=[x for x in r['mem'] if re.search(r'\b%s\b'%re.escape(x),b)]; ct=bool(re.search(r'\b%s\s*\(\s*\)\s*;'%c,b))
            s=(len(hm_)==len(r['mem']),len(hv)+ct,-len(D)); 
            if best is None or s>best[0]: best=(s,f,sorted(D&hm),[v for v in own if v not in hv],ct,[x for x in r['mem'] if x not in hm_])
        R[c]=best
    pickle.dump(R,open(L+'cover.pkl','wb')); n=collections.Counter()
    for c,b in R.items():
        if b is None: n['no header or no retail class']+=1; print('--',c,J[c]['base'],'hdr' if J[c]['hdr'] else 'NEW'); continue
        k=('all members' if not b[5] else 'members missing',"nothing missing" if not b[3] else 'virtuals missing','ctor' if b[4] else 'no ctor'); n[k]+=1
    print(n.most_common())
