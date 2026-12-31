"""fixcomments_06C.py : comment text only, in w/06 : statements of landed 06A rows that are no longer true. Same number of lines."""
import os,glob,shutil
S=os.environ['S']; H=S+'/lanes/ED2/snap/'
R={
'0047ed0a':[("Under the size pragma VC7.1 calls both out of line,\n// so they are __forceinline here. Plain inline gives 109v108, and the speed TU gives 116v108.","Both come from the shared header;\n// the `y` pragma after the function gives the template copies no frame, as their homes have none.")],
'004564eb':[("No engine header models CFactionDef, so it is declared here.","engine/CFactionDef.h has the class too; this row still declares its own.")],
'0046c3b9':[("No engine\n//   header for the entry; local model.","The entry\n//   is in engine/CObjectFamilyDef.h too; this row still declares its own.")],
'00557d20':[("No engine header for the class; modelled locally.","engine/NUISystem_CKeyRedefiner.h has the class too; this row still models it.")],
}
R['005957d9']=R['0047ed0a']
R['009e54e0']=[("(the module needs `__forceinline` on Add, the pair ctor and CSymbolInfo's memberwise copy)","(the module needs `__forceinline` on Add: FABLE_RETAIL_CVECTORMAP_ADD_FORCEINLINE)")]; R['009e5420']=R['009e54e0']
for a,P in R.items():
    p,=glob.glob(H+'rebuild/src/compiled/*/*/*_%s.cpp'%a); q='w/06/'+os.path.relpath(p,H); os.makedirs(os.path.dirname(q),exist_ok=True)
    t=open(p,newline='',encoding='latin1').read(); n=t.count('\n'); cr='\r\n' in t
    for x,y in P:
        if cr: x,y=x.replace('\n','\r\n'),y.replace('\n','\r\n')
        assert t.count(x)==1,(a,t.count(x)); t=t.replace(x,y)
    assert t.count('\n')==n; open(q,'w',newline='',encoding='latin1').write(t); print('ok',a)
