// CThingAICreature::AutoSetupSexuality(float maleChance) -- decide whether the creature can be courted and married: a female with interfaces 0x4F and 0xD7 can; a male can when he has a talk component voiced "AM3" and a random roll comes in under the chance; a courtable creature without a wife component gets a CTCWife
// Leaf: ?AutoSetupSexuality@CThingAICreature@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008330D0, length 340 bytes (`ret 4`, no frame pointer; Ego_r.pdb
//   `?AutoSetupSexuality@CThingAICreature@@QAEXM@Z`).
// Callees: CThingCreatureBase::GetSex() const 0x00661FF0 (as landed; manifest "CPixelShader::CountReferences" propagated);
//   CVectorMap LowerBound const 0x004365B0 (inlined const GetTC, interface 0xF = CTCTalk); CCharString(const CCharString&)
//   0x0099EC30 and ~CCharString 0x0099EAE0; CBasicString<char>::Compare 0x00411570 (the inlined CCharString equality of
//   fable_string.h); CThing::GetPWorldSeed() const 0x004C7AE0 (NF155: Ego_r / FableWin, protected); GFFloatRandom(float, unsigned long*) 0x004978A0
//   (__fastcall); CCharString(const char*, long) 0x0099EBF0; CThing::AddTC(const CCharString&, bool, CTCParamsBase*)
//   0x004C9D60 (as landed).
// Data: CTCWife::MarriageEnabledMaleVoice = "AM3" (0x013BAB2C); "CTCWife" 0x0123A700.
// Layout: the shared headers engine/CThing.h, CThingCreatureBase.h, CThingAICreature.h, CTCTalk.h, CTCWife.h: interface bitset +0x20 and map +0x44, CanBeCourted bit 3 and
//   CanBeMarried bit 4 of +0x1C9, CTCTalk DialogueVoice +0x38.
// Shape: GetSex() is called once per test (`== female`, else `== male`); the male verdict is one bool built from
//   `PeekTC(TCI_TALK, &talk) && talk->GetDialogueVoice() == "AM3" && roll < chance` (the out-parameter lookup leaves the
//   component in eax; the voice is a by-value copy, a conditionally constructed temporary with its frame flag, which
//   shares its word with the lookup key) and then written to both bits
//   through an if/else of constant stores (VC7.1 merges them into `or al,18h` / `and al,0E7h`; `a = b = v` inserts each
//   bit); the "CTCWife" name is a block-scoped named local (built in
//   the dead argument slot before the AddTC pushes).
#define FABLE_RETAIL_CCHARSTRING
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ (shared header) -- Fable.exe expands the string comparison in place (0x008330D0, 340 bytes);
//   with the plain inline body the row has 307 bytes.
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_MALEVOICE
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CTCTalk.h"
#include "engine/CTCWife.h"
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

void CThingAICreature::AutoSetupSexuality(float maleChance)
{
    if (GetSex() == SEX_FEMALE) {
        if (HasTC(TCI_CREATURE_OPINION_OF_HERO) && HasTC(TCI_WIFE)) {
            CanBeCourted = true;
            CanBeMarried = true;
        }
    } else if (GetSex() == SEX_MALE) {
        const CTCTalk* talk;
        bool marriageable = PeekTC(TCI_TALK, &talk) && talk->GetDialogueVoice() == CTCWife::MarriageEnabledMaleVoice &&
                            GFFloatRandom(1.0f, GetPWorldSeed()) < maleChance;
        if (marriageable) {
            CanBeCourted = true;
            CanBeMarried = true;
        } else {
            CanBeCourted = false;
            CanBeMarried = false;
        }
    }
    if (CanBeCourted && !HasTC(TCI_WIFE)) {
        CCharString wifeName("CTCWife");
        AddTC(wifeName, false, 0);
    }
}
