# B_STRONG_31B: two Option S units: four rows that callers copied strongly become thin rows of the caller's file, eight other callers bind their real spelling, and the sound event manager plays the class that the lookup returns

Account B link-first kit (B7, strong-copy rows; the second half of B_STRONG_31). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_31B.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at d9be0fb1ba, on one throwaway commit that held only the new header libpk/CObjectMap.h and the `/EHsc` flag of 0x00C19680 (the builder reads both from a commit; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `CATALOG_EDITS.tsv` carries the flag). After the build two landings changed other lines of libpk/CSoundEventManager.h: NE3_EVENT_UPDATE_1 (e869a51e31) and 22db5046ea (the opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS for 0x00C1C110). The staged header is the landed text of 22db5046ea with this kit's four hunks, applied without fuzz; pre-checks, tests and gate ran on it, and UpdatePlaybacks with its guard stands there as landed. All 72 landed rows that name this header were compiled with the landed text and with the staged one: 69 objects are equal, 0x00C12000 and 0x00C12040 of the first landing among them; the other three are the edited rows 0x00C131C0, 0x00C13310 and 0x00C133D0. 0x00C1C110, which uses the new opt-in through libpk/CSoundSystemOwner.h, was compiled both ways too: equal. Gated at a58c279725.

**Problem.** Two landed rows define a strong same-file body of a callee whose home is a separate landed row, or a stand-in for it. A link gets two definitions, or keeps the stand-in and never reaches the home. The body cannot simply be removed: with the callee only declared, each owner no longer matches.

**Form.** Option S: the owner file holds the bodies; each home becomes a thin row (its comments, a full `// Leaf:`, one include of the owner). No `inline`, no pick-any change: every home stays strong.

| Unit | Owner | Thin rows | Other rows edited (respell of the callee only) |
|---|---|---|---|
| GETALLITEMS | 0x005BF77D | 0x005BF03C, 0x005BF2C6, 0x005BF482 | none |
| OBJECTMAP | 0x00C196A0 | 0x00C19680 | 0x00C19CB0 0x00C19D20 0x00C19D90 (GetScope); 0x00C19B70 0x00C19C10 0x00C19AD0 0x00C199A0 0x00C11AC0 (Find); 0x00C133D0 0x00C131C0 0x00C13310 (see Event manager) |

**GETALLITEMS.** At HEAD 0x005BF77D `GetResurrectionItemInInventory` calls its own strong body of `GetAllItems` over a local vector type, not 0x005BF482; and 0x005BF2C6 and 0x005BF03C define made-up names, so 0x005BF482 and 0x0059CF49 bind names that no object defines.
With `GetAllItems` only declared the owner has 324 bytes, retail 334: VC7.1 must see that the local vector does not escape. So each function that takes the vector is visible and out of line, down to push_back 0x005947B6 and _M_insert_overflow 0x0059400C. The functions are 177 to 180 of tc_inventory_base.obj in Ego_r.pdb.

**New header.** libpk/CObjectMap.h: the class CObjectMap (its two methods, two offsets) that 0x00C196A0 defines and nine rows of the kit use, so no row models it anew. The key is `LHA::CET` (engine/LHA_CET.h, both PDBs): 0x00C196A0 reads NumType +4, NumId +8, TextId +0xc and Bank +0x10, and `LHA::CEngine::FindEvent` 0x00C11AC0 passes its CET on.
New local models in 0x00C196A0: CItemDispatcher, CNamedSet, CObjectMapOwner and SScopeRecord (the part of a bank read here). No header has the last two; the first two have one, see Left. They replace the address-named models of the same file and spell the landed callees 0x00C10140, 0x00C101D0 and 0x00C10120.

