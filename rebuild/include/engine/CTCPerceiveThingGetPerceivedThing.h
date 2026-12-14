// CTCPerceiveThing::GetPerceivedThing() const -- the inline body: the thing this perception component currently perceives
// (PerceivedThing.Get()). Ego_r.pdb / FableWin.pdb ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ; retail 0x007446A0 (8 bytes,
// `add ecx,0Ch ; jmp 0x00A01B50`) is its out-of-line copy.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g14, 2026-12-14): the owner row 0x007446A0 and the Codex pass 33 row 0x00745840
// CTCPerceiveThing::DrawPreparePrimitivesForRendering, which expands it and emits the copy (its row-local copy of this text moved here;
// declared only, that row grades DIFFER(1063v1068), pass 33 RECONCILE).
// Include after engine/CTCPerceiveThing.h in a configuration whose class declares GetPerceivedThing without a body.
#ifndef FABLE_ENGINE_CTCPERCEIVETHINGGETPERCEIVEDTHING_H
#define FABLE_ENGINE_CTCPERCEIVETHINGGETPERCEIVEDTHING_H
#include "engine/CTCPerceiveThing.h"

inline const CThing* CTCPerceiveThing::GetPerceivedThing() const { return PerceivedThing.Get(); }

#endif // FABLE_ENGINE_CTCPERCEIVETHINGGETPERCEIVEDTHING_H
