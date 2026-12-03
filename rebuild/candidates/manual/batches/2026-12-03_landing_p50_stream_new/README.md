# park50 continuation landing (2026-12-03): new row 0x00C12E50 CSoundEventManager::PlayEvent and its two unwind funclets

Hand-back: `pending/2026-12-03_park50_continuation/STREAM/NEW/` (porter P50STREAM). Lands on top of its two co-row units, `pooled`
(0de86cdfe0) and `load` (5ef8ed92ae), whose header spellings it binds.

## Rows

- NEW 0x00C12E50 `?PlayEvent@CSoundEventManager@@UAEHAAVCBank@LHA@@IIABVCEventPlayOptions@3@@Z` (741 bytes, /EHsc): slot 14 (+0x38) of
  the libpk engine table 0x012B2748; the method and signature are the LHA::CEngine::PlayEvent overload at vftable offset 56 in both
  Ego_r.pdb and FableWin.pdb, the class is the libpk light descriptive CSoundEventManager (descriptive, basis style).
- NEW funclets 0x012117A5 (8 bytes) and 0x012117AD (21 bytes), catalog `_global::Unwind@<addr>`: each row includes the parent's source.
- Headers (add-only): libpk CSoundEventList / CSoundEventSet / CSoundEventGroup / CSoundEventManager / CStreamSoundBank behind
  `FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT`, and the new engine/LHA_CBank.h (Ego_r LF_CLASS `VCBank@LHA@@` vftable). The porter showed
  the 27 landed includers OBJ EQUAL with and without the opt-in.
- Coordinator confirms RT-1 (the owner-decided `CHandleBasedMemoryPool_012b4098` callee spellings). Every other callee spelling is a
  landed one; DEBT.tsv lists the pre-existing splits it reuses. NAME_FIXES.tsv holds two header-only notes (unbound declarations).

## Gates

Landed through vland.py --land (NEW-row route). Parent: RELOCATION_MATCH non-strict and strict at HEAD 5ef8ed92ae. Funclets graded in their
landing form (the include of the landed parent): RELOCATION_MATCH non-strict and strict. Recheck of all three from the tree after landing:
RELOCATION_MATCH (logs/recheck.log). Tracker: exactly 00c12e50 None -> agree_descriptive, 012117a5 / 012117ad None -> agree_std; 0 new or
wider splits. Purity genuine (rows and test). Porter's pk_all: no copies, no NEQ; definer link adds exactly the new self.
