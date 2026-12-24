// CFontBank::~CFontBank() -- store the class table, destroy the bank name string (+8), run the base destructor
// Leaf: ??1CFontBank@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A0B00. It stores 0x0129AB38, the class table whose type descriptor names CFontBank, calls ~CCharString 0x0099EAE0 and goes on
//   to ~CBaseClassNonCopyable 0x0099A300. The destructors of the derived classes CStreamingFontBank and CStaticFontBank call it.
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#include "engine/CFontBank.h"

CFontBank::~CFontBank()
{
}
