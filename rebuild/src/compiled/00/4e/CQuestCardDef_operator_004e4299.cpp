// CQuestCardDef::operator=(const CQuestCardDef&) -- def copy: CDefClassBase part, then the CQuestCardDef fields memberwise in declaration order
// Leaf: ??4CQuestCardDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4299, 141 bytes, size-optimised def TU.
// Identity: reached through the 5-byte `jmp` thunk at 0x004E4294 in slot 19 of vtable 0x01241E44 = CQuestCardDef
//   (rtti-vtables.tsv); the manifest label "CThingBuildingDef::operator=" is propagated over every def assignment.
// Callees: CDefClassBase::operator= @ 0x00431F10, vector<long>::operator= @ 0x00454886, map<EQuestCardPrerequisite,long>::operator= @ 0x004E4326.
// Layout (engine/CQuestCardDef.h, PDB minus 4 after RewardObjects and 8 after Prerequisites): QuestName +0x28, QuestSummary +0x2c, QuestObjective +0x30, SuccessSummary +0x34, RegionName +0x38, TeleporterRegionName +0x3c, InventoryCategory +0x40, RenownReward +0x44, GoldReward +0x48, RewardObjects +0x4c, IsCore +0x58, IsVignette +0x59, IsExclusive +0x5a, MakeVignetteRouteAppearOnMinimap +0x5b, Prerequisites +0x5c, NumBoasts +0x68, CanPlayerCancel +0x6c, QuestEpilogue +0x70.
// Shape: the implicit memberwise assignment written out (the def module out-lines it). The class stays local: engine/CQuestCardDef.h leaves operator= to
//   the compiler, which would make this function a copy that the linker may pick from any object.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // vector<long>::operator= 0x00454886 is called out of line
#include "stlport/fable_containers.h"

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"                       // retail def chain (0x25 packed, vtable 0x01230BCC)
// NF70 (round 7, land1117fu): the stand-in tree struct(s) CPrerequisiteMap are now the STLport std::map<EQuestCardPrerequisite, long> from stlport/fable_map.h; the implicit map/set operator= is inline and calls the instance's out-of-line _Rb_tree::operator=.
#include "stlport/fable_map.h"
enum EQuestCardPrerequisite;

// def vtable 0x01241E44: slot 0 0x004E2349 (implicit inline dtor); real overrides from the def vtable scan
class CQuestCardDef : public CDefClassBase { public:
    long                     QuestName;                   // +0x28
    long                     QuestSummary;                // +0x2c
    long                     QuestObjective;              // +0x30
    long                     SuccessSummary;              // +0x34
    CDefString               RegionName;                  // +0x38
    CDefString               TeleporterRegionName;        // +0x3c
    long                     InventoryCategory;           // +0x40
    long                     RenownReward;                // +0x44
    long                     GoldReward;                  // +0x48
    std::vector<long>              RewardObjects;               // +0x4c
    bool                     IsCore;                      // +0x58
    bool                     IsVignette;                  // +0x59
    bool                     IsExclusive;                 // +0x5a
    bool                     MakeVignetteRouteAppearOnMinimap; // +0x5b
    std::map<EQuestCardPrerequisite, long>         Prerequisites;               // +0x5c
    long                     NumBoasts;                   // +0x68
    bool                     CanPlayerCancel;             // +0x6c
    unsigned long            QuestEpilogue;               // +0x70
    CQuestCardDef& operator=(const CQuestCardDef& other);
    virtual void Transfer(CPersistContext& context);         // slot 18 0x004E795A
    virtual void Copy(const CDefClassBase* other);           // slot 19 0x004E4294
    virtual unsigned long GetSizeofClass();                  // slot 20 0x004E00E9
};

CQuestCardDef& CQuestCardDef::operator=(const CQuestCardDef& other)
{
    CDefClassBase::operator=(other);
    QuestName = other.QuestName;
    QuestSummary = other.QuestSummary;
    QuestObjective = other.QuestObjective;
    SuccessSummary = other.SuccessSummary;
    RegionName = other.RegionName;
    TeleporterRegionName = other.TeleporterRegionName;
    InventoryCategory = other.InventoryCategory;
    RenownReward = other.RenownReward;
    GoldReward = other.GoldReward;
    RewardObjects = other.RewardObjects;
    IsCore = other.IsCore;
    IsVignette = other.IsVignette;
    IsExclusive = other.IsExclusive;
    MakeVignetteRouteAppearOnMinimap = other.MakeVignetteRouteAppearOnMinimap;
    Prerequisites = other.Prerequisites;
    NumBoasts = other.NumBoasts;
    CanPlayerCancel = other.CanPlayerCancel;
    QuestEpilogue = other.QuestEpilogue;
    return *this;
}