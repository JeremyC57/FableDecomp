# B_SH_DSHOW_CTORS: 19 rows, the CHAR and WCHAR overloads of the DirectShow base classes change places

Account B link-first kit (B6), strong copies, wave 2. Built at 60702875d4. Gated at 13bd6bbc87. No header edit.

**Problem.** Retail holds both overloads of CUnknown, CBasePin, CDynamicOutputPin and CBaseAllocator. The two CUnknown homes are right, but every caller edited here binds them the wrong way round, and the callers'
own names have narrow and wide swapped too.

**Fix.**

| CHAR overload | WCHAR overload |
|---|---|
| 0x00CACB80 CUnknown(LPCSTR, IUnknown*), no edit | 0x00CACC80 CUnknown(LPCWSTR, IUnknown*), no edit |
| 0x00CAB370 CBasePin | 0x00CAC070 CBasePin |
| 0x00CAB770 CDynamicOutputPin | 0x00CAC300 CDynamicOutputPin |
| 0x00CABAE0 CBaseAllocator | 0x00CAC570 CBaseAllocator |
| | 0x00CAC830 CBaseFilter, 0x00CAC9D0 CMemAllocator::CreateInstance, 0x00CAF230 CDeferredCommand |

- Only pointer types of a parameter that is passed on change, so no byte moves.
- The eight unwind funclets 0x01216F40 0x01216F48 0x01216FA0 0x01216FA8 0x01217080 0x01217088 0x012170C0 0x012170C8 carry their parent's name as self and follow it. Their files gain a Leaf line, and four of them named the wrong parent in a comment. Their own
  block and its FuncInfo are equal under the new names (LEAFEQ.tsv, `logs/funclets.txt`).
- Two rows of other groups: 0x005FD1D0 calls GetAllLeafThings<CThingMarker, ...> 0x00617780 and vector<C2DCoordI>::_M_insert_overflow 0x00618550 by their own names; 0x008A80F0 CGameScriptInterface::
  GetFollowingEntityList takes const CScriptThing& and vector<CScriptThing>&, and calls std::__find 0x008AB5D0 and vector<CScriptThing>::push_back 0x008ADF90 by their own names.

**Names.**
- The vendor library strmbase of the DirectX SDK, Summer 2004, is the source. In combase.obj the narrow CUnknown constructor stands before _GetInterface and the wide one after it; retail has 0x00CACB80, 0x00CACBE0,
  0x00CACC80. In amfilter.obj ReleaseBuffer follows the CHAR overload of CBaseAllocator and Alloc the WCHAR one; retail has 0x00CABB70 after 0x00CABAE0 and 0x00CAC640 after 0x00CAC570.
- 0x00CAC9D0 and 0x00CAF230 use TCHAR in the vendor source, and landed 0x00CA61D0 already calls 0x00CAC830 by the wide name.
- GetFollowingEntityList has these parameters in Ego_r.pdb and FableWin.pdb.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). Copies of other landed homes: `logs/HOMECMP.txt`.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x008A8AF0 0x008ADBA0 0x008ADC30.

**Left.**
- `rebuild/oracles/vendor_signatures.tsv` has two low-confidence lines with the overloads swapped, 0x00CAB770 and 0x00CAC300: the masked bytes cannot tell the overloads apart. They need a hand edit.
- 0x00CAC260 calls 0x00CAC070 as an invented CEntryBase. It is CBaseInputPin's constructor; it goes with its caller 0x00CA4F40.
- 0x005FE830 calls 0x005FD1D0 through a made-up free function.
- 0x008A80F0 keeps its row-local CThing, CThingVector and one-slot CGameScriptInterface.

**Moves.** EXPECTED_MOVES.tsv (11).

## Landing
- Queue subject: `land: 19 rows put the CHAR and WCHAR overloads of the DirectShow base classes the right way round, 11 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_DSHOW_CTORS): CBasePin, CDynamicOutputPin, CBaseAllocator and CBaseFilter take the vendor's parameter types and call the right CUnknown overload; eight unwind funclets follow their parents' names. Leaves unchanged, no header edit. Built at 60702875d4.`
