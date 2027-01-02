"""ip.py : C_SLOT_4, the intelligent pointer constructors with the shared engine/CIntelligentPointer.h"""
import glob,os,re
W=os.environ['W']+'/rebuild/src/compiled/'
R='0048a400 0056c860 00654d58 0091f990 004d67e3 0050f3f0 0050f410 0065e15d 0065e65f 00668c30 007de1b0 00982080 0066c0c0 0069b960 0069c450 00a51d60 00a53080'.split()
for a in R:
    p=glob.glob(W+'*/*/*_%s.cpp'%a)[0]; s=open(p).read(); T=re.search(r'template (?:class )?CIntelligentPointer<([^>]*)>',s)[1]; C=T.replace('const ',''); M=('$$CBV' if 'const' in T else 'V')+C+'@@'
    size='#pragma optimize("s"' in s; conv='class U' in s; kind='conv' if conv else 'copy' if 'const CIntelligentPointer<T>& other);' in s else 'item' if '(T* item);' in s else 'none'
    leaf='??0?$CIntelligentPointer@%s@@QAE@'%M+{'none':'XZ','item':'P%sV%s@@@Z'%('B' if 'const' in T else 'A',C),'copy':'ABV0@@Z'}.get(kind,'')
    if conv: leaf=re.search(r'// Leaf: (\S+)',s)[1]
    old=re.search(r'// Leaf: (\S+)',s)[1]; hd=[l for l in s.split('\n') if l.startswith('//')]; hd=[('// Leaf: '+leaf if l.startswith('// Leaf:') else l) for l in hd]
    sw=['FABLE_RETAIL_CINTELLIGENTPOINTER']+{'item':['FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE'],'copy':['FABLE_RETAIL_CINTELLIGENTPOINTER_COPY'],'conv':['FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE','FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE']}.get(kind,[])
    arg={'none':'','item':T+'*','copy':'const CIntelligentPointer<%s>&'%T,'conv':'CIntelligentPointer<CThingCreatureBase>&'}[kind]
    out='\n'.join(hd)+'\n'+''.join('#define %s\n'%x for x in sw)+'#include "engine/CIntelligentPointer.h"\n'+('#pragma optimize("s", on)   // compiled for size: push dword ptr [esp+8]\n' if size else '')+'class %s;\n'%C+('class CThingCreatureBase;\n' if conv else '')+'template CIntelligentPointer<%s>::CIntelligentPointer(%s);\n'%(T,arg)
    open(p,'w',newline='\n').write(out); print(a,kind,T,'size' if size else '',old==leaf)
