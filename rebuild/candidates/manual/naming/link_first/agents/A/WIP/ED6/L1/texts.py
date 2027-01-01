"""texts.py : the final texts of C_ONE_LEFT1 -> w/L1m (rows, headers). Code from the trial stages, comment blocks of HEAD with what is no longer true corrected"""
import glob,os,re,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; M='w/L1m/'; shutil.rmtree(M,ignore_errors=True); E=M+'rebuild/include/engine/'; os.makedirs(E); R=[]
src=lambda a: glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
def raw(p): return open(p,encoding='latin1',newline='').read()
rt=lambda a: raw(src(a)).replace('\r\n','\n')
def tr(d,a): return raw(glob.glob(d+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]).replace('\r\n','\n')
def lead(t):
    o=[]
    for l in t.split('\n'):
        if l.startswith('//') or not l.strip(): o.append(l)
        else: break
    return '\n'.join(x for x in o if x.strip())+'\n'
def rep(t,*ps):
    for x,y in ps: assert t.count(x)==1,(t.count(x),x[:90]); t=t.replace(x,y)
    return t
def drop(t,*xs):
    """takes out the comment line that begins with x and its continuation lines"""
    for x in xs:
        L=t.split('\n'); i=[k for k,l in enumerate(L) if l.startswith(x)]; assert len(i)==1,(len(i),x[:80]); j=i[0]+1
        while j<len(L) and re.match(r'//   ?\s*\S',L[j]) and L[j].startswith('//   '): j+=1
        t='\n'.join(L[:i[0]]+L[j:])
    return t
def put(a,t):
    q=M+src(a)[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t if t.endswith('\n') else t+'\n'); R.append(a)
def thin(a,b,why,cm=None): put(a,(cm or lead(rt(a)))+'// %s\n#include "../src/compiled/%s/%s/%s"\n'%(why,b[:2],b[2:4],os.path.basename(src(b))))
def hdr(n,x,y,last=False):
    h=raw(W+'rebuild/include/engine/'+n); nl='\r\n' if '\r\n' in h else '\n'; x=x.replace('\n',nl); y=y.replace('\n',nl); c=h.count(x); assert c==(2 if last else 1),(n,c); i=h.rindex(x); open(E+n,'w',encoding='latin1',newline='').write(h[:i]+y+h[i+len(x):])

# ---- headers
open(E+'CUserProfileManager_GetDisplayModes.h','w').write('''#ifndef FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
#define FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
// The one body of ?GetDisplayModes@CUserProfileManager@@QBE.. 0x00406880 (class: fable_user_profile.h). In retail it is an ordinary function of
// user_profile_manager.cpp, lines 3450-3452 in FableWin.pdb and Ego_r.pdb. Four functions of the same file have it in place: 0x004093E0, 0x00409B70,
// 0x0040A7F0 and 0x0040C790. Their rows are units of their own here, so the body stands in this header and is inline; it is an ordinary function
// again when the rows of the file are one unit.
#include "fable_user_profile.h"
inline const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const
{
    return DisplayModes;
}
#endif
''')
open(E+'CGameCameraManager_PlayCameraSound.h','w').write('''#ifndef FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
#define FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
// The one body of ?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z 0x00698B20. In retail it is an ordinary function of
// game_camera_manager.cpp, lines 158-160 in FableWin.pdb. PushUpManualCameraList 0x00698B50 of the same file has it in place (0x00698C07..0x00698C18).
// The two rows are units of their own here, so the body stands in this header; it is an ordinary function again when the rows of the file are one unit.
// FABLE_FORCEINLINE: with plain inline VC7.1 calls it in 0x00698B50 (221 bytes, Fable.exe 218).
#if !defined(FABLE_RETAIL_CGAMECAMERAMANAGER_FULL) || !defined(FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND)
#error engine/CGameCameraManager_PlayCameraSound.h needs FABLE_RETAIL_CGAMECAMERAMANAGER_FULL and _OBSERVEDTHINGSOUND
#endif
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CThingGameObject.h"
#include "engine/CGameCameraManager.h"
namespace { void FABLE_FASTCALL PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30
FABLE_FORCEINLINE void CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& name) const
{
    ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, name);
}
#endif
''')
hdr('CGameCameraManager.h','#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHZTARGETMODE\n','''#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND
    // Opt-in (rows 0x00698B20 and 0x00698B50): Ego_r.pdb / FableWin.pdb ?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z
    // (its body stands in engine/CGameCameraManager_PlayCameraSound.h) and ?PushUpManualCameraList@CGameCameraManager@@QAEXXZ, both public.
    // Declarations only: no layout change.
public:
    void PlayCameraSoundThroughObservedThing(const CCharString& name) const;                  // 0x00698B20
    void PushUpManualCameraList();                                                            // 0x00698B50
private:
#endif
#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHZTARGETMODE
''')
hdr('CParticleSystem.h','#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES\n','''#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLDECALS
 // Opt-in (rows 0x00AF5430 and 0x00AF5770): Ego_r.pdb / FableWin.pdb ?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ. Declaration only.
 void DeleteAllDecals();                                              // 0x00AF5770
#endif
#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES
''')
D0='class CDecal {\npublic:\n    ~CDecal();                                                           // 0x00AF7C10\n    virtual void Delete(); '
hdr('CDecal.h',D0,'''class CDecal {
public:
#ifdef FABLE_RETAIL_CDECAL_INLINE_DTOR
    // Opt-in (rows 0x00AF5430 and 0x00AF5770): the destructor in the class. DeleteAllDecals 0x00AF5770 has it in place in Fable.exe; the function
    // itself is 0x00AF7C10.
    ~CDecal() {}
#else
    ~CDecal();                                                           // 0x00AF7C10
#endif
    virtual void Delete(); ''',True)

