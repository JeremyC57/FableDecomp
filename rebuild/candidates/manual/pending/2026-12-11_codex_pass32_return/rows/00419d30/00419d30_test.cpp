#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_SETCONTROLSCHEME
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
#define FABLE_RETAIL_GLOBAL_CONSOLE_COMMANDS_PASS32
#include "fable_string.h"
#include "engine/CGenericVar.h"
#include "engine/NGlobalConsole.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CGameDefinitionManager.h"

#ifndef FABLE_TEST_LINK_SUBJECT
#include "00419d30.cpp"
#endif
#include <stdio.h>
#include <string.h>
static unsigned int constructions, destructions, assignments;
CCharString::CCharString() : PStringData(0) { ++constructions; }
CCharString::CCharString(const char* text, long)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) { ++constructions; }
CCharString::CCharString(const CCharString& source) : PStringData(source.PStringData) { ++constructions; }
CCharString::~CCharString() { ++destructions; }
const CCharString& CCharString::operator=(const CCharString& source)
{ PStringData=source.PStringData; ++assignments; return *this; }
CGenericVar::~CGenericVar() {}

static const char* tag(const CCharString& value)
{
    const char* data;
    memcpy(&data,&value,sizeof(data));
    return data;
}
class StringArgument : public CGenericVar {
public:
    explicit StringArgument(const char* text) { ValString=CCharString(text,-1); }
};
class ArgumentView : public std::vector<CGenericVar> {
public:
    ArgumentView(CGenericVar* first, CGenericVar* last) { _M_start=first; _M_finish=last; }
    ~ArgumentView() { _M_start=_M_finish=0; }
};

// Accessor receivers are the actual retail offsets inside word-aligned images.
// The recording callees accept only the instance belonging to that chain.
static unsigned long gameImage[(sizeof(CMainGameComponent)+3)/4];
static unsigned long playerImage[(sizeof(CPlayer)+3)/4];
static unsigned long interfaceImage, playerManagerImage, definitionManagerImage;
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(gameImage);
static const char *wanted;
static long answer, received;
static unsigned int step;
static bool wrong;
CGameDefinitionManager& CGameDefinitionManager::Get()
{
    if (step++!=0) wrong=true;
    return *reinterpret_cast<CGameDefinitionManager*>(&definitionManagerImage);
}
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    if (this!=reinterpret_cast<CDefinitionManager*>(&definitionManagerImage) || tag(name)!=wanted || step++!=1) wrong=true;
    return answer;
}
CPlayer& CPlayerManager::GetMainPlayer()
{
    if (this!=reinterpret_cast<CPlayerManager*>(&playerManagerImage) || step++!=2) wrong=true;
    return *reinterpret_cast<CPlayer*>(playerImage);
}
void CGamePlayerInterface::SetControlScheme(long scheme)
{
    if (this!=reinterpret_cast<CGamePlayerInterface*>(&interfaceImage) || step++!=3) wrong=true;
    received=scheme;
}
int main()
{
    gameImage[0x1c/4]=reinterpret_cast<unsigned long>(&playerManagerImage);
    playerImage[0x0c/4]=reinterpret_cast<unsigned long>(&interfaceImage);
    CGenericVar values[2];
    values[1]=StringArgument("ignored");
    ArgumentView args(values,values+2);
    const char* schemes[]={"gamepad","keyboard",""};
    long indices[]={0,735,-1};
    for (int i=0;i<3;++i) {
        wanted=schemes[i];
        answer=indices[i];
        values[0]=StringArgument(wanted);
        received=1234;
        step=constructions=assignments=destructions=0;
        wrong=false;
        NGlobalConsole::ConsoleSetControlScheme(args);
        if (wrong || step!=4 || answer!=received) return 1;
        if (constructions!=1 || destructions!=1 || assignments!=1) return 2;
    }
    puts("00419d30_TEST PASS");
    return 0;
}
