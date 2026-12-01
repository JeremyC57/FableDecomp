#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <vector>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_PORTABLE
#include <strings.h>
#define _stricmp strcasecmp
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_WHITESPACE
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"

const char CCharString::NullChar = 0;
static int live_blocks, failures;
static void check(bool ok) { if (!ok) ++failures; }
template<class T> void CBasicString<T>::SetString(const T* text, unsigned long length) {
    PData = new T[length + 1];
    for (unsigned long i=0; i<length; ++i) PData[i]=text[i];
    PData[length] = 0;
    StringLength = length;
    DataLength = length + 1;
}
static CCharStringData* make_data(const char* text, long length) {
    if (length <= 0) return 0;
    ++live_blocks;
    return new CCharStringData(text, length);
}
static void drop(CCharStringData* data) {
    if (data) {
        --live_blocks;
        delete[] data->Data.PeekData();
        delete data;
    }
}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text,long length)
    : PStringData(make_data(text,length < 0 ? (long)strlen(text) : length)) {}
CCharString::CCharString(const CCharString& copy)
    : PStringData(make_data(copy.GetAsCharArray(),copy.GetLength())) {}
CCharString::~CCharString() { drop(PStringData); }
const CCharString& CCharString::operator=(const CCharString& other) {
    CCharStringData* next = make_data(other.GetAsCharArray(),other.GetLength());
    drop(PStringData); PStringData = next; return *this;
}
long CCharString::FindCharPos(char c) const {
    const char* text = GetAsCharArray();
    const char* pos = strchr(text,c); return pos ? (long)(pos-text) : -1;
}
CCharString CCharString::GetSubString(unsigned long start,unsigned long end) const {
    unsigned long size = (unsigned long)GetLength();
    if (start > size) start=size;
    if (end > size) end=size;
    return CCharString(GetAsCharArray()+start, (long)(end>start ? end-start : 0));
}
void CCharString::RemoveWhiteSpaceBeginEnd() {
    const char* text=GetAsCharArray();
    long end=GetLength(), start=0;
    while (start<end && isspace((unsigned char)text[start])) ++start;
    while (end>start && isspace((unsigned char)text[end-1])) --end;
    CCharStringData* next=make_data(text+start,end-start);
    drop(PStringData); PStringData=next;
}
static int present, stop_at, frames, progress, limit, queries, events, calls;
static bool active;
static const char* expected[32];
class CASuspendableProcess {
public:
    static CASuspendableProcess* GetPActiveProcess() {
        static CASuspendableProcess process;
        return present ? &process : 0;
    }
    bool IsSuspendableProcessStopping() const {
        return stop_at >= 0 && frames >= stop_at;
    }
};
class C3DVector;
class CRightHandedSet;
class CGameScriptInterfaceBase {
public:
    void CameraSetCameraPreloadFlag(bool value) {
        check(events==(value ? 0 : 1)); active=value; ++events;
    }
    void CameraUseCameraPoint(const CCharString& name,const C3DVector* pos,
                              const CRightHandedSet* orient,float f,long x,long y) {
        check(active && !pos && !orient && f==-1.0f && x==0 && y==-1);
        check(calls<32 && expected[calls] && strcmp(expected[calls],name.GetAsCharArray())==0);
        ++calls;
    }
    const CCharString& GetRegionName() const {
        static CCharString region("CutsceneRegion"); check(events==2 && !active); return region;
    }
    bool IsRegionLoadedAndPreloaded(const CCharString& region) {
        ++queries; check(!strcmp(region.GetAsCharArray(),"CutsceneRegion"));
        return frames>=limit;
    }
    void NewScriptFrame() { check(progress==frames+1); ++frames; }
};
static CGameScriptInterfaceBase services;
CGameScriptInterfaceBase* pDSTGame=&services;
namespace NProgressDisplay {
    void DisplayProgress(const CCharString& text,float p,bool a,bool b) {
        check(!active && !text.GetLength() && p==-1.0f && !a && !b); ++progress;
    }
}

