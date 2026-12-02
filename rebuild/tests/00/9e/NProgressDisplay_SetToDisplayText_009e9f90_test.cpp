#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/NProgressDisplay.h"
#include "engine/CCountedPointer.h"
#include <cstdlib>
#include <cstdio>
namespace NProgressDisplay { CCountedPointer<CAProgressDisplay> PProgressDisplay; }
class ProgressProbe : public CAProgressDisplay {
public:
    int calls;
    bool latest;
    ProgressProbe():calls(0),latest(false){}
    void StartProgress(bool,bool,bool,bool,bool,bool){std::abort();}
    void StopProgress(bool,bool){std::abort();}
    void DisplayProgress(const CCharString&,float,bool,bool){std::abort();}
    bool IsActive() const{std::abort();return false;}
    void SetToDisplayText(bool display){++calls;latest=display;}
};
int main()
{
    ProgressProbe first,second;
    for (int i=0;i<75;++i) {
        ProgressProbe* p=i%3==0?0:(i%3==1?&first:&second);
        int initial=first.calls+second.calls;
        bool value=(i&1)!=0;
        NProgressDisplay::PProgressDisplay.Data=p;
        NProgressDisplay::SetToDisplayText(value);
        if (first.calls+second.calls!=initial+(p?1:0) || (p && p->latest!=value)) return 1;
    }
    NProgressDisplay::PProgressDisplay.Data=0;
    std::puts("009e9f90_TEST PASS");
    return 0;
}
