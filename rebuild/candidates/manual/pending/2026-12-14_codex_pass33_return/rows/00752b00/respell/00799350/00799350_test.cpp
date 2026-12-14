#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <math.h>
#define private public
#define protected public
#define FABLE_RETAIL_MINION_CONFIRMATION_PASS29
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOPLAYERINTERACTION_VIRTUAL_MODEL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_ATTACHEDDIALOGUE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_BRIBE
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOP_ATTITUDEPRICE
#include "fable_string.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CTCShop.h"


#undef private
#undef protected
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00799350.cpp"
#endif

static unsigned long keeper_space[(sizeof(CTCShopKeeper)+3)/4],shop_space[(sizeof(CTCShop)+3)/4];
static CTCShopKeeper* keeper=(CTCShopKeeper*)keeper_space;
static CTCShop* shop=(CTCShop*)shop_space;
static volatile float sale,buy;static bool exists;static int shop_calls,sales,buys,faults,constructions;
static const char* expected;
CTCShop* CTCShopKeeper::GetShopTC() const {if(this!=keeper) ++faults;++shop_calls;return exists?shop:0;}
float CTCShop::GetAttitudeBuyPriceMultiplier() const {if(this!=shop||sales!=1) ++faults;++buys;return buy;}
float CTCShop::GetAttitudeSellPriceMultiplier() const {if(this!=shop||buys) ++faults;++sales;return sale;}
CCharString::CCharString(const char* text,long n):PStringData(0) {
    if(n!=-1 || strcmp(expected,text)) {printf("wanted=%s got=%s n=%ld buy=%.10g sell=%.10g\n",expected,text,n,buy,sale);++faults;} ++constructions;
}
CCharString::~CCharString() {}
int main() {
 const float deltas[]={-1.f,0.f,.19f,.2f,.20001f,.54f,.55f,.55001f,1.f};
 unsigned count=0;
 for(int has=0;has<2;++has) for(unsigned i=0;i<9;++i) for(int base=0;base<4;++base) {
    exists=has!=0;buy=(float)base*.375f;sale=buy+deltas[i];
    double f=(double)sale-(double)buy;
    expected=!has?"":f<.2f?"TEXT_AI_SHOP_KEEPER_SHOW_WARES_LIKES":f<.55f?"TEXT_AI_SHOP_KEEPER_SHOW_WARES_NEUTRAL":"TEXT_AI_SHOP_KEEPER_SHOW_WARES_DISLIKES";
    shop_calls=sales=buys=faults=constructions=0;
    CCharString result=keeper->GetFriendlynessIndicator();
    if(shop_calls!=1 || sales!=has || buys!=has || faults || constructions!=1) {printf("has=%d i=%u base=%d faults=%d\n",has,i,base,faults);return 1;}
    ++count;
 }
 printf("%u cases\n00799350_TEST PASS\n",count);return 0;
}