SC='// Fidelity: scaffolding, not retail: makes the compiler write the function above from its body in the header; internal to this TU, never called.\n'
# ---- GetDisplayModes
t=tr('w/lt5','00406880'); t=t[:t.index('typedef const std::vector')]
inc=''.join(l+'\n' for l in t.split('\n') if re.match(r'#(define|include)',l))
put('00406880','''// CUserProfileManager::GetDisplayModes() const -- the list of the display modes (member DisplayModes, +0x80)
// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00406880, 7 bytes: `lea eax,[ecx+80h] ; ret`.
// Name: Ego_r.pdb and FableWin.pdb, user_profile_manager.cpp lines 3450-3452, directly after ConvertFloatToVideoOptionQuality, the order of Fable.exe. The only two
//   callers, 0x0058D741 and 0x005991E4, call it on CUserProfileManager::Get(). The row had the name CModeBlock::GetAnimFilter before: that function is virtual,
//   and no table of Fable.exe holds 0x00406880.
// Body: engine/CUserProfileManager_GetDisplayModes.h, shared with the four rows that have it in place.
'''+inc+'''
namespace {
'''+SC+'''typedef const std::vector<CDisplayModeDesc>& (CUserProfileManager::*GetDisplayModesFunction)() const;
GetDisplayModesFunction ReferenceGetDisplayModes() { return &CUserProfileManager::GetDisplayModes; }
}
''')
I1='#include "engine/CUserProfileManager_GetDisplayModes.h"\n'
t=tr('w/lt5','004093e0')
t=rep(t,("This row's\n//     TU never references 0x00406880 and binds no symbol to it: the 7 bytes there (`lea eax,[ecx+80h] ; ret`) are an ICF fold\n//     landed as NCreatureMode::CModeBlock::GetAnimFilter (CModeBlock_GetAnimFilter_00406880.cpp); the address belongs to whichever\n//     function the linker kept, and no caller relocation shows GetDisplayModes there. The out-of-line copy compiled from this\n//     source is byte-identical to those 7 bytes (fg MATCH), which proves the body only. No landed row of its own.\n",
 "The\n//     function itself is row 0x00406880 (`lea eax,[ecx+80h] ; ret`); both take the one body of engine/CUserProfileManager_GetDisplayModes.h.\n"))
t=t.replace('// Expanded at 0x00409548..0x0040954E. No symbol of this TU binds 0x00406880 (an ICF fold landed as CModeBlock::GetAnimFilter).\n','// Expanded at 0x00409548..0x0040954E.\n'); put('004093e0',t)
for a,w in(('00409b70','0x00409D8C'),('0040c790','0x0040C960')):
    t=rep(tr('w/lt5',a),('// Expanded at 0x00409548..0x0040954E. No symbol of this TU binds 0x00406880 (an ICF fold landed as CModeBlock::GetAnimFilter).\n','// Expanded at %s; the function itself is row 0x00406880.\n'%w)); put(a,t)
