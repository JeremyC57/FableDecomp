# CXD_D8_BankBase_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

Fourteen decisions across eight split_unknown and six standin records. Pending check passed against 977 ledger lines. Kit reservation passed. The full scan covers 21 addresses and finds the parked D4 wrapper 00c0f4b0. No source edits, header claims, builds or measured moves.

## Interface evidence

Retail 012b1a64 has fourteen pure slots and a deleting destructor at +38h. Its concrete counterpart at 012b1e24 implements LHA::CSystem in libpk/CSoundSystemOwner.h. FableWin 70b63 with fields 70b62 and Ego_r 62c37 with fields 62c36 agree on the public virtual destructor and offset. The body at 00c09770 is reached through 01210b7e and restores the abstract table.

Retail 012b221c has six pure slots followed by the deleting destructor at +18h. The CScriptHost counterpart at 012b25a8 implements LHA::CBank. The constructor cleanup 01211105 reaches 00c0e580. Both FableWin 70c59 with fields 70c58 and Ego_r 62d2d with fields 62d2c give 0012h for ~CBank and 0112h for the compiler deleting slot, identifying protected virtual access. The current engine/LHA_CBank.h declares the destructor public. Coordinate that access correction with all header users before attempting these symbols. The scalar deleting bodies test flag bit zero and call operator delete. The proposed ABI follows the actual retail bodies.

## Driver lookup and bank lifecycle

The slot 2 implementation 00c0eb70 validates the public unsigned index under the audio lock. Its helper at 00c0ea70 takes the unsigned long of the existing Fetch declaration and visits the list at +50h. The visitor table 012b2240 selects 00c0efe0, which compares the running count to the requested index and stores the match at +ch. The caller consumes this as LHA::CDriver*. The parked deleting wrapper calls 00c0f000, which restores the abstract 012b2238 visitor table. Preserve the EventScripts CDriverIndexVisitor name and coordinate the CDriverVisitor base declaration. The private names and interface bindings are proposals. No exact PDB or RTTI symbols found for these bodies. Insufficient naming evidence for proven private spellings.

The FABLE_RETAIL_SOUND_BANK_API_PASS33 branch of libpk/CScriptHost.h declares GetAlignment, Lock and Unlock. The 00c08d40 caller uses all three around the file load. The latter pair switches both lists between tree and array through PKCTRList slots 6 and 5. Recheck the prior g14 pick-any failure with BankFactory before integrating its binders.

Coordinate the host lifetime with ScriptHost and BankLists and the visitor with EventScripts. Keep the current CSoundSystem destructor and dependent unwind symbols. The three T destructors need coordinator disposition across 175 homes. Recheck tracker, reservations and pending decisions after the dependencies land.

## Additional address references

- 00c09780  `??_GCSystem@LHA@@UAEPAXI@Z`  
  compiler. Slot 14 of 012b1a64 restores the interface and conditionally deletes this. Both PDB field lists give public virtual access.
- 00c0e590  `??_GCBank@LHA@@MAEPAXI@Z`  
  compiler. Slot 6 of 012b221c restores the interface and conditionally frees this. Both PDB records show protected access for the deleting destructor.
- 00c0e5c0  `?Unlock@CScriptHost@@QAEXXZ`  
  one-source:libpk/CScriptHost.h and 00c08d40. After OpenBankFile, the bank restores the lists at +50h then +60h to array form through slot 5. The shared bank API calls this Unlock.
- 00c0e5e0  `?Lock@CScriptHost@@QAEXXZ`  
  one-source:libpk/CScriptHost.h and 00c08d40. Before OpenBankFile, the bank switches the lists at +60h then +50h to tree form through slot 6. The shared bank API calls this Lock.
- 00c0e6e0  `?GetAlignment@CScriptHost@@QBEKXZ`  
  one-source:libpk/CScriptHost.h and 00c08ec7. Queries slot 2 of the pointer at +4, or returns one for null. The bank factory rounds the request size up to this multiple.
- 00c0f010  `??_GCDriverVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b2238 restores the same table and frees this when the low flag is set. The sole pure slot is the driver callback.
