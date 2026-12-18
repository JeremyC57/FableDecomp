# CXD_D12_PlayerObjects_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

Eleven proposals across sixteen records. Five remain unresolved. The tracker inputs match 4618c31b, with 14 standin and two split_unknown. The final pending check passed against 1,365 ledger lines and kit reservation passed. All eleven proposals demangle with llvm-undname. No source edits, builds, header claims or measured moves.

## State lookup and prior decision

The initial map::find candidate for 0042b402 failed ONE_ADDRESS. A separate body at 0042b6dc already has the public map spelling bound from 0041e6d3. Preserve that home. The distinguishing evidence is the non-const and const pair of GetState methods at 0052ceb0 and 0052cee0. CXD_C11_TreeIterators_1 identifies 0052d6b0 as the const _Rb_tree::find and 0042b402 as its non-const twin.

The non-const caller at 0052ceb0 uses the +24h States member with the tree header, node count and comparator fields directly in its local CStateMap model. It tests the returned iterator against the header and takes the mapped CUIState address. GetCurrentState at 0052cf10 has another direct call at 0052cf23 beyond the recorded alias. The body at 0042b402 calls 0042a82b, the typed _M_find, and wraps the returned node. That is the iterator construction in stlport/fable_map.h line 616. The public map lookup at line 1186 forwards to the tree. The two optimized wrappers have identical instruction sequences, so the layer assignment depends on the existing 0041e6d3 binding and the paired GetState evidence. Confirm with P3 before proof. No change to P3's 0042b6dc.

## Player and startup records

CPlayer is assigned to C. The 004496b0 predicate uses both frozen-control enumerators and matches the FableWin name. For its mode list, 00488020 binds the node release at 0044b970. The outer list destructor at 0044ba10 jumps directly there. The first sentinel constructor precedes the base destructor and the second precedes the outer destructor. Both take an allocator reference under STLport. Preserve the two layers and verify these constructor associations before applying.

The 0043c3f0 comment calls its member a narrow string. The target 0099aed0 constructs CWideString and 0043c400 jumps to the matching destructor, consistent with CWParsedItem. The +8 member at 0044a570 instead calls 0099e4b0, consistent with CPlayerSave. The three false stores at 0041a780 match the CInputManagerInit layout and the inlined initialization in 00403b10. These layout-based constructors have no direct typed callers.

## Controller and ownership

The two controller adjustors reuse the existing 0042992b proposal from CXD_C10_GameAndEngineMethods_1. Retail tables 0122fd3c and 0122fd34 select the four-byte and 24-byte adjustments. Keep the secondary deleting entry spellings aligned with the prior COk and CYesNo work. The 32-byte Ego_d adjustment belongs to a different layout.

The 38-address reservation scan includes P2 at 0122dc6c and P3 at 0042a82b, 0042b6dc, 0099aed0 and 0099e4b0. Caller 0041e6d3 is shared by A and C. The 00404860 constructor uses P2's table as RTTI evidence only. Refresh reservations and the tracker, obtain the class-owner and producer decisions and reconcile callers before proof.

## Additional address references

- 0042982f  `??_ECControllerDisconnect@NUISystem@@W3AEPAXI@Z`  
  one-pdb:Ego_d. Ego_d PUB32 has this exact adjustor. Slot 0122fd3c subtracts four and reaches the 0042992b deleting wrapper from the 0122fd64 primary table.
- 00429837  `??_ECControllerDisconnect@NUISystem@@WBI@AEPAXI@Z`  
  compiler. Slot 0122fd34 subtracts 24 before jumping to the same 0042992b deleting wrapper. Retail uses the 24-byte displacement versus 32 in Ego_d WCA@. Same thunk pair as 0042984f and 00429857.
- 0044b950  `??0?$_List_base@W4EPlayerMode@@V?$allocator@W4EPlayerMode@@@std@@@std@@QAE@ABV?$allocator@W4EPlayerMode@@@1@@Z`  
  std. First 12-byte sentinel constructor immediately precedes 0044b970, the list-base destructor for CPlayer::PlayerModes. Its second copy at 0044b9f0 immediately precedes the forwarding list destructor.
- 0044b9f0  `??0?$list@W4EPlayerMode@@V?$allocator@W4EPlayerMode@@@std@@@std@@QAE@ABV?$allocator@W4EPlayerMode@@@1@@Z`  
  std. Second 12-byte sentinel constructor immediately precedes the 0044ba10 list destructor that jumps to 0044b970. The outer list constructor takes the allocator by const reference in STLport and returns with ret 4.