t=rep(tr('w/lt5','0040a7f0'),('inline here as in the sibling 0x00409B70.\n','in place here (0x0040A8B2 and later) as in the sibling 0x00409B70; the function itself is row 0x00406880.\n')); put('0040a7f0',t)

# ---- camera sound
t=tr('w/lt6','00698b20'); inc=''.join(l+'\n' for l in t.split('\n') if re.match(r'#(define|include)',l))
put('00698b20','''// CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString&) const -- play a camera sound on the observed thing, with the sound names of the camera manager definition
// Leaf: ?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00698B20, length 36 bytes (48 with padding).
// Name: Ego_r.pdb and FableWin.pdb (game_camera_manager.cpp 158-160).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the function of the same name in the anonymous namespace 0x00698A30 (fastcall).
// Body: engine/CGameCameraManager_PlayCameraSound.h, shared with 0x00698B50, which has it in place.
'''+inc+'''
namespace {
'''+SC+'''typedef void (CGameCameraManager::*PlayCameraSoundFunction)(const CCharString&) const;
PlayCameraSoundFunction ReferencePlayCameraSound() { return &CGameCameraManager::PlayCameraSoundThroughObservedThing; }
}
''')
c=rep(lead(rt('00698b50')),('// Flags:\n','// PlayCameraSoundThroughObservedThing 0x00698B20 (game_camera_manager.cpp 158-160 in FableWin.pdb) is in place here at 0x00698C07..0x00698C18. It is an ordinary\n//   function in retail. FABLE_FORCEINLINE: with plain inline VC7.1 calls it here (221 bytes, Fable.exe 218). The row of 0x00698B20 is this unit.\n')); t=tr('w/lt6','00698b50'); t=t[t.index('#define'):]
t=rep(t,('#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT\n',''),('#include "engine/CGameCameraManager_PlayCameraSound.h"\n','''#include "fable_compiler.h"
namespace { void FABLE_FASTCALL PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30

FABLE_FORCEINLINE void CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& name) const
{
    ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, name);
}

''')); put('00698b50',c+t)

