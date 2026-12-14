// CTCPerceiveThing::IsAwareOfThing() const -- the inline body: AwarenessTimer != 0.0f (Ego_r.pdb / FableWin.pdb
// ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ). Retail 0x00643B3B (size TU) is its out-of-line copy.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g14, 2026-12-14): the owner row 0x00643B3B and the Codex pass 33 row 0x00745840
// CTCPerceiveThing::DrawPreparePrimitivesForRendering, which expands it and emits the copy (its row-local copy of this text moved here).
// Fidelity: scaffolding, not retail: the optimize("s", on) around IsAwareOfThing makes every pick-any copy equal the size-TU owner
// 0x00643B3B, whose catalog flags carry /Os (EXTRA_RULES 2026-11-20 / 2026-11-21 size-pragma scaffolding, condition 2). optimize("", on)
// then restores the command-line settings (VC7.1 has no push / pop for optimize): a user must not carry a row-head optimize pragma before
// its include of this header.
// Include after engine/CTCPerceiveThing.h in a configuration whose class declares IsAwareOfThing without a body
// (the configurations of its users above).
#ifndef FABLE_ENGINE_CTCPERCEIVETHINGISAWAREOFTHING_H
#define FABLE_ENGINE_CTCPERCEIVETHINGISAWAREOFTHING_H
#include "engine/CTCPerceiveThing.h"

#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
inline bool CTCPerceiveThing::IsAwareOfThing() const { return AwarenessTimer != 0.0f; }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif

#endif // FABLE_ENGINE_CTCPERCEIVETHINGISAWAREOFTHING_H
