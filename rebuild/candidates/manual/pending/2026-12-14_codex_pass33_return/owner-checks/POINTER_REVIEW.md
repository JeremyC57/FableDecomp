# Pointer names and linkage in Pass 33

Use REPLACEMENTS.tsv to go from an old spelling to a matched source
directory, each replacement field, the associated target proposal and
its evidence files. Each entry corresponds to one historical caller,
target and spelling. Several fields can share a spelling. An exact
FableWin PUBLIC32 hit confirms the name, not the retail address.
For STLport specializations, compare the types and the live callers.
The debug library can use different templates. PENDING_CALLERS.tsv and
JOINT_CALLERS.tsv remain separate. Apply no blanket namespace edits.

## Screen effects and carrying

Apply 006A3130 and 006A3180 together with the existing 006A3950
specializations. For 006A31D0 and 006A3220 the corresponding caller is
006A3A70. In both groups the caller already emits the right STLport
template. The old helper used a namespace local to that address. Use
the common CIntelligentPointer<CThing>, including its real pointer
record and destructor slot. Each helper has four corrected operands.
BINDINGS.tsv also records the old and new function names. See PROOF.md
and CALLER.tsv under each respell directory. All four tests pass 4096
ranges individually and in both link orders. Each integrated run checks
seven executable bodies, 15 fields and two vtable slots. The selected
helper changes object when the order changes. Its rebound digest stays
the same.

## Creature trigger removal

Apply 0074A1E0, 0074CE40, 0074CEE0 and 0074D3E0 as a group, with the
two default-off STLport changes in 0074A1E0/PATCHES.json included in the
merged header set. The generator's vector holds intelligent pointers to
CThingCreatureBase. Do not use the const CThing specialization from
007379D0 here. Both searches have a 249-byte body. The owner and the
callers distinguish their types. FableWin confirms the member, table
and base pointer names listed in each PROOF.md. The range helpers use
the native STLport caller declarations.

0074A1E0 and 0074D3E0 keep their own names. They replace unequal helper
copies. The local 0074A1E0 build saves the end iterator before setting
the handle. This retains the comparison order and the 115-byte primary.
The generator test covers all 11 selected functions, 39 resolved fields
and two destructor slots per order. The four drivers each pass 4096 cases
alone and in both orders. PHYSICAL.tsv, FIELDS.tsv and SLOTS.tsv record
which object supplied each body or slot.

Both groups use 00A01B10 from rows/007e0f20/respell and 00A01B50 from
respell. Include those proposals in the same review. The two other
base members at 00A01B90 and 00A01C10 are unchanged stock owners.
These checks do not certify every historical caller or a full game link.

## Dialogue and minimap placement copies

006E4BD0 uses NSpeechGainManager::CActiveDialogueInfo. 0082C5E0 uses
CMiniMapDisplay::CMarkerInfo. The former holds a mutable CThing handle
and the latter holds a const CThing handle. The two vtables select
004A9710 and 0048A4F0 respectively. Both tests cover 4096 element
copies and 512 null destinations, with live, empty and expired records.
Each also passed with the real owners in both orders. Both spellings
come from the shared STLport template and the actual element types.
The exact PDB symbols for the base methods and tables are listed in
the two PROOF.md files. Neither placement helper has a recorded incoming
edge in the frozen ledger. Keep this distinction when reviewing names.

## Targeting filters

00804020 identifies both STLport remove_copy_if specializations. Use
the shared class declarations and the same anonymous predicate types.
The separate source tests and both optimized link orders each pass
10,752 ranges per helper. The optimized tests use the shared getter
and stock setter. See each PROOF.md for fixture boundaries and evidence.

### 00807b70 Enemy predicate

The old N00807b70 types hide CThing and the CTCEnemy static
member. At +49 this loop calls 0076D2F0 between four getter calls and
the setter. The 167-byte result instantiates CTargetPointIsNotEnemyOfThing
from TargetingPlayerSupport.h. Tests cover null, expired, dead, hostile
and friendly records. AreThingsEnemies is a fixture in both link orders.

### 00809d60 Shop stock in field of view

N00809d60 hid the two-argument filter and the global component types.
The 213-byte instance calls the target-point overload at 006A7380, then
tests for TCI_STOCK_ITEM and calls the const Components.LowerBound at
004365B0. The shop test precedes the Stealable flag. The selected
60-byte LowerBound is exact. The field-of-view overload and GetShopTC
are fixtures. Tests cover points ahead and behind, absent components,
missing shops and both states of the flag.

## Two pointer filters

These replacements remove the address-derived local namespaces N00737ad0
and N0080df90 and use the shared CIntelligentPointer and STLport headers.
The base getter returns CBaseObject* even for the const CThing case.
Conversion belongs in the template. The setter accepts CBaseObject*.
BINDINGS.tsv records the old and new spellings, including the destructor
in the predicate case. Neither proposal changes the packet headers.

See [00737ad0](../respell/00737ad0/PROOF.md) and [0080df90](../respell/0080df90/PROOF.md) for the caller evidence, inline decisions and two-order checks.

## Solid-list and search callers

Apply 00770e80, 007379d0, 00737ad0, 00738d70 and 00737d50 together
with the 0074cee0 type correction. The 00770e80 proof records four
renamed references and the 007379d0 proof distinguishes the two search
instantiations. The former 00738d70 object could supply a 35-byte
shallow copy even though its own erase code was correct. Both choices
now supply the matching 60-byte assignment loop. See the separate
PROOF.md files for the link and runtime evidence.

## Const CThing vector growth and removal

007352d0 and 007ffdb0 now use the 007379d0 search. The latter also
uses 00737ad0 and 00737d50. Their link checks cover 12 bodies with
53 fields and 10 bodies with 38 fields per order respectively. Include
007398b0, 00739550, 00737750 and 007377a0 as a group. The protected
overflow member and both range algorithms now use the shared STLport
templates. The 00739550 evidence explains the frozen 007377a0 warning
and the copy-constructor choice. Each directory has a separate PROOF.md.

## Camera scan

The 00877d20 vector call and 0069b790 caller now use the full camera
headers and the same 00738d70 erase identity. See their PROOF.md files
for FableWin names, offsets and two-order evidence.
