// NPlayerGui::CDrawGuildSeal::ClearMessages, retail 0x0064AE66
// Leaf: ?ClearMessages@CDrawGuildSeal@NPlayerGui@@QAEXXZ
// Flags: /Os
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_GUILDSEAL_DEQUE_POP_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
class CEnginePrimitivePrepareInfo;
#include "engine/NPlayerGui_CDrawGuildSeal.h"

void NPlayerGui::CDrawGuildSeal::ClearMessages()
{
    CurrentMessageEndFrame = 0;
    while (!Messages.empty())
        Messages.pop();
}
