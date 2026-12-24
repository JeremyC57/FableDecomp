"""mkcd.py : drafts of the names kit 0x013B8C18 (s_CachedItemDef -> CTCInventoryItem::MostRecentInventoryItemDef, private static): header and 19 rows, in $L/view3. Rows 005d9320 / 005d94b0 are read from view3/draft (kit 2's text)."""
import os,re,glob,subprocess
W=os.environ['W']; V=os.environ['L']+'/view3/'; os.chdir(W); O='s_CachedItemDef'; N='MostRecentInventoryItemDef'; H='rebuild/include/engine/CTCInventoryItem.h'
s=open(H).read(); 
a='''    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;
#endif
    static bool __fastcall CacheDef(long defIndex);                                 // 0x005D94B0
public:
    static CDefPointer<const CInventoryItemDef> s_CachedItemDef;                    // 0x013B8C18
#endif
'''
assert s.count(a)==1
s=s.replace(a,'''#endif
    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;         // 0x013B8C18
    static bool __fastcall CacheDef(long defIndex);                                 // 0x005D94B0
public:
#endif
''')
i=s.index("the cached CInventoryItemDef pointer at 0x013B8C18"); j=s.index('    // Needs engine/CDefPointer.h and engine/CInventoryItemDef.h.',i); print(s[i-90:j])
s=s[:i]+'''the cached CInventoryItemDef pointer at 0x013B8C18 is the private static that
    // Ego_d.pdb names ?MostRecentInventoryItemDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCInventoryItemDef@@@@A (Ego_r.pdb and FableWin.pdb
    // hold its dynamic initializer and atexit destructor under the same name).
'''+s[j:]
open(V+H,'w').write(s)
R='005d94b0 005d9320 005d95c0 005d9630 005d96a0 005d97b0 005d99d0 005d99b0 005d99f0 005d97d0 005d9730 005d9b70 005d96f0 005d9710 005d9b50 005d9c60 005d9790 005d9b30 01229060'.split()
L5='005d9630 005d96a0 005d9730 005d9c60 01229060'.split()
for r in R:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%r)[0]; d=V+'draft/%s.cpp'%r
    t=open(d).read() if r in('005d94b0','005d9320') else subprocess.check_output(['git','show','HEAD:'+f],text=True)
    if r in L5 and r!='01229060':
        m=re.search(r'^    static CDefPointer<const CInventoryItemDef>\s+s_CachedItemDef;.*\n',t,re.M); l=m[0]; t=t.replace(l,''); k=re.search(r'^    static bool __fastcall CacheDef\(long defIndex\);.*\n',t,re.M); t=t[:k.end()]+l+t[k.end():]
    if r=='01229060': t=t.replace('class CTCInventoryItem:public CTCBase{public:static','class CTCInventoryItem:public CTCBase{private:static')
    if r=='005d9320':
        i=t.index('// Names: '); j=t.index('#define FABLE_RETAIL_CCLASS',i)
        t=t[:i]+'''// Names: private statics of CTCInventoryItem (engine/CTCInventoryItem.h), symbols from Ego_d.pdb: MostRecentDefIndexCached (one PDB),
// MostRecentThingDef and MostRecentInventoryItemDef (Ego_r.pdb and FableWin.pdb hold their dynamic initializers).
'''+t[j:]
    t=t.replace(O,N); open(d,'w').write(t)
    c=[l for l in t.split('\n') if N in l and l.lstrip().startswith('//')]; print(r,t.count(N),[x[:150] for x in c])
