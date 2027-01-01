// CThingBaseDef::Transfer(CPersistContext& context) -- persist the base thing definition: the component set, the twenty named flag bits with their defaults, the group/fade/persistence words, the health and mesh-size floats and the default script name/data
// Leaf: ?Transfer@CThingBaseDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00676BE0, 1770 bytes (+ int3 padding), `ret 4`; virtual Transfer of CThingBaseDef
//   (vtable 0x0125B6AC; derived def Transfers call it directly).
// Callees: CPersistContext::CheckCRC 0x00404500 (pooled empty key 0x0122D70E), CThingComponentSet::TransferBinaryIn 0x008707A0
//   / TransferBinaryOut 0x008708F0, operator delete[] 0x00BFEB1C (the default-constructed CThingComponentSet temporary's
//   destructor, folded to delete[] 0), Transfer<bool>(name, value, default) 0x004045C0, CPersistTraits<long>::TransferBinaryIn
//   0x0040FE60 / CDataOutputStream::WriteSLONG 0x00993EB0, CPersistTraits<float>::TransferBinaryIn 0x0040EFB0 / WriteFloat
//   0x00993EE0, CDefString::TransferBinaryIn 0x0044FC00.
// Layout: Ego_r.pdb CThingBaseDef (0x74) over the retail 0x39-byte CParentDefClassBase (all members 4 bytes below the PDB):
//   Components +0x39 (unaligned, pack(1)), the flag bits in +0x41..+0x43, GroupDef +0x44 .. DefaultScriptData +0x6c (retail 0x70).
// Shape: each plain member runs the body of the one-argument CPersistContext::Transfer<T>(T&), expanded in place: CheckCRC(""), a CPersistTraits<T> object, the two binary modes.
//   Fable.exe has that body for the component set at 0x00676B40, right before this function; the rows 0x00431102 (long), 0x00431061 (float) and 0x0045228F (CDefString) are its
//   size-code copies. No PDB has this form (landed descriptive name).
//   Two wrappers of it stand there too, called by nobody: 0x00676B90 (name, value) and 0x00676AF0 (name, value, default), which read neither the name nor the default. FableWin.exe
//   calls the named five-mode templates here with the same argument counts, so the original's calls most likely go through the wrappers. Their names are not known, so this
//   text calls the one-argument form; the code is the same.
//   The traits of the component set hold an empty default set, whose destructor is the one `delete[] 0`.
//   Each flag bit goes through a block-scoped bool and Transfer<bool>(name, value, default) out of line.
// The three size-mode specializations give the copies the form of their homes (as in 0x00675E20). The readers of CPersistTraits have their body in sight: without it VC7.1 keeps
//   the store of the traits' zero value, which Fable.exe does not have here, nor in 0x00676AF0 (float).
// Naming (NF491 sr491): callee ?TransferBinaryIn@CThingComponentSet@@QAEXPAVCMemoryDataInputStream@@@Z -> ?TransferBinaryIn@CThingComponentSet@@QAEXAAVCMemoryDataInputStream@@@Z (ptr2ref p0; unit with the self 0x008707A0)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CTHINGCOMPONENTSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CTHINGCOMPONENTSET_TRANSFERBINARYOUT
#define FABLE_RETAIL_CTHINGBASEDEF_DEFAULTSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CThingBaseDef.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

inline CThingComponentSet::~CThingComponentSet() {}

template<> class CPersistTraits<CThingComponentSet> {
public:
    CThingComponentSet DefaultVal;
    void TransferBinaryIn(CMemoryDataInputStream& stream, CThingComponentSet& value) { value.TransferBinaryIn(stream); }
    void TransferBinaryOut(CDataOutputStream& stream, const CThingComponentSet& value) { value.TransferBinaryOut(stream); }
};

template<> inline void CPersistContext::Transfer<CThingComponentSet>(CThingComponentSet& value)
{
    CheckCRC("");
    CPersistTraits<CThingComponentSet> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}

#pragma optimize("s", on)
template<> inline void CPersistContext::Transfer<long>(long& value)
{
    CheckCRC("");
    CPersistTraits<long> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}
template<> inline void CPersistContext::Transfer<float>(float& value)
{
    CheckCRC("");
    CPersistTraits<float> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}
