# CXD_D12_Subtitles_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

Five decisions in the 0049 band, all standin. Pending check passed against 1107 ledger lines. Kit reservation passed. No source changes, header claims, builds or measured moves.

## Subtitle containers

CSubtitleRenderer::CEmbeddedHighlight has a single nontrivial member, CWideString Text at +0. Ego_r TPI bd5f gives 14h bytes, FableWin ba33 gives 18h. The call at 0049378c targets the established wide string constructor 0099aed0. This corrects the old narrow string comment. FableWin 01a6ddcb supplies the default constructor name. The typed copy and assignment at 00493617 and 004936ec are held by P2. C owns CSubtitleRenderer.

Both forwarding bodies take first and last in ECX and EDX, pass the destination, the address of an empty tag and a null distance pointer, then pop two words. That is the __false_type path of std::__copy_ptrs in stlport/fable_containers.h. Typed calls at 00493e2c and 004940ac identify the two __copy destinations. Coordinate 004936ba and 00493a5a with P3.

## World helpers

The CPersistContextWriteSection default constructor appears at FableWin 01b3cfc0. The debug executable clears +8 after constructing its string. FableWin TPI 23d0 gives an eight-byte CCharString and a0db gives a twelve-byte section. Ego_r 27dc gives a four-byte string and a492 gives an eight-byte section, Name at +0 and StartPosition at +4. This matches retail and the established StartSection and EndSection methods at 009bab60 and 009babf0. Both string constructor contacts are P3.

The static CWorld camera command has the same decorated name at Ego_r 004a7970 and FableWin 01b52750. Preserve protected access and the const vector parameter with C, the CWorld owner. Refresh reservations and tracker before any source work.

## Additional address references

- 004939aa  `??$__copy_ptrs@PAVCEmbeddedGraphic@CSubtitleRenderer@@PAV12@@std@@YIPAVCEmbeddedGraphic@CSubtitleRenderer@@PAV12@00ABU__false_type@0@@Z`  
  std. At 004939b6 passes an empty iterator tag and null distance pointer to 004936ba. Caller 00493e2c identifies the CEmbeddedGraphic specialization of __copy. The wrapper is the __false_type path in stlport/fable_containers.h.
- 00493c58  `??$__copy_ptrs@PAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@@std@@YIPAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@00ABU__false_type@0@@Z`  
  std. At 00493c64 passes the same tag and null distance pointer to 00493a5a. The 004940ac binder and the element assignment at 004936ec identify CEmbeddedHighlight.
- 0049cfe0  `??0CPersistContextWriteSection@@QAE@XZ`  
  one-pdb:FableWin. FableWin 01b3cfc0. Default construction of Name followed by zeroing StartPosition. The release offsets +0 and +4 agree with Ego_r TPI a492 and the section model at 009bab60.
- 0049ed30  `?ConsoleSetFreeCameraPos@CWorld@@KIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z`  
  pdb. Ego_r 004a7970 and FableWin 01b52750. The protected static fastcall member reads three consecutive CGenericVar::ValFloat fields and moves the main player's free camera.
