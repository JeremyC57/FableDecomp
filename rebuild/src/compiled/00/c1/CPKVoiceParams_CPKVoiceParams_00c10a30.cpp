// CPKVoiceParams::CPKVoiceParams() -- constructor of the 0x50-byte libpk voice play-parameter record: message-list owner, zero words, two 1.0f scales (volume, pitch), an empty event record, zero tail
// Leaf: ??0CPKVoiceParams@@QAE@XZ
// History, Vendor naming wave V1 (superseded by advisor kit r10: the row now calls 0x00C20390 as ??0CSoundPosition@@QAE@XZ and 0x00C203A0 as ??0CSoundPlayParameterOverride@@QAE@XZ): 0x00C20390 ??0SEventRecord@@QAE@XZ (was ??0CNavigationLayer@@QAE@XZ); 0x00C203A0 ??0CMessageListOwner_00c203a0@@QAE@XZ (was ??0CMessageListOwner@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10A30, length 57 bytes. No vtable.
// Naming (naming wave 21, DECISIONS_W20_RESOLVED / chunk 687): CPKVoiceParams, the record CAmbientEvent::Trigger 0x00C61D10, CAmbientTrigger::Play
//   0x00C62530, CAmbientChannel::Update 0x00C621B0 and the sound loop's Update 0x00C37840 build on the stack and hand to CSoundEventManager::Play
//   0x00C13140 (sound, 0, &params); its setters are 0x00C20480 / 0x00C204A0 / 0x00C20420. Was landed as SNavigationRequest (the manifest label
//   "CScriptModuleBase::CScriptModuleBase" is propagated from an unrelated body). Descriptive (libpk, no PDB); member names kept.
// Callees: CSoundPlayParameterOverride::CSoundPlayParameterOverride @ 0x00C203A0 (on +0), CSoundPosition::CSoundPosition
// @ 0x00C20390 (on +0x30) -- both landed (0x00C203A0, 0x00C20390), out of line.
// Advisor kit r10: ported onto the shared libpk/CPKVoiceParams.h (FIELDS_P50) in the nf86 / nf88 pick-any form: the header's inline
//   constructor (the body 0x00C266E0 expands) is the definition, and the scaffolding helper below makes this object emit it as a pick-any
//   COMDAT like every includer (0x00C266E0, 0x00C44AB0, and the local models of 0x00C37840 / 0x00C621B0 / 0x00C62530), instead of the
//   strong definition that clashed with them (LNK2005). The row-local CPKVoiceParams / CMessageListOwner_00c203a0 / SEventRecord models
//   are gone.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#include "libpk/CPKVoiceParams.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the header's inline constructor (a returned temporary), so this
// object emits CPKVoiceParams::CPKVoiceParams as a pick-any COMDAT. Unreferenced and internal to this TU.
CPKVoiceParams ReferenceVoiceParamsConstructor()
{
    return CPKVoiceParams();
}
}
