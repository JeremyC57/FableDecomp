import os,subprocess
L='$S/lanes/CD2/'; t=open(L+'lt/v/005bf414.cpp').read()
VEC=t.replace('''    CCategory* CategoriesFirst;                                // +0x20
    CCategory* CategoriesLast;                                 // +0x24
    CCategory* CategoriesEnd;                                  // +0x28
''','    std::vector<CCategory> Categories;\n').replace('CategoriesFirst, CategoriesLast','Categories.begin(), Categories.end()')
def b(s,**k): return s
V={'base':t,'vec':VEC,
 'const':t.replace('GetTC(long wanted)','GetTC(long wanted) const').replace('HasTC(long wanted)','HasTC(long wanted) const').replace('const_cast<CThing&>(thing)','thing'),
 'enumkey':t.replace('wanted < it->first','type < it->first'),
 'outptr':t.replace('template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)','template<class T> FABLE_FORCEINLINE void GetTC(long wanted,T** out)').replace('return (T*)((void*)','*out=(T*)((void*)').replace('item = const_cast<CThing&>(thing).GetTC<CTCInventoryItem>(0x1A);','const_cast<CThing&>(thing).GetTC(0x1A,&item);'),
 'hasbool':t.replace('unsigned long HasTC','bool HasTC'),
 'hasenum':t.replace('unsigned long HasTC(long wanted)','unsigned long HasTC(ETCInterfaceType wanted)').replace('.HasTC(0x1A)','.HasTC((ETCInterfaceType)0x1A)'),
}
for k,s in V.items():
    f=L+'lt/w/r_%s.cpp'%k; o=L+'lt/tr/r_%s.obj'%k; open(f,'w').write(s)
    r=subprocess.run(['bash',L+'lt/cc.sh',f,o,'/O2','/Oy'],capture_output=True,text=True)
    print(k,'SAME TEXT' if k!='base' and s==t else '', (subprocess.run(['python3',L+'lt/w/cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0].split()[1:3] if os.path.exists(o) else r.stdout[-300:]),flush=True)
    if os.path.exists(o): os.remove(o)
