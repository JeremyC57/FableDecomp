// CLevelLoader::ProcessHoverAnimQueue() -- when the loader's pending-object list is not empty: show the "Level loader update" progress text, run the front object's Load step with this loader as the suspendable process, show "Level loader update end" and pop the object off the list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C2710, length 144 bytes.
// Leaf: ?ProcessHoverAnimQueue@CLevelLoader@@QAEXXZ
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, DisplayProgress @ 0x009E9F40 (`__fastcall`:
//          string in ecx, the first bool in dl, the float and the second bool on the stack),
//          CCharString::~CCharString @ 0x0099EAE0, CLevelLoader::CObject::Load(CASuspendableProcess*) @ 0x006C2170,
//          the list's erase(iterator) @ 0x006C2BA0 (iterator by value, result by hidden pointer).
// Shape: the retail list (+0x14) is the single sentinel pointer of the landed constructor 0x006C26B0; the empty
// test is `head->next == head`. The two CCharString named locals (each in its own block, built before the pushes) and erase's discarded result share the one
// `push ecx` frame word; the by-value iterator has user constructors so it is built in the argument area
// (`push ecx ; mov eax,esp ; mov [eax],ecx`). The catalog name is kept; the body is the loader's update step.
// Name fix (agentNF6 2026-11-10): NProgressDisplay::DisplayProgress 0x009E9F40 is ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (Ego_r.pdb / FableWin.pdb; namespace NProgressDisplay, (text, float, bool, bool)); the float takes the stack slot either way under __fastcall, so the call bytes are unchanged.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CCharString {
public:
    CCharString(const char* text, long length);    // 0x0099EBF0
    ~CCharString();                                // 0x0099EAE0
private:
    void* m_pData;
};
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float fraction, bool flag, bool flag2); }   // 0x009E9F40
class CASuspendableProcess { public: virtual void v00(); };
struct SCountBlock;
class CLevelLoader : public CASuspendableProcess { public:
    class CObject {
        friend class CLevelLoader;
        void Load(CASuspendableProcess& process);
    };
    unsigned char _pad04[0x10];
    std::list<CCountedPointer<CObject> > ObjectList;                      // +0x14
    void ProcessHoverAnimQueue();
};

void CLevelLoader::ProcessHoverAnimQueue()
{
    if (!ObjectList.empty())
    {
        {
            CCharString text("Level loader update", -1);
            NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
        }
        ObjectList.front()->Load(*this);
        {
            CCharString text("Level loader update end", -1);
            NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
        }
        ObjectList.erase(ObjectList.begin());
    }
}
