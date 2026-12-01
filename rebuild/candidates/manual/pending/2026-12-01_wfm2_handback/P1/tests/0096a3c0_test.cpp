// Leaf: ?GetValidJumpPosition@CAIStateGroup_WhisperPotionCombat@@IAE_NAAVC3DVector@@@Z
// Flags: /Gr
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_SQUARED_SUM
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_UNPAREN
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_CVECTORFILTER_ISWITHINHEIGHTRANGE_PASS30
#define FABLE_RETAIL_WHISPER_JUMP_FILTERS_PASS30
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#include "fable_compiler.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_WhisperPotionCombat.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/NCreatureHiding.h"
#include "engine/CVectorFilter_FurtherFromPointThan.h"
#include "engine/CVectorFilter_IsWithinHeightRange.h"
#include "stlport/fable_algorithm.h"
#include "engine/GFRandom.h"

// FableWin.pdb S_LDATA32, FableWin 04422F30.
static const float JUMP_BACK_DISTANCE = 9.5f;

bool CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition(C3DVector& jump_pos)
{
    bool found = false;
    if (IS_THING_ALIVE(PTargetThing)) {
        std::vector<C3DVector> validPositions;
        NCreatureHiding::GetValidPositions(validPositions, GetWorld().GetWorldMap(),
            GetWorld().PeekThingSearchTools(), PTargetThing->GetPos(), JUMP_BACK_DISTANCE + 1.0, false, 0);
        if (validPositions.empty()) {
            return false;
        } else {
            validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                std::not1(CVectorFilter_FurtherFromPointThan(PTargetThing->GetPos(), JUMP_BACK_DISTANCE))), validPositions.end());
            validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                std::not1(CVectorFilter_IsWithinHeightRange(PTargetThing->GetPos().Z, 1.5f))), validPositions.end());
            long num_traps = TrapThings.size();
            for (long n = 0; n < num_traps; ++n) {
                if (IS_THING_ALIVE(TrapThings[n])) {
                    validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                        std::not1(CVectorFilter_FurtherFromPointThan(TrapThings[n]->GetPos(), 3.0f))), validPositions.end());
                }
            }
            CTCCreatureNavigation* ptc_nav;
            GetCreature().GetTC(&ptc_nav);
            while (!found && validPositions.size() > 0) {
                long random_index = GFRandom(validPositions.size(), GetWorld().GetWorldSeed());
                if (ptc_nav->IsAbleToNavigateFromPosToPos(GetCreature().GetPos(), validPositions[random_index], 0.0f)) {
                    jump_pos = validPositions[random_index];
                    found = true;
                } else {
                    validPositions.erase(validPositions.begin() + random_index);
                }
            }
        }
    }
    return found;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Native x86 fixture. These buffers model the engine objects at their measured retail ABI offsets.
