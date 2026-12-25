// CVtable_012b4f74::CVtable_012b4f74() -- base CVtable_012b5860() called, this class's vtable, then an embedded seven-dword record at +0x10 and the word at +0x2c cleared
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C3B0, length 46 bytes.
// Leaf: ??0CSalBufferBase@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b4f74@@QAE@XZ.
// Callees: CVtable_012b5860::CVtable_012b5860() @ 0x00C3C590 (landed: base 0x00C4CF20, vtable 0x012B5860, +0xc cleared).
// The manifest label "CShopItemDef::CShopItemDef" is propagated (CShopItemDef's own constructor is 0x004D405A with
// vtable 0x0123B644); vtable 0x012B4F74 has no RTTI, so the class is named by its vtable like the landed base.
// Shape: the vtable store, `xor eax,eax`, the record addressed once (`lea ecx,[esi+10h]`) and its seven words
// zeroed through ecx by its inline constructor's 28-byte memset (expanded into dword stores through the
// destination register; member-wise initialisers fold the offsets into esi), then +0x2c through esi (an initialiser after the member).
#include <string.h>
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

CSalBufferBase::CSalBufferBase()
{
    memset(&m_Desc, 0, sizeof(m_Desc));
    m_ffStatus = 0;
}
