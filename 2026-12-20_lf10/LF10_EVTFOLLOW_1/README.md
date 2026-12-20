# LF10_EVTFOLLOW_1: Two event-posting rows move onto the shared NEntityEvents derived-event headers, so their event vtables and deleting destructors equal the homes

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF10_EVTFOLLOW_1.tsv`, `logs/edits.patch`). Built at 56a5b716bf. Gated at 56a5b716bf: `KIT_LF10_EVTFOLLOW_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x005BE028 `?OnItemAdded@CTCInventoryBase@NInventory@@MAEXJ_N0@Z` (was `??_7CEventReceivedItemInInventory@NEntityEvents@@6B@`), 0x0087CB10 `?FrameUpdate@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ` (was `??_7CEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@6B@`).

**Headers.** None changed. Both rows take the shared derived-event headers of 5fe717beb6 (engine/NEntityEvents_CEventReceivedItemInInventory.h, engine/NEntityEvents_CEventAttackedWithFlourishWithoutHittingAnything.h) on the canonical CEventBase of engine/NEntityEvents_CEventCreatureCharging.h.

**Rows (model moves, self unchanged).** 0x005BE028 (NInventory::CTCInventoryBase::OnItemAdded) modelled the event on a local __declspec(novtable) CEventBase with a placeholder virtual (v00); 0x0087CB10 (CCreatureAction_InterruptableMidAttackAutoTurn::FrameUpdate) on a local CEventBase with a placeholder virtual and a made-up member name (Data). Their ??_7 copies (one slot) differed from retail's five-slot tables 0x01253C8C / 0x01277874. Both now take the shared class headers (follow-up of LF10_EVTBASE_1, ordered by the coordinator). The leaves are leafeq-equal; the ??_G / ??_7 copies each object emits, and its ??_7CEventBase@NEntityEvents@@6B@ / ??_GCEventBase@NEntityEvents@@ copies, are comdat_cmp IDENTICAL to the homes (0x005C0754 / 0x0087DD70 / 0x0124F2C4 / 0x0057A502): identical-copy edits (advisor LF6_ISALIVE_1).
**Row device.** 0x005BE028 is a size-mode unit: it restates optimize("s", on) after the canonical header, whose region ends with optimize("", on), commented "Fidelity: row device, not retail" (kit LF2_CHARGING_1 precedent).
**Not in this kit.** 0x008D3AF0 (MsgOnMoralityChanged) defines no event symbols (references only). 0x008D4D90 (GetEvent<Flourish>) belongs to the CTCEntityEvents::GetEvent family: its self has a made-up CTCEntityEventsMethods class scope, a later family kit.
**Ownership.** link_first ownership; LF10.

**Link items cleared (2).** two differing ??_7 copies (??_7CEventReceivedItemInInventory@NEntityEvents@@6B@, ??_7CEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@6B@) and their placeholder virtual spellings leave the link; the copies now equal the homes.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Two event-posting rows move onto the shared NEntityEvents derived-event headers, so their event vtables and deleting destructors equal the homes, 2 rows, 0 tracker moves (LF3 kit LF10_EVTFOLLOW_1)`
- Body: `Two event-posting rows (CTCInventoryBase::OnItemAdded, the interruptable mid-attack FrameUpdate) take the shared derived-event headers instead of local placeholder models, so the event vtables and deleting destructors they emit equal the homes. Built at 56a5b716bf: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