// The real leaf, STLport algorithms, intelligent-pointer clients, component map lookup and RNG execute.
namespace {
struct Storage {
    unsigned long words[512];
    unsigned char* bytes() { return reinterpret_cast<unsigned char*>(words); }
    void put(unsigned offset, const void* value) { memcpy(bytes() + offset, &value, sizeof(value)); }
    void flag(unsigned offset, unsigned char value) { bytes()[offset] = value; }
};
void check(bool ok) { if (!ok) { puts("0096a3c0_TEST FAIL"); exit(1); } }
Storage state, brain, world, worldmap, search, creature, target, traps[3], nav;
void* worldTable[13];
void* component[2];
void* handles[8];
C3DVector creaturePos(1,2,3), targetPos(0,0,10), trapPos[3], inputs[16], attempts[16];
unsigned long seed;
int count, visits, requests, passAfter;
bool reserveEmpty;
class AccessibleJump : public CAIStateGroup_WhisperPotionCombat {
public: using CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition;
};
bool same(const C3DVector& a, const C3DVector& b) { return a.X==b.X && a.Y==b.Y && a.Z==b.Z; }
void* FABLE_FASTCALL mapSlot(void* owner, void*) { check(owner==&world); return &worldmap; }
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObject* item; memcpy(&item,reinterpret_cast<const char*>(this)+4,sizeof(item)); return item;
}
CWorld& CAIStateGroupBase::GetWorld() const {
    check(static_cast<const void*>(this)==&state); return *reinterpret_cast<CWorld*>(&world);
}
unsigned long* CWorld::GetWorldSeed() const {
    check(static_cast<const void*>(this)==&world); return &seed;
}
const C3DVector& CThing::GetPos() const {
    if (static_cast<const void*>(this)==&target) return targetPos;
    if (static_cast<const void*>(this)==&creature) return creaturePos;
    for (int i=0;i<3;++i) if (static_cast<const void*>(this)==&traps[i]) return trapPos[i];
    check(false); return creaturePos;
}
long FABLE_FASTCALL GFROR13(unsigned long value) { return (value>>13) | (value<<19); }
void FABLE_FASTCALL NCreatureHiding::GetValidPositions(std::vector<C3DVector>& out, const CWorldMap& map,
        const CThingSearchTools& tools, const C3DVector& centre, float range, bool flag, const CTCShapeManager* shape) {
    ++requests;
    check(&map==reinterpret_cast<CWorldMap*>(&worldmap) && &tools==reinterpret_cast<CThingSearchTools*>(&search));
    check(&centre==&targetPos && range==10.5f && !flag && shape==0 && out.empty());
    if (count || reserveEmpty) {
        C3DVector* items=static_cast<C3DVector*>(malloc(sizeof(C3DVector)*(count+1)));
        check(items!=0);
        for (int i=0;i<count;++i) new(items+i) C3DVector(inputs[i]);
        C3DVector* words[3]={items,items+count,items+count+1};
        memcpy(&out,words,sizeof(words));
    }
}
bool CTCCreatureNavigation::IsAbleToNavigateFromPosToPos(const C3DVector& from,const C3DVector& to,float proximity) const {
    check(static_cast<const void*>(this)==&nav && &from==&creaturePos && proximity==0.0f && visits<16);
    attempts[visits++]=to; return visits==passAfter;
}
int main() {
    check(sizeof(void*)==4 && sizeof(unsigned long)==4 && sizeof(std::vector<C3DVector>)==12);
    worldTable[12]=reinterpret_cast<void*>(&mapSlot); world.put(0,worldTable); world.put(0x20,&search);
    state.put(4,&brain); brain.put(0x18,&creature);
    component[0]=reinterpret_cast<void*>(7); component[1]=&nav;
    creature.flag(0x20,0x80); creature.put(0x44,component); creature.put(0x48,component+2); creature.put(0x4c,component+2);
    trapPos[0]=C3DVector(15,0,500); trapPos[1]=C3DVector(-25,0,10); trapPos[2]=C3DVector(0,25,10);
    const C3DVector points[]={C3DVector(0,0,10),C3DVector(9.5f,0,10),C3DVector(10,0,11.5f),
        C3DVector(0,12,8.5f),C3DVector(12,0,10),C3DVector(15,0,10),C3DVector(19,0,10),
        C3DVector(-25,0,10.5f),C3DVector(0,25,9),C3DVector(10,1,11),C3DVector(0,-16,9)};
    for (int health=0;health<3;++health) for(int n=0;n<=11;++n) for(int trapMode=0;trapMode<5;++trapMode)
        for(int round=0;round<4;++round) for(int attempt=1;attempt<=8;++attempt) {
            state.put(0x18,health?&target:0); target.flag(0x91,health==1?1:0);
            int nt=trapMode?3:0; state.put(0x1c,handles); state.put(0x20,handles+2*nt); state.put(0x24,handles+2*nt);
            for(int t=0;t<3;++t) { handles[2*t+1]=t==trapMode-1?0:&traps[t]; traps[t].flag(0x91,(trapMode+t)%3==0); }
            for(int i=0;i<n;++i) inputs[i]=points[(i+round*3)%11];
            count=n; visits=requests=0; reserveEmpty=(round&1)!=0; passAfter=attempt; seed=round*0x39128415u;
            unsigned long expectedSeed=seed;
            C3DVector survivors[16],wanted[16],expected(912,913,914),out=expected;
            int left=0, steps=0; bool found=false;
            if(health==2) for(int i=0;i<n;++i) {
                C3DVector p=inputs[i]; float z=p.Z-targetPos.Z;
                bool keep=p.X*p.X+p.Y*p.Y>90.25f && z>-1.5f && z<1.5f;
                for(int j=0;j<nt;++j) {
                    if(!handles[j*2+1] || traps[j].bytes()[0x91]) continue;
                    float dx=p.X-trapPos[j].X, dy=p.Y-trapPos[j].Y;
                    if(dx*dx+dy*dy<=9.0f) keep=false;
                }
                if(keep) survivors[left++]=p;
            }
            while(left) {
                unsigned long b=expectedSeed*9377u+9439u;
                expectedSeed=(b>>13)|(b<<19);
                int index=expectedSeed%left;
                wanted[steps++]=survivors[index];
                if(steps==attempt){ expected=survivors[index]; found=true; break; }
                for(int j=index+1;j<left;++j) survivors[j-1]=survivors[j];
                --left;
            }
            bool got=reinterpret_cast<AccessibleJump*>(&state)->GetValidJumpPosition(out);
            check(got==found && same(expected,out) && visits==steps && seed==expectedSeed && requests==(health==2));
            for(int k=0;k<steps;++k) check(same(wanted[k],attempts[k]));
        }
    puts("0096a3c0_TEST PASS"); return 0;
}
