# CXD_C8_BankQueries_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 6 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c133d0 (g12). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.

**Changed proposals**

- 00c131c0. The current target differs from the previous g12 leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c13310. The current target differs from the previous g12 leaf. The method changes from PlaySoundList to PlayItem. The supporting evidence is listed below. Recheck all callers before implementation.

## Original review

Seven decisions and three dependent unwind records. The tracker reports six split_unknown and four standin. Pending check passed against 1009 ledger lines and the kit reservation check passed. The 15-address scan found one parked D4 wrapper at 00c08790. No source edits, header claims, builds or measured moves.

## Query identity

The local CSampleQueryLH record is LHA::CET. FableWin 70c10 with fields 70c0f and Ego_r 62ce4 with fields 62ce3 agree on the 14h-byte object, NumType at +4, NumId at +8, TextId at +ch, Bank at +10h and public virtual destructor in slot zero. Retail 012b1a54 has one deleting slot at 00c08790. The following word is 10h. Both live constructor bodies install this table, and 00c08780 restores it.

The numeric overload at 00c08750 is FableWin 70c04 with argument list 70c03 and Ego_r 62cd8 with 62cd7. The types are LHA::CBank*, LHA::CET::ETypes and unsigned int. The enum is 70bff and 62cd3. Text overload 00c08720 is FableWin 70c06 with 70c05 and Ego_r 62cda with 62cd9. The second argument is const char* via 110d and 1358, respectively. These TPI records identify the types and signatures. The exact decorated bodies are absent from the tracker PDB symbol sets.

CSoundBankLH::GetSampleInfo at 00a0b790 and IsSoundEventValid at 00a0ba40 are relocation witnesses. The source scan adds GetSampleValue at 00a0b850 and GetSampleLength at 00a0b900 with the same old declarations and calls. Preserve the four agree_descriptive owners. None of these four is claimed by a scanned pending kit. Coordinate the old query declaration in libpk/CSoundSystem.h and all its header users with the bank and audio producers before any source changes. Keep the shared T destructor pending disposition across 175 homes.

## Playback path

The public signature follows slot 16 of 012b2748 in libpk/CSoundEventManager.h. This also resolves the conflicting older long-return CSampleQueryLH declaration in libpk/CSoundSystem.h. The system trigger lookup at +68h returns a CItem. Its slot 5 is GetTable in libpk/CItem.h. The private helpers retain long returns. 00c13310 builds CPKVoiceParams from the public options and 00c131c0 starts each valid driver. The shared StartEvent declaration takes a const CPKVoiceParams pointer. No PDB or RTTI names found for these private helpers. Insufficient naming evidence for proven helper spellings.

The earlier g12 reachable pick-any failure still blocks all three manager bodies. The new evidence joins both key constructors to the exact PlayEvent overload and resolves the trigger lookup and voice parameters. Require fresh proof of every emitted copy with BankLists 00c196a0, EventTriggers, PooledResources 00c27c10, 00c29ec0 and 00c29f70, and SoundPlayers 00c21f20. That allocator previously split at g30 when its 00c131c0 binder remained stale. Keep the TriggerRefs disposition on 00c12cd0 and 00c12940. Recheck tracker, pending decisions and reservations after coordination.

## Additional address references

- 00c133d0  `?PlayEvent@CSoundEventManager@@UAEHABVCET@LHA@@ABVCEventPlayOptions@3@@Z`  
  one-source:libpk/CSoundEventManager.h slot 16. 012b2748 slot 16 resolves a CET through the event triggers at system +68h via 00c196a0. It returns -1 for a miss or forwards the item and options to 00c13310.
