#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
static unsigned narrow,wide,translations,keyCalls;
static bool keyboardOk,emptyName;
static char observed[96];
class CCharString {
public:
    const char* data;
    CCharString():data(""){++narrow;}
    ~CCharString(){assert(narrow--);}
    const CCharString& operator=(const char* text){data=text;return *this;}
    bool operator!=(const char* text)const{return strcmp(data,text)!=0;}
};
class CWideString {
public:
    const wchar_t* text;
    CWideString():text(L""){++wide;}
    CWideString(const wchar_t* p):text(p){++wide;}
    CWideString(const CWideString& s):text(s.text){++wide;}
    ~CWideString(){assert(wide--);}
    const CWideString& operator=(const CWideString& s){text=s.text;return *this;}
    const CWideString& operator=(const wchar_t* s){text=s;return *this;}
    bool operator!=(const wchar_t* s)const{return wcscmp(text,s)!=0;}
};
namespace NGameText {
class CDataBank {
public:
    const wchar_t* title;
    const CWideString GetTextBySymbol(const CCharString& s)const{
        assert(strlen(s.data)<sizeof observed && !translations++);
        strcpy(observed,s.data);
        return CWideString(emptyName?L"":title);
    }
};
}
class CMainGameComponent {
protected: static CMainGameComponent* PMainGameComponent;
public:
    unsigned pad[5];
    NGameText::CDataBank* bank;
    static void set(CMainGameComponent* t){PMainGameComponent=t;}
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;
class CNewFrontendGameComponent {
    static CNewFrontendGameComponent* m_pNewFrontendGameComponent;
public:
    unsigned pad[24];
    NGameText::CDataBank* bank;
    static void set(CNewFrontendGameComponent* t){m_pNewFrontendGameComponent=t;}
};
CNewFrontendGameComponent* CNewFrontendGameComponent::m_pNewFrontendGameComponent;
class Keyboard {
public:
    virtual void zero(){abort();}
    virtual void one(){abort();}
    virtual void two(){abort();}
    virtual void three(){abort();}
    virtual bool GetKeyName(long key,CWideString& s)const{
        assert(key==30 && !keyCalls++);
        if(keyboardOk)s=L"A";
        return keyboardOk;
    }
};
class Input {public: unsigned pad[10]; Keyboard* keyboard;};
class CSystemManager {public: unsigned pad[22]; Input* input;};
static CSystemManager systemManager;
inline CSystemManager* __fastcall GFGetSystemManager(){return &systemManager;}
class CActionInputControl {public:long info[7];};
class CGamePlayerInterface {
public:
    static bool __fastcall GetActionName(const CActionInputControl&,CWideString&,bool);
};
static void checkAction(){
    { CCharString s; s=""; assert(!(s!="")); CWideString a,b; a=b; assert(!(a!=L"")); }
    assert(&NGameText::CDataBank::GetTextBySymbol && &GFGetSystemManager);
    NGameText::CDataBank gameBank={L"Game"},menuBank={L"Menu"};
    CMainGameComponent game;game.bank=&gameBank;
    CNewFrontendGameComponent menu;menu.bank=&menuBank;
    Keyboard kb;Input input;input.keyboard=&kb;systemManager.input=&input;
    const char* tags[]={"","LMB","RMB","MMB","MOUSE_MOVEMENT","MOUSE_WHEEL","MOUSE_WHEEL_UP","MOUSE_WHEEL_DOWN","MB4","MB5","MB6","MB7","MB8",""};
    int keys[]={0,42,54,57,30};
    const char* special[]={"","TEXT_GUI_KEY_LEFTSHIFT","TEXT_GUI_KEY_RIGHTSHIFT","TEXT_GUI_KEY_SPACE",""};
    for(unsigned i=0;i<16384;++i) {
        bool playing=(i&1)!=0,front=(i&2)!=0,brief=(i&4)!=0;
        keyboardOk=(i&8)!=0;emptyName=(i&16)!=0;
        CMainGameComponent::set(playing?&game:0);
        CNewFrontendGameComponent::set(front?&menu:0);
        int device=(i/32)%5,button=(i/160)%14,key=(i/160)%5;
        CActionInputControl control={{0,device,keys[key],0,button,0,0}};
        translations=keyCalls=0;
        char expected[96]="";
        const wchar_t* wanted=L"NULL";
        bool success=false;
        if(device==1)wanted=L"Assigned to Xbox pad - bugger";
        if(device==2) {
            if(key>=1 && key<=3){strcpy(expected,special[key]);success=true;wanted=L"";}
            if(key==4 && keyboardOk){wanted=L"A";success=true;}
        }
        if(device==3) {
            wanted=L"";
            if(button>0 && button<13){
                sprintf(expected,"TEXT_GUI_CONTROL_%s%s",tags[button],brief&&(button<4||button>=8)?"_ABBREVIATED":"");
                success=(playing||front)&&!emptyName;
            }
        }
        bool translated=expected[0]&&(playing||front);
        if(translated&&!emptyName)wanted=playing?L"Game":L"Menu";
        {
            CWideString result;
            assert(CGamePlayerInterface::GetActionName(control,result,brief)==success);
            assert(!wcscmp(result.text,wanted) && !narrow && wide==1);
            assert(translations==unsigned(translated) && (!translated||!strcmp(observed,expected)));
            assert(keyCalls==unsigned(device==2 && key==4));
        }
        assert(!wide);
    }
}

int main(){checkAction();puts("00446720_TEST PASS 16384");return 0;}
