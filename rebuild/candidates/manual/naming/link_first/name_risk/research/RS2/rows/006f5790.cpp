// CCombatAction_StrikeResponseScorpionKing::CCombatAction_StrikeResponseScorpionKing() -- base CCombatAction_GenericStrikeResponseBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5790, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase ; mov dword ptr [esi],offset CCombatAction_StrikeResponseScorpionKing::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00867950 runs, then the compiler stores this class's vtable (0x01262874
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
class CCreatureActionBase;
class CCombatAction_StrikeResponseScorpionKing : public CCombatAction_GenericStrikeResponseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual bool AllowsCombinationAnims() const;
    virtual void Initialise();
 public:
    CCombatAction_StrikeResponseScorpionKing();
};

CCombatAction_StrikeResponseScorpionKing::CCombatAction_StrikeResponseScorpionKing()
    : CCombatAction_GenericStrikeResponseBase()
{
}