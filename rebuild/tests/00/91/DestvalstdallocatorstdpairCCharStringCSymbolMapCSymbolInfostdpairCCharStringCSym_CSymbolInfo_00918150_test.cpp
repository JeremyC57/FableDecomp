#include <cstdio>
// CAIStateGroup_Gaze::~CAIStateGroup_Gaze() (retail 0x00918150): the implicit destructor -- GazeMarker +0x14, then the base chain
//   (~CAIStateGroupBase: Name +0x0C, then ~CBaseClass). Self-contained, the form of the 0x008FD544 test: the classes have implicit destructors.
static long g_seq[16]; static int g_n = 0; static char* g_base = 0;
static void Note(void* p) { if (g_n < 16) g_seq[g_n] = (long)((char*)p - g_base); g_n++; }
class SBaseModel { public: virtual ~SBaseModel(); };
class SNameModel { public: ~SNameModel(); void* PString; };
class SPointerModel { public: virtual ~SPointerModel(); void* PData; };
class SBrainModel;
class SStateGroupBaseModel : public SBaseModel { public: SBrainModel* PBrain; long ScriptAIPriority; SNameModel Name; bool Terminated; unsigned char Priority; bool Enabled; };
SBaseModel::~SBaseModel() { Note(this); }
SNameModel::~SNameModel() { Note(this); }
SPointerModel::~SPointerModel() { Note(this); }
class SGazeModel : public SStateGroupBaseModel { public: SPointerModel GazeMarker; };
int main()
{
    void* buf[0x60] = {(void*)0x1234};
    g_base = (char*)buf;
    ((SGazeModel*)buf)->SGazeModel::~SGazeModel();
    static const long want[] = {0x14, 0xc, 0x0};
    if (g_n != 3) { std::printf("BAD_COUNT %d\n", g_n); return 1; }
    for (int i = 0; i < 3; i++) if (g_seq[i] != want[i]) { std::printf("BAD_ORDER %d %ld\n", i, g_seq[i]); return 1; }
    std::printf("DESTVAL_ORDER_OK\n"); return 0;
}
