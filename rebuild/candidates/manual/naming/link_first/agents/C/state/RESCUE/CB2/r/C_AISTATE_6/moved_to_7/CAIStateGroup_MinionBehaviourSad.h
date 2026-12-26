#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURSAD_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURSAD_H
// CAIStateGroup_MinionBehaviourSad : CAIStateGroupBehaviourBase. Class table 0x0128D11C (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS and FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBehaviourBase.h"
class CThing;
class CCharString;
class CAIStateGroup_MinionBehaviourSad : public CAIStateGroupBehaviourBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00902E25
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FDFF3
    virtual void Update();                                               // slot 12 0x0096F050
    virtual void InitLeaf();                                             // slot 14 0x0096F010
    virtual bool IsRunnableLeaf();                                       // slot 15 0x0096F240
    virtual void OnActivateLeaf();                                       // slot 16 0x0096F020
    virtual void CleanupLeaf();                                          // slot 17 0x0096F030
    virtual EReactionSpeechType GetLeafConfrontationSpeech() const;      // slot 18 0x00902849
private:
    bool FoundDeadSpouse();                                              // 0x0096F180
    CIntelligentPointer<const CThing> PSadBecauseOfThing;                // +0x34
    bool Mourning;                                                       // +0x3c
    bool WasMourning;                                                    // +0x3d
    float NextSpeakTime;                                                 // +0x40
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionBehaviourSad) == 0x44);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURSAD_H
