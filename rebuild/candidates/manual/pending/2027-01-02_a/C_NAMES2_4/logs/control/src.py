"""src.py : texts of C_NAMES2_4"""
import glob,os
def d(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
LEAF={'0041c090':'?Release@CGraphicFrameData@@QAEXXZ','0041c260':'?GetFrame@CGraphicInfoFrame@@QBE_NAAVCGraphicFrame@@KK@Z','009ff8d0':'?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z',
'00b2d330':'?UpdateDiskCacheTexture@CEngineSurfaceCompositionManager@@AAE_NAAVCCompositeSurfaceCache@@K_N@Z','00b2efb0':'??$__destroy_aux@PAVCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@0ABU__false_type@0@@Z'}
PAR={'0041c260':'0041c090'}; FLAGS={}; SAME=[]; HED=[]
SW='''STATICBLOCKS_TEXTURE_HELPERS CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_RESET_ADOPT CRESOURCELIST CRESOURCE_TOUCHRESOURCE CGRAPHICINFOFRAME_GETFRAME CGRAPHICINFO_SPRITE
CGRAPHICINFO_PASS22_SPRITE CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP CGRAPHICDATABANK_PEEKGRAPHIC PRELOAD_COMPLETED_BANK_PASS29 CGRAPHICINFO_GETBANK_PRIVATE STLP_DESTROY_FASTCALL'''
def rep(t,*r):
    for a,b in r: assert t.count(a)==1,(t.count(a),a[:70]); t=t.replace(a,b)
    return t
def texts(src):
    rd=lambda a: open(os.environ['W'].rstrip('/')+'/rebuild/src/compiled/'+src(a)).read(); T={}
    T['0041c090']=rep(rd('0041c090'),('//   CGraphicFrame::ReleaseData 0x0041C150, CGraphicFrame::~CGraphicFrame 0x0041C700. CGraphicInfoFrame::GetFrame 0x0041C260 stands among them and has a file of its own.\n',
      '//   CGraphicFrame::ReleaseData 0x0041C150, CGraphicInfoFrame::GetFrame 0x0041C260, CGraphicFrame::~CGraphicFrame 0x0041C700.\n'),('#include "engine/CGraphicInfo.h"\n',d('CGRAPHICINFO_GETBANK_PRIVATE')+'#include "engine/CGraphicInfo.h"\n'))
    T['0041c260']='''// CGraphicInfoFrame::GetFrame(CGraphicFrame&, unsigned long mipmap_level, unsigned long flags) const -- hand out one frame of a bank graphic at a level: with the data loaded, touch its textures once in each frame of the
//   bank, give the frame when its level is fine enough, else begin to load (and still give it, unless flag 0x10 is set and a file is being read); without data make them first, unless flag 4 is set. Then only flag 1 and a
//   forced load give a frame.
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C260, 567 bytes, thiscall, `ret 0Ch`; no caller and no stored address in Fable.exe: every user expands it, as CGraphicInfo::GetFrame 0x009FF8D0 does.
// Name: FableWin.pdb, const; an inline function of lib_graphic_data_bank.hpp, lines 718 to 763. The body is in engine/CGraphicInfo.h.
// Callees: CResource::ListRemove 0x009FBFB0, ListInsert 0x009FBF90, CGraphicInfoFrame::CFrameData::BeginLoading 0x009FDE80, its constructor 0x009FE380, CGraphicFrameData::Uninitialise 0x009FCBA0,
//   CGraphicInfoFrame::InternalGetFrameForcedLoading 0x009FF6B0, operator new 0x00BFEA1A, operator delete 0x00BFE9BC.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0041C090; it has no code of its own.
#include "../src/compiled/%s"
'''%(LEAF['0041c260'],src('0041c090'))
    t=rd('009ff8d0'); i=t.index('#define'); j=t.index('#include "engine/CGraphicInfo.h"'); S=list(dict.fromkeys(l.replace('#define FABLE_RETAIL_','') for l in t[i:j].split('\n') if l)); assert all(' ' not in x for x in S)
    T['009ff8d0']=t[:i]+d(' '.join(S+['CGRAPHICINFO_GETBANK_PRIVATE']))+t[j:]
    T['00b2efb0']='''// std::__destroy_aux<CGraphicFrame*>(first, last, const __false_type&) -- STLport stl/_construct.h: ~CGraphicFrame for each frame of the range, expanded: a shared reference goes, the last one deletes the data
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EFB0, 104 bytes, __fastcall: first in ecx, last in edx, the tag on the stack, `ret 4`. Callers: 0x00B2D98B in CEngineSurfaceCompositionManager::UpdateDiskCacheTexture
//   0x00B2D330 and five more.
// Callees: CGraphicFrameData::Uninitialise 0x009FCBA0, the destroy function of the texture's count block, operator delete 0x00BFE9BC.
// Name: the function of the STLport source for the element CGraphicFrame (the debug build used another library, so no PDB has it). _Destroy of one frame, expanded here, is 0x00B2EEC0.
%s#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
template void __fastcall std::__destroy_aux(CGraphicFrame*, CGraphicFrame*, const std::__false_type&);
'''%(LEAF['00b2efb0'],d('CGRAPHICFRAME CGRAPHICFRAME_GETTEXTURE CGRAPHICFRAME_DTOR_FORCEINLINE STLP_DESTROY_FASTCALL STLP_DESTROY_AUX_FASTCALL'))
    from pdbtext import body
    t=rd('00b2d330'); a=t.index('bool CEngineSurfaceCompositionManager::UpdateDiskCacheTexture('); h=t[:a]; i=h.index('// Inline (expanded):'); j=h.index('#define'); k=h.index('// Inline-budget:'); m=h.index('// Retail:')
    b=rep(h[k:m],('GFGetTopBit\n//   (FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE; variable sites c1 120','GFGetTopBit\n//   (FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE; c1 120'))
    h=h[:k]+b+h[m:i]+'''// Inline (expanded): GetCurrentMorph, GetGraphicBank, PeekGraphic, PeekInfoFrame, the map find / end / iterator compare, the
//   CGraphicBankStateBlock constructor chain and its GetDefault virtual call (slot 1), CCountedPointer copy / release, IsAlpha,
//   GetGPUScratchBufferTextureManager, GFGetTopBit x2, CGraphicInfoFrame::GetFrame (the same body as 0x0041C260), CGraphicFrame::operator= and ~CGraphicFrame,
//   CGraphicFrameData::Release, GetCurrentLoadedMipmapLevel, the CArray<CGraphicFrame> destructor.
// Shape: written after the debug build. FableWin.pdb has the lines of the function (engine_surface_composition_manager.cpp, 512 to 612) and its locals, and the code of FableWin.exe 0x02D89BC0 shows
//   each step: `sub eax,5` behind both calls of GFGetTopBit, the cache's own morph for IsNearlyIdentical and for the map, `morph` for the rest. The debug messages are not in Fable.exe.
//   Two named locals are not in the debug build, and other bytes come out without them: texture_index (Fable.exe loads it once, 0x00B2D397, for the key and the name) and bank_index.
'''+d(SW)+h[j:]
    b=body(bl=1,rh=2,ti=2,bi=1,im=1,cr=0,cg=1)
    T['00b2d330']=h+b
    return T
