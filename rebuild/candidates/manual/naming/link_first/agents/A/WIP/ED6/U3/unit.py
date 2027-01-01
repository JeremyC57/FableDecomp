"""unit.py DIR PARENT ROW.. : trial unit: the defines and includes of all rows joined, then the bodies in the given order (stand-in blocks cut, equal top-level blocks once); every row but PARENT becomes thin"""
import os,sys,glob,re
S=os.environ['S']; X=S+'/lanes/ED2/snap/'; d,par,rows=sys.argv[1],sys.argv[2],sys.argv[3:]
CUT={'005c66b2':('#if defined(_MSC_VER)\n// Same-TU stand-in','#endif\n'),'005c8176':('#if defined(_MSC_VER)\n// Same-TU stand-in','#endif\n'),'005c8459':('#if defined(_MSC_VER)\n// Same-TU stand-in','#endif\n'),'005c9a95':('#if defined(_MSC_VER)\n// Same-TU stand-in','#endif\n')}
src={a:glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0] for a in rows}; D=[]; I=[]; B=[]; seen=set()
for a in rows:
    t=open(src[a],encoding='latin1').read().replace('\r','')
    if a in CUT:
        i=t.index(CUT[a][0]); j=t.index(CUT[a][1],i)+len(CUT[a][1]); t=t[:i]+t[j:]
    L=t.split('\n'); last=max(k for k,l in enumerate(L) if l.startswith('#include'))
    for l in L[:last+1]:
        if l.startswith('#define'):
            n=l.split()[1]
            if n not in [x.split()[1] for x in D]: D.append(l)
        elif l.startswith('#include') and l.split()[1] not in [x.split()[1] for x in I]: I.append(l)
    body='\n'.join(l for l in L[last+1:] if not l.startswith('#pragma optimize'))
    for blk in re.split(r'\n\n+(?=\S)',body):      # blocks separated by blank lines
        k=re.sub(r'//[^\n]*','',blk); k=re.sub(r'\s+','',k)
        if not k or k in seen: continue
        g='GSD' if 'CDefClassBase::GetSubDef(' in blk and 'template' in blk else 'GD' if 'CDefinitionManager::GetDef(' in blk and 'template' in blk else None
        if g=='GD' or g and g in seen: print('dropped',a,g,len(blk)); continue
        if g: seen.add(g)
        seen.add(k); B.append(blk)
t='// trial unit\n'+'\n'.join(D)+'\n'+'\n'.join(I)+'\n#pragma optimize("s", on)\n\n'+'\n\n'.join(B)+'\n'
def put(a,t):
    p=d+'/'+src[a][len(X):]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
put(par,t); r=open(src[par],encoding='latin1').read()
for a in rows:
    if a!=par:
        h=open(src[a],encoding='latin1').read().replace('\r',''); m=re.search(r'^// Leaf:.*$',h,re.M); put(a,'// thin trial\n'+(m[0]+'\n' if m else '')+'#include "../src/compiled/%s"\n'%src[par].split('/compiled/')[1])
open(d+'/rows','w').write('\n'.join(rows)+'\n')
if par=='005c3e91':   # the template bodies retail's file sees: with the constructor declared only, the compiler must assume that it keeps the reference
    p=d+'/'+src[par][len(X):]; t=open(p,encoding='latin1').read(); m='#pragma optimize("s", on)\n\n'; assert t.count(m)==1
    t=t.replace(m,m+'''namespace NUISystem {
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template <class T>
CActionParamCCountedPointer<T>::CActionParamCCountedPointer(CCountedPointer<T>& value)   // CComponent: 0x004854DF, called
    : CActionParam(UI_ACTION_PARAM_TYPE_COUNTED_POINTER)
    , Value(value)
{
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
template <class T>
inline CActionParamCCountedPointer<T>::~CActionParamCCountedPointer()
{
}
}

'''); open(p,'w',encoding='latin1',newline='').write(t)
