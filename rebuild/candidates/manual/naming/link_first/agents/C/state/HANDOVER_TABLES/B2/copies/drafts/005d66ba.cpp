// CTCInventoryStats::SetCreatureAsKilled(CThing* creature) -- counts a kill of the creature's kind in the stats screen's kill table (first kill inserts 1)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D66BA, length 140 bytes. Size TU: optimize("s",on); VC7.1 frames the row by itself.
// Ego_r.pdb: ?SetCreatureAsKilled@CTCInventoryStats@@QAEXPAVCThing@@@Z.
// Callees: CGameDefinitionManager::Get() @ 0x0044C6B0 (`__fastcall`, reads 0x013B879C), CDefinitionManager::GetDef<CThingBaseDef>
// (long, CDefPointer<const CThingBaseDef>*) const @ 0x0042AF3C, CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const ..>*) const
// @ 0x00485815 (its StatGetTypeName literal 0x01231D3C is "CCreatureDef"), the kill table's find @ 0x005D83B3 (manifest "CMemoryAllocatorVariableSize_FindNode", propagated) and
// operator[] @ 0x005D8933 (STLport map<unsigned long,long>, stlport/fable_map.h), the defs' slot 1 on release.
// Shape: the thing's def is a zeroed CDefPointer local ([ebp-4]); the sub-def pointer is a second zeroed local that VC homes in
// the dead `creature` slot ([ebp+8]); both are released by their destructors (the sub-def first, then the thing's def). The find result is compared with the header
// word directly; the hit increments the node's value (+0x14).
// Layout: CThing def index (unsigned short) +0x8C; retail CTCInventoryStats kill table (STLport map<long,long>, header word
// first) at +0x134; the creature sub-def's CreatureGroup key at +0xAC (retail offsets).
#include "fable_compiler.h"
// STLport map<unsigned long, long> (stlport/fable_map.h): _M_find 0x005D83B3 and operator[] 0x005D8933 are called out of line here.
// Name fix (NF185, 2026-11-20, q4386): the kill table was the invented CKillMap / CKillMapNode stand-in.
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // 0x0042AF3C
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
// FABLE_RETAIL_STLP_MAP_FIND_ULONG_LONG_SIZE_BODY (Fidelity: scaffolding, not retail; NF189, EXTRA_RULES 2026-11-20 size-pragma
// scaffolding): the TU's pick-any map<unsigned long,long>::find COMDAT gets the owner 0x005D8548's size-optimised body. The header
// block ends with optimize("", on); it is included before this row's own optimize pragmas below, so they still apply to the row.
#define FABLE_RETAIL_STLP_MAP_FIND_ULONG_LONG_SIZE_BODY
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#ifdef _MSC_VER
#pragma optimize("s", on)      // below the includes: their size bodies end in optimize("", on)
#endif
class CThing { public:
    unsigned char  _pad00[0x8c];
    unsigned short DefIndex;                    // +0x8c
};
class CTCInventoryStats { public:
    unsigned char _pad00[0x134];
    std::map<unsigned long, long> CreaturesKilled;   // +0x134 (Ego_r.pdb CTCInventoryStats::CreaturesKilled, STLport map)
    void SetCreatureAsKilled(CThing* creature);
};

void CTCInventoryStats::SetCreatureAsKilled(CThing* creature)
{
    CDefPointer<const CThingBaseDef> def;
    CGameDefinitionManager::Get().GetDef(creature->DefIndex, &def);
    CDefPointer<const CCreatureDef> creatureDef;
    def->GetSubDef(&creatureDef);
    const unsigned long& category = creatureDef->CreatureGroup;
    std::map<unsigned long, long>::iterator node = CreaturesKilled.find(category);
    if (node == CreaturesKilled.end())
        CreaturesKilled[category] = 1;
    else
        ++node->second;
}
