"""src.py : texts of C_USEDCOPY_1: the eight texts of $KEEP/used2/c_texts (seven prepared by account C on 2026-12-28, 0x007D2260 by ED7), with full Leaf lines"""
import os,glob,re,subprocess
C=os.environ['KEEP']+'/used2/c_texts/'; A='0066ccc0 00a148d0 00df5c90 00436fb0 004f932c 0053cef6 007d2260 00b67ec0'.split()
RAW={a:open(glob.glob(C+'*_%s.cpp'%a)[0]).read().rstrip('\n')+'\n' for a in A}
RAW['0066ccc0']=RAW['0066ccc0'].replace('// Leaf: ??0CRegionMinimap\n','// Leaf: ??0CRegionMinimap@@QAE@XZ\n')
RAW['00b67ec0']=RAW['00b67ec0'].replace('// Retail: Fable.exe','// Leaf: ?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z\n// Retail: Fable.exe',1)
def cutc(a,x,new=''): t=RAW[a]; i=t.index(x); j=t.index('};\n',i)+3; RAW[a]=t[:i]+new+t[j:]
def sub(a,x,y,n=1): assert RAW[a].count(x)==n,(a,x,RAW[a].count(x)); RAW[a]=RAW[a].replace(x,y)
# shared headers in place of the local classes that the header gate names
cutc('0053cef6','class C2DVector {','#include "engine/C2DVector.h"\n')
sub('0066ccc0',' (modelled as one dword)','')
cutc('0066ccc0','class CTexture { public:','#define FABLE_RETAIL_CTEXTURE\n#include "engine/CTexture.h"\n')
cutc('0066ccc0','class C2DBoxI { public:','#include "engine/C2DBoxI.h"\n'); cutc('0066ccc0','class CRGBColour { public:','#include "engine/CRGBColour.h"\n')
sub('0066ccc0','RegionMinimapThemeColour +0x58..+0x63 (the header has +0x58/+0x5c): the class is modelled locally.','RegionMinimapThemeColour +0x58..+0x63. The class stays local: the shared header holds the texture as eight plain bytes, which its\n// constructor would not clear. Surface, texture, boxes, vector and colour are the shared classes.')
cutc('00b67ec0','class CEngineLandscapeRenderer {')
sub('00b67ec0','#include "stlport/fable_containers.h"\n','#define FABLE_RETAIL_CENGINELANDSCAPERENDERER\n#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED\n#include "engine/CEngineLandscapeRenderer.h"\n')
for x,y,n in (('FrameForegroundTexturePriorities','FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared',6),('FrameForegroundTextureFlags','FastForegroundTextureLoadInfo.CurrentTextureLODLevels',1),('FrameForegroundTexturesUsed.push','FastForegroundTextureLoadInfo.TexturesUsedThisFrame.push',1)): sub('00b67ec0',x,y,n)
i=RAW['00b67ec0'].index('// Layout: local model.'); j=RAW['00b67ec0'].index('// Earlier tries'); RAW['00b67ec0']=RAW['00b67ec0'][:i]+"""// Layout: engine/CEngineLandscapeRenderer.h. The three vectors are FastForegroundTextureLoadInfo (+0x68c, names of Ego_r.pdb): TexturesUsedThisFrame (the used list), TextureIDToMinPatchDistanceSquared
//   (+0x698, the priorities; -1 is unset) and CurrentTextureLODLevels (+0x6a4, the flags).
"""+RAW['00b67ec0'][j:]
RAW['007d2260']=RAW['007d2260'].replace('// Leaf: ?erase@?$vector@\n','// Leaf: ?erase@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAEPAVCShoveHaPennyRegionDef@@PAV3@0@Z\n')
def rep(a,x,y): assert RAW[a].count(x)==1,(a,x); RAW[a]=RAW[a].replace(x,y)
HED=[('include/engine/CQ_TraderConflictEvilScript.h','    virtual void RegisterMain();                                         // 0x00DF5F50\n','''#ifdef FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_ALLOC
    // Opt-in (rows 0x00DF5C90 and 0x00DFA020, one file): the class's own factory. Name: Ego_r.pdb and FableWin.pdb. Declaration only.
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00DFA020
#endif
    virtual void RegisterMain();                                         // 0x00DF5F50
''')]
rep('00df5c90','#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR\n','#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR\n#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_ALLOC\n')
rep('00df5c90','// Callees: CScriptBase::CScriptBase','// Unit: this file holds the constructor and, behind it, Alloc 0x00DFA020 (thin row), which has the constructor expanded in it.\n// Callees: CScriptBase::CScriptBase')
rep('00df5c90','NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)\n    :','''// Inline: in FableWin.pdb the constructor and Alloc stand in the class (register_scripts.obj, q_traderconflictevil.hpp line 2).
inline NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    :''')
RAW['00df5c90']+='''
// 0x00DFA020, 92 bytes, static __fastcall: new(0x70), then the constructor above, expanded; no memory gives 0. Registered at 0x00CD76B3.
CScriptBase* FABLE_FASTCALL NScript::CQ_TraderConflictEvilScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_TraderConflictEvilScript(data, game);
}
'''
def src0(a): i=CATT.index("Address = '%s'"%a); return re.search(r"Source = '([^']*)'",CATT[i:])[1]
CATT=open(os.environ['W'].rstrip('/')+'/rebuild/build_candidates.ps1',errors='replace').read(); A+=['00dfa020']
RAW['00dfa020']='''// NScript::CQ_TraderConflictEvilScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory: `new CQ_TraderConflictEvilScript(data, game)` with the constructor expanded
// Leaf: ?Alloc@CQ_TraderConflictEvilScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DFA020, 92 bytes, static __fastcall (data in ecx, game in edx); registered at 0x00CD76B3 as "S_QTCE" / "Q_TraderConflictEvil".
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new 0x00BFEA1A (0x70 bytes), CScriptBase::CScriptBase 0x00CB8110, pDSTGame (0x0143E8F8)->RegisterTimer (slot 87) for ScreamOutTimer. Class table 0x012DE6A4.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00DF5C90; it has no code of its own.
#include "../src/compiled/%s"
'''%src0('00df5c90')
LEAF={a:re.search(r'^// Leaf: (\S+)',RAW[a],re.M)[1] for a in A}
PAR={'00dfa020':'00df5c90'}; FLAGS={'0053cef6':('/Gr',)}; SAME=[]
MORE={'0066ccc0':['??_GCSurface@@UAEPAXI@Z'],'00a148d0':['??_GCAsyncLoadingMemoryPool@@UAEPAXI@Z'],'00df5c90':['??_GCQ_TraderConflictEvilScript@NScript@@UAEPAXI@Z'],'00436fb0':['??_GCEngineManager@@UAEPAXI@Z'],'004f932c':['??_GCAttackHistoryCombo@@QAEPAXI@Z']}
def texts(src): return dict(RAW)
