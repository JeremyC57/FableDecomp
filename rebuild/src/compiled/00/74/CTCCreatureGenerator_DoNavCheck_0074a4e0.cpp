// CTCCreatureGenerator::DoNavCheck -- Remove positions the generator navigation component cannot reach.
// Grade: RELOCATION_MATCH
// Shape: FableWin 0x0251AD60 (/Od) statement order and FableWin.pdb locals (pCreatureToTest, pointsBeforeCheck; block: startPos,
//   pTCNavigate, numPoints, i): startPos copy-initialised from GetParentThing().GetPos(), PeekTC, `i = 0` set BEFORE `numPoints =
//   pointsBeforeCheck` (the deciding fact: with i declared in the for header, c2 keeps a shared zero in ebx and loads the creature into
//   eax, DIFFER 232v234), the while loop, `--numPoints` before the swap-with-last copy and pop_back. FableWin's later debug-only block
//   (pointsCulled warning) and its asserts have no retail code.
// Leaf: ?DoNavCheck@CTCCreatureGenerator@@IAEXABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) 0x0074A4E0, 234 bytes, thiscall `ret 4`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCCreatureGenerator.h"

void CTCCreatureGenerator::DoNavCheck(const CThingCreatureBase& pCreatureToTest)
{
    const long pointsBeforeCheck = OpenPositions.size();
    if (pointsBeforeCheck > 0) {
        C3DVector startPos = GetParentThing().GetPos();
        const CTCCreatureNavigation* pTCNavigate;
        pCreatureToTest.PeekTC(&pTCNavigate);
        long i = 0;
        long numPoints = pointsBeforeCheck;
        while (i < numPoints) {
            if (!pTCNavigate->IsAbleToNavigateFromPosToPos(startPos, OpenPositions[i], 0.0f)) {
                --numPoints;
                OpenPositions[i] = OpenPositions[numPoints];
                OpenPositions.pop_back();
            } else {
                ++i;
            }
        }
    }
}