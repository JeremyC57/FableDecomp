// NScript::CV_ArcheryCompetitionScript::UpdateGameScore()  @ 0x00e32fe0
// Leaf: ?UpdateGameScore@CV_ArcheryCompetitionScript@NScript@@QAEXXZ
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_ArcheryCompetitionScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_ArcheryCompetitionScript::UpdateGameScore()
{
    Game->UpdateQuestInfoCounter(ArcheryGameScoreInfoID, Score, -1);
}
