// CThingNoiseDef::Copy(const CDefClassBase*) -- copy every member of another CThingNoiseDef: `*this = *(const CThingNoiseDef*)other;`
// Leaf: ?Copy@CThingNoiseDef@@UAEXPBVCDefClassBase@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n3, R520-2 port_onto_header): defined on the real class of engine/CThingNoiseDef.h
//   (FABLE_RETAIL_CTHINGNOISEDEF_VIRTUAL_MODEL: slot 19 0x00463923, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed
//   0x0046F4EB CSkyDef::Copy. The implicit CThingNoiseDef::operator= expands in place: CThingBaseDef::operator= 0x00463950
//   (FABLE_RETAIL_CTHINGBASEDEF_COPY_DECLS) then CTCNoiseDef::operator= 0x004537E9 on Noise (+0x70). Was ?Copy@CThingNoiseDef@@QAEXPBVCDefClassBase@@@Z
//   (a local CBaseNoiseDef / SubMember model, stand-in callees ?Copy@CBaseNoiseDef / ?Copy@SubMember).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_COPY_DECLS
#define FABLE_RETAIL_CTHINGNOISEDEF_VIRTUAL_MODEL
#include "rebuild_abi.h"
#include "engine/CThingNoiseDef.h"

void CThingNoiseDef::Copy(const CDefClassBase* other)
{
    *this = *(const CThingNoiseDef*)other;
}
