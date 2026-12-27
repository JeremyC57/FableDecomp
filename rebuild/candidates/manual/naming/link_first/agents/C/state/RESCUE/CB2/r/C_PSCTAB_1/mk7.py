import re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PSCTAB_1/e/'
def ed(a,subs):
    p=R+a+'.cpp'; t=open(p).read()
    for x,y in subs:
        assert t.count(x)==1,(a,x[:60],t.count(x)); t=t.replace(x,y)
    open(p,'w').write(t)
def head(a,h):
    p=R+a+'.cpp'; t=open(p).read().split('\n'); i=0
    while t[i].startswith('//') or not t[i]: i+=1
    open(p,'w').write(h.strip('\n')+'\n'+'\n'.join(t[i:]))
C='// Class (account C, 2026-12-27): '
N='@NParticleEngine@@'
ed('00afbbd0',[('// Leaf: ??1CPSCRenderSprite\n','// Leaf: ??1CPSCRenderSprite'+N+'UAE@XZ\n'),('// Label: the catalog\'s "CPSCRenderMesh::~CPSCRenderMesh" is a propagated byte-twin name: this body stores vtable\n//   0x0129F67C','// Identity: this body stores class table\n//   0x0129F67C'),
 ("one shared zero register (ebx).\n".capitalize(),"One shared zero register (ebx).\n"+C+'engine/CPSCRenderSprite.h; the object writes the whole class table 0x0129F67C (32 slots).\n')])
ed('00b017f0',[('// Leaf: ??1CPSCRenderMesh\n','// Leaf: ??1CPSCRenderMesh'+N+'UAE@XZ\n'),
 ("One shared zero register (ebx).\n","One shared zero register (ebx).\n"+C+'engine/CPSCRenderMesh.h; the object writes the whole class table 0x0129F96C (32 slots).\n')])
