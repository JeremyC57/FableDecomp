#ifndef FABLE_ENGINE_CTCLIGHTNINGNODE_H
#define FABLE_ENGINE_CTCLIGHTNINGNODE_H
// New shared header (w22 agent2022, row 0x007F26B0 CTCLightningOrb::Initialise): the lightning-node component the orb attaches to its
// thing. RTTI .?AVCTCLightningNode@@ : CTCBase. Members: Ego_r.pdb names and order at the retail offsets (no container before the vector):
// PParent CIntelligentPointer<CThing> +0x0C, PSourceOfFaction CIntelligentPointer<const CThing> +0x14, PSourceOfHit CIntelligentPointer<CThing>
// +0x1C, PDef CDefPointer<const CLightningDef> +0x24, Timer +0x28, LightningBranches vector<CCountedPointer<CLightningBranch> > +0x2C (12-byte
// STLport vector), sizeof 0x38 (the landed SetPDef 0x007F3A90's audit). Setters: Ego_r.pdb / FableWin.pdb ?SetPParent@CTCLightningNode@@QAEXAAVCThing@@@Z,
// ?SetPSourceOfFaction@..QAEXPBVCThing@@@Z, ?SetPSourceOfHit@..QAEXPAVCThing@@@Z, ?SetPDef@..QAEXABV?$CDefPointer@$$CBVCLightningDef@@@@@Z, inline
// (class body): retail keeps out-of-line copies at 0x007F39A0 (writes +0x0C through the CThing pointer vtable 0x01238C6C) / 0x007F39F0 (+0x14,
// the const-CThing vtable 0x01237F1C) / 0x007F3A40 (+0x1C) / 0x007F3A90 (SetPDef), the bodies `P.. = pointer` (a temporary pointer, then
// GetPItem / SetPItem: FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN). Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CINTELLIGENTPOINTER(_ASSIGN),
// FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
class CThing;
class CLightningDef;
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE
#include "engine/ETCInterfaceType.h"
class CCharString;
#endif

class CTCLightningNode : public CTCBase {
public:
    class CLightningBranch;
    CTCLightningNode(CThing&);                                           // ??0CTCLightningNode@@QAE@AAVCThing@@@Z
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE
    // Opt-in (row 0x004E6D17, the constructor, which writes the class table 0x0124337C): the seven virtuals the class declares (FableWin.pdb class
    // record). The destructor is implicit: 0x004E769F has no store of the class's own table at its start.
    virtual ETCInterfaceType GetInterfaceType() const;                   // 0x004E6D71
    virtual CCharString GetClassTypeName() const;                        // 0x004E6D77
    virtual void OnInitialActivate();                                    // 0x007F20C0
    virtual void FrameUpdate();                                          // 0x007F2DC0
    virtual bool HasFrameUpdate() const;                                 // 0x004E6D87
    virtual void OnKill();                                               // 0x007F20E0
    virtual void OnRemove();                                             // 0x007F20F0
#else
    virtual ~CTCLightningNode();
#endif
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_SETTERS_DECL
    // NF39 opt-in (rows 0x007F39A0 / 0x007F39F0 / 0x007F3A40): the three pointer setters declared only, for the rows that define their
    // out-of-line copies (the same bodies as the default in-class ones).
    void SetPParent(CThing& parent);                                     // 0x007F39A0
    void SetPSourceOfFaction(const CThing* source);                      // 0x007F39F0
    void SetPSourceOfHit(CThing* source);                                // 0x007F3A40
#else
    void SetPParent(CThing& parent) { PParent = &parent; }               // ?SetPParent@CTCLightningNode@@QAEXAAVCThing@@@Z (0x007F39A0)
    void SetPSourceOfFaction(const CThing* source) { PSourceOfFaction = source; }   // ?SetPSourceOfFaction@..QAEXPBVCThing@@@Z (0x007F39F0)
    void SetPSourceOfHit(CThing* source) { PSourceOfHit = source; }      // ?SetPSourceOfHit@..QAEXPAVCThing@@@Z (0x007F3A40)
#endif
    void SetPDef(const CDefPointer<const CLightningDef>& def) { PDef = def; }   // ?SetPDef@..QAEXABV?$CDefPointer@$$CBVCLightningDef@@@@@Z (0x007F3A90)
#if defined(FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE) && !defined(FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE)
    // Nested opt-in (w22 agent2042, row 0x007F2DC0): Ego_r.pdb / FableWin.pdb ?FrameUpdate@CTCLightningNode@@UAEXXZ (vtable 0x0124337C slot 9)
    // and the inline static ?StatGetInterfaceType@CTCLightningNode@@SI?AW4ETCInterfaceType@@XZ (FableWin.pdb; TCI_LIGHTNING_NODE = 267: the
    // node removes itself with RemoveTC(0x10B) and tests its parent's bitset word +0x40 bit 11, `test ch,8` 0x007F2E44).
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_LIGHTNING_NODE; }
    virtual void FrameUpdate();
#endif
    CIntelligentPointer<CThing>                          PParent;              // +0x0c
    CIntelligentPointer<const CThing>                    PSourceOfFaction;     // +0x14
    CIntelligentPointer<CThing>                          PSourceOfHit;         // +0x1c
    CDefPointer<const CLightningDef>                     PDef;                 // +0x24
    long                                                 Timer;                // +0x28
    std::vector<CCountedPointer<CLightningBranch> >      LightningBranches;    // +0x2c
};
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE
// The nested branch record (Ego_r.pdb / FableWin.pdb ??0CLightningBranch@CTCLightningNode@@QAE@AAVCThing@@@Z, ??1 / ??_G; inline in the class
// body, out-of-line copies in retail: ctor 0x007F3AD0 (landed), dtor 0x007F2360, scalar deleting dtor 0x007F3DC0). No PDB layout record
// exists, so the member names are DESCRIPTIVE: the ctor binds +0x00 to the target thing (SetPItem), leaves +0x08 empty and clears +0x10;
// FrameUpdate reads +0x00 as the branch's target, stores the particle effect thing into +0x08 and counts damage frames in +0x10.
// sizeof 0x14 (`push 14h ; call operator new`, 0x007F3085).
class CTCLightningNode::CLightningBranch {
public:
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_CTOR_DECL
    // NF39 opt-in (row 0x007F3AD0): declaration only, for the row that defines the out-of-line ctor copy (the same body).
    CLightningBranch(CThing& target);                                    // 0x007F3AD0
#else
    CLightningBranch(CThing& target) : PTarget(&target), Timer(0) { }
#endif
#ifdef FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL
    // NFB7 opt-in (row 0x007F3F00 CCountedPointer<CLightningBranch>::DeleteData): the destructor declared only (Ego_r.pdb 0x007EB810 /
    // FableWin.pdb 0x027AE830 ??1CLightningBranch@CTCLightningNode@@QAE@XZ), so `delete` calls retail's out-of-line copy 0x007F2360.
    ~CLightningBranch();                                                 // 0x007F2360
#endif
    CIntelligentPointer<CThing> PTarget;                                 // +0x00 (descriptive)
    CIntelligentPointer<CThing> PEffect;                                 // +0x08 (descriptive)
    long                        Timer;                                   // +0x10 (descriptive)
};
#endif
FABLE_STATIC_ASSERT_AT(60, offsetof(CTCLightningNode, PSourceOfFaction) == 0x14);
FABLE_STATIC_ASSERT_AT(61, offsetof(CTCLightningNode, PDef) == 0x24);
FABLE_STATIC_ASSERT_AT(62, sizeof(CTCLightningNode) == 0x38);
#endif
