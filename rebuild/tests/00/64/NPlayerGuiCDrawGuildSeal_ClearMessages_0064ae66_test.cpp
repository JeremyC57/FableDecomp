#define FABLE_STLPORT_DEQUE_PUSH_BACK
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


#include "engine/CPlayerGui.h"
#include <stdio.h>
#include <stdlib.h>

typedef std::pair<CCharString, long> Message;
static unsigned int message_count, next_message;
static long initial_frame;
static Message* queued_messages;
static bool clearing;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& s) : PStringData(s.PStringData) {}
CCharString::~CCharString() {
    if (!clearing) return;
    if (next_message >= message_count || this != &queued_messages[next_message].first ||
        queued_messages[next_message].second != (long)next_message) abort();
    ++next_message;
}

// All cases fit into one 16-element deque block. Unexpected transitions fail the fixture.
namespace std {
template<> void deque<Message>::_M_push_back_aux_v(const Message&) { abort(); }
template<> void deque<Message>::_M_pop_front_aux() { abort(); }
}
NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& gui, std::vector<CDrawBase*>&)
    : PlayerGui(&gui), PlayerManager(0), World(0), Component(0), Bank(0), Drawing(false) {}
NPlayerGui::CDrawBase::~CDrawBase() {}
void NPlayerGui::CDrawBase::ClearPrimitives() { abort(); }
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { abort(); }
NPlayerGui::CDrawGuildSeal::CDrawGuildSeal(CPlayerGui& gui, std::vector<CDrawBase*>& drawers)
    : CDrawBase(gui, drawers), LevelUpGraphic(77), CurrentMessageEndFrame(initial_frame), NextMessageDelayEndFrame(initial_frame+7)
{
    for (unsigned int i=0; i<message_count; ++i) {
        Message item;
        item.second = (long)i;
        Messages.push(item);
        if (i == 0) queued_messages = &Messages.front();
    }
}
NPlayerGui::CDrawGuildSeal::~CDrawGuildSeal()
{
    if (!Messages.empty() || CurrentMessageEndFrame || LevelUpGraphic != 77 ||
        NextMessageDelayEndFrame != initial_frame+7) abort();
}
int main()
{
    CPlayerGui gui;
    std::vector<NPlayerGui::CDrawBase*> drawers;
    unsigned int cases = 0;
    for (initial_frame=-32; initial_frame < 32; ++initial_frame) {
        for (message_count=0; message_count <= 15; ++message_count) {
            NPlayerGui::CDrawGuildSeal guild(gui, drawers);
            next_message = 0;
            clearing = true;
            guild.ClearMessages();
            guild.ClearMessages();
            clearing = false;
            if (next_message != message_count) return 1;
            ++cases;
        }
    }
    printf("0064ae66_TEST PASS (%u cases)\n", cases);
    return 0;
}
