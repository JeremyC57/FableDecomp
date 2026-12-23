// CCreatureAction_BriarRoseInvulnerableTeleport::CCreatureAction_BriarRoseInvulnerableTeleport(const CCreatureAction_BriarRoseInvulnerableTeleport&) -- copy constructor: base CBase_0062f3b0(other), own vtable, CIntelligentPointer member at +0x114 copied via GetPItem/SetPItem
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E8DE0, oracle length 67 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,[esp+8] ; push esi ; push edi ; push ebx ; mov esi,ecx ; call CBase_0062f3b0::CCombatActionBase(const&) ; lea edi,[esi+0x114] ; mov ecx,edi ; mov dword ptr [esi],offset CCreatureAction_BriarRoseInvulnerableTeleport::`vftable' ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; lea ecx,[ebx+0x114] ; mov dword ptr [edi],offset CIntelligentPointer::`vftable' ; call GetPItem ; push eax ; mov ecx,edi ; call SetPItem ; pop edi ; mov eax,esi ; pop esi ; pop ebx ; ret 4
// Copy constructor: the base copy constructor @ 0x0062F3B0 runs out of line, this class's vtable
// (0x01287A4C) is installed, then the CIntelligentPointer member at +0x114 is copy-constructed with the
// family-44 copy constructor inlined: base CBaseIntelligentPointer() @ 0x00A01B10, its vtable (0x0123E7D8),
// SetPItem(other.GetPItem()) (@ 0x00A01B90 / 0x00A01B50). Class names from rtti-vtables.tsv.
// One of 9 bodies of this shape.
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CBaseObject;

struct CBaseIntelligentPointer {
    virtual void v00();
    CBaseIntelligentPointer();                          // 0x00A01B10
    CBaseObject* GetPItem() const;         // 0x00A01B50
    void SetPItem(CBaseObject* item);      // 0x00A01B90
};

struct CIntelligentPointer : CBaseIntelligentPointer {
    virtual void v00();
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }
};


class CCreatureAction_BriarRoseInvulnerableTeleport : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:
    
    CIntelligentPointer m_target;                       // +0x114
    CCreatureAction_BriarRoseInvulnerableTeleport(const CCreatureAction_BriarRoseInvulnerableTeleport& other);
};

CCreatureAction_BriarRoseInvulnerableTeleport::CCreatureAction_BriarRoseInvulnerableTeleport(const CCreatureAction_BriarRoseInvulnerableTeleport& other)
    : CCombatActionBase(other)
    , m_target(other.m_target)
{
}