p=R+'00b09360.cpp'; t=open(p).read()
t=re.sub(r'// Plan phase [34][^\n]*\n','',t); t=t.replace('// Leaf: ??0CPSCSingleSprite\n','// Leaf: ??0CPSCSingleSprite'+N+'QAE@XZ\n')
a=t.index('\n//          (manifest label "C3DPrimitive2")'); 
t=t.replace('\n//          (manifest label "C3DPrimitive2"), NParticleEngine','\n//          of the trail, NParticleEngine').replace('0x013D2E1C;\n//          manifest label "GFGetPreMainMemoryUsed" is a byte twin) four','0x013D2E1C)\n//          four')
t=t.replace(' No engine/ header exists for the class.','')
i=t.index('// NF158'); j=t.index('#define',i); t=t[:i]+C+'engine/CPSCSingleSprite.h and engine/CParticleEmitterManager.h (the four default getters are inline there,\n//   as in the sibling constructors 0x00B012E0 and 0x00B1DFD0); the object writes the whole class table 0x0129FB84 (32 slots).\n'+t[j:]
open(p,'w').write(t)
ed('00af7a90',[('// Leaf: ??0CParticle\n','// Leaf: ??0CParticle'+N+'QAE@XZ\n'),('base CBase()','base CBaseClassNonCopyable()'),("`push 1 ; call [eax]`).\n","`push 1 ; call [eax]`).\n"+C+'engine/CParticle.h; the object writes the class table 0x0129F4F0 (2 slots) and the deleting destructor 0x00AF7B40,\n//   which gives the memory back through the class\'s own operator delete 0x00AF8650.\n')])
ed('00af87c0',[('// Label: catalog "CDynamicObjectHeapBase_Construct_Large" is behavioural.\n',C+'engine/CDynamicObjectHeap.h, as the row 0x00AF8B40; the object writes the class table 0x0129F644 (2 slots) and the\n//   deleting destructor 0x00AF8A70.\n')])
p=R+'00af0380.cpp'; t=open(p).read(); t=re.sub(r'// Plan phase [34][^\n]*\n','',t)
t=t.replace('CRightHandedSet::SetDefault 0x00AF07A0','CRightHandedSet::SetIdentity 0x00AF07A0').replace("own vtable is 0x0129F348.\n","own vtable is 0x0129F348.\n"+C+'engine/CParticleEmitter.h with its typed members; the object writes the class table 0x0129F348 (2 slots) and the\n//   deleting destructors 0x00AF10C0 and 0x006E2550.\n')
open(p,'w').write(t)
p=R+'00af1480.cpp'; t=open(p).read(); t=re.sub(r'// Plan phase 5[^\n]*\n','// Leaf: ?GetEmitterTemplate@CParticleEmitterInfo@NParticleEngine@@QAE_NAAV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@_N@Z\n',t)
t=t.replace(' (manifest label correct)','').replace(' (x2; labelled\n//          "CCountedPointer<CDiskFileWin32>::operator=", a byte-twin), the',' (x2), the').replace('skips the "has the file finished" test.\n','skips the "has the file finished" test.\n'+C+'engine/NParticleEngine_CParticleEmitterInfo.h; the constructor of CEmitterData is written in the class and stands in\n//   place here. The object writes the class table 0x0129F354 (10 slots), 0x00AF19A0 and 0x00AF1BD0.\n')
open(p,'w').write(t)
DB=C+'engine/NParticleEngine_CParticleDataBank.h'
p=R+'00af1600.cpp'; t=open(p).read(); i=t.index('// Identity'); j=t.index('// Leaf:')
t=t[:i]+'''// Identity: it stores class table 0x0129F38C (RTTI .?AVCParticleDataBank@NParticleEngine@@) at +0 and 0x0129F380 at +0x164, the CResourceBank part.
// Callees: ~CSymbolMap 0x006FD040 twice, std::__destroy_aux 0x00AF1D90 for the array's elements, free 0x00BFEA14, ~CResourceBank 0x009FC690
//   and ~CBankFileAsync 0x009D6490.
// Shape: an empty body; the members go in reverse order (MeshSymbols +0x210, GraphicSymbols +0x1ec, ParticleEmitters +0x1e0), then the bases.
'''+DB+'''; the object writes both class tables whole (21 slots and 1).
// Leaf: ??1CParticleDataBank@NParticleEngine@@UAE@XZ
'''+t[t.index('\n',j)+1:]
open(p,'w').write(t.replace('then the secondary base and the CBankFile base','then the CResourceBank base and the CBankFileAsync base'))
head('00af1670','''// NParticleEngine::CParticleDataBank::CParticleDataBank() -- the two bases, an empty emitter array, the graphic and mesh symbol maps; resources are unloaded without delay and may take 64 KB
// Leaf: ??0CParticleDataBank@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1670, 103 bytes.
// Callees: CBankFileAsync() 0x009D5F80, CResourceBank() 0x009FC5F0, CSymbolMap() 0x009E5200 (x2), CResourceList::SetMaximumMemory 0x009FC520.
// Shape: the table of the CResourceBank part (0x0129F380, +0x164) is stored before the primary one (0x0129F38C). The body sets
//   ResourceList.UnloadDelay (+0x34 of the list) to 0; its setter SetResourceUnloadDelay stands in particle_data_bank.obj of FableWin.pdb.
'''+DB+'; the object writes both class tables whole.')
head('00af15b0','''// NParticleEngine::CParticleDataBank::Close() -- drop every emitter record, then close the bank file
// Leaf: ?Close@CParticleDataBank@NParticleEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF15B0, 69 bytes. Slot 5 of class table 0x0129F38C.
// Callees: std::__copy 0x00AF1CE0 and std::__destroy_aux 0x00AF1D90 (vector::clear(), which is erase(begin(), end())), CBankFile::Close
//   0x009CE360 (not the function of CBankFileAsync, 0x009D58A0).
'''+DB+' (was a local model with the two container functions written out).')
for a,h in {'00af11e0':'''// NParticleEngine::CParticleDataBank::GetDataFormatVersion() -- version 111
// Leaf: ?GetDataFormatVersion@CParticleDataBank@NParticleEngine@@MAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF11E0. Slot 8 of class table 0x0129F38C.''',
'00af11f0':'''// NParticleEngine::CParticleDataBank::IsDiskFile(unsigned long, unsigned long) -- no entry is a file of its own
// Leaf: ?IsDiskFile@CParticleDataBank@NParticleEngine@@MAE_NKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF11F0. Slot 17 of class table 0x0129F38C.''',
'00af1200':'''// NParticleEngine::CParticleDataBank::PrepareDataForInclusion(...) -- does nothing in the game
// Leaf: ?PrepareDataForInclusion@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCCharString@@@@KKAAVCDataOutputStream@@1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1200, a plain `ret 18h` (six argument words). Slot 20 of class table 0x0129F38C, the last one: both
//   PDBs give this function a parameter list of six words, CBankFile's function of that name (slot 16, 0x009CC9F0) has seven.''',
'00af1280':'''// NParticleEngine::CParticleDataBank::GetParticleEmitterInfo(unsigned long index) -- the record of one emitter
// Leaf: ?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1280. Returns &ParticleEmitters[index] (+0x1e0, 12 bytes each).''',
'00af16e0':'''// NParticleEngine::CParticleDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&) -- one empty record per entry, each with its index and its bank
// Leaf: ?NotifyBankSize@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF16E0, 91 bytes, `ret 8` (the second argument is not read). Slot 10 of class table 0x0129F38C.
// Callees: vector<CParticleEmitterInfo>::resize(size, value) 0x00AF2170 (the one-argument resize 0x00AF2200 stands in place).
// Shape: the record is reached once per pass through a reference; Index is stored before Bank.'''}.items(): head(a,h+'\n'+DB+' (was a local model).')
p=R+'009cc9f0.cpp'; t=open(p).read(); i=t.index('// Callees'); j=t.index('#define')
t='''// CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>& filenames, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream& data, CDataOutputStream&) -- copy the first source file into the bank's stream
// Leaf: ?PrepareDataForInclusion@CBankFile@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC9F0, 302 bytes, `ret 1Ch` (seven argument words). Slot 16 of CBankFile's class table 0x0129B54C.
// Callees: CCharString::ToWideString 0x0099E480, CDiskFileWin32::Open 0x0099A6A0 / Read 0x0099A960 / Close 0x0099A920, malloc 0x00BFEA0E, free
//   0x00BFEA14, the stream's Write (slot 4), operator delete 0x00BFE9BC (the state block's count block).
// Class (account C, 2026-12-27): engine/CBankFile.h; name and parameters as in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The source name is
//   filenames[0], the buffer a CArray<unsigned char>(size) (was a local model with other parameter types). CDiskFileWin32's class table
//   0x0122D06C stays whole.
'''+t[j:]
open(p,'w').write(t)
open(R+'00af07a0.cpp','w').write('''// CRightHandedSet::SetIdentity() -- reset the orientation: Up = (0, 0, 1), Forward = (0, 1, 0)
// Leaf: ?SetIdentity@CRightHandedSet@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF07A0, 96 bytes. Callers: the CParticleEmitter constructor 0x00AF0380, at 0x00AF057D and 0x00AF0585.
// Name (account C, 2026-12-27): FableWin.pdb, particle_emitter.obj, and the only setter without arguments of the class in the PDBs that a
//   default orientation can call; "SetDefault" stood in no PDB.
// Shape: one 12-byte temporary per assignment (`Up = C3DVector(0,0,1)`); each float is stored as an immediate and read again as a dword.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SETIDENTITY
#include "engine/CRightHandedSet.h"

void CRightHandedSet::SetIdentity()
{
    Up = C3DVector(0.0f, 0.0f, 1.0f);
    Forward = C3DVector(0.0f, 1.0f, 0.0f);
}
''')
