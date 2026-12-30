// CBountyHuntActivationChecker::RemoveFishermen() -- remove the fishing competition's organiser if he is alive, then every living competitor
// Leaf: ?RemoveFishermen@CBountyHuntActivationChecker@CV_FishingCompetitionScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E7FB80, 456 bytes (464 with padding), plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC (the counted
//   pointer's info block), ~CBaseClass 0x0099A2E0, CScriptThing's virtual destructor (slot 0) and free 0x00BFEA14 (the
//   local vector); CScriptThing::IsAlive slot 75 (+0x12c); through the game script interface (+0x04):
//   GetThingWithScriptName 72 (+0x120, by value), GetAllThingsWithScriptName 75 (+0x12c), RemoveThing 108 (+0x1b0).
// Literals "FishCompOrganiser" 0x012EA554, "FishCompCompetitor" 0x012EA568.
// Layout: Ego_r.pdb CBountyHuntActivationChecker (28 bytes): entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14.
// Shape: the landed CQ_WizardBattleScript::CleanUp (0x00E1D690) model: by-value CScriptThing temporaries with the inline
//   counted-pointer destructor, a local STLport vector with a __forceinline destructor (free); the competitor count is
//   read once.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CBOUNTYHUNTACTIVATIONCHECKER_ONE
#include "engine/NScript_CV_FishingCompetitionScript.h"
inline CScriptThing::~CScriptThing() { }

class NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CV_FishingCompetitionScript& ParentClass;      // +0x14
    CQ_SunnyvaleMasterData* PMasterData;           // +0x18
private:
    virtual void Main();
    void RemoveFishermen();
};

void NScript::CV_FishingCompetitionScript::CBountyHuntActivationChecker::RemoveFishermen()
{
    if (Game->GetThingWithScriptName("FishCompOrganiser").IsAlive())
        Game->RemoveThing(Game->GetThingWithScriptName("FishCompOrganiser"), false, true);
    std::vector<CScriptThing> competitors;
    Game->GetAllThingsWithScriptName("FishCompCompetitor", competitors);
    long count = competitors.size();
    if (count != 0) {
        for (long i = 0; i < count; ++i) {
            if (competitors[i].IsAlive())
                Game->RemoveThing(competitors[i], false, true);
        }
    }
}
