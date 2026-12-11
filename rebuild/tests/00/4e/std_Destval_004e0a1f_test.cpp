#include "rebuild_abi.h"
#include <cstdio>
// C32X (h12 caller respell): the row's tail call is now the virtual ~CInitBaseClass 0x0099A410 (??1CInitBaseClass@@UAE@XZ,
// Ego_r.pdb + FableWin.pdb), called qualified through engine/CInitBaseClass.h; this stand-in has the same spelling and the
// header's 8 bytes (vfptr + Valid), and counts the call as the old `outer` did.
static int g_inner = 0, g_outer = 0;
class CInitBaseClass
{
public:
    virtual ~CInitBaseClass();
    bool Valid;
};
CInitBaseClass::~CInitBaseClass() { g_outer++; }
struct FableDestVal_004e0a1f_t : CInitBaseClass
{
    void FABLE_FASTCALL inner();
};
void FABLE_FASTCALL FableDestVal_004e0a1f_t::inner() { g_inner++; }
extern "C" void FABLE_FASTCALL FableDestVal_004e0a1f(FableDestVal_004e0a1f_t* self);
int main()
{
    char buf[0x8 + 8];
    FableDestVal_004e0a1f_t* self = (FableDestVal_004e0a1f_t*)buf;
    FableDestVal_004e0a1f(self);
    if (g_inner != 1) { std::printf("BAD_INNER\n"); return 1; }
    if (g_outer != 1) { std::printf("BAD_OUTER\n"); return 1; }
    std::printf("DESTVAL_004e0a1f_OK\n");
    return 0;
}