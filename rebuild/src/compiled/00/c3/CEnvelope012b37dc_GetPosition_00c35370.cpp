// CVirtualPlayer::GetPosition(void* context, SEnvelopePosition_012b37dc* out) -- bring the envelope up to date (Update(1.0f) through slot 0), then report the position over the whole envelope (ticks done / attack+loop+release) and the loops left (0 once releasing; done reports 1.0)
// Grade: RELOCATION_MATCH (wave-2 sec6): the attack/loop locals removed -- the sums read the members directly (m_release
//   + m_attack + m_loop; m_pos + m_attack [+ m_loop]) and VC7.1 loads attack, release, loop and adds attack first as
//   retail
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35370, 198 bytes, thiscall `ret 8`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 2 of vtable 0x012B37DC (its only reference, 0x012B37E4), the
//   envelope member at +0x78 of the landed CScriptModuleBase 0x00C21BA0; slot 0 is Update 0x00C35290. The first argument
//   is never read. Catalog gapscan name is a placeholder.
// Callees: slot 0 (virtual); constant 2^32 (0x0122DCB4) for the unsigned-to-float fix-ups.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c35370 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPosition@CVirtualPlayer@@UAEXPAUCSoundEventManager@@PAUSSamplePlaybackPosition@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::GetPosition(CSoundEventManager*, SSamplePlaybackPosition* out)
{
    SetPitch(1.0f);
    float total = (float)(TailLength + IntroLength + LoopLength);
    unsigned long done;
    switch (Phase) {
    case Intro:
        done = Position;
        out->LoopsRemaining = LoopsRemaining;
        out->Fraction = (float)done / total;
        break;
    case Loop:
        done = Position + IntroLength;
        out->LoopsRemaining = LoopsRemaining;
        out->Fraction = (float)done / total;
        break;
    case Tail:
        done = Position + IntroLength + LoopLength;
        out->LoopsRemaining = 0;
        out->Fraction = (float)done / total;
        break;
    default:
        out->LoopsRemaining = 0;
        out->Fraction = 1.0f;
        break;
    }
}
