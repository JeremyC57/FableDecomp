# E4_INVSTAT_1: land: 22 rows call the cached inventory definitions by their original names (E4_INVSTAT_1)

Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** `CTCInventoryItem` keeps the last definition it looked up in two static variables. The landed rows call the one at 0x013B8C18 `s_CachedItemDef` (public, a descriptive name). Both PDBs have it: `CTCInventoryItem::MostRecentInventoryItemDef`, private. The one at 0x013B8C14 has its right name (`MostRecentThingDef`) in the member functions; only its exit destructor still used `s_CachedThingDef`.

**Change.** 22 rows:
- 18 member functions read or write the variable by its PDB name now.
- 2 exit destructors (0x01229030 0x01229060) define the variable by its PDB name.
- 2 initializers (0x0121AE20 0x0121AE30) defined an empty class made for one address; each is a thin row that includes the exit destructor's text now.

**Proof.** Ego_r.pdb and FableWin.pdb both have the two private statics, with these types, and `dynamic initializer` / `dynamic atexit destructor` lines for both in tc_inventory_item.obj. `CacheDef` (0x005D94B0) stores the thing definition at 0x013B8C14 and the item definition at 0x013B8C18; the types fit the names.

## Per line
| row | name at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x005D9320 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D94B0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D95C0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9630 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D96A0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D96F0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9710 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9730 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9790 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D97B0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D97D0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D99B0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D99D0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D99F0 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9B30 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9B50 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9B70 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x005D9C60 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |
| 0x01229030 | `public: static CDefPointer<CThingBaseDef const> CTCInventoryItem::s_CachedThingDef` | `private: static CDefPointer<CThingBaseDef const> CTCInventoryItem::MostRecentThingDef` | 0x013B8C14 |
| 0x01229060 | `public: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::s_CachedItemDef` | `private: static CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 0x013B8C18 |

## Per address: which rows still have another name after this kit?
Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.

| address | name | rows that still have another name |
|---|---|---|

The other addresses of the table have no other name left.

**Shared header.** `CTCInventoryItem.h`: under `FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF` the public member `s_CachedItemDef` is gone; `MostRecentInventoryItemDef`, which stood under another switch, is declared private there for all. No row outside this kit uses the old member.

**Descriptive name.** The line of 0x013B8C18 in `descriptive_names.tsv` goes: the name is proven.

**Copy in 0x0121AE30.** The thin row writes the same unused copy of `~CDefPointer<const CInventoryItemDef>` that 0x01229060 writes at HEAD already. It differs from the home 0x004D998F (a size-optimised body). It is booked with a PK_DEBT line and a `// Pick-any:` note. I tried the shared `CDefPointer.h` and a size-optimised copy: the exit destructor needs another form of `Release` than the home, so both cannot come from one definition.

**Tests.** Nine tests have their own small model of the class and still say `s_CachedItemDef` in it. They link no row, so they stay as they are.

## Landing
- Queue subject: `land: 22 rows call the cached inventory definitions by their original names (E4_INVSTAT_1)`
- Body: `The two static variables of CTCInventoryItem have the names and the access of the PDBs. No function byte changes.`
