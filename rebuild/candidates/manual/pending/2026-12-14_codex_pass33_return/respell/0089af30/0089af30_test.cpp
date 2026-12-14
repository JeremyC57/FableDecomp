#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Leaf: ?RemoveAllCutSceneSkippedMessages@CGameScriptInterface@@UBEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"

#ifndef FABLE_TEST_WITH_MESSAGES
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& e) const
{
    return Type==e.Type;
}
#endif

struct Link { Link* next; Link* prev; };
struct MessageNode { Link link; unsigned long data[sizeof(CMessageEvent)/4]; };
struct Manager { CWorld* world; Link* sentinel; };
static unsigned removed, count;
static void* doomed[32];
static void* __fastcall destroy(void* self,void*,unsigned flags)
{
    if (flags || removed>=count || doomed[removed]!=self) abort();
    ++removed;
    return self;
}

int main()
{
#ifndef FABLE_TEST_WITH_MESSAGES
    bool (CMessageEventFilter_IsOfType::*filter)(const CMessageEvent&) const=&CMessageEventFilter_IsOfType::operator();
    if (!filter) return 1;
#endif
    void* table[]={reinterpret_cast<void*>(destroy)};
    unsigned long world[sizeof(CWorld)/4+1]={0}, script[sizeof(CGameScriptInterface)/4+1]={0};
    Link end;
    Manager manager={ reinterpret_cast<CWorld*>(world), &end };
    *reinterpret_cast<Manager**>(world+0x60/4)=&manager;
    *reinterpret_cast<CWorld**>(script+1)=manager.world;
    CGameScriptInterface* api=reinterpret_cast<CGameScriptInterface*>(script);
    for (unsigned i=0;i<8192;++i) {
        Link* survivors[32];
        unsigned kept=0;
        removed=count=0;
        end.next=end.prev=&end;
        for (unsigned j=0;j<i%33;++j) {
            MessageNode* node=static_cast<MessageNode*>(malloc(sizeof(MessageNode)));
            if (!node) abort();
            memset(node,0,sizeof(*node));
            node->link.next=&end;
            node->link.prev=end.prev;
            end.prev->next=&node->link;
            end.prev=&node->link;
            *reinterpret_cast<void***>(node->data)=table;
            bool skip=(i%4==1) || (i%4>1 && ((i*7+j*5)%11 < i%11));
            CMessageEvent* ev=reinterpret_cast<CMessageEvent*>(node->data);
            ev->Type=skip?MESSAGE_EVENT_SKIP_CUT_SCENE:MESSAGE_EVENT_HERO_CAST_SPELL;
            if (skip) doomed[count++]=ev;
            else survivors[kept++]=&node->link;
        }
        api->CGameScriptInterface::RemoveAllCutSceneSkippedMessages();
        if (removed!=count) return 2;
        Link* prev=&end;
        for (unsigned k=0;k<kept;++k) {
            if (prev->next!=survivors[k] || survivors[k]->prev!=prev) return 3;
            prev=survivors[k];
        }
        if (prev->next!=&end || end.prev!=prev) return 4;
        api->CGameScriptInterface::RemoveAllCutSceneSkippedMessages();
        if (removed!=count) return 5;
        for (unsigned n=0;n<kept;++n) free(survivors[n]);
    }
    puts("0089af30_TEST PASS 8192 message lists, two passes each");
    return 0;
}
