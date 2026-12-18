# CXD_D9_PKCQueues_1

Base: 716b4e2d86bd5c8c8e98cf4e3ef815a87dbf52e5

The pending checker accepted 13 decisions. The 5 associated unwind records inherit their parent spellings. The tracker confirmed each one remained open. These names are descriptive. Each new spelling requires the basis in DECISIONS.tsv at integration. No PDB or RTTI name was found.

The mailbox header has an untyped reader model. These template decisions require a shared port together with the typed reader and decoder queue declarations. Coordinate with the existing AudioStreams and reader work before editing any of their call sites. Reconcile the two CRACBuffer accessors through their common 00c3bf30 caller.

The retail frame queue table at 012b80c8 has 00c49f10 and 00c49e30 in slots 0 and 1. The request queue at 012b8364 has 00c4beb0 and 00c4bb20 in those positions. The proposed Put and Take signatures follow the actual queue bodies. Some local caller models still describe a Pop output argument or a Push return value. Preserve the leaf calling convention during the port. The existing SFileRequest destructor spelling receives a descriptive basis only.

## Decisions

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c1aea0 | `??1?$PKCStaticQueue@USFileRequest@@@@QAE@XZ` | File requests use this static queue. Its destructor already matches the 00c1b2a0 binding. Keep the name and document it as descriptive. |
| 00c48db0 | `??1?$PKCStaticQueue@USDecoderMessage@@@@QAE@XZ` | The constructor uses SDecoderMessage lifetime functions 00c48f30 and 00c48740. Keep the existing template self and reconcile 00c48220 and 00c485e0. |
| 00c49af0 | `??1?$PKCStaticQueue@PAVCCodaFrame@@@@QAE@XZ` | The constructor binding at 00c49820 takes the capacity of a CCodaFrame pointer queue. The destructor restores 012b80c8. Slot 0 at 00c49f10 returns one pointer. Slot 1 at 00c49e30 stores one pointer from the reference. |
| 00c49e30 | `?Put@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEXABQAVCCodaFrame@@@Z` | The constructor binding at 00c49820 takes the capacity of a CCodaFrame pointer queue. The destructor restores 012b80c8. Slot 0 at 00c49f10 returns one pointer. Slot 1 at 00c49e30 stores one pointer from the reference. |
| 00c49f10 | `?Take@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEPAVCCodaFrame@@XZ` | The constructor binding at 00c49820 takes the capacity of a CCodaFrame pointer queue. The destructor restores 012b80c8. Slot 0 at 00c49f10 returns one pointer. Slot 1 at 00c49e30 stores one pointer from the reference. |
| 00c4aa30 | `?GetSize@PKCBufferedReader@@QAEKXZ` | Keep the size accessor called by 00c89c10. Reconcile the forwarding symbol in 00c3aa30. |
| 00c4bab0 | `??1?$PKCMailbox@USReadRequest@@@@QAE@XZ` | The reader constructs PKCStaticQueue<SReadRequest> at +0x34 and its mailbox at +0x48. The destructor releases the semaphore at +0x1c and critical section at +0. |
| 00c4bb00 | `??1?$PKCStaticQueue@USReadRequest@@@@QAE@XZ` | The reader constructs PKCStaticQueue<SReadRequest> at +0x34 and its mailbox at +0x48. Its destructor restores 012b8364 and deletes the underlying request array. |
| 00c4bb20 | `?Put@?$PKCStaticQueue@USReadRequest@@@@UAEXABUSReadRequest@@@Z` | The reader constructs PKCStaticQueue<SReadRequest> at +0x34 and its mailbox at +0x48. Slot 1 of 012b8364 appends the referenced one-word request. |
| 00c4bc20 | `??0?$PKCMailbox@USReadRequest@@@@QAE@PAV?$PKCQueue@USReadRequest@@@@J@Z` | The reader constructs PKCStaticQueue<SReadRequest> at +0x34 and its mailbox at +0x48. The read mailbox stores its queue at +0x18 and constructs the semaphore at +0x1c. |
| 00c4bf80 | `?OldestIndex@?$PKCStaticQueue@USReadRequest@@@@QAEHXZ` | The reader constructs PKCStaticQueue<SReadRequest> at +0x34 and its mailbox at +0x48. The slot 0 method at 00c4beb0 computes the oldest index through this helper. The 00c48f20 decoder queue supplies its sibling name. |
| 00c4c010 | `?GetHeadPadding@CRACBuffer@@QAEKXZ` | The landed caller binds GetHeadPadding as an unsigned long method. This accessor reads the word at +0x10. |
| 00c4c020 | `?GetSize@CRACBuffer@@QAEKXZ` | The landed caller binds GetSize as an unsigned long method. This accessor reads the word at +4. |

## Unwind associations

| Parent | Unwind |
| --- | --- |
| 00c49e30 | 01215c30 |
| 00c49f10 | 01215c50 |
| 00c4bab0 | 01215cb0 |
| 00c4bb20 | 01215e50 |
| 00c4bc20 | 01215e70 |

Six existing names also label unwind rows, causing ONE_ADDRESS failures. The request return type and its unwind are unresolved. LEFT.tsv lists all eight exclusions.

These are decisions only. No header, source or gate results accompany this folder.
