# in/O_RESLIST: CResourceList 0x0129C808, CResource 0x012354A4, CIVCountedPointeeBase 0x012354D0 on the shared headers. Run from $S/wt_coord
import re,glob,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=L+'in/O_RESLIST/'; O=K+'src/'; H=K+'hdr/'
os.makedirs(O,exist_ok=True); os.makedirs(H,exist_ok=True)
def row(r): return open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n')
h=open('rebuild/include/engine/CResourceList.h').read(); a='    virtual ~CResourceList();\n    virtual bool HandleFailedAllocation(unsigned long);\n'; assert h.count(a)==1
h=h.replace(a,'''#ifdef FABLE_RETAIL_CRESOURCELIST_CTOR
    // Opt-in (rows 0x009FC570, 0x009FC5F0): ??0CResourceList@@QAE@XZ. A declaration only.
    CResourceList();                                                     // 0x009FC570
#endif
'''+a); open(H+'CResourceList.h','w').write(h)
shutil.copy(L+'in/C_SHADERTAB_1/hdr/CFailedAllocationHandler.h',H)
LIST=['FABLE_RETAIL_CRESOURCELIST','FABLE_RETAIL_DEF_CLASS_BASE']
CT=['FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR','FABLE_RETAIL_CRESOURCELIST_CTOR']
RM=['FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE','FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE']
D=lambda s:''.join(f'#define {x}\n' for x in s)
def head(t,stop,subs=(),leaf=None):
    c=t[:t.index(stop)]
    for a,b in subs:
        assert c.count(a)==1,(a[:50],c.count(a)); c=c.replace(a,b)
    if leaf: c=re.sub(r'// Leaf: .*\n','// Leaf: '+leaf+'\n',c)
    return c
RC='''// Fable.exe expands it here; out of line it is 0x009FBEC0.
inline CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
}

'''
RD='''// Fable.exe expands it here; out of line it is 0x009FC550.
inline CResource::~CResource()
{
    if (ResourceList)
        ResourceList->RemoveResource(*this);
}

'''
t=row('009fc570'); b=t[t.index('CResourceList::CResourceList()\n{'):]
c=head(t,'class CResourceList;',[(' is inlined here; local polymorphic models with the PDB member names (engine/CResource.h, engine/CResourceList.h).',' is inlined here; engine/CResource.h and engine/CResourceList.h.')],'??0CResourceList@@QAE@XZ')
open(O+'009fc570.cpp','w').write(c+D(LIST+CT)+'#include "engine/CResourceList.h"\n\n'+RC+b)
b5=b
t=row('009fc5c0')
c=head(t,'class CResourceList;',[("  The engine\n// headers are flattened PODs (`void* __vftable`), unusable as polymorphic bases, so the classes are\n// modelled locally with the header's member names.\n","\n")],'??1CResourceList@@UAE@XZ')
open(O+'009fc5c0.cpp','w').write(c+D(LIST+RM)+'#include "engine/CResourceList.h"\n\n'+RD+'CResourceList::~CResourceList()\n{\n}\n')
t=row('009fc5f0'); c=head(t,'struct CBaseClassNonCopyable {')
c=re.sub(r'// Model: local polymorphic model.*\n','// Model: engine/CResourceBank.h and engine/CResourceList.h.\n',c); c=re.sub(r'// NF181 .*\n//   \?\?0CBase.*\n','',c)
open(O+'009fc5f0.cpp','w').write(c+D(LIST+CT)+'#include "engine/CResourceBank.h"\n\n'+RC+'// Fable.exe expands it here, twice; out of line it is 0x009FC570.\ninline '+b5.rstrip('\n')+'\n\nCResourceBank::CResourceBank()\n{\n}\n')
open(O+'009fc700.cpp','w').write('''// CResourceList::`scalar deleting destructor'(unsigned int) -- destroys the list, whose head resource takes itself out of a list it is still in, then frees it when bit 0 is set
// Leaf: ??_GCResourceList@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FC700, 67 bytes, slot 0 of the class table 0x0129C808; the destructor is expanded.
// TU: VC7.1 writes it with the class table, in the unit of 0x009FC5C0, included below with no code of its own (Option S).
#include "../src/compiled/00/9f/CResourceList_CResourceList_009fc5c0.cpp"
''')
t=row('0046649a'); c=head(t,'class CResourceList;',[(' The generated header holds the vptr as a plain\n// word, so a local polymorphic model is used.','')],'??0CResource@@QAE@ABV0@@Z')
i=t.index('inline void* __cdecl operator new'); open(O+'0046649a.cpp','w').write(c+D(LIST[1:])+'#include "engine/CResource.h"\n\n'+t[i:])
t=row('004664e0'); i=t.index('class CIVCountedPointeeBase {'); j=t.index('// VC7.1 emits')
open(O+'004664e0.cpp','w').write(t[:i]+D(LIST[1:])+'#include "rebuild_abi.h"\n#include "engine/CIVCountedPointeeBase.h"\n\n'+t[j:])
t=row('009fbec0'); c=head(t,'class CResourceList;',[(' A local polymorphic model is used (the generated header flattens the vptr).','')],'??0CResource@@QAE@XZ')
open(O+'009fbec0.cpp','w').write(c+D(LIST[1:]+CT[:1])+'#include "engine/CResource.h"\n\n'+t[t.index('CResource::CResource()\n    :'):])
open(K+'rows.txt','w').write('\n'.join(sorted(f[:8] for f in os.listdir(O)))+'\n')
open(K+'names.txt','w').write('009fc5c0=??1CResourceList@@UAE@XZ\n')
open(K+'NEW','w').write('rebuild/include/engine/CResourceList.h\n')
