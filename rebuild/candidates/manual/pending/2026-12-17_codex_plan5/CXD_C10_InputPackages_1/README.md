# CXD_C10_InputPackages_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240

Eleven proposals passed decisions_check.py --pending against 260 ledger lines. No edits, no header claims, no tracker moves. Seventeen unresolved records are listed separately. P1 owns input caller 009f5d70. P2 owns queue caller 009fc410. Keep their bindings paired with the homes.

## Input manager

CInputEvent and CInputEventPackage have 52-byte and 48-byte retail strides respectively. At 009f6fe0 the insertion path uses 009f69b0 to copy the package. Its overflow path copies two ranges around the insertion point and destroys the old storage. The two append names agree in both PDBs. A VC7.1 probe on the branch STLport declarations confirmed the protected growth member and both fastcall range specializations.

## Other identities

- The CCodeSectionManager singleton pointer is 013caa68. The retail store of the section loading flag is at +0x28. The three map objects occupy 12 bytes each in retail, versus 16 in Ego_r. This accounts for the entire displacement difference from the debug store at +0x34. LongNameToHandle gives the exact map iterator type.
- The environment texture constructor calls 009f3220 before initializing a CSurface. The 15 bytes agree with Ego_r 00b46f20. CTexture has its own longer method. Update the two-dimensional argument and result types at the caller together.
- The two placement copies use the graphic data bank list and profile child vector types already bound by neighboring retail rows. Their VC7.1 spellings preserve the class and struct distinction.
- The queue body walks CResourceList and tests the global load abort flag. The other debug ProcessLoadingQueue owners have separate entry points. Caller 009fc410 uses an allocator stand-in at the moment and must be reconciled with P2.

The reference scan found no typed caller for the retained LEFT list operations. The apparent pointer to 009f0900 is part of a repeating packed sequence, so it does not establish an owner.

## Additional address references

- 009f0140  `?SetEnableSectionLoading@CCodeSectionManager@@QAEX_N@Z`  
  pdb. 004138c0 supplies the singleton at 013caa68. CCodeSectionManager.h puts SectionLoadingEnabled at +28. Ego_r 00b42310 matches nine of ten bytes, differing only in the offset +34 after three larger debug maps.
- 009f0e30  `?erase@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@2@@Z`  
  std. 009f03b0 at 009f0472 removes the long name. CCodeSectionManager.h LongNameToHandle is map<CCharString,unsigned long>. It destroys the string after unlinking. Sibling descriptor map erase 009f0e80. VC7.1 STLport probe.
- 009f6c00  `??$__uninitialized_copy@PAVCInputEventPackage@@PAV1@@std@@YIPAVCInputEventPackage@@PAV1@00ABU__false_type@0@@Z`  
  std. Two mutable package ranges in 009f6ed0, at 009f6f2a and 009f6f77. 48-byte stride, nontrivial copy, fastcall and false tag. VC7.1 STLport probe.
- 009f6d50  `?push_back@?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAEXABVCInputEvent@@@Z`  
  pdb. 52-byte stride. Growth helper 009f6ac0 has a typed CInputEvent binding from 009f5600. Matched vector specialization in both PDBs at 00b4a670, 030d12c0.
- 009f6e00  `??$__destroy_aux@PAVCInputEventPackage@@@std@@YIXPAVCInputEventPackage@@0ABU__false_type@0@@Z`  
  std. Typed package destructor range from 009f5c80 and 009f6ed0. The latter explicitly binds CInputEventPackage pointers and the false tag. VC7.1 STLport probe.
- 009f6ed0  `?_M_insert_overflow@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@IAEXPAVCInputEventPackage@@ABV3@ABU__false_type@2@I_N@Z`  
  std. Growth from 009f6fe0 at 009f7012, both nontrivial package copy ranges flank a placement copy at 009f69b0. Retail CInputEventPackage.h and input manager bindings. VC7.1 STLport probe.
- 009f8780  `??$_Construct@VCGraphicDataBankInfo@CGraphicBankManager@@V12@@std@@YIXPAVCGraphicDataBankInfo@CGraphicBankManager@@ABV12@@Z`  
  std. CGraphicBankManager.h GraphicDataBanks list. The placement copy moves 44 bytes of initialization, copies CCharString at +2c and increments the count at +34. The typed node factory at 009f8860 fixes the nested class. VC7.1 STLport probe.
- 009f9a90  `??$_Construct@UCProfileTreeEntry@CProfileManager@@U12@@std@@YIXPAUCProfileTreeEntry@CProfileManager@@ABU12@@Z`  
  std. Placement copy invokes 009f9450 then the typed vector<CProfileManager::CProfileTreeEntry*> copy at 009f9930 for the +4c field. The list insert at 009f9ba0 confirms the nested struct. VC7.1 STLport probe.
- 009fc250  `?ProcessLoadingQueue@CResourceList@@QAEX_NN@Z`  
  pdb. Ego_r 00b6c190 and FableWin 03178190. The owner manages the resource queue under the abort flag 01396c5c. Caller 009fc410 and ret 0c match the bool and double time limit.
