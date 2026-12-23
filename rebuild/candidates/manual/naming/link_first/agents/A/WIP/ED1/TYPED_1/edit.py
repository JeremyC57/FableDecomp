"""edit.py [ROOT] : row texts of kit E1_TYPED_1 : clear() members of STLport trees, CVectorMap Sort / Update, converting CIntelligentPointer constructors, CGlobalDef. Reads RS5's proven texts from $L/tree4 (made from research/RS5), swaps the clear pairs (rule of 2026-12-23)."""
import os,re,glob,sys
K=os.environ['KEEP']+'/TYPED_1/'; T=os.environ['L']+'/tree4/rebuild/src/compiled/'; root=sys.argv[1]+'/' if len(sys.argv)>1 else ''
src=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
rows5=[l.split('\t')[0] for l in open(K+'src.tsv')]
txt=lambda a:open(glob.glob(T+'*/*/*_%s.cpp'%a)[0]).read()
SWAP=dict(x for p in ('0047c880 0047cae0','00528340 00528b40','0052de50 0052dfd0','00783d90 00783e20','007ace20 007adaf0') for x in (p.split(),p.split()[::-1]))
OTHER={'0067b160':'0045110c 00451981','0067b2e0':'004dba86 004dd3ee','006daec0':'004db88a 004dd21c','00801570':'004dbc3a 004dd56c','008015b0':'004dbbed 004dd52b'}
CONT={'00674790':('?clear@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ','template void std::map<CCharString, long, std::less<CCharString >, std::allocator<std::pair<CCharString const, long > > >::clear();'),
'00638e50':('?clear@?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAEXXZ','template void std::set<long, std::less<long >, std::allocator<long > >::clear();')}
def wrap(s,first='// ',rest='//   ',w=150):
    out=[]; cur=first
    for x in s.split(' '):
        if len(cur)+len(x)>w and cur.strip('/ '): out.append(cur.rstrip()); cur=rest
        cur+=x+' '
    return '\n'.join(out+[cur.rstrip()])+'\n'
up=lambda a:'0x'+a.upper(); OUT={}; BASIS={}
for a in rows5:
    if a=='00c573e0': continue                                     # its caller 00c3ee10 belongs to the CSalStreaming family: later
    t=txt(a); leaf=re.search(r'// Leaf: (\S+)',t)[1]
    if leaf.startswith('?clear@'):
        t2=txt(SWAP.get(a,a)); leaf=re.search(r'// Leaf: (\S+)',t2)[1]; body=t2[t2.index('#define'):]; 
        if a in CONT: leaf,inst=CONT[a]; body=body[:body.index('template void std::')]+inst+'\n'
        if a=='00638e50': body=body.replace('#define FABLE_RETAIL_STLP_MAP\n','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_ERASE\n')
        e=re.search(r'_M_erase stays declared only, 0x(\w{8})',t2)[1]
        kind=re.match(r'\?clear@\?\$(\w+)@',leaf)[1]; cls='std::'+kind
        if a in SWAP:
            o=SWAP[a]; why='Pair with %s, the same bytes over the same callee in one unit: the lower address is _Rb_tree::clear, the higher the container\'s clear (EXTRA_RULES, ruling corrected 2026-12-23).'%up(o)
            if a=='007adaf0': why+=' TransferMap 0x007AE3D0 calls it as map.clear().'
        elif a in OTHER: o,d=OTHER[a].split(); why='The tree\'s own clear is %s in another unit: ~_Rb_tree %s calls it. This is the container\'s clear with the same work.'%(up(o),up(d))
        elif a=='0082f310': why='The tree\'s own clear is the landed 0x00824E40, the same bytes.'
        elif a=='00638e50': why='0x004AB570 has the same bytes over the same callee in an earlier unit: that lower one is the tree\'s, this one the container\'s (EXTRA_RULES 2026-12-23, two units).'
        elif a=='00674790': why='The tree\'s own clear is 0x0043027A (size-optimised unit): operator= 0x00432B38 and erase 0x004753D4 of this tree call it. This is the container\'s clear with the same work.'
        else: why='No other clear() in Fable.exe calls this _M_erase; one clear alone is the tree\'s.'
        s=wrap('%s::clear() -- STLport 4.6: when the tree holds nodes _M_erase %s on the root, then the header reset and the count zeroed'%(cls,up(e.lower())))
        s+='// Leaf: %s\n'%leaf+wrap('Retail: Fable.exe (TLC, VC7.1) @ %s, 51 bytes.'%up(a))+wrap('Type: that of the landed callee %s. '%up(e.lower())+why+' STLport instances are in no PDB name set: descriptive_names.tsv.')+wrap('Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.')
        OUT[a]=s+body.rstrip('\n')+'\n'; BASIS[a]=(leaf,'std',cls,'clear',why,e.lower())
    elif 'CIntelligentPointer' in leaf:
        c=re.search(r'\?0V(\w+)@@@',leaf)[1]
        OUT[a]=wrap('CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer<%s>(CIntelligentPointer<%s>&) -- converting constructor: base constructor, this instance\'s table, then SetPItem(other\'s item)'%(c,c))+'// Leaf: %s\n'%leaf+wrap('Retail: Fable.exe (TLC, VC7.1) @ %s, 37 bytes. Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90; table 0x0125A8A4.'%up(a))+wrap('Name: FableWin.pdb has seven instances of this constructor for CVillageTaskBase, one in the object of each task\'s state group; this row stands between functions of %s in retail.'%c)+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_%s
#include "engine/%s.h"

template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(CIntelligentPointer<%s>&);

// The unit also emits the pointer's deleting destructor. Retail kept the size-optimised one of 0x0065E3A3; this makes the copy here equal to it.
#pragma optimize("s", on)
'''%(c.upper(),c,c); BASIS[a]=(leaf,'pdb1','CIntelligentPointer<CVillageTaskBase>','CIntelligentPointer<%s>'%c,'','')
    else:
        OUT[a]=t.rstrip('\n')+'\n'; m=re.search(r'// (?:void )?(CVectorMap<.*>)::(\w+)\(\)',t); BASIS[a]=(leaf,'pdb1',m[1],m[2],'','')
for a,s in OUT.items(): open(root+src(a),'w').write(s)
# caller of map<CCharString,bool>::clear
f=src('007ae3d0'); s=open(f,encoding='utf-8',errors='surrogateescape',newline='').read(); o='    void clear() { _M_t.clear(); }'; assert s.count(o)==1
s=s.replace(o,'    void clear();                                                  // 0x007ADAF0'); o='    void clear();                                                  // 0x007ADAF0\n};'; assert s.count(o)==2; i=s.index(o); s=s[:i]+'    void clear();                                                  // 0x007ACE20\n};'+s[i+len(o):]
o='map::find / insert / erase / clear inlined'; assert s.count(o)==1; s=s.replace(o,'map::find / insert / erase inlined'); open(root+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s)
import json; json.dump(BASIS,open(K+'basis.json','w')); open(K+'rows.txt','w').write('\n'.join(sorted(OUT)+['007ae3d0'])+'\n'); print(len(OUT),'rows')
