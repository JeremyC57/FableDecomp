"""src.py : the names, the source texts and the header edits of C_NAMES2_1"""
import os
CDP='?Reset@?$CDefPointer@$$CBV%s@@@@QAEXPBV%s@@@Z'
LEAF={'0041c090':'?Release@CGraphicFrameData@@QAEXXZ','0041c0e0':'??4CGraphicFrame@@QAEABV0@ABV0@@Z','0041c150':'?ReleaseData@CGraphicFrame@@AAEXXZ','0041c700':'??1CGraphicFrame@@QAE@XZ',
'009ff8d0':'?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z','00b2eec0':'??$_Destroy@VCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@@Z','0042fc66':CDP%(('CFrontEndDef',)*2),'00655230':CDP%(('CMeleeCombatAbilityDef',)*2),'00cd23da':CDP%(('CScriptDef',)*2),
'006a2ba0':'??$?0VCThing@@@?$CIntelligentPointer@VCThing@@@@QAE@AAV0@@Z','006d4d10':'??$?0VCThingAICreature@@@?$CIntelligentPointer@VCThingAICreature@@@@QAE@AAV0@@Z','00a2d050':'??0CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ',
'007f3de0':'??1CLinearSpline@NBBBMaths@@QAE@XZ','0090ba20':'??1DatagrammPacket@LHNetworkLib@@QAE@XZ','009a0880':'?SetString@CCharString@@IAEXPBDJ@Z','00a4ab10':'?push_back@?$CArray@VCLipSyncPhoneme@@@@QAEXABVCLipSyncPhoneme@@@Z','00c46ed0':'?ToC2DVectorI@C2DVector@@QBE?AUC2DVectorI@@XZ',
'0041ac20':'?GetDataFromDef@CSprite@NUISystem@@QAEXXZ','0042ebb6':'?Shutdown@CNewFrontendGameComponent@@AAEXXZ','00cbeeb0':'?ResetGlobalScriptDef@@YIXXZ','0041c260':'?GetFrame@CGraphicInfoFrame@@QAE_NAAVCGraphicFrame@@KK@Z'}   # the last four: cures, no name moves
PAR={'0041c0e0':'0041c090','0041c150':'0041c090','0041c700':'0041c090','009a0880':'0099ec70'}; FLAGS={'00b2eec0':['/Gr']}
def d(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
GF=d('STATICBLOCKS_TEXTURE_HELPERS DEF_CLASS_BASE CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_GET CIVCOUNTEDPOINTER_RESET_ADOPT CCHARSTRING CRESOURCELIST CRESOURCE_TOUCHRESOURCE CGRAPHICFRAME CGRAPHICFRAME_GETTEXTURE CGRAPHICINFOFRAME_GETFRAME')
NOUSE='// Fidelity: scaffolding, not retail. Its use makes the compiler write %s; internal to this unit, never called.\n'
def head(what,a,n,conv,rest): return '// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, %s; no caller and no stored address in Fable.exe.\n%s'%(what,LEAF[a],a.upper(),n,conv,rest)
def thin(what,a,n,conv,rest,src): return head(what,a,n,conv,rest)+'// Unit: Option S thin row (owner ruling 2026-11-24) of 0x%s; it has no code of its own.\n#include "../src/compiled/%s"\n'%(PAR[a].upper(),src(PAR[a]))
def reset(a,t,obj,inc):
    return head('CDefPointer<const %s>::Reset(const %s*) -- release the held definition (count down, self-delete at zero) and take the new one without a reference'%(t,t),a,32,'thiscall, `ret 4`',
    '''// Name: FableWin.pdb (one PDB name set). It is the only Reset of a pointer class in %s, and in FableWin.exe it calls Release and stores the pointer, without a count.
//   It was named CIVCountedPointer<N3DPrimitive::CTriangleList>::Attach before, a type that this object does not use.
// Form: as the landed 0x006ADE10, the member of engine/CDefPointer.h by explicit instantiation; the object is optimised for size (`and dword ptr [esi],0`).
'''%obj)+'#pragma optimize("s", on)\n'+d('CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE CDEFPOINTER_RESET_ADOPT')+inc+'template void CDefPointer<const %s>::Reset(const %s*);\n'%(t,t)
def ip(a,t,plain,size=''):
    return head('CIntelligentPointer<%s>::CIntelligentPointer(CIntelligentPointer<%s>&) -- the constructor from a pointer that is not const: base constructor, own vtable, then the item of the source'%(t,t),a,37,'thiscall, returns this, `ret 4`',
    '''// Name: Ego_r.pdb and FableWin.pdb have this template constructor beside the copy constructor. Both give the same bytes; the copy constructor is 0x%s, which has callers.
//   It was named as the copy constructor before.
'''%plain+('//   The pointer-owner switch gives the copy of the deleting destructor the size code of 0x004D6931; the constructor itself is speed code, aligned to 16.\n' if size else ''))+d('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_CONVERT_MUTABLE CINTELLIGENTPOINTER_POINTEE_OPAQUE'+size)+'#include "engine/CIntelligentPointer.h"\nclass %s;\ntemplate CIntelligentPointer<%s>::CIntelligentPointer(CIntelligentPointer<%s>&);\n'%(t,t,t)
def texts(src):
    T={}; T['0041c260']=open(os.environ['W'].rstrip('/')+'/rebuild/src/compiled/'+src('0041c260'),newline='').read(); a='    FABLE_FORCEINLINE CGraphicFrame& operator=(const CGraphicFrame& other)'; assert T['0041c260'].count(a)==1
    T['0041c260']=T['0041c260'].replace(a,'    FABLE_FORCEINLINE const CGraphicFrame& operator=(const CGraphicFrame& other)   // FableWin.pdb ??4CGraphicFrame@@QAEABV0@ABV0@@Z, 0x0041C0E0')   # the spelling of the PDB; the unused copy is equal to 0x0041C0E0
    T['0041c090']='''// CGraphicFrameData::Release() -- drop one reference; on the last one destroy the frame data (Uninitialise when initialised, release the counted texture) and free it
// Leaf: ?Release@CGraphicFrameData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C090, 78 bytes (row padded to 80), plain `ret`. No call in Fable.exe: every user expands it.
// Name: FableWin.pdb ?Release@CGraphicFrameData@@QAEXXZ, an inline function of lib_graphic_frame.hpp, line 37. The body is the member of
//   engine/CGraphicFrame.h, so the function is pick-any here as in retail.
// Body: `dec dword ptr [esi] ; jne` on the count at +0, then the expanded destructor (Uninitialise 0x009FCBA0 when IsInitialised, bit 4 of the
//   flag byte +0x1A, is set; the counted texture at +8: count down on its block, at zero the block's destroy function (+4) on the object (+8, in ecx) and
//   operator delete on the block), then operator delete 0x00BFE9BC on the frame data.
// Unit: the inline functions of the frame that ui_sprite.obj has (FableWin.pdb), all without a caller in Fable.exe. Thin rows of this file: CGraphicFrame::operator= 0x0041C0E0,
//   CGraphicFrame::ReleaseData 0x0041C150, CGraphicFrame::~CGraphicFrame 0x0041C700. CGraphicInfoFrame::GetFrame 0x0041C260 stands among them and has a file of its own.
'''+GF+d('CGRAPHICFRAME_DTOR_FORCEINLINE CGRAPHICFRAME_RELEASEDATA')+'''#include "engine/CGraphicInfo.h"
namespace {
'''+NOUSE%'the inline members'+'''bool UseFrame(const CGraphicInfoFrame& source, CGraphicFrame& frame)
{
    bool found = source.GetFrame(frame, 0, 0);
    frame.~CGraphicFrame();
    return found;
}
bool (*const UseFramePointer)(const CGraphicInfoFrame&, CGraphicFrame&) = &UseFrame;
}
'''
    T['0041c0e0']=thin('CGraphicFrame::operator=(const CGraphicFrame&) -- drop the reference to the old frame data (the last one deletes it), then share the data of the other frame',
      '0041c0e0',106,'thiscall, returns this, `ret 4`','// Name: FableWin.pdb; the returned reference is const there. No test for the same frame, as in Fable.exe.\n',src)
    T['0041c150']=thin('CGraphicFrame::ReleaseData() -- drop the reference to the frame data (the last one deletes it) and clear the pointer','0041c150',94,'thiscall',
      '''// Name: FableWin.pdb, private; called by ~CGraphicFrame there. ui_sprite.obj has ReleaseData and ~CGraphicFrame and no UnInitialise, the name this address had before; the three
//   have the same bytes. Order: with the members declared as in the PDB VC7.1 writes Release, operator=, ReleaseData, GetFrame, ~CGraphicFrame, the order of 0x0041C090, 0x0041C0E0,
//   0x0041C150, 0x0041C260, 0x0041C700; ReleaseData stands before ~CGraphicFrame in every form compiled. UnInitialise is 0x00A00B90, which ResetTexture 0x009FE440 calls.
''',src)
    T['009ff8d0']='''// CGraphicInfo::GetFrame(CGraphicFrame&, unsigned long, unsigned long, unsigned long) const -- one frame of a bank graphic: Frames[frame_index].GetFrame(frame, mipmap_level, flags), expanded
// Leaf: ?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FF8D0, length 578 bytes (`ret 10h`).
// Callees: those of CGraphicInfoFrame::GetFrame 0x0041C260, whose body engine/CGraphicInfo.h has.
// Layout: CGraphicInfo has Bank at +0x20, Index at +0x24 and Frames at +0x28, records of 16 bytes (Ego_r.pdb).
'''+GF+d('CGRAPHICINFO_GETFRAME')+'''#include "engine/CGraphicInfo.h"
bool CGraphicInfo::GetFrame(CGraphicFrame& frame, unsigned long frame_index, unsigned long mipmap_level, unsigned long flags) const
{
    return Frames[frame_index].GetFrame(frame, mipmap_level, flags);
}
'''
    T['00b2eec0']=head('std::_Destroy(CGraphicFrame*) -- STLport destroy of one element: ~CGraphicFrame, expanded','00b2eec0',96,'__fastcall',
      '''// Flags: /Gr
// Name: the function of the STLport source for the element CGraphicFrame (the debug build used another library, so no PDB has it). It stands between the deleting destructor of CGraphicFrame
//   0x00B2ED60 and std::__destroy_aux<CGraphicFrame*> 0x00B2EFB0; VC7.1 writes the three in this order for a vector of frames. It was named UnInitialise_00b2eec0 before.
''')+d('CGRAPHICFRAME CGRAPHICFRAME_GETTEXTURE CGRAPHICFRAME_DTOR_FORCEINLINE')+'#include "engine/CGraphicFrame.h"\n#include "stlport/fable_containers.h"\ntemplate void std::_Destroy<CGraphicFrame>(CGraphicFrame*);\n'
    I='#include "fable_string.h"\n#include "engine/CDefString.h"\n'
    T['0042fc66']=reset('0042fc66','CFrontEndDef','new_frontend_game_component.obj',I+'#include "engine/CDefPointer.h"\n#include "engine/CFrontEndDef.h"\n')
    T['00655230']=reset('00655230','CMeleeCombatAbilityDef','player_gui_draw_modules.obj',d('CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27')+I+'#include "engine/CDefPointer.h"\n#include "engine/CMeleeCombatAbilityDef.h"\n')
    T['00cd23da']=reset('00cd23da','CScriptDef','dene_scripting_tools.obj',d('CPARENTDEFCLASSBASE')+'#define FABLE_PDCB_TYPED_MEMBERS\n#define FABLE_STLPORT_HTTP\n'+I+'#include "engine/CVectorMap.h"\n#include "engine/CDefPointer.h"\n#include "engine/CScriptDef.h"\n')
    T['006a2ba0']=ip('006a2ba0','CThing','004A9730'); T['006d4d10']=ip('006d4d10','CThingAICreature','0050F410',' TRESPASSER_CREATURE_POINTER_OWNER_PASS32')
    T['00a2d050']=head('CMeshBankStateBlock::CAnimationStateBlock::CAnimationStateBlock() -- the empty set of excluded bones','00a2d050',54,'thiscall, returns this',
      '''// Name: FableWin.pdb, written by the compiler there and here. The one member is std::set<CCharString> ExcludedBones, so the bytes are those of the constructor of that set 0x004AD460,
//   whose name this address had before. The destructor of the block is 0x00A2D090. Callee: malloc 0x00BFEA0E.
''')+d('CMESHBANKSTATEBLOCK CCHARSTRING STLP_MAP STLP_SET')+'#include "fable_string.h"\n#include "stlport/fable_map.h"\n#include "engine/CMeshBankStateBlock.h"\nnamespace {\n'+NOUSE%'the constructor'+'''void MakeBlock(void* place) { new (place) CMeshBankStateBlock::CAnimationStateBlock; }
void (*const MakeBlockUse)(void*) = &MakeBlock;
}
'''
    T['007f3de0']=head('NBBBMaths::CLinearSpline::~CLinearSpline() -- free the processed points, then the control points','007f3de0',36,'thiscall',
      '''// Name: FableWin.pdb, tc_lightning_orb.obj; written by the compiler there and here. CDualArrayRecord, the name before, was made up.
// Callee: free 0x00BFEA14, twice.
''')+'#include "engine/NBBBMaths_CLinearSpline.h"\nnamespace {\n'+NOUSE%'the destructor'+'''void DestroySpline(NBBBMaths::CLinearSpline* spline) { spline->~CLinearSpline(); }
void (*const DestroySplineUse)(NBBBMaths::CLinearSpline*) = &DestroySpline;
}
'''
    T['0090ba20']=head('LHNetworkLib::DatagrammPacket::~DatagrammPacket() -- free the server name of the source address, then the data','0090ba20',36,'thiscall',
      '''// Name: Ego_r.pdb and FableWin.pdb, LServerSocket.obj (lserversocket.h, lines 20 to 22). Both mark it as written by hand; in FableWin.exe it has no statement of its own.
//   CDualArrayRecord, the name before, was made up. Callee: free 0x00BFEA14, twice.
''')+'#include "engine/LHNetworkLib_DatagrammPacket.h"\nnamespace {\n'+NOUSE%'the inline destructor'+'''void DestroyPacket(LHNetworkLib::DatagrammPacket* packet) { packet->~DatagrammPacket(); }
void (*const DestroyPacketUse)(LHNetworkLib::DatagrammPacket*) = &DestroyPacket;
}
'''
    T['009a0880']=thin('CCharString::SetString(const char*, long) -- drop the old text and, for a text that is not empty, take a block with its first characters','009a0880',45,'thiscall, `ret 8`',
      '''// Name: FableWin.pdb, protected. SetAsSubString 0x0099EF40, whose name this address had before, is a call of it in FableWin.exe; VC7.1 expands the call, so the two have the same bytes.
// Inline: the ordinary functions of lib_char_string.obj stand in one block, 0x0099E480 to 0x0099FB60, also those written behind SetString in the .cpp (UnassignString, AllocStringData).
//   SetString stands behind that block, after the members of CBasicString<char> and the constructors of CCharStringData and before GFFloatToCharString 0x009A08B0, which is inline too.
//   VC7.1 writes a model of the file in this order when SetString is inline. Callees: UnassignString 0x0099E9B0, AllocStringData 0x0099EA60.
''',src)
    T['00a4ab10']=head('CArray<CLipSyncPhoneme>::push_back(const CLipSyncPhoneme&) -- the push_back of the vector below it, expanded','00a4ab10',78,'thiscall, `ret 4`',
      '''// Name: Ego_r.pdb and FableWin.pdb, lib_speech_analyser.obj. engine/CArray.h has it as a call of vector::push_back 0x00A4A8C0, whose name this address had before; VC7.1 expands the
//   call, so the two have the same bytes, and writes the vector's first. Callees: the copy constructor of CCharString 0x0099EC30, vector::_M_insert_overflow 0x00A4A710.
''')+'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n'+d('CCHARSTRING PASS22_LIP_SYNC_SAMPLE_READ CARRAY_ORIGINAL_INDEX_BASE_PASS22 CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22')+'#include "engine/CArray.h"\n#include "fable_string.h"\n#include "engine/CLipSyncPhoneme.h"\ntemplate void CArray<CLipSyncPhoneme>::push_back(const CLipSyncPhoneme&);\n'
    T['00c46ed0']=head('C2DVector::ToC2DVectorI() const -- float point to integer point by value','00c46ed0',37,'thiscall, hidden result pointer, `ret 4`',
      '''// Descriptive name: libpk is in no PDB. The function stands among the vector functions of libpk (0x00C46DC0 to 0x00C46F20) and is the opposite of C2DVectorI::ToC2DVectorF 0x00C620B0.
//   It was named C2DVector::ToC2DCoordI before; that is 0x00405F40, in the object of the user profiles (FableWin.pdb).
// Callee: __ftol2 0x00BFEA70, for Y first.
''')+d('C2DVECTOR C2DVECTOR_TOC2DVECTORI C2DVECTORI_XY')+'''#include "engine/C2DVector.h"
#include "libpk/CRegionVisitors.h"

C2DVectorI C2DVector::ToC2DVectorI() const
{
    return C2DVectorI((long)X, (long)Y);
}
'''
    return T
SPRITE='// NUISystem::CSprite::GetDataFromDef() -- read the definition of the sprite: angle, width, height, sprite flag and the graphic of its first state; with a graphic, take its size from\n//   the bank of the front end, start its first frame loading, and fetch that frame once (forced) and let it go\n// Leaf: ?GetDataFromDef@CSprite@NUISystem@@QAEXXZ\n// Retail: Fable.exe (TLC, VC7.1) @ 0x0041AC20, 881 bytes, `ret` (called from the constructor of CSprite 0x0041B800).\n// Callees: slot 108 LoadAndReturnDef (hidden pointer) and the Delete of the definition on its last reference, __ftol2, CManager::GetInstance 0x0041E5F2, bank slots 21 and 22\n//   (GetGraphicFrameWidth, GetGraphicFrameHeight), CGraphicInfoFrame::BeginLoading 0x009FE620, and those of the expanded CGraphicInfoFrame::GetFrame 0x0041C260: CResource::ListRemove\n//   0x009FBFB0 and ListInsert 0x009FBF90, CFrameData::BeginLoading 0x009FDE80, the constructor of CFrameData 0x009FE380, InternalGetFrameForcedLoading 0x009FF6B0,\n//   CGraphicFrameData::Uninitialise 0x009FCBA0, operator new and delete.\n// Classes: engine headers only (CSprite, CUIDef, CUIStateDef, CManager, CGraphicInfo, CGraphicFrame).\n#include "fable_compiler.h"\n#define FABLE_RETAIL_CGRAPHICDATABANK_POINTER_DTOR_PASS33\n#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY\n#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n#define FABLE_RETAIL_CUIDEF\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_CMANAGER\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT\n#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE\n#define FABLE_RETAIL_CGRAPHICFRAME\n#define FABLE_RETAIL_CGRAPHICFRAME_CTOR\n#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE\n#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE\n#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME\n#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING\n#define FABLE_RETAIL_CGRAPHICINFO_SPRITE\n#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC\n#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME\n#include "fable_string.h"\n#include "engine/CDefPointer.h"\n#include "engine/NUISystem_CUIDef.h"\n#include "engine/NUISystem_CUIStateDef.h"\n#include "engine/NUISystem_CSprite.h"\n#include "engine/NUISystem_CManager.h"\n#include "engine/CGraphicInfo.h"\n\nnamespace NUISystem {\nvoid CSprite::GetDataFromDef()\n{\n    CDefPointer<const CUIDef> def = LoadAndReturnDef();\n    Angle = def->Angle;\n    Width = (unsigned long)def->Width;\n    Height = (unsigned long)def->Height;\n    Sprite2DFlag = (EEngineSprite2DFlag)def->Sprite2DFlag;\n    if (def->States.size()) {\n        unsigned long graphic = LoadAndReturnDef()->States[0].GraphicIndex;\n        GraphicIndex = graphic;\n    } else\n        GraphicIndex = 0;\n    if (GraphicIndex > 0) {\n        Size.X = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameWidth(GraphicIndex, 0);\n        Size.Y = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameHeight(GraphicIndex, 0);\n        const CGraphicInfoFrame* info_frame = CManager::GetInstance()->GetGraphicsBank()->PeekGraphicInfoFrame(GraphicIndex, 0);\n        info_frame->BeginLoading(0, 0x10);\n        CGraphicFrame frame;\n        info_frame->GetFrame(frame, 0, 1);\n    }\n}\n}\n'
CUT={'0042ebb6':[('#pragma optimize("y", off)\n#pragma optimize("s", on)','#pragma optimize("s", on)'),('#define FABLE_RETAIL_CDEFPOINTER_RESET\n','#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT\n'),
('Size-optimised TU with a frame pointer: `#pragma optimize("y",\n//   off)` + `#pragma optimize("s", on)` (as the landed CNewFrontendGameComponent rows of this module).','Size-optimised TU (`#pragma optimize("s", on)`); with\n//   RESET_ADOPT its copy of Reset is the one of 0x0042FC66.')],
'00cbeeb0':[('#pragma optimize("y", off)\n',''),('#define FABLE_RETAIL_CDEFPOINTER_RESET\n','#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT\n'),('#define FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF\n','#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE\n'),
('FABLE_RETAIL_CDEFPOINTER_RESET and FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF','FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT and FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE')]}
def cures(old):   # old = address -> text of the head
    T={'0041ac20':SPRITE}
    for a,E in CUT.items():
        x=old(a)
        for p,q in E: assert x.count(p)==1,(a,x.count(p),p[:60]); x=x.replace(p,q)
        T[a]=x
    return T
F='include/engine/CGraphicFrame.h'; G='include/engine/CGraphicInfoFrame.h'
HED=[(F,'''    // FableWin.pdb ?IsInitialised@CGraphicFrame@@QBE_NXZ, ?UnInitialise@CGraphicFrame@@QAEXXZ (retail COMDATs 0x0041C700 / 0x00A00B90 /
    // 0x00B2EEC0) and ??4CGraphicFrame@@QAEABV0@ABV0@@Z (retail COMDAT 0x0041C0E0, no self test; expanded at 0x00B2D719..0x00B2D77B).
''','''    // FableWin.pdb ?IsInitialised@CGraphicFrame@@QBE_NXZ, ?UnInitialise@CGraphicFrame@@QAEXXZ (retail COMDAT 0x00A00B90; the same bytes at 0x0041C150
    // ReleaseData, 0x0041C700 ~) and ??4CGraphicFrame@@QAEABV0@ABV0@@Z (retail COMDAT 0x0041C0E0, no self test; expanded at 0x00B2D719..0x00B2D77B).
'''),(F,'''(graded 2026-11-12, session 3), while retail has no out-of-line ?ReleaseData@CGraphicFrame.''','''(graded 2026-11-12, session 3); retail's out-of-line copy 0x0041C150 has no caller.'''),
(F,'''    // UnInitialise / operator= as retail's uncalled COMDATs 0x00B2EEC0 / 0x0041C0E0:''','''    // UnInitialise / operator= as retail's COMDATs 0x00A00B90 / 0x0041C0E0:'''),
(F,'''so that the object holds no copy of the body beside its homes
    // 0x0041C150 / 0x0041C700 / 0x00A00B90.''','''so that the object holds no copy of the body beside its home
    // 0x00A00B90.'''),(F,'''    // ?UnInitialise@CGraphicFrame@@QAEXXZ (0x0041C700) does.''','''    // ??1CGraphicFrame@@QAE@XZ (0x0041C700) does.'''),
(G,'''no Ego_r.pdb copy and no retail out-of-line copy, expanded in its''','''no Ego_r.pdb copy; the retail copy 0x0041C260 has no caller, expanded in its'''),
(G,'''(no Ego_r.pdb copy, no retail out-of-line copy; expanded in both rows).''','''(no Ego_r.pdb copy; the retail copy 0x0041C260 has no caller; expanded in both rows).'''),
('include/engine/C2DVector.h','''#ifdef FABLE_RETAIL_C2DVECTOR_TOC2DVECTOR
''','''#ifdef FABLE_RETAIL_C2DVECTOR_TOC2DVECTORI
    // Opt-in (row 0x00C46ED0): the conversion to the integer point of libpk (libpk/CRegionVisitors.h). Descriptive name. Declaration only.
    struct C2DVectorI ToC2DVectorI() const;
#endif
#ifdef FABLE_RETAIL_C2DVECTOR_TOC2DVECTOR
'''),('include/libpk/CRegionVisitors.h','''    C2DVectorI() : X(0), Y(0) { }
''','''    C2DVectorI() : X(0), Y(0) { }
#ifdef FABLE_RETAIL_C2DVECTORI_XY        // opt-in (row 0x00C46ED0)
    C2DVectorI(long x, long y) : X(x), Y(y) { }
#endif
''')]
