// CPersistContext::TransferMap<bool, EOpinionReactionType>(map<EOpinionReactionType, bool>& map) -- unnamed binary-only map transfer: CRC check, then the binary map reader (Mode 2) or writer (Mode 3)
// Leaf: ??$TransferMap@_NW4EOpinionReactionType@@@CPersistContext@@QAEXAAV?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045DEE9, 53 bytes, `ret 4`; ecx = the context, one pushed map address; no frame.
// Identity (V = bool, K = EOpinionReactionType): COpinionReactionMaskDef +0x3C = Ego_r ReactionEnabled; COpinionSourceDef +0x50 = Ego_r ReactionFlag (map<EOpinionReactionType,bool>).
//   Ego_r.pdb / FableWin.pdb name the named form ??$TransferMap@_NW4EOpinionReactionType@@@CPersistContext@@QAEXPBDAAV?$map@... for this map, and
//   both stream helpers this row calls: GFSerialiseMapBinaryOut<bool,EOpinionReactionType,less> 0x0045DF1E (mode 3, the save stream) and
//   GFSerialiseMapBinaryIn<bool,EOpinionReactionType,less> 0x0045DF5E (mode 2, the load stream), __fastcall (stream ecx, map edx). The one-argument
//   parameter list is the established descriptive spelling of the unnamed retail-only transfer family (engine/CPersistContext.h
//   `TransferMap(map&)`, the sibling of the landed `Transfer(T&)` rows 0x00431020 / 0x00431143): no PDB carries it (descriptive, NOTES).
// Body: CheckCRC("") (0x00404500, the pooled empty literal 0x0122D70E), then the Mode switch (`dec;dec;je / dec;jne`).
// Pick-any form (agent DEF15, 2026-12-06; GOTCHAS 2026-11-20 nf135): the instance comes from the shared one-argument body
//   (engine/CPersistContext.h FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY) by an explicit instantiation, a pick-any COMDAT, so it links beside
//   the /O2 includer COpinionReactionManagerDef::Transfer 0x00679740 that inlines the same body (that object also emits this instance, byte- and
//   relocation-identical under its trailing size-mode pragma: symeq). The old strong explicit specialization collided with it (LNK2005).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY
#include "engine/CPersistContext.h"
#include "engine/EOpinionReactionType.h"

template void CPersistContext::TransferMap<bool, EOpinionReactionType>(std::map<EOpinionReactionType, bool, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, bool> > >& map);
