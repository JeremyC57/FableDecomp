// public: __thiscall std::vector<class CHeroSoulsRoundDef, class std::allocator<class CHeroSoulsRoundDef>>::~vector<class CHeroSoulsRoundDef, class std::allocator<class CHeroSoulsRoundDef>>(void)
// Leaf: ??1?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDB960; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00D80C00 (public: virtual void * __thiscall NScript::CQ_HeroSoulsArenaScript::`scalar deleting dtor') binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ??1?$vector@VCUnprovenElement_00cdb960@@V?$allocator@VCUnprovenElement_00cdb960@@@std@@@std@@QAE@XZ.
// Model: the caller 0x00D80C00's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CQ_HeroSoulsArenaScript.h"
inline NScript::CQ_HeroSoulsArenaScript::CQ_HeroSoulsArenaScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
template  std::vector<CHeroSoulsRoundDef, std::allocator<CHeroSoulsRoundDef> >::~vector<CHeroSoulsRoundDef, std::allocator<CHeroSoulsRoundDef> >();
