// NScript::CV_FisticuffsClubScript::Init() -- resets the club script's region state: region 6, Village cleared to an empty script thing, the four per-region completion flags cleared
// Leaf: ?Init@CV_FisticuffsClubScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E82010, 192 bytes (plain `ret`). Manifest label "CChunkedFile::~CChunkedFile" is
//          propagated and wrong: the body writes the CV_FisticuffsClubScript layout (Ego_r.pdb minus 0x14, as the landed
//          SetFightCount 0x00E82800): RelevantRegion +0x48, CompletedKnothole/Bowerstone/Bandit/OakvalePunchClub
//          +0x95..+0x98, Village (CScriptThing, vtable 0x01238C8C) +0x9c (PImp_Data +0xa0, PImp_Info +0xa4).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 / CBaseClass::~CBaseClass @ 0x0099A2E0 (the temporary's base), the count block's
//          destroy hook (`call [block+4]`, object [block+8] in ecx), operator delete @ 0x00BFE9BC.
// Shape: `Village = CScriptThing();` -- the temporary is built in the frame (base ctor, own vtable, zero words); the
//          inline counted operator= reads the source words first, so with a null source it folds to "release the old
//          block and zero both words, only when the old block is non-null"; the temporary's inline destructor
//          re-stores its vtable, releases its (null) block, zeroes the words and calls the base destructor.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is the one of engine/CV_FisticuffsClubScript.h.
// Naming wave 35: identity outer script vtable 012eaf14 slot 3 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00e82220 (slot 2) registers 4 entity scripts whose PDB Alloc outer is CV_FisticuffsClubScript; PDB ?Init@CV_FisticuffsClubScript@NScript@@; refs=1; was NScript::CV_FisticuffsClubScript::ResetRegion_00e82010 (wave3/labels_alloc.tsv); PDB ?Init@CV_FisticuffsClubScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?ResetRegion_00e82010@CV_FisticuffsClubScript@NScript@@QAEXXZ`; the PDB member since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_FisticuffsClubScript.h"
inline CScriptThing::CScriptThing() { }

void NScript::CV_FisticuffsClubScript::Init()
{
    RelevantRegion = NOT_GOT_REGION;
    Village = CScriptThing();
    CompletedKnotholePunchClub = false;
    CompletedBowerstonePunchClub = false;
    CompletedBanditPunchClub = false;
    CompletedOakvalePunchClub = false;
}
