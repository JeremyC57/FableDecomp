// CSoundBankLH::CSoundBankLH(CSoundManagerLH* manager) -- a bank of this manager, not open yet
// Leaf: ??0CSoundBankLH@@QAE@PAVCSoundManagerLH@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BAC0, 47 bytes, thiscall `ret 4`. Callee: CBaseClassNonCopyable() 0x0099A2F0.
// Name: the constructor of the class whose table it stores (0x0129C9DC, RTTI .?AVCSoundBankLH@@). Its callers 0x00A3E430 and 0x0042E17C pass the sound manager.
// Shape: the constructor of CASoundBank (PSymbolMap = null) is expanded. BackendBank is cleared before the table store, Resource and Atmos after it.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#define FABLE_RETAIL_CASOUNDBANK_CTOR
#include "engine/CSoundBankLH.h"

CSoundBankLH::CSoundBankLH(CSoundManagerLH* manager)
    : Manager(manager), BackendBank(0)
{
    Atmos = false;
}
