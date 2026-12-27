#ifndef FABLE_LIBPK_PKCCUSTOMDRIVERS_H
#define FABLE_LIBPK_PKCCUSTOMDRIVERS_H
#include "rebuild_abi.h"
#include "engine/LHA_CCustomDrivers.h"
#ifdef FABLE_RETAIL_BANK_CLASS                 // opt-in (kit C_BANK_CLASS_1): the bank by its one name; the old one goes with C_BANK_CLASS_2
class CStreamSoundBank; typedef CStreamSoundBank CScriptHost;
#else
class CScriptHost;
#endif

// libpk's implementation of the LHA custom-driver interface (vftable 0x012B2AB0: Add16BitDriver 0x00C16310, RemoveDriver 0x00C164B0).
// The interface LHA::CCustomDrivers and its two override signatures are PDB-backed (Ego_r @STRUCT CCustomDrivers; FableWin LHA type records).
// The implementing class has no name in any PDB set, no RTTI (libpk has none), and none in the GameCODA 2.10 SDK, FSE, Aeon's ports or the
// Anniversary data (libpk is TLC-only there). Best-guess name in libpk's own prefix style (its assert strings name ten `PKC<Name>` files:
// PKCAutoDelete.h, PKCFrallocStatic.h, PKCMailbox.h, ...): rebuild/oracles/descriptive_names.tsv, basis style (was the placeholder
// CVtable012b2ab0, and CHelper_00c09380 / CSteeringHelper6C in its two binders).
// Members: the sound system that owns it (CSoundSystem passes `this`) at +4 and the 0xA4-byte script host (0x00C0EDF0) built from it at +8.
struct PKCCustomDrivers : public LHA::CCustomDrivers {
    virtual LHA::CDriver* Add16BitDriver(void*, const LHA::C16BitDescriptor&, const LHA::CResourceOptions&);   // slot 0, 0x00C16310
    virtual int RemoveDriver(LHA::CDriver*);                                                                 // slot 1, 0x00C164B0
    PKCCustomDrivers(void* source);                                                                          // 0x00C165A0
    ~PKCCustomDrivers();                                                                                     // 0x00C16580
    void* m_pSource;
    CScriptHost* m_pHelper;
};
FABLE_STATIC_ASSERT_AT(22, sizeof(PKCCustomDrivers)==12);
#endif
