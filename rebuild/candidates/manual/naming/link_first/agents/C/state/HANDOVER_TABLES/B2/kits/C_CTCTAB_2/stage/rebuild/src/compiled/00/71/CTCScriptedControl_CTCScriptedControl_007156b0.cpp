// CTCScriptedControl::CTCScriptedControl(CThing* thing) -- CTCBase(thing), own vtable, an empty script-handle intelligent pointer, an empty action list, unlocked, priority 0, an empty attitude-tag list
// Leaf: ??0CTCScriptedControl@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCScriptedControl@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007156B0, length 92 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, malloc
// @ 0x00BFEA0E (twice, the two lists' sentinel nodes). Vtables 0x012658E4 = CTCScriptedControl, 0x0126552C = CIntelligentPointer
// (rtti-vtables.tsv): the chunk label "CTCRegionDisplay::CTCRegionDisplay" is propagated.
// Layout = Ego_r.pdb CTCScriptedControl (0x34) with 4-byte retail lists (one sentinel pointer, as the landed
// CTCCreatureExpression constructor 0x00729360): PScriptHandleImp (CIntelligentPointer<CScriptGameResourceObjectScriptedThing>)
// +0x0c, PActionList (list<CCountedPointer<CActionBase>>, 16-byte nodes) +0x14, Locked +0x18, ScriptAIPriority +0x1c,
// AttitudeTags (list<pair<long, EConversationAttitude>>, 16-byte nodes) +0x20.
// Shape: speed TU; the intelligent pointer is the out-of-line base constructor plus the inline vtable store through `edi`; each
// list is the inline VC6 constructor (head nulled from the `xor ebx,ebx` register, node self-linked next then prev, head
// stored); the two mallocs' arguments are popped together (`add esp,8`) after the second.
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E

#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; enum ETCInterfaceType;
class CScriptGameResourceObjectScriptedThing;
#pragma pack(pop)

template<class T>
struct CRetailList {                                        // retail std::list: one sentinel pointer
    struct node { node* next; node* prev; T value; };
    node* head;
    CRetailList() : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
};

struct SCountedActionPointer { void* m_pObject; void* m_pBlock; };   // CCountedPointer<CTCScriptedControl::CActionBase>
struct SAttitudeTag { long m_tag; long m_attitude; };              // pair<long, EConversationAttitude>

class CTCScriptedControl : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCScriptedControl();   // the compiler's own in both PDBs; a call in the deleting destructor 0x00719C50, so its home 0x00719C70 is only declared here
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnDie();
    virtual void OnKill();
 public:                 // vtable 0x012658E4
    CIntelligentPointer<CScriptGameResourceObjectScriptedThing>                PScriptHandleImp;    // +0x0c
    CRetailList<SCountedActionPointer> PActionList;         // +0x14
    bool                               Locked;              // +0x18
    long                               ScriptAIPriority;    // +0x1c EScriptAIPriority
    CRetailList<SAttitudeTag>          AttitudeTags;        // +0x20
    CTCScriptedControl(CThing& thing);
};

CTCScriptedControl::CTCScriptedControl(CThing& thing)
    : CTCBase(thing)
    , PScriptHandleImp()
    , PActionList()
    , Locked(false)
    , ScriptAIPriority(0)
    , AttitudeTags()
{
}
