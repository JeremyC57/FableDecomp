// CAIStateGroup_GazeAtWork::~CAIStateGroup_GazeAtWork() @ 0x00927BE0: the implicit destructor destroys the GazeMarker pointer (+0x14), then
//   Name (+0x0C), then the base class CBaseClass (+0x00). The row includes the file of 0x00927C00, so the test holds the classes as a small model.
#include <cstdio>
static char* g_base;
static int g_seq, g_offPointer = -1, g_offName = -1, g_offBase = -1, g_orderPointer, g_orderName, g_orderBase;
static void note(void* self, int& off, int& order) { off = (int)((char*)self - g_base); order = g_seq++; }
struct CBaseIntelligentPointer { void* Table; void* PThing; ~CBaseIntelligentPointer() { note(this, g_offPointer, g_orderPointer); } };
struct CCharString { void* PStringData; ~CCharString() { note(this, g_offName, g_orderName); } };
struct CBaseClass { void* Table; ~CBaseClass() { note(this, g_offBase, g_orderBase); } };
struct CAIStateGroupBase : CBaseClass { void* PBrain; long ScriptAIPriority; CCharString Name; bool Terminated; };
struct CAIStateGroup_Gaze : CAIStateGroupBase { CBaseIntelligentPointer GazeMarker; float ChanceOfRunning, MinJourneyForRunning, MaxDistanceForCreaturesToLookAt; long PrimaryMarkerDef, SecondaryMarkerDef; };
struct CAIStateGroup_GazeAtWork : CAIStateGroup_Gaze {};
int main()
{
    CAIStateGroup_GazeAtWork* group = new CAIStateGroup_GazeAtWork; g_base = (char*)group;
    const int pointer = (int)((char*)&group->GazeMarker - g_base), name = (int)((char*)&group->Name - g_base);
    delete group;
    bool ok = (sizeof(void*) != 4 || (pointer == 0x14 && name == 0x0c && sizeof(CAIStateGroup_GazeAtWork) == 0x30)) && g_offPointer == pointer && g_offName == name && g_offBase == 0 && g_orderPointer == 0 && g_orderName == 1 && g_orderBase == 2 && g_seq == 3;
    if (ok) std::printf("DESTVAL_OK\n");
    else std::printf("DESTVAL_FAIL pointer %d name %d base %d\n", g_offPointer, g_offName, g_offBase);
    return ok ? 0 : 1;
}
