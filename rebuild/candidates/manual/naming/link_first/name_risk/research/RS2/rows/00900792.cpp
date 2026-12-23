// CAIStateGroup_MazeDefensiveMeleeCombat::CAIStateGroup_MazeDefensiveMeleeCombat() -- base CAIStateGroup_MazeBase() then this class's vtable
// Leaf: ??0CAIStateGroup_MazeDefensiveMeleeCombat@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900792, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],offset CAIStateGroup_MazeDefensiveMeleeCombat::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00900720 runs, then the compiler stores this class's vtable (0x0128C224
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Naming kit n08: the base is CAIStateGroup_MazeBase (retail RTTI: this class's direct base; 0x00900720 stores the MazeBase
// vftable 0x0128C1AC and is the landed ??0CAIStateGroup_MazeBase@@QAE@XZ). The row named it CAIStateGroupBehaviourBase (0x009009A7).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CAIBrain; class CCharString; class CThingAICreature; enum EAIStateGroupType; enum EScriptAIPriority;
struct CAIStateGroup_MazeBase : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void OnActivate();
    virtual void OnReplace();

    CAIStateGroup_MazeBase();                           // 0x00900720
};

struct CAIStateGroup_MazeDefensiveMeleeCombat : CAIStateGroup_MazeBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual bool IsTimingCritical() const;
    virtual void Update();
    virtual bool IsRunnable();
    virtual void OnActivate();
    virtual void OnReplace();

    CAIStateGroup_MazeDefensiveMeleeCombat();
};

CAIStateGroup_MazeDefensiveMeleeCombat::CAIStateGroup_MazeDefensiveMeleeCombat()
    : CAIStateGroup_MazeBase()
{
}