// Leaf: ?SetCrimeDeedReportedToVillage@CTCHeroOpinionDeedLog@@QAEXJ@Z
// CTCHeroOpinionDeedLog::SetCrimeDeedReportedToVillage(long) -- marks the deed with this handle as reported to the village, if it is still logged
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C5A50, 44 bytes (+4 int3 padding).
// Callees: map<long,COpinionDeed*>::find(const long&) @ 0x006C77E0 (STLport red-black tree, non-const; the const
//          twin 0x006C7830 is used by GetDeedFromHandle).
//
// Shape: GetDeedFromHandle's frame (one-word hidden-pointer iterator, key by reference to its own argument slot,
// `end()` = the header word re-read after the call) with the test inverted: `je` past a byte store of 1 into
// COpinionDeed::IsCrimeReportedToVillage (+0x22) through the node's mapped pointer (+0x14).
// Layout: OpinionDeedMap +0x0C as in the PDB; COpinionDeed as in the PDB (+0x22 IsCrimeReportedToVillage).

class COpinionDeed { public:
    long          DeedType;                   // +0x00 EOpinionDeedType
    long          DeedHandle;                 // +0x04
    float         Position[3];                // +0x08 C3DVector
    long          FrameHappened;              // +0x14
    void*         PTarget[2];                 // +0x18 CIntelligentPointer<const CThing>
    bool          WasSearchingForWitnesses;   // +0x20
    bool          IsStillHappening;           // +0x21
    bool          IsCrimeReportedToVillage;   // +0x22
    bool          IsCrime;                    // +0x23
    long          ExtraData;                  // +0x24
};

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#include "stlport/fable_map.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_CRIMES
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#include "engine/CTCHeroOpinionDeedLog.h"             // OpinionDeedMap +0x0C

void CTCHeroOpinionDeedLog::SetCrimeDeedReportedToVillage(long handle)
{
    std::map<long, COpinionDeed*>::iterator it = OpinionDeedMap.find(handle);
    if (it != OpinionDeedMap.end())
        it->second->IsCrimeReportedToVillage = true;
}