# ---- mesh bank
t=tr('w/lt5','0070c0d0'); inc=''.join(l+'\n' for l in t.split('\n') if re.match(r'(#(define|include)|class \w+;$)',l))
put('0070c0d0','''// CAnimateThing::GetMeshBank() const -- the main mesh bank of the main game component's world
// Leaf: ?GetMeshBank@CAnimateThing@@QBEABVCMeshDataBank@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070C0D0, 12 bytes: `mov eax,[13B86A0h] ; mov ecx,[eax+24h] ; mov eax,[ecx+3Ch] ; ret`.
// Name: Ego_r.pdb and FableWin.pdb (animate_thing.cpp 72-76). The row had the made-up name GetMeshBank_2 before.
// Body: engine/CAnimateThing_GetMeshBank.h, shared with 0x0070D940 and 0x0070E520, which have it in place.
'''+inc+'''
namespace {
'''+SC+'''typedef const CMeshDataBank& (CAnimateThing::*GetMeshBankFunction)() const;
GetMeshBankFunction ReferenceGetMeshBank() { return &CAnimateThing::GetMeshBank; }
}
''')
# ---- simulation manager
for a in('00b806e0','00b812f0','00b814b0','00b81640'): put(a,tr('w/lt',a))
# ---- LookFov
c=rep(lead(rt('0092a8a0')),('// Data: LookFov 0x0138CBA8;','// Unit: GoToLibrary 0x0092ACE0 reads the same file static LookFov and stands below; its row includes this one.\n// Data: LookFov 0x0138CBA8;')); t=tr('w/lt2','0092a8a0'); t=t[t.index('#define'):]; t=re.sub(r'\n\n\n+','\n\n',t)
t=rep(t,('bool CAIStateGroup_ApprenticeHero::GoToLibrary()\n','// 0x0092ACE0\nbool CAIStateGroup_ApprenticeHero::GoToLibrary()\n'),('static float LookFov = 0.01f;    // 0x0138CBA8','static float LookFov = 0.01f;    // 0x0138CBA8, a static float in Ego_r.pdb, FableWin.pdb and Ego_d.pdb')); put('0092a8a0',c+t)
thin('0092ace0','0092a8a0','Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; GoToLibrary stands there.')
# ---- water
t=tr('w/wa_FABLE_FORCEINLINE','00b76bc0')
i=t.index('// Globals: the two function-local statics'); j=t.index('#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY')
t=t[:i]+'''// Unit: SetupBackgroundShaderConstantsAndFog 0x00B7F0F0 stands in this file, and its row includes this one. RenderBackground has it in place and reads the same two
//   function-local statics. The PDB line records put it in engine_water_renderer_inline.hpp 588-615. FABLE_FORCEINLINE: with plain inline, or as an ordinary
//   function, VC7.1 calls it here (1289 bytes, Fable.exe 1965).
// Globals: the statics light_dot 0x01437898 (0.8, 0.8, 0, 0; guard bit 1) and colour 0x01437888 (0, 0.4, 0.8, 1; guard bit 2), guard word 0x014378A8. Names and types:
//   Ego_r.pdb, where colour stands 16 bytes before light_dot, as in Fable.exe.
'''+t[j:]
t=t.replace('CRGBFloatColour colour = lowEndColour *','CRGBFloatColour modulated = colour *').replace('C4DVector(colour)','C4DVector(modulated)').replace('lowEndColour','colour').replace('lowEndConstant','light_dot'); assert t.count('light_dot')==4 and 'lowEnd' not in t,(t.count('light_dot'))
put('00b76bc0',t)
c=lead(rt('00b7f0f0')); c=drop(c,'// NF127 (2026-11-20)','// Label correction','// Callees: the BoneMatrices','// Layout: Ego_r.pdb CEngineWaterRenderer')
c=rep(c,('// Shape: the theme colour product','''// Name: Ego_r.pdb and FableWin.pdb (private). The name is proven by the two function-local statics: RenderBackground 0x00B76BC0 has the body in place and reads
//   the same three addresses 0x01437888, 0x01437898 and 0x014378A8.
// Shape: the theme colour product'''))
thin('00b7f0f0','00b76bc0','Option S thin row: the unit is the row of RenderBackground 0x00B76BC0, which has this function in place; both share the two statics light_dot and colour.',c)
# ---- particles, decals
t=tr('w/lt3','00af5090'); t=rep(t,('\nvoid CParticleSystem::DeleteAllParticles()\n','\n// 0x00AF56E0; its row includes this one.\nvoid CParticleSystem::DeleteAllParticles()\n')); t=rep(t,('#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE\n','#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE\n#define FABLE_RETAIL_CPARTICLE_CLEARPARENTHANDLE_ERASE\n')); put('00af5090',t)
c=lead(rt('00af56e0')); c=rep(c,(re.search(r' The out-of-line callee is therefore given a\n(//.*\n)+',c).group(0),'\n'))
thin('00af56e0','00af5090','Option S thin row: the unit is the row of ClearParticle 0x00AF5090, with its real body; DeleteAllParticles stands there.',c)
t=tr('w/lt4','00af5430'); t=rep(t,('\nvoid CParticleSystem::DeleteAllDecals()\n','\n// 0x00AF5770; its row includes this one.\nvoid CParticleSystem::DeleteAllDecals()\n')); t=rep(t,('#define FABLE_RETAIL_STLP_VECTOR\n','#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n')); i=t.index('namespace std {\n// STLport __copy for the handle'); j=t.index('}\n',i)+2; t=t[:i]+t[j:]
t=rep(t,('#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n','#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE   // __copy 0x00440260 expands it\n'),('#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR\n','#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR   // the deleting destructor 0x0041C500 expands it\n'),('#define FABLE_RETAIL_CDECAL_CLEAR\n','#define FABLE_RETAIL_CDECAL_CLEAR\n#define FABLE_RETAIL_CDECAL_GETPARENTHANDLE_FORCEINLINE\n#define FABLE_RETAIL_CDECAL_CLEARPARENTHANDLE_ERASE\n'),
 (' __copy<CEnginePrimitiveHandle*> is declared (its landed body is\n//   0x00440260) so that ParentHandleList.clear() expands inline as in retail while the copy stays a call.\n','\n// Inline-budget, as in the twin ClearParticle 0x00AF5090: the handle\'s operator= forced -- __copy 0x00440260 expands it in Fable.exe; GetParentHandle forced --\n//   this function expands it at both reads (0x00AF5470..0x00AF54E8), which the larger operator= otherwise turns into calls; the destructor forced -- the deleting\n//   destructor 0x0041C500 expands it. With them the unit\'s copies of 0x00440260, 0x00440D70 and 0x0041C500 equal Fable.exe.\n')); put('00af5430',t)