bool FABLE_FASTCALL CutsceneCameraPreloader(std::vector<CCharString>& OurMacro, bool checkforpreloadflag, long* tc)
{
    bool adjusttc = true;
    int msize = OurMacro.size();
    if (checkforpreloadflag) {
        for (int c = 0; c < msize; c++) {
            if (OurMacro[c].StartsWith("DoCameraPreloading"))
                return false;
        }
    }
    pDSTGame->CameraSetCameraPreloadFlag(true);
    for (int c = 0; c < msize; c++) {
        if (OurMacro[c].StartsWith("StartTimeCode"))
            adjusttc = false;
        if (OurMacro[c].StartsWith("UseCamera") || OurMacro[c].StartsWith("CameraLookAt")
            || OurMacro[c].StartsWith("CameraLookBetween") || OurMacro[c].StartsWith("CameraFOVLookBetween")) {
            int firstspace = OurMacro[c].FindCharPos(' ');
            ++firstspace;
            int end = OurMacro[c].GetLength();
            int comma = OurMacro[c].FindCharPos(',');
            if (comma != -1)
                end = comma;
            CCharString cameraname = OurMacro[c].GetSubString(firstspace, end);
            cameraname.RemoveWhiteSpaceBeginEnd();
            pDSTGame->CameraUseCameraPoint(cameraname, 0, 0, -1.0f, 0, -1);
        }
    }
    pDSTGame->CameraSetCameraPreloadFlag(false);
    if (adjusttc)
        *tc = 0;
    CCharString Region = pDSTGame->GetRegionName();
    while (!pDSTGame->IsRegionLoadedAndPreloaded(Region)) {
        NProgressDisplay::DisplayProgress("", -1.0f, false, false);
        if (CASuspendableProcess::GetPActiveProcess() && CASuspendableProcess::GetPActiveProcess()->IsSuspendableProcessStopping())
            break;
        pDSTGame->NewScriptFrame();
    }
    return true;
}

struct Command { const char* line; const char* camera; bool skip, time; };
static const Command corpus[] = {
    {"",0,false,false},{"# comment",0,false,false},{"DoCameraPreloadingLater",0,true,false},
    {"StartTimeCode=23",0,false,true},{"UseCamera   North , 30","North",false,false},
    {"CameraLookAt Guard","Guard",false,false},{"CameraLookBetween East, West","East",false,false},
    {"CameraFOVLookBetween View A ,View B","View A",false,false},{"UseCamera","UseCamera",false,false},
    {"UseCamera  ,unused","",false,false},{"usecamera Lower",0,false,false},{"CameraLookAt With spaces","With spaces",false,false}
};
static void run(int first,int second,bool enabled,int wait,int process,int stop) {
    std::vector<CCharString> commands;
    int wanted=0; bool skip=false,time=false;
    const int indices[]={first,second};
    for(int i=0;i<2;++i) if(indices[i]>=0){
        const Command& c=corpus[indices[i]]; commands.push_back(CCharString(c.line));
        if(c.camera)expected[wanted++]=c.camera;
        if(c.skip)skip=true;
        if(c.time)time=true;
    }
    expected[wanted]=0;
    long clock=37;
    limit=wait;stop_at=stop;present=process;frames=progress=queries=calls=events=0;active=false;
    bool result=CutsceneCameraPreloader(commands,enabled,&clock);
    if(enabled&&skip) {check(!result && clock==37 && !events && !queries && !calls && !progress && !frames); return;}
    int completed=(process && stop>=0 && stop<wait)?stop:wait;
    check(result && !active && events==2 && calls==wanted && clock==(time ? 37 : 0));
    check(frames==completed && progress==completed+(completed<wait ? 1 : 0) && queries==completed+1);
}
int main() {
    (void)services;
    for(int first=-1;first<12;++first)for(int second=-1;second<12;++second)
        for(int enabled=0;enabled<2;++enabled)for(int wait=0;wait<4;++wait)
            for(int proc=0;proc<2;++proc)for(int stop=-1;stop<4;++stop)
                run(first,second,enabled!=0,wait,proc,stop);
    check(live_blocks==1);
    if(failures) {printf("failed %d\n",failures);return 1;}
    puts("00cbf29f_TEST PASS"); return 0;
}
