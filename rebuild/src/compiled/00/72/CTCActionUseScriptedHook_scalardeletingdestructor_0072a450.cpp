// CTCActionUseScriptedHook::`scalar deleting destructor'(unsigned int) -- its vtable, the global-TC removal, ~AnimationName / ~SoundName, ~PCameraTrack / ~PEntranceConnectedTo, ~CTCBase, free for flag bit 0
// Leaf: ??_GCTCActionUseScriptedHook@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe 0x0072A450, 75 bytes; CTCActionUseScriptedHook vtable 0x0126664C slot 0 (rtti-vtables.tsv).
// The manifest label "CThingTrackNode::`vector_deleting_destructor'" is propagated.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0 (the destructor body), CCharString::~CCharString 0x0099EAE0
// (+0x44, +0x40), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (+0x38, +0x20), CTCBase::~CTCBase
// 0x00686830, operator delete 0x00BFE9BC.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table. The file of the constructor 0x00729A90 stores the table and defines the destructor, which the compiler expands here; that file is included with no code of its own.
#include "../src/compiled/00/72/CTCActionUseScriptedHook_CTCActionUseScriptedHook_00729a90.cpp"