c=lead(rt('00af5770')); c=rep(c,('// Leaf: DeleteAllDecals\n','// Leaf: ?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ\n'),('// Shape: a stand-in ClearDecal body sits above the function under `auto_inline(off)` (see there); the PDB\'s\n//   DeleteDecal(iterator&)','// Shape: the PDB\'s DeleteDecal(iterator&)'))
thin('00af5770','00af5430','Option S thin row: the unit is the row of ClearDecal 0x00AF5430, with its real body; DeleteAllDecals stands there.',c)
for a,u,w in (('00af7b00','00af5090','particle.hpp 159-162 in FableWin.pdb; the unit is the row of ClearParticle 0x00AF5090, which has'),('00af7c10','00af5430','decal.hpp 30 in FableWin.pdb and Ego_r.pdb; the unit is the row of ClearDecal 0x00AF5430; DeleteAllDecals 0x00AF5770 there has'),('00af7c50','00af5430','decal.hpp 117-120 in FableWin.pdb; the unit is the row of ClearDecal 0x00AF5430, which has')):
    c=lead(rt(a)); c=c.replace('// Flags: none\n','').replace('// Shape: empty user body.\n',''); thin(a,u,'Option S thin row: inline in retail, '+w+' it in place.',c)
# ---- GetTextBySymbol
c=lead(rt('0041cfb2')); c=drop(c,'// Plan phase 5','// Naming wave 18','// Lane gap','// Name fix (agentNF26')
c=rep(c,('// Leaf: GetTextBySymbol\n','// Leaf: ?GetTextBySymbol@@YG?AVCWideString@@ABVCCharString@@@Z\n'),(' (this TU; graded separately)',''),(' (the TU\'s /Oy- /Os pragmas)',''))
thin('0041cfb2','0041db84','Option S thin row: the unit is the row of its only caller, ShowErrorMessage 0x0041DB84; GetTextBySymbol is a static function there.',c)
# ---- sorts over CIsHouseLargerThan
for a in('005154c0','00517500','0051acf0'): put(a,tr('w/lt2',a))
for a in('007751a0','006b6560','0044a070'): put(a,tr('w/lt',a))
# ---- deleting destructors and pairs
put('00ab3b10',open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/L1/00ab3b10.cpp').read())
thin('00ab4690','00ab3b10','Option S thin row: the unit is the row of the constructor 0x00AB3B10, which writes the class table and this function.','''// CVertexShaderInput::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table
// Leaf: ??_GCVertexShaderInput@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4690, 30 bytes, `ret 4`.
''')
thin('00f39d10','00f38990','Option S thin row: the unit is the row of the constructor 0x00F38990, which writes the class table and this function.','''// CSurfaceCompositor::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x01301CF0; calls ~CSurfaceCompositor 0x00B2E6C0
// Leaf: ??_GCSurfaceCompositor@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F39D10, 30 bytes, `ret 4`.
''')
thin('00cd27b4','00cd344a','Option S thin row: the unit is the row of the map tree\'s _M_erase 0x00CD344A, which writes this destructor.','''// std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>::~pair() -- the thing 0x007E74D0 at +4, then the string as the tail jump
// Leaf: ??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD27B4, 19 bytes.
''')
thin('00cd2c1e','00cd344a','Option S thin row: the unit is the row of the map tree\'s _M_erase 0x00CD344A, which writes this function.','''// std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>::`scalar deleting destructor'(unsigned int) -- ~pair 0x00CD27B4, then free on flag 1
// Leaf: ??_G?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2C1E, 28 bytes, `ret 4`.
''')
c=lead(rt('00b83d20')); i=c.index('// ---- definer TU'); c=c[:i]; c=drop(c,'// TU: the thunk is emitted'); c=rep(c,('// Flags: none\n',''))
thin('00b83d20','00b81cf0','Option S thin row: the unit is the row of the destructor 0x00B81CF0, which writes the class tables and this thunk.',c)
# ---- size of the wave
c=lead(rt('00f25ca0')); c=drop(c,'// Class: the class model of the landed'); t=tr('w/lt7','00f25ca0'); put('00f25ca0',c+'// Class: engine/CArenaWaveDef.h.\n'+t[t.index('#define'):])
# ---- clothing vector
t=tr('w/lt9','005bb4e6'); t=t[t.index('#define'):]; t=t.replace('#pragma optimize("s", on)\n','#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\n')
put('005bb4e6','''// std::vector<EClothingSuitPart>::_M_insert_overflow(EClothingSuitPart* position, const EClothingSuitPart& x, const __false_type&, size_t fill_len, bool atend) -- STLport vector growth: allocate old + max(old, fill_len) slots, copy the head, construct fill_len copies of x, copy the tail unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z
// Retail: Fable.exe @ 0x005BB4E6, 180 bytes, `ret 14h` (thiscall; position, x, the __false_type reference, fill_len, atend).
// Element: the caller, push_back 0x005BBA94, is vector<EClothingSuitPart>'s; an enum goes down STLport's __false_type path.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, STLport __uninitialized_copy 0x005BA146 (fastcall, called twice).
// Shape: size code with a frame. __uninitialized_fill_n is expanded: its size form of stlport/fable_vector_counted_component_speed.h, as in 0x005B76D1 and 0x005B8743.
'''+t)
# ---- furthest thing
t=tr('w/lt8','0089a6e0'); t=t[t.index('#include "fable_compiler.h"'):]; c=lead(rt('0089a6e0'))
i=t.index('class CCharString { public: void* PStringData; };'); j=t.index('template <class T> FABLE_FORCEINLINE void _Destroy')
t=t[:i]+"""class CCharString { public: void* PStringData; };
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "engine/CScriptThing.h"
// Bodies that Fable.exe has in place here; the copy of GetPos is the home's, 0x004AA980.
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
"""+t[j:]
i=t.index('template <class T> FABLE_FORCEINLINE void _Destroy'); j=t.index('using std::vector;\n')+len('using std::vector;\n')
t=t[:i]+'#include "stlport/fable_containers.h"\n'+t[j:].replace('things._M_start','things.begin()').replace('things._M_finish','things.end()')
k=t.rindex('#define FABLE_RETAIL_NSCRIPT\n'); assert t.count('#define FABLE_RETAIL_NSCRIPT\n')==2; t=t[:k]+t[k+len('#define FABLE_RETAIL_NSCRIPT\n'):]
c=rep(c,('// Layout: the CScriptThing / CCountedPointer<CScriptThingImp> model of the matched 0x008A9C40 (vptr 0x01238C8C, PImp\n// {Data, Info}), STLport vector over malloc. CScriptThingImp slots: 6 GetPos, 78 IsSameThing (used by the Nearest twin).\n','// Layout: CScriptThing, CGameScriptInterface and std::vector from the shared headers.\n'))
c=rep(c,('// Shape: the vector dtor must be __forceinline with a by-value _Destroy(first, last) helper (retail caches `last` in a\n// register); CScriptThing::GetPos inline virtual so','// Shape: CScriptThing::GetPos inline virtual so')); put('0089a6e0',c+t)
# ---- counted pointer copy
t=tr('w/lt7','00a8d8c0'); t=t[t.index('#define'):]
put('00a8d8c0','''// std::__copy(CCountedPointer<CScopedMemoryHandle>* first, last, result, const random_access_iterator_tag&, int*) -- copy-assign [first, last) onto result, return the advanced result
// Leaf: ??$__copy@PAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8D8C0, 115 bytes, fastcall, `ret 0Ch`.
// Element: the callers 0x00A8DB80 and 0x00A8DD10 are the constructor and the destructor of vector<CCountedPointer<CScopedMemoryHandle> >.
// Form: as the landed 0x0084F330, the same template function for another element, from the shared headers; speed code.
'''+t)
# ---- Kraken
t=tr('w/lt8','007fba20'); t=t[t.index('#define'):]; t=rep(t,('#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN\n')); c=lead(rt('007fba20'))
c=rep(c,('// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FBA20','// Leaf: ?AddStrikeExplosion@CTCKraken@@QAEXPAVCThing@@@Z\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FBA20'),('// CExplosionDriver::AddExcludedThing(CThing*) @ 0x0080CBF0.','// CTCDExplosion::SetThingAsImmune(CThing&) @ 0x0080CBF0.'),('driver is the thing\'s\n// driver comes from','driver\n// comes from'))
c=c.replace('// Layout: retail CTCKraken','// Classes: engine/CTCKraken.h, CThing.h, CTCDExplosion.h, CIntelligentPointer.h and std::list of the shared headers.\n// Layout: retail CTCKraken'); put('007fba20',c+t)
# ---- hit parameters
t=tr('w/lt9','007a3bc0'); t=t[t.index('#define'):]; t=rep(t,('#define FABLE_RETAIL_CHITPARAMETERS_CTOR\n','#define FABLE_RETAIL_CHITPARAMETERS_CTOR\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n')); c=lead(rt('007a3bc0')); c=drop(c,'// Plan phase 5','// Plan phase 3'); c=c.replace('// Shape: member-initialiser','// Class: engine/CHitParameters.h with its real member types.\n// Shape: member-initialiser'); put('007a3bc0',c+t)
# ---- block optimiser
t=tr('w/lt7','00ad9f10'); put('00ad9f10',t)
# ---- constants
def gone(t): return t
t=tr('w/d4','00b314e0'); i=t.index('// NF41 (2026-11-16): VC7.1 emits'); j=t.index('inline float DegreesToRadians'); k=t.index('class C2DBoxF'); u=t[j:k]
t=t[:i]+'''// The angle is given in turns. Written as `fov * 360 * (1/360) * 2 pi` in one expression VC7.1 folds the constants (511 bytes, Fable.exe 535). Retail keeps three products,
//   360 0x01238020, 1/360 0x01238E00 and 2 pi 0x0128F608, all three constants of the compiler. This function exists expanded only; its name is ours (in no PDB).
'''+u+t[k:]; t=rep(t,('the three pooled constants (written as literals VC7.1 folds `* 360 / 360` away, so they are named constants)','the three pooled constants (see DegreesToRadians below)')); put('00b314e0',t)
t=rep(tr('w/lt5','005beb57'),('the float 0x01253D40 (51.0) is the landed g_mapEdgeZ.','the float 0x01253D40 (51.0) is the compiler\'s constant.')); put('005beb57',t)
for a in('00c25f40','00c2d160','00c2d210'): put(a,tr('w/lt5',a))
# ---- mini map
t=tr('w/mm','0082be60'); i=t.index('static const float PRISON_MINIMAP'); j=t.index('bool CMiniMapDisplay::IsThingAsPosBeingDrawn',i)
t=t[:i]+'''// File statics: the names are in all three PDBs; Ego_r.pdb and FableWin.pdb have the two side by side in mini_map_display.obj, as Fable.exe has them.
// Only the two functions below read them.
static const float PRISON_MINIMAP_CHANGE_Z = 51.0f;              // 0x01272580
static const float HEADSMANS_HILL_MINIMAP_CHANGE_Y = 4740.0f;    // 0x01272584

// 0x00829D20; its row includes this one.
'''+t[j:]
t=rep(t,('// Constants: 51.0f 0x01272580 (courtyard height), 4740.0f 0x01272584 (hill split).','// Constants: PRISON_MINIMAP_CHANGE_Z 0x01272580 (courtyard height), HEADSMANS_HILL_MINIMAP_CHANGE_Y 0x01272584 (hill split).')); t=t.rstrip('\n')+'\n\n'+"""#ifdef _MSC_VER
// The unit's copy of map<CCharString, long>::find is the size form, as the function itself 0x0042BEF2 (20 bytes; 21 without this line). DrawMap does not call it.
#pragma optimize("s", on)
#endif
"""; put('0082be60',t)
c=lead(rt('00829d20')); c=drop(c,'// Plan phase 3'); c=rep(c,('// The method name is descriptive (twin of the CTCInventoryMap test @ 0x005FABA0).\n',''),('// Globals: the Z edge @ 0x01272580, the Y edge @ 0x01272584 (floats).','// Globals: PRISON_MINIMAP_CHANGE_Z 0x01272580 and HEADSMANS_HILL_MINIMAP_CHANGE_Y 0x01272584.'))
thin('00829d20','0082be60','Option S thin row: the unit is the row of DrawMap 0x0082BE60, which reads the same two file statics; this function stands there.',c)
t=rt('00612db0'); put('00612db0',rep(t,('extern const float g_mapEdgeZ;\nextern const float g_mapEdgeY;\n','')))
open(M+'rows','w').write('\n'.join(R)+'\n'); print(len(R),'rows',len(set(R))); miss=set(open(S+'/keep/ED6/seeds_L1').read().split())-set(R); print('not written',miss)
