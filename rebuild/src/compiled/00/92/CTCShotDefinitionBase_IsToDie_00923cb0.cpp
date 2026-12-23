// CTCKrakenTentacle::IsReadyToRise() const -- the wait after a strike is over
// Leaf: ?IsReadyToRise@CTCKrakenTentacle@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923CB0; unreferenced in retail (no call, no data).
// Identity: FableWin.pdb ?IsReadyToRise@CTCKrakenTentacle@@QBE_NXZ; TickToRise is +0x34 in the shared class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_CTCKRAKENTENTACLE_ISREADYTORISE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCKrakenTentacle.h"
class CWorld {
public:
    static long __fastcall GetFrame();                  // 0x0049D870
};
bool CTCKrakenTentacle::IsReadyToRise() const
{
    return TickToRise != 0 && CWorld::GetFrame() > TickToRise;
}
