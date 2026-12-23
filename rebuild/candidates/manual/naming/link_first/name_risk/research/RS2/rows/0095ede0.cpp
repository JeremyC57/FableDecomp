// Leaf: ?GetDebugText@CAIStateGroup_OpinionReactionRoot@@UBEPBVCCharString@@XZ
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CCharString; class CThingAICreature; class CWorld;
class CCharString; struct Elem40 { char _[40]; };
extern Elem40 g_dbgtable[];
struct CAIStateGroup_OpinionReactionRoot : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsStillValid() const;
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual void OnActivate();
    virtual const CCharString *GetDebugText() const;
 char pad[4]; unsigned long CurrentReactionType; };
const CCharString * CAIStateGroup_OpinionReactionRoot::GetDebugText() const
{ return (const CCharString*)&g_dbgtable[this->CurrentReactionType]; }