**Event manager.** libpk/CSoundEventManager.h had its own models of the same map, key and entry (`CObjectMap_00c196a0`, `SObjectKey_00c196a0`, `CObject_00c196a0`, macro `FABLE_RETAIL_EVENT_LIST_PLAY_PASS33`). It now includes libpk/CObjectMap.h; the entry, with the same six slots, is the class CNamedEntry that `Find` returns, and both `PlaySoundList` overloads take it. The number of lines stays the same, so no FABLE_STATIC_ASSERT name moves.
- 0x00C131C0 and 0x00C13310 only change the parameter type.
- 0x00C133D0 was a method of a made-up class `CTCHeroExperience_00c133d0` with casts around a made-up map class. It is `CSoundEventManager::PlayEvent(const LHA::CET&, const LHA::CEventPlayOptions&)`: slot 16 of the class table 0x012B2748, counted in Fable.exe; the landed neighbours 0x00C12E50 (slot 14), 0x00C12D50 (slot 15) and 0x00C11AC0 (slot 17, FindEvent) fix the count. `LHA::CEngine` has this PlayEvent in slot 16 in the type records of Ego_r.pdb and FableWin.pdb. It now calls `Owner->EventMap->Find(event)` without a cast.
- The funclet rows 0x012117D4, 0x012117E6 and 0x012117F8 include these three; their comment, `// Leaf:` and self line follow the parent's name. SELF_MULTI_OK.tsv allows the symbol they share with the parent, as in B_LOGICERROR_1.
- Seven more landed rows read the changed part of the header: 0x00C12D50 0x00C21F20 0x00C222B0 0x00C29EC0 0x00C29EE0 0x00C29F70 and the funclet 0x01211793. Their sources are not edited; their whole objects are equal to HEAD's (step 7c), apart from the numbers of `$L` and `$T` labels.

**Shared header.** stlport/fable_containers.h: one add-only opt-in, `FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER`, off by default, only for 0x005BF77D. Account A agreed to it on these conditions, all met:
- Below the present last line of the header, so no line number moves (it has its own once-guard).
- An explicit specialization of one instance, `__uninitialized_fill_n<pair<long, long>*, unsigned int, pair<long, long> >`, with a guard for the two wrong uses: without `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`, and together with one of the three opt-ins that give the function another form (`FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL`, `FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29`, `FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27`). cl 13.10 hangs on a plain `#error` under Wine, so under `_MSC_VER` the guard is an array type whose size is an undeclared identifier that names the macros; every other compiler gets `#error` with the same text. Tried on 0x005BF77D with cl 13.10: each of the four wrong uses stops with one error C2065 that names the macros; with and without the guard lines the object is the same.
- `#pragma optimize("", on)` restores the command line's mode after it; the row sets its size mode after the include.
- The comment names 0x00513A80 as the owner of the bytes and 0x005BF77D as the user.
- No other landed row changes: the header equivalence step lists only kit rows, and no other row defines the macro.

A second opt-in of the same header comes along for the next kit of the weapon trail lists, so that the header is checked once: `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY`, add-only, off by default, no user in this kit. It declares `~_List_base` only and leaves the constructor inline; its users will be 0x00770990 and 0x00770D60, which match with it. The two `#if` lines that name every form of that destructor name it too. It adds five lines above `__stl_throw_out_of_range`, whose `abort()` keeps its line through `#line 2409`; no static assert stands below.

Why the first one is needed: retail keeps the /O2 body of that instance, 0x00513A80, 40 bytes. The size unit of 0x005BF77D makes 35 bytes of the same text, and `_M_insert_overflow` in the same object calls that copy. Tried before:
- the existing opt-in that declares both `__uninitialized_copy` and `__uninitialized_fill_n` only: `_M_insert_overflow` has 182 bytes, retail 181;
- `__uninitialized_fill_n` alone declared only: 181 bytes, but the tag stands at another stack byte (`lea eax,[ebp+17h]`, retail 1Bh);
- `#pragma optimize("y", off)` at the end of the file: 38 bytes, and other copies change;
- `_M_insert_overflow` declared only: the owner itself has 324 bytes;
- no landed row emits the 35-byte copy, so a PK_DEBT line does not fit.

## Evidence that owner and thin rows come from one retail object

GETALLITEMS: proven by both PDBs (tc_inventory_base.obj, module 261 in Ego_r.pdb, 260 in FableWin.pdb). The other one is likely, not proven, because libpk has no PDB:

| Unit | Hidden body -> owner | Address run | So |
|---|---|---|---|
| OBJECTMAP | 190 v 186 | 0x00C19680, 0x00C196A0 (adjacent) | one source file likely, not proven |

`logs/PARENTS.txt` lists every strong function of each owner's object at HEAD and in the kit, with its landed row. In the kit no owner has a strong copy of a landed row outside its unit.

## Copies

`logs/PA.txt` compares each thin row's HEAD home with the owner's kit object: identical, except that 0x005BF03C and 0x005BF2C6 have the same bytes and one new callee name each. `logs/ALLCOPIES.txt`: the copies of landed homes are all IDENTICAL.
HEAD's copy of `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` 0x0040F020 in 0x005BF77D had 61 bytes, retail 60; the existing opt-in `FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER` makes it equal. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Home changes.** None: every home was strong and stays strong.

