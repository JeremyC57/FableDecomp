# Advisor work kit r16: the seven CSalOpenAL inline owners in the pick-any form (RULINGS A4.2 / g52 HEAD_DUPLICATES, 2026-12-15)

g52 found seven `CSalOpenAL` header inlines that landed audio rows emit as pick-any COMDATs, while one landed owner row defines each of them
strongly: a link-level duplicate (R-LNK2005-HEADER / R3). This kit moves the seven owners onto the header's in-class bodies, in the nf86 / nf88
form. Owner and includers then emit the same COMDAT. Staged and gated, nothing landed. Gated by `land_check.sh` on origin/FullDecomp 63a1aa02fa
(no local base). The last line of a passing run is `ADV_R16_GATES_PASS`. In-place kit: 7 owners. No table change, no rename, no catalog edit.

## Owners
| address | symbol (unchanged self) | was (strong, opt-in) | now (header inline under) |
|---|---|---|---|
| 0x00C57550 | `?SourceI@CSalOpenAL@@QAEXIHH@Z` | `CSALOPENAL_SOURCEI_OUTOFLINE` | CALCPARAMS_PASS31 body |
| 0x00C575A0 | `?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z` | `CSALOPENAL_SOURCE_OUTOFLINE` | SOURCE_INLINES body |
| 0x00C57640 | `?SourceStop@CSalOpenAL@@QAEXI@Z` | `CSALOPENAL_SOURCE_STOP` declaration | + `SOURCESTOP_INLINE` |
| 0x00C4D960 | `?GetError@CSalOpenAL@@QAEHXZ` | `CSALOPENAL_GETERROR_OUTOFLINE` | CODA_OPENAL_BUFFER_PASS26 body |
| 0x00C72510 | `?SourceF@CSalOpenAL@@QAEXIHM@Z` | `CSALOPENAL_SOURCE_PARAMS` declaration | PLAYQUEUE_PASS31 body (0x00C880A0's opt-in set) |
| 0x00C73380 | `?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z` | `CSALOPENAL_EAX3SETSOURCE_OUTOFLINE` | DIMENSION_PARAMS_PASS31 + `EAX3SETSOURCE_SOURCE_FIRST` (0x00C880A0's set) |
| 0x00C4D740 | `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z` | class-body declaration + row definition | DIMENSION_PARAMS_PASS31 inline (0x00C880A0's set) |

- Each row keeps its comments and its `// Leaf:` line, and adds an owner-port note. A scaffolding helper in an anonymous namespace returns
  the member's address (`// Fidelity: scaffolding, not retail`, never called), so the object emits the member's pick-any COMDAT.
- These are non-virtual members, so taking the address gives the function itself, not a vcall thunk.
- The bytes are unchanged: all seven are RELOCATION_MATCH, test PASS under strict headers and strict leaf. The tests are standalone models
  and are unchanged.

## Definer census (`logs/DEFINER_CENSUS.tsv`)
The 95 landed rows whose source names `CSalOpenAL` were compiled with catalog flags. 46 of them define a symbol that the new owner objects
define (`OWNER_DEFINERS.txt`). HEAD emitters of the seven (from that compile):
- SourceI: 6
- GetSourceI: 6
- SourceStop: 2
- GetError: 12
- SourceF: 3
- EAX3SetSource: 2
- ALGetProcAddress: 2

That matches g52's HEAD_DUPLICATES.tsv.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 7 / 7 RELOCATION_MATCH, test PASS |
| pk_all | 0 gained NEQ (EQ 3, NOADDR 12) |
| vtgate2 | no owner object defines a vftable |
| real VC7.1 link (7b, full link logs) | the 7 new owners + 46 definers: 14 LNK2005 symbols, none of the seven. HEAD's 7 owners + the same definers: 21, all seven among them. 0 gained, 7 removed (the g52 debt closes) |
| tracker | 0 moves |

## Also in this kit
`FINDINGS.tsv`: the run's findings and the items left open (r10 to r16), including item 7c (not attempted, reason given).

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r16. Independent of the other kits. No reloc_bindings.tsv change.
