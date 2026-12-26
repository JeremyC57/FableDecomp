// CSoundEmitter::CSoundEmitter(CInstanceRegistry* owner, CEmitterSource* source, long id, long handle, float gain, const CSoundPosition* position, bool sendGain, bool sendPosition) -- an emitter that adds itself to the three lists that find it
// Leaf: ??0CSoundEmitter@@QAE@PAVCInstanceRegistry@@PAUCEmitterSource@@JJMPBUCSoundPosition@@_N3@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37C90, 263 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0COpinionState_00c37c90@@QAE@PAUCOwner_00c37c90@@PAX111PBUSBounds_00c37c90@@_N3@Z.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEmitter.h"
#include "libpk/CResourceRegistry.h"

CSoundEmitter::CSoundEmitter(CInstanceRegistry* owner, CEmitterSource* source, long id, long handle, float gain, const CSoundPosition* position, bool sendGain, bool sendPosition)
    : m_pOwner(owner), m_key(source, handle), m_gain(gain), m_position(*position), m_positionDirty(false), m_entries(0), m_id(id), m_flags((sendGain ? 1 : 0) | (sendPosition ? 2 : 0))
{
    m_pOwner->m_bySource.Add(this);
    GetSoundControls(m_pOwner->m_pSystem).Add(this);
    m_pOwner->m_byKey.Add(this);
    SyncVoice3D();
    CreateEntriesForSource();
}