template<> inline void CPersistContext::Transfer<CDefString>(CDefString& value)
{
    CheckCRC("");
    CPersistTraits<CDefString> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}
#pragma optimize("", on)

void CThingBaseDef::Transfer(CPersistContext& context)
{
    context.Transfer(Components);
    {
        bool flag = AvailableInEditor;
        context.Transfer("AvailableInEditor", flag, true);
        AvailableInEditor = flag;
    }
    {
        bool flag = GameStatePersisted;
        context.Transfer("GameStatePersisted", flag, false);
        GameStatePersisted = flag;
    }
    {
        bool flag = LevelLess;
        context.Transfer("LevelLess", flag, false);
        LevelLess = flag;
    }
    {
        bool flag = IsDrawable;
        context.Transfer("IsDrawable", flag, false);
        IsDrawable = flag;
    }
    {
        bool flag = AlwaysFrameUpdate;
        context.Transfer("AlwaysFrameUpdate", flag, true);
        AlwaysFrameUpdate = flag;
    }
    {
        bool flag = InMapSearches;
        context.Transfer("InMapSearches", flag, true);
        InMapSearches = flag;
    }
    {
        bool flag = StartKillLocked;
        context.Transfer("StartKillLocked", flag, false);
        StartKillLocked = flag;
    }
    {
        bool flag = IsLoadableGlobal;
        context.Transfer("IsLoadableGlobal", flag, false);
        IsLoadableGlobal = flag;
    }
    {
        bool flag = CanComeBetweenCameraAndObservedThing;
        context.Transfer("CanComeBetweenCameraAndObservedThing", flag, true);
        CanComeBetweenCameraAndObservedThing = flag;
    }
    {
        bool flag = IsVulnerableToMelee;
        context.Transfer("IsVulnerableToMelee", flag, false);
        IsVulnerableToMelee = flag;
    }
    {
        bool flag = Damageable;
        context.Transfer("Damageable", flag, false);
        Damageable = flag;
    }
    {
        bool flag = ForceNoSerialise;
        context.Transfer("ForceNoSerialise", flag, false);
        ForceNoSerialise = flag;
    }
    {
        bool flag = DrawWeaponTrails;
        context.Transfer("DrawWeaponTrails", flag, true);
        DrawWeaponTrails = flag;
    }
    {
        bool flag = DrawProjectileWeaponTrails;
        context.Transfer("DrawProjectileWeaponTrails", flag, true);
        DrawProjectileWeaponTrails = flag;
    }
    {
        bool flag = AlwaysIncludeInObjectStrikeScans;
        context.Transfer("AlwaysIncludeInObjectStrikeScans", flag, false);
        AlwaysIncludeInObjectStrikeScans = flag;
    }
    {
        bool flag = DisableOcclusionTesting;
        context.Transfer("DisableOcclusionTesting", flag, false);
        DisableOcclusionTesting = flag;
    }
    {
        bool flag = DrawAfterWater;
        context.Transfer("DrawAfterWater", flag, false);
        DrawAfterWater = flag;
    }
    {
        bool flag = ForceRenderedLastFrameOverride;
        context.Transfer("ForceRenderedLastFrameOverride", flag, false);
        ForceRenderedLastFrameOverride = flag;
    }
    {
        bool flag = AddToComboMultiplierOnHit;
        context.Transfer("AddToComboMultiplierOnHit", flag, false);
        AddToComboMultiplierOnHit = flag;
    }
    {
        bool flag = GiveHeroStatChangesOnBeingHit;
        context.Transfer("GiveHeroStatChangesOnBeingHit", flag, false);
        GiveHeroStatChangesOnBeingHit = flag;
    }
    context.Transfer(GroupDef);
    context.Transfer(RenderFadeDistance);
    context.Transfer(PersistenceFlags);
    context.Transfer(Health);
    context.Transfer(MinHealth);
    context.Transfer(MeshHeightOffset);
    context.Transfer(MeshHeight);
    context.Transfer(MeshRadius);
    context.Transfer(ApproxMaxMeshHeight);
    context.Transfer(DefaultScriptName);
    context.Transfer(DefaultScriptData);
}