## Names

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005BF03C | CItem_Methods::GetItemThings | NInventory::CItem::GetItemThings | Ego_r.pdb 0x006225D9 + FableWin.pdb 0x0236006F |
| 0x005BF2C6 | CCategory_Methods::GetAllItemsInCategory | NInventory::CCategory::GetAllItemsInCategory | Ego_r.pdb 0x006225FD + FableWin.pdb 0x02363D71 |
| 0x00C19680 | CObjectMap::GetScope(SScopeRecord*) | CObjectMap::GetScope(LHA::CBank*) | descriptive; the parameter is the CBank* member of LHA::CET |
| 0x00C196A0 | CObjectMap_00c196a0::Find | CObjectMap::Find(const LHA::CET&) | descriptive. No PDB has a libpk name; the class is the one the landed home 0x00C19680 spells |
| 0x00C133D0 | CTCHeroExperience_00c133d0::ResolveSuitEntry | CSoundEventManager::PlayEvent(const LHA::CET&, const LHA::CEventPlayOptions&) | slot 16, see Event manager; the class name is descriptive |
| 0x00C131C0, 0x00C13310 | CSoundEventManager::PlaySoundList(CObject_00c196a0*, ...) | the same with CNamedEntry* | descriptive; the type is the class 0x00C196A0 returns |

The eight OBJECTMAP callers keep their own address-named classes; only the callee is respelt, through a cast. 0x005BF77D keeps its local CThing and interface models and loses its local inventory, item and vector models.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Other funclet rows.** 0x01212100 includes the owner 0x00C196A0. It is not staged; its funclet bytes do not change.

**Catalog.** CATALOG_EDITS.tsv: 0x00C19680 gets its owner's `/EHsc`. It now compiles the owner's file, and without the flag its object would hold a second, different copy of the owner's function.

**Left.** **0x00C196A0 has local classes `CItemDispatcher` and `CNamedSet`, although libpk/CItem.h and libpk/CBankProcessor.h have them.** At HEAD the same code stood in this file under address names (`CScope_00c196a0`); the kit gives it the real names. The cure is tried: on both shared headers, without its local CString, CItemDispatcher and CNamedSet, the row is RELOCATION_MATCH, with one add-only opt-in in libpk/CBankProcessor.h that declares `CNamedSet::FindByHash` 0x00C10120. It follows at once in B_SUBEVENT_1.
The unit of 0x00C2E8D0 (IsSubEventName 0x00C2ECD0 and the caller 0x00C2E960): the unwinding rows 0x01213C2C and 0x01213C3E, which include 0x00C2E8D0 and 0x00C2E960, call 0x00C2EBA0 in retail, while their object names `CString::~CString`, 0x00C0BA40. HEAD has the same fault. The three rows follow in their own kit once that callee has its real name. 0x00C21F20 still has the old names in a comment; that row is on account A's list.

**Tests.** Unchanged (`logs/kit_tests.log`).

**EXPECTED_MOVES (18).**
- split_unknown to agree_pdb: 0x005BF03C.
- split_fixable to agree_pdb: 0x005BF2C6, 0x005BF482.
- split_unknown to agree_unverified: 0x00C10120, 0x00C10140.
- standin to agree_descriptive: 0x00C131C0, 0x00C13310, 0x00C133D0.
- split_unknown to agree_descriptive: 0x00C19680, 0x00C196A0.
- standin to agree_std: 0x012117D4, 0x012117E6, 0x012117F8, 0x01212100.
- - to agree_unverified: 0x012117DC, 0x012117EE, 0x01211800, 0x01212108.
Nothing gets worse.

## Landing

- Queue subject: land: B_STRONG_31B, GetResurrectionItemInInventory calls the real GetAllItems 0x005BF482, a libpk callee becomes a thin row of the caller's file, and the sound event manager's PlayEvent and PlaySoundList use the class the lookup returns, 20 rows
- Body: 20 rows edited and 7 that read a changed header with equal objects, four thin homes, five names corrected, two add-only opt-ins in stlport/fable_containers.h (one without a user yet), one catalog flag. New header libpk/CObjectMap.h; libpk/CSoundEventManager.h uses it. Gated alone, because of the headers. After B_LINKREPAIR_2, which edits stlport/fable_containers.h too.
