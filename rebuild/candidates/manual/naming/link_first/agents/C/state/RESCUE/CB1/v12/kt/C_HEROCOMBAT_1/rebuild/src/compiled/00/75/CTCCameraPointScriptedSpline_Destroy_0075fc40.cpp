// 0075fc40 CTCCameraPointScriptedSpline::Destroy
// Flags: /O2 /Oy
// Leaf: ?CTCCameraPointScriptedSpline_Destroy@@YIXPAVCTCCameraPointScriptedSpline@@@Z
#include "fable_compiler.h"
class CTCBase {
public:
    virtual ~CTCBase();   // 0x00686830
};
class CTCCameraPointScriptedSpline;
#include <stdlib.h>
#include "stlport/fable_map.h"
// Binder port (run erase, 2026-12-08): the tree at +0xC0 is Ego_r ValidAnimList, the shared STLport std::set<long> of stlport/fable_map.h,
//   destroyed in place (its inline ~_Rb_tree: clear, then the header freed), so the erase call binds std::_Rb_tree<long,...>::_M_erase 0x004A9CB0
//   by its STLport spelling (was the made-up ?Erase@Tree@@QAEXPAUNode@@@Z). The self is unchanged.
// Layout: retail tree+c0/count+c4, object at+9c, pointer+98, counted pairs60/78/80/88/90, vector68/6c. Donor container widths differ.
struct Info{int count;void (__fastcall *destroy)(void*);void* data;};
struct Counted{void* data;Info* info;FABLE_FORCEINLINE void Release(){if(info){--info->count;if(info->count==0){info->destroy(info->data);delete info;}}data=0;info=0;}};
typedef std::set<long> CValidAnimList;   // Ego_r CTCCameraPointScriptedSpline::ValidAnimList, set<long> at retail +0xC0
class CCharString {public:char* data;~CCharString();};void __fastcall Clear98(void*);
void __fastcall CTCCameraPointScriptedSpline_Destroy(CTCCameraPointScriptedSpline* self){
 char* bytes=(char*)self;((CValidAnimList*)(bytes+0xc0))->~CValidAnimList();
 ((CCharString*)(bytes+0x9c))->~CCharString();Clear98(bytes+0x98);if(*(void**)(bytes+0x98))free(*(void**)(bytes+0x98));
 ((Counted*)(bytes+0x90))->Release();((Counted*)(bytes+0x88))->Release();((Counted*)(bytes+0x80))->Release();((Counted*)(bytes+0x78))->Release();
 char* end=*(char**)(bytes+0x6c);for(char* p=*(char**)(bytes+0x68);p!=end;p+=56)((CCharString*)(p+48))->~CCharString();if(*(void**)(bytes+0x68))free(*(void**)(bytes+0x68));
 ((Counted*)(bytes+0x60))->Release();((CTCBase*)(self))->CTCBase::~CTCBase();
}