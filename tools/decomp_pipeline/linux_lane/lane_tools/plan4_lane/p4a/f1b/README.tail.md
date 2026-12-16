
### Binders and owners (17, no self change; their callee declarations and calls follow the new spellings)
- 0x004189C2 Run and 0x00418B7A ~CMainGameComponent (Shutdown, protected: same class); 0x004197B3 (`??_GCMainGameComponent`, a thin row of
  0x00418B7A: no text change, owner for the include gate, LEAFEQ under the Shutdown map).
- 0x00703590 CThingObject::DrawPreparePrimitivesForRendering (GetCarriedPositionInfo: const, references); 0x0072ED10 OnActionUse
  (OnActionUseMain: private, same class; passes `*house`); 0x00830DD0 InitialiseMovementSpeeds (RandomiseMovementSpeed: protected, same
  class; float&); 0x007ED2C0 GiveBeer::OnActionUse (Drink ctor, references); 0x008C55B0 ScorpionCharge::FinishAction (ScorpionChargeStrike
  ctor, references); 0x008E9950 UpdateWeaponState (SetChangeOfWeapon: private, same class).
- 0x009387C0 MoveToSeatAndSitDown (same class) and 0x0090FDB0 CAIStateGroup_MinionSitAtSchool::Update (MoveToSeat: protected; MinionSitAtSchool
  derives from CAIStateGroup_UsesSeat). 0x0090FDB0 includes the shared engine/EMovementType.h and spells its two movement values
  AI_MOVEMENT_RUNNING (5) / AI_MOVEMENT_WALKING (3) instead of the old `long` literals.
- 0x0098F350 CThreadedFile::AddObject (passes `*this`); 0x00A2F2D0 C3DMeshStats::LoadBinary (passes `in`).
- 0x009D5440 OnFileReadBegin and 0x009D5B60 WaitUntilFinished (SetupBuffer, private: same class); 0x009D5970 (a row itself) calls SetupBuffer
  from CBankFileAsyncEntry; 0x009D6060 BeginReadData and 0x009D6100 BeginReadDataAutoAlloc (SetupRead, private: same class; pass `*data.GetPtr()`).
- 0x00944470 (the CAIFilter_ShouldStillBeWorkingInWarehouse ctor) emits the class vftable whose slot 0 is 0x009444E0: its local model's
  `operator()` becomes const, so the slot names the new self.
- Binders come from the census pairs (every pair whose target is a row address), not reloc_bindings.tsv.
- **Friend line (PDB access proof, the P4A_C7A precedent):** `CBankFileAsyncData::SetupBuffer` is private in both PDBs (`AAE`) and retail
  CBankFileAsyncEntry::SetupRead 0x009D5970 (another class) calls it, so the row's and 0x009D5970's CBankFileAsyncData models declare
  `friend class CBankFileAsyncEntry;`. Every other private / protected callee here is called from its own or a derived class.
- **Model notes:** adding `virtual` gives a row-local model a vptr: where the model spelled it as a `void* __vftable` word that word goes
  (0x006C0810); 0x006E0470's lead pad shrinks 0x1C -> 0x18. 0x00662850 returns `CDefPointer<const CMaterialDef>` by value through the shared
  engine/CDefPointer.h (the class return travels as the hidden pointer: same `ret 4` bytes); 0x006116C0 returns the callee's component.
  Unused `long` / `int` parameters that the PDBs spell `bool` are unnamed bools (same bytes).

## Table, descriptive, T3
- **TABLE_CHANGES: 13 `replace` lines**, each the binder-witnessed line of a respelt self, old spelling -> the PDB spelling (same target,
  same witness). Step 3: 0 misses, multi-target 44 -> 44. Step 3c: 1021 -> 1021.
- **RESIDUAL_OK: 12 lines.** Step 3b's text census finds each old `Class::member` in sources and tests outside the kit; for every one the
  compiled census of step 3d finds 0 landed objects that define or reference the old symbol, and the text hits are comments, other overloads
  (copy constructors, the 0x007055D0 GetCarriedPositionInfo overload, the 0x008D0250 two-argument ctor) or standalone behaviour tests
  (include no row source, link no row object). Each line names its files.
- **DESCRIPTIVE: 1 add**, 0x00A10720 `?WordWrap_TokenizeW@@YIHPBGPAPAG@Z`, basis `best-evidence:pdb-name-wchar-mangling` (the 0x00A5FAC0
  precedent; R6b: the basis cites the PDB name, no insufficient-evidence note). The row's catalog flags carry no `/Zc:wchar_t`, so the PDB's
  `_W` cannot be built; the result letter is the PDB's `H` (int). The tracker counts it agree_descriptive.
- **T3_ADD: 13 lines** (below). T3 lines fixed: none (no T3 line names a respelt self's old spelling; nf290 names 0x009387C0, whose self
  already has its PDB spelling since S2_STX: a strike candidate for the coordinator, not edited here).

## Scope: the 35 F1 signature rows (plus 0x00A10720 and 0x00948D40)
| kind | screened | passed | failed (measured) | dropped before the gate (T3) |
|---|---:|---:|---:|---:|
| F1 signature / binder rows of `c7/f1sel_info.tsv` | 34 | 22 | 6 | 6 |
| F1 `_W` hint 0x00A10720 (catalog-flag check: no /Zc:wchar_t) | 1 | 1 | 0 | 0 |
| F1 conflict 0x00948D40 (`B!`) | 1 | - | - | identity T3 line |

The brief's 35th row is 0x00802420 (const `GetTargetedPos` calling the non-const CTCBase::GetTargetedThing), left out since F1A: its callee's
spelling would change (no cascade).

Measured failures (lane probe or gate, one T3 line each): 0x0055D4D0 (vptr padded to 8 by a double member: NEQ), 0x007234C0 (`long` flags
compile `sar`, retail `shr`: NEQ), 0x007327B0 (engine/CTCBase.h's default branch has no vptr: NEQ), 0x00965F30 (CThingObject is not a
CThing in engine/CThingObject.h's default branch: C2440). Gate run 1 measured two more as cascades and dropped them: 0x00723570 (its base
call's table line at 0x006AF700 has a second landed binder 0x00759900: step 3d ORPHAN) and 0x008CFF60 (the landed 0x008D4740 already defines
the private ctor strongly). Dropped before probing: 0x008BFA60 / 0x008BFAC0 / 0x008BFB20 (the PDB `0` back-reference makes the second
parameter CThingCreatureBase&: binder and base ctor models change), 0x00A91180 / 0x00A92740 (const parameter, non-const callee), 0x005D9430
(template CDefPointer return with a same-TU stand-in).
