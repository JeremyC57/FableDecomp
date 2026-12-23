// CCreatureAction_NymphGetHit::CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit&) -- copy constructor: CCombatAction_GenericStrikeResponseBase copy @ 0x006F83C0, own vtable, 3 dword members copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F8940, oracle length 63 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[other] ; push edi ; mov esi,ecx ; call CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) ; mov dword ptr [esi],offset CCreatureAction_NymphGetHit::`vftable' ; mov eax,[edi+0x148] ; mov [esi+0x148],eax ; mov eax,[edi+0x14c] ; mov [esi+0x14c],eax ; mov eax,[edi+0x150] ; mov [esi+0x150],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy constructor of a CCombatAction_GenericStrikeResponseBase-derived class: the base copy constructor @ 0x006F83C0 runs,
// this class's vtable (0x01263F84, rtti-vtables.tsv) is installed and the 3 trailing dword
// members are copied in declaration order; `this` is returned. Member types are not
// recoverable beyond their size (`long`). One of 11 bodies of this shape.

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
class CCreatureActionBase;
class CCreatureAction_NymphGetHit : public CCombatAction_GenericStrikeResponseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void OnAnimationLoaded();
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FrameUpdate();
 public:
    long m_148;                         // +0x148
    long m_14c;                         // +0x14c
    long m_150;                         // +0x150
    CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit& other);
};

CCreatureAction_NymphGetHit::CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit& other)
    : CCombatAction_GenericStrikeResponseBase(other)
    , m_148(other.m_148)
    , m_14c(other.m_14c)
    , m_150(other.m_150)
{
}