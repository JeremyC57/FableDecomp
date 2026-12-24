// std::_Construct(std::pair<CCharString, unsigned long>* p, const std::pair<CCharString, unsigned long>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@VCCharString@@K@std@@U12@@std@@YIXPAU?$pair@VCCharString@@K@0@ABU10@@Z
// Retail: Fable.exe @ 0x004B82D0, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: CQuestManager holds a std::list of this pair (Ego_r.pdb: PendingQuestsToDeactivate); FableWin.pdb constructs it in quest_manager.obj (0x01C759E0). The rows around it are of the same file, and no other element of it is a string and 4 bytes.
// Copies the quest name, then the number. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(std::pair<CCharString, unsigned long>*, const std::pair<CCharString, unsigned long>&);
