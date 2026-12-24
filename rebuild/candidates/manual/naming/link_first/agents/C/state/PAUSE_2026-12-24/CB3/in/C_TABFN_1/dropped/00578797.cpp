// Leaf: ?OnSerialise@CTCInventoryExperience@@UAEXAAVCPersistContext@@_N@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASE
#pragma optimize("s", on)
// CTCInventoryExperience::OnSerialise(CPersistContext&, bool) -- persist the "OpenedExperienceSpending" flag at +0x1a0 and the "TutorialsPlayed" vector at +0x248
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00578797, length 49 bytes.
// Callees: CPersistContext::Transfer<bool> @ 0x004107C0 (the manifest label "CEngineSceneGrid::GetCellBoundingBox" is propagated: the callee builds a one-byte
// temporary), CPersistContext::TransferVector<CCharString> @ 0x0049B8D0. Strings @ 0x0124F298 / 0x0124F288. Shape: the context is re-read from the stack for each
// call (ecx is clobbered by the first), the first member address is a `lea`, the second an `add esi,248h` (esi is dead afterwards); the second argument is unused.
// Slot 1 of the class table 0x0124F11C. Name: Ego_r.pdb and FableWin.pdb. Was a class named after the address.
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/NHeroInformationScreens_CBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CWideString; enum EPlayerMode; enum ETCInterfaceType;
namespace NHeroInformationScreens { enum EScreenType; }
class CCharString;
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value);   // 0x004107C0 <bool> (Ego_r / FableWin ??$Transfer@_N@...AA_N@Z)
    template <class T> void TransferVector(const char* name, std::vector<T, std::allocator<T> >& value);   // 0x0049B8D0 <CCharString> (Ego_r / FableWin ??$TransferVector@VCCharString@@@)
};

class CTCInventoryExperience : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCInventoryExperience();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnKill();
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnItemSelected(long, bool &);
    virtual void OpenInventoryInternal(bool);
    virtual void OpenInventoryInternalPC(bool);
    virtual void OpenInventory();
    virtual void OpenInventoryOld();
    virtual void CloseInventory();
    virtual void CloseInventoryInternal(bool);
    virtual void CloseInventoryInternalPC(bool);
    virtual void OnChangeCategory();
    virtual void GlobalUpdate(bool);
    virtual void ProcessInventoryInputUp();
    virtual void ProcessInventoryInputDown();
    virtual void ProcessInventoryInputLeft();
    virtual void ProcessInventoryInputRight();
    virtual void ProcessButtonAHeld();
    virtual void ProcessButtonAReleased();
    virtual void ProcessButtonBHeld();
    virtual void ProcessButtonBReleased();
    virtual void ProcessButtonXHeld();
    virtual void ProcessButtonXReleased();
    virtual void ProcessButtonYHeld();
    virtual void ProcessButtonYReleased();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
    virtual void UpdateMenuScrollButtonsItem();
    virtual void SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState);

    unsigned char _pad0[0x6c];
    bool          OpenedExperienceSpending;      // +0x1a0
    unsigned char _pad1[0xa7];
    std::vector<CCharString, std::allocator<CCharString> > TutorialsPlayed;   // +0x248 (Ego_r CTCInventoryExperience::TutorialsPlayed, vector<CCharString>)
};
void CTCInventoryExperience::OnSerialise(CPersistContext & context, bool)
{
    context.Transfer("OpenedExperienceSpending", OpenedExperienceSpending);
    context.TransferVector("TutorialsPlayed", TutorialsPlayed);
}
