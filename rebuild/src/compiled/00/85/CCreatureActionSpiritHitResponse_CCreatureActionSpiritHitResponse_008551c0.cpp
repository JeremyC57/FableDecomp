// Leaf: ??0CCreatureAction_SpiritHitResponse@@QAE@ABV0@@Z
// CCreatureAction_SpiritHitResponse::CCreatureAction_SpiritHitResponse(const CCreatureAction_SpiritHitResponse&) -- copy constructor: CCreatureActionBase copy @ 0x0062EBC0, own vtable, 3 dword members copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008551C0, oracle length 63 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[other] ; push edi ; mov esi,ecx ; call CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) ; mov dword ptr [esi],offset CCreatureAction_SpiritHitResponse::`vftable' ; mov eax,[edi+0xa8] ; mov [esi+0xa8],eax ; mov eax,[edi+0xac] ; mov [esi+0xac],eax ; mov eax,[edi+0xb0] ; mov [esi+0xb0],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Copy constructor of a CCreatureActionBase-derived class: the base copy constructor @ 0x0062EBC0 runs,
// this class's vtable (0x01275B34, rtti-vtables.tsv) is installed and the 3 trailing dword
// members are copied in declaration order; `this` is returned. Member types are not
// recoverable beyond their size (`long`). One of 11 bodies of this shape.

#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CCreatureAction_SpiritHitResponse : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:
    long m_a8;                          // +0xa8
    long m_ac;                          // +0xac
    long m_b0;                          // +0xb0
    CCreatureAction_SpiritHitResponse(const CCreatureAction_SpiritHitResponse& other);
};

CCreatureAction_SpiritHitResponse::CCreatureAction_SpiritHitResponse(const CCreatureAction_SpiritHitResponse& other)
    : CCreatureActionBase(other)
    , m_a8(other.m_a8)
    , m_ac(other.m_ac)
    , m_b0(other.m_b0)
{
}