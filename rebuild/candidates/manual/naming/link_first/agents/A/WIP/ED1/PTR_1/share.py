"""share.py ADDR... : RS3's row text -> the shared engine/CIntelligentPointer.h in place of the row's own pointer classes; tries the header's opt-ins until the row's function is equal to retail; writes fix/ADDR.cpp, prints what worked. Rows it cannot convert are printed as FALLBACK (RS3's text stays)"""
import os,sys,re,glob,subprocess
W=os.environ['W']; L=os.environ['L']; K=os.environ['KEEP']; os.makedirs(K+'/PTR_1/fix',exist_ok=True); T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
D='#define FABLE_RETAIL_CINTELLIGENTPOINTER'
C=[[],['_COPY'],['_ASSIGN'],['_ASSIGN','_ASSIGN_DIRECT'],['_COPY','_ASSIGN'],['_COPY','_ASSIGN','_ASSIGN_DIRECT'],['_COPY','_GET_ORIGINAL_CHAIN','_ASSIGN'],['_COPY','_COPY_ORIGINAL_CHAIN','_GET_ORIGINAL_CHAIN','_ASSIGN'],['_COPY','_ASSIGN','_DEREFERENCE'],['_CONVERT_INLINE','_ASSIGN'],['_CONVERT_MUTABLE','_ASSIGN'],['_FORCEINLINE_CTOR','_COPY','_ASSIGN'],['_COPY','_ASSIGN','_ASSIGN_FORCEINLINE']]
def cut(t):
    """remove the pointer classes; -> (text, removed count)"""
    n=0; t=re.sub(r'(?m)^[ \t]*template ?<(?:class|typename) T> ?class CIntelligentPointer;[^\n]*\n','',t)
    while 1:
        m=re.search(r'(?m)^[ \t]*(?:template ?<[^>]*>\s*)?(?:struct|class)\s+(CBaseIntelligentPointer\w*|CIntelligentPointer\w*(?:<[^{;:]*>)?)\s*(?::[^{;]*)?\{',t)
        if not m: return t,n
        d=0; j=m.end()-1
        while 1:
            d+={'{':1,'}':-1}.get(t[j],0); j+=1
            if d==0: break
        e=re.match(r'\s*;[^\n]*\n?',t[j:]); t=t[:m.start()]+t[j+(e.end() if e else 0):]; n+=1
def comp(f,s,a,g):
    open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s); o=L+'/share.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout','90','nice','-n','10',sys.executable,'-I',T,f,o]+g,capture_output=True,text=True)
    if not os.path.exists(o): return 'error '+(re.findall(r'error C\d+[^\n]*',r.stdout+r.stderr) or ['?'])[0][:120]
    leaf=re.search(r'(?m)^// Leaf:\s*(\S+)',s)[1]; q=subprocess.run([sys.executable,K+'/dcmp.py',o,leaf,a],capture_output=True,text=True).stdout
    return 'EQUAL' if ' EQUAL' in q else 'differs '+(re.findall(r'\d+ bytes[^\n]{0,60}',q) or [q[:80]])[0]
for a in sys.argv[1:]:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; h=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8','surrogateescape'); t0=open(os.environ['S']+'/research/RS3/rows/'+os.path.basename(f),encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
    g=subprocess.run([sys.executable,K+'/fl.py',a],capture_output=True,text=True).stdout.split(); t,n=cut(t0); w='FALLBACK already shared' if 'engine/CIntelligentPointer.h' in t0 else 'FALLBACK'; log=[]
    if n and 'engine/CIntelligentPointer.h' not in t0:
        t=re.sub(r'\n[ \t]*\n[ \t]*\n+','\n\n',t); ls=t.split('\n'); i=next(i for i,l in enumerate(ls) if l.strip() and not l.startswith('//') and not l.startswith('#pragma optimize'))
        for c in C:
            s='\n'.join(ls[:i]+[D]+[D+x for x in c]+['#include "engine/CIntelligentPointer.h"']+ls[i:]); r=comp(f,s,a,g); log.append(r)
            if r=='EQUAL': open(K+'/PTR_1/fix/%s.cpp'%a,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s); w='SHARED '+' '.join(c); break
            if r.startswith('error') and 'C2' in r and len(log)>5 and len(set(log))==1: break
        else: pass
    open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(h); print(a,w,'' if w.startswith('SHARED') else ' / '.join(dict.fromkeys(log))[:300],flush=True)
