#ifndef FABLE_ENGINE_CTCACTIONUSEREADABLE_H
#define FABLE_ENGINE_CTCACTIONUSEREADABLE_H
#ifdef FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24
#include "engine/CTCActionUseBase.h"
#include "engine/CReadableDef.h"
#include "fable_string.h"
// Original action-use subtype and its two members. Native +0x14 reads PDef.
class CTCActionUseReadable : public CTCActionUseBase {
public:
    bool UsesInfoDisplay() const { return PDef->UseInfoDisplay; }
#ifdef FABLE_RETAIL_CTCACTIONUSEREADABLE_ONCREATE
 // Opt-in (PLAN3 N2 S2_SPLIT26S, row 0x007E8140): Ego_r / FableWin ?OnCreate@CTCActionUseReadable@@UAEXXZ, the CTCBase slot-4 override
 // (??_7CTCActionUseReadable@@6B@ 0x0123F234 slot 4). Declaration only; no layout change.
 virtual void OnCreate();
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSEREADABLE_LIFETIME
#if defined(FABLE_RETAIL_TARGETING_PLAYER_TEST_PASS27) || defined(FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27)
#error FABLE_RETAIL_CTCACTIONUSEREADABLE_LIFETIME has its own constructor and StatGetClassTypeName: not together with the two PASS27 switches
#endif
    // Opt-in (rows 0x004DA9D7 0x004DC03D 0x004DC021 0x004DC004 0x004DA9FB 0x004DAA0B): the constructor, the factory and the other overrides of the class table 0x0123F234. The
    // destructor 0x004DC03D is the compiler's own (Ego_r.pdb and FableWin.pdb), so it is not declared.
    CTCActionUseReadable(CThing& thing);                                 // 0x004DA9D7
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004DC004
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCActionUseReadable", -1); }   // 0x004D2B8D
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x004DA9FB
    virtual bool IsComponentSerialisable() const;                        // slot 23 0x004DAA0B
    virtual void OnActionUse(CThing& user);                              // 0x007E80C0
    virtual void OnSerialise(CPersistContext& context, bool loading);    // slot 1 0x007E8160
#endif
#ifdef FABLE_RETAIL_TARGETING_PLAYER_TEST_PASS27
    CTCActionUseReadable(CThing& thing);
#endif
#ifdef FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCActionUseReadable"); }
    const CReadableDef& PeekDef() const { return *PDef; }
    const CWideString& GetTextTag() const { return TextTag; }
#endif
private:
    CDefPointer<const CReadableDef> PDef;
    CWideString TextTag;
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CTCActionUseReadable) == 0x1c);
#endif
#endif
