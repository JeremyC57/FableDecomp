// CSimVoicesDef::CSimVoicesDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CSimVoicesDef vtable, then the members' constructors
// Leaf: ??0CSimVoicesDef@@QAE@XZ
// Retail: Fable.exe @ 0x00455E72. Identity: the vtable it stores, 0x012337BC, is RTTI .?AVCSimVoicesDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CSimVoicesDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model; CSimVoice::CSimVoice 0x00455E39 (??0CSimVoice@@QAE@XZ) on Entry.
// Layout: Ego_r.pdb CSimVoicesDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). No engine header models CSimVoicesDef, so it is declared here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CPersistContext;
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CSIMVOICE_CTOR
#include "engine/CSimVoice.h"
#pragma optimize("s",on)

class CSimVoicesDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSimVoicesDef();                                   // 0x00455E72
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    CSimVoice Entry;
};

CSimVoicesDef::CSimVoicesDef()
{
}
