// CTCCreatureGroupBoastingCrowd::CTCCreatureGroupBoastingCrowd(CThing& parent) -- boasting-crowd group component: the inline CTCCreatureGroup base (counts, shutdown flag, empty member map), a null hero pointer, crowd state 0 / encouragement state 2, no deed handle; forces a frame update and clears the base's shutdown-on-empty flag
// Leaf: ??0CTCCreatureGroupBoastingCrowd@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCCreatureGroupBoastingCrowd@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCCreatureGroupBoastingCrowd@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00784B30, length 158 bytes (+ int3 padding).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, malloc @ 0x00BFEA0E (the 0x30-byte map header node),
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CThing::SetForceFrameUpdate(bool) @ 0x004C7C60.
// Vtables: 0x0124326C CTCCreatureGroup, 0x0126B5DC CTCCreatureGroupBoastingCrowd, 0x01238C6C CIntelligentPointer<CThing>.
// Layout: engine/CTCCreatureGroupBoastingCrowd.h is the PDB layout; retail's STLport map in CTCCreatureGroup is 12 bytes
// (PDB 16), so every member here sits 4 bytes lower: PHero +0x24, CrowdState +0x2C, CurrentEncouragementState +0x30,
// HeroBoasted +0x34, HeroMadeGoodBoast +0x35, CurrentOpinionDeedHandle +0x38, HeroOpinionSourcesPushed +0x3C,
// FrameToClearRemainingOpinionSources +0x40 (FrameToLeavePostBoastState +0x44 is left unset). The two classes stay in
// this file: with the class of engine/CTCCreatureGroup.h the expanded base constructor leaves a pick-any copy under the name of 0x004E5C2F, whose own file
// defines it strong, and one link cannot hold both.
// Shape: the CTCCreatureGroup ctor is an inline base (`__forceinline`) whose map is the STLport tree (header nulled, malloc'd,
// count zeroed, `_M_empty_initialize`); the intelligent pointer is an inline derived ctor over the out-of-line base ctor;
// the parent's +0x70 test reuses the 2 held in ecx.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; class CThingAICreature; enum ETCInterfaceType;
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E

struct CThingGraphic_0x70 {
    unsigned char _pad[0x41];
    unsigned char m_flags;                         // +0x41 (bit 1: already frame-updating)
};
class CThing { public:
    unsigned char       _pad[0x70];
    CThingGraphic_0x70* m_pState;                  // +0x70
    void SetForceFrameUpdate(bool force);          // 0x004C7C60
};


struct SMemberNode {                               // 0x30 bytes: rb links, key (8), CGroupMemberData (20)
    unsigned char m_color;                         // +0x00 (0 = red)
    SMemberNode*  m_pParent;                       // +0x04
    SMemberNode*  m_pLeft;                         // +0x08
    SMemberNode*  m_pRight;                        // +0x0c
    unsigned char m_value[0x20];                   // +0x10
};
struct CMemberTreeBase {
    SMemberNode* m_pHeader;
    FABLE_FORCEINLINE CMemberTreeBase() : m_pHeader(0)
    {
        m_pHeader = (SMemberNode*)malloc(sizeof(SMemberNode));
    }
};
struct CMemberTree : CMemberTreeBase {             // map<unsigned __int64, CGroupMemberData> (12 bytes in retail)
    unsigned long m_nodeCount;
    unsigned char m_compare;                       // empty std::less
    FABLE_FORCEINLINE CMemberTree() : m_nodeCount(0)
    {
        m_pHeader->m_color = 0;
        m_pHeader->m_pParent = 0;
        m_pHeader->m_pLeft = m_pHeader;
        m_pHeader->m_pRight = m_pHeader;
    }
};


class CTCCreatureGroup : public CTCBase {           // virtual functions: FableWin.pdb class record; its constructor 0x004E5C2F stands in place here
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool AddNewMember(const CThingAICreature *);
    virtual bool RemoveMember(const CThingAICreature *);
    virtual bool DeactivateMember(const CThingAICreature *);
    virtual bool ActivateMember(const CThingAICreature *);
    unsigned long MemberCount;                     // +0x0c
    unsigned long ActiveMemberCount;               // +0x10
    bool          ShutdownOnEmpty;                 // +0x14
    CMemberTree   Members;                         // +0x18
    FABLE_FORCEINLINE CTCCreatureGroup(CThing* parent);
    virtual ~CTCCreatureGroup();                   // 0x004E5C71, only declared here
};
#pragma optimize("s", on)      // the deleting destructor of the class takes this setting; its home 0x004E75BD is compiled for size
FABLE_FORCEINLINE CTCCreatureGroup::CTCCreatureGroup(CThing* parent)
    : CTCBase(*parent), MemberCount(0), ActiveMemberCount(0), ShutdownOnEmpty(true)
{
}
#pragma optimize("", on)

#include "engine/CIntelligentPointer.h"

class CTCCreatureGroupBoastingCrowd : public CTCCreatureGroup {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCCreatureGroupBoastingCrowd();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
 public:
    CIntelligentPointer<CThing> PHero;             // +0x24
    long CrowdState;                               // +0x2c EBoastingCrowdState
    long CurrentEncouragementState;                // +0x30 EBoastingCrowdState
    bool HeroBoasted;                              // +0x34
    bool HeroMadeGoodBoast;                        // +0x35
    long CurrentOpinionDeedHandle;                 // +0x38
    long HeroOpinionSourcesPushed;                 // +0x3c
    long FrameToClearRemainingOpinionSources;      // +0x40
    long FrameToLeavePostBoastState;               // +0x44
    CTCCreatureGroupBoastingCrowd(CThing& parent);
};

CTCCreatureGroupBoastingCrowd::CTCCreatureGroupBoastingCrowd(CThing& parent)
    : CTCCreatureGroup(&parent)
    , CrowdState(0)
    , CurrentEncouragementState(2)
    , HeroBoasted(false)
    , HeroMadeGoodBoast(false)
    , CurrentOpinionDeedHandle(-1)
    , HeroOpinionSourcesPushed(0)
    , FrameToClearRemainingOpinionSources(0)
{
    if (parent.m_pState && !(parent.m_pState->m_flags & 2))
        parent.SetForceFrameUpdate(true);
    ShutdownOnEmpty = false;
}