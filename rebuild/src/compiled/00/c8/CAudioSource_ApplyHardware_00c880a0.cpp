// CSalOpenAL3DVoice::CalcParams(const CCoda3DSource* pcSource, unsigned int ffUpdate) -- GameCODA OpenAL 3D voice: push a 3D source's changed parameters to its hardware OpenAL source: the EAX 3.0 direct level (the source's direct level plus the cone x distance gain in millibels, clamped to [-10000, 1000]), direct HF and the listener HF reference, the environment (room) levels with a zero room-rolloff, the AL gain (source gain x level envelope, x cone and distance gain for caps bit 0x2000, x the platform headroom gain, at most 1), the AL pitch (retried at 80% while OpenAL rejects it as AL_INVALID_VALUE) and the AL position (z negated; only the direction without caps bit 0x2000), each only when its update bits are set
// Leaf: ?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C880A0, 1307 bytes (one function, `ret 8` at 0x00C885B8; the landed COggVorbisStream
// ctor 0x00C885C0 follows the 0xCC pad), thiscall.
// Retail-asm: 0x00C88103 `fld dword ptr [esp+10h]` + 0x00C88107 `fistp dword ptr [esp+14h]` -- the inline FtoL rounding of
//   sal_gainToLevel (GameCODA sal_round; engine/SalMath.h on the shared libpk/FtoL.h)
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL3DVoice.obj ?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z:
//   the same instruction sequence as retail (sdkcmp2 bounded to the row length: 1307 / 1307 bytes, 378 / 378 instructions, 0 structural
//   differences, 8 layout-only differences); the landed caller CSalOpenALVoice::CalcParams 0x00C72E00 (SDK SalOpenALVoice.obj) calls it
//   at the SDK's site (the 3D branch). No PDB set names it. Was the stand-in ?ApplyHardware@CAudioSource@@QAEXPAVCAudioObject@@K@Z on
//   row-local CAudioSource / CAudioObject / CLibpkObject1D8 models and the row-local platform stand-in CAudioContext / g_AudioContext
//   (it bound 0x00C4D740 as ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z and 0x0143BDB0 as ?g_AudioContext@@3UCAudioContext@@A).
// Callees and statement order: the CODAApiDbg.lib object's call relocations (GetParams, Get3DParams, GetOpenAL, GetCaps,
//   sal_gainToLevel, EAX3SetSource / EAX3SetGlobal, GetError after each EAX call (Dbg asserts, compiled out), GetHeadroomGain, SourceF,
//   SourceFv). The platform object is engine/CSalOpenAL.h's g_OpenAL 0x0143BDB0 (B's DIMENSION_PARAMS_PASS31 branch, with this run's
//   add-only FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST: EAX3SetSource(source, property, ...) as retail's out-of-line copy 0x00C73380,
//   so the COMDAT this TU emits equals it; the inline
//   ALGetProcAddress 0x00C4D740 body (VC7.1 expands it only inside the pitch retry loop, as retail), EAX3SetSource, SourceFv,
//   GetHeadroomGain +0xF8; SourceF +0x50 / SourceFv +0x54 / GetError +0xE0 / EAXSet +0xF0 resolved on first use, GetProcAddress IAT
//   0x0143FE44). GUIDs ?SAL_EAX30_BufferProperties@@3U_GUID@@B 0x012BEEA0 (this row is its table witness) and
//   ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90. Constants 0.0f 0x0122DEDC, 1.0f 0x0122DED8, 2000.0f 0x012A2AD4, 0.8f 0x01254DA8.
// Model: `this` engine/CSalOpenAL3DVoice.h (m_fLevelEnvGain +0x30, m_fPitchLFOPitch +0x3C, m_uiVoice +0x58); the source
//   engine/CCoda3DSource.h (m_ffCaps +0x0C, m_Params.fGain +0x18 / fPitch +0x20, m_3D at +0xFC: vPosition, fDistanceGain +0x130,
//   fConeGain +0x134, fDoppler +0x138, iDirect / iDirectHF / uiDirectHFReference +0x13C..+0x144, iEnvFx / iEnvFxHF /
//   uiEnvFxHFReference +0x148..+0x150).
// Shape (kept from the landed row): the pitch retry computes the next pitch after GetError (retail schedules the multiply ahead of the
//   call); the squared length is x*x + (y*y + z*z) (retail adds y*y + z*z first). Local names are mine (the Dbg object has no S_ records).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/SalMath.h"          // sal_round (libpk/FtoL.h), log10f
#include "engine/CCodaSource.h"
#include "engine/CSalOpenAL3DVoice.h"
#include "engine/CCoda3DSource.h"
#pragma intrinsic(sqrt)

// OpenAL / EAX 3.0 ids (al.h, eax.h).
#define AL_PITCH                                0x1003
#define AL_POSITION                             0x1004
#define AL_GAIN                                 0x100a
#define AL_INVALID_VALUE                        0xa003
#define DSPROPERTY_EAXBUFFER_DIRECT             5
#define DSPROPERTY_EAXBUFFER_DIRECTHF           6
#define DSPROPERTY_EAXBUFFER_ROOM               7
#define DSPROPERTY_EAXBUFFER_ROOMHF             8
#define DSPROPERTY_EAXBUFFER_ROOMROLLOFFFACTOR  20
#define DSPROPERTY_EAXLISTENER_HFREFERENCE      22

void CSalOpenAL3DVoice::CalcParams(const CCoda3DSource* pcSource, unsigned int ffUpdate)
{
    const CODASOURCE& params = pcSource->GetParams();
    const CODA3DSOURCE& params3D = pcSource->Get3DParams();
    // EAX direct path: on an EAX change (0x400000), or a gain change of a source without caps bit 0x2000 (whose cone and distance
    // gain then go into the direct level instead of the AL gain).
    if ((ffUpdate & 0x400000) || ((ffUpdate & 0xa48002) && !(pcSource->GetCaps() & 0x2000))) {
        // sal_gainToLevel (SalMath.h; VC7.1 expands the file static here, retail 0x00C880D2..0x00C8811C) spelled out on sal_round, so
        // that the row names the retail-asm helper it runs (crawl/purity.py does not follow a helper reached through another function).
        float fGain = params3D.fConeGain * params3D.fDistanceGain;
        int iLevel;
        if (fGain == 0.0f)
            iLevel = -10000;
        else {
            iLevel = sal_round(log10f(fGain) * 2000.0f);
            if (iLevel < -10000)
                iLevel = -10000;
        }
        int iDirect = params3D.iDirect + iLevel;
        if (iDirect > 1000)
            iDirect = 1000;
        else if (iDirect < -10000)
            iDirect = -10000;
        GetOpenAL().EAX3SetSource(m_uiVoice, DSPROPERTY_EAXBUFFER_DIRECT, &iDirect, 4);
        if (ffUpdate & 0x400000) {
            GetOpenAL().EAX3SetSource(m_uiVoice, DSPROPERTY_EAXBUFFER_DIRECTHF, (void*)&params3D.iDirectHF, 4);
            GetOpenAL().EAX3SetGlobal(DSPROPERTY_EAXLISTENER_HFREFERENCE, (void*)&params3D.uiDirectHFReference, 4);
        }
    }
    // Environment (room) path.
    if (ffUpdate & 0x1000000) {
        float fRolloff = 0.0f;
        GetOpenAL().EAX3SetSource(m_uiVoice, DSPROPERTY_EAXBUFFER_ROOM, (void*)&params3D.iEnvFx, 4);
        GetOpenAL().EAX3SetSource(m_uiVoice, DSPROPERTY_EAXBUFFER_ROOMHF, (void*)&params3D.iEnvFxHF, 4);
        GetOpenAL().EAX3SetSource(m_uiVoice, DSPROPERTY_EAXBUFFER_ROOMROLLOFFFACTOR, &fRolloff, 4);
        GetOpenAL().EAX3SetGlobal(DSPROPERTY_EAXLISTENER_HFREFERENCE, (void*)&params3D.uiEnvFxHFReference, 4);
    }
    // AL gain.
    if (ffUpdate & 0xa4800a) {
        float fGain = params.fGain * m_fLevelEnvGain;
        if (pcSource->GetCaps() & 0x2000)
        {
            fGain *= params3D.fConeGain;
            fGain *= params3D.fDistanceGain;
        }
        fGain *= GetOpenAL().GetHeadroomGain();
        if (fGain > 1.0f)
            fGain = 1.0f;
        GetOpenAL().SourceF(m_uiVoice, AL_GAIN, fGain);
    }
    // AL pitch: clear the error state, then lower the pitch until OpenAL accepts it.
    if (ffUpdate & 0x10024) {
        GetOpenAL().GetError();
        float fPitch = params3D.fDoppler * params.fPitch * m_fPitchLFOPitch;
        int err;
        do {
            if (!(fPitch > 0.0f))
                break;
            GetOpenAL().SourceF(m_uiVoice, AL_PITCH, fPitch);
            err = GetOpenAL().GetError();
            fPitch *= 0.8f;
        } while (err == AL_INVALID_VALUE);
    }
    // AL position (z negated); without caps bit 0x2000 only the direction is kept (normalised; straight up when zero).
    if (ffUpdate & 0x8000) {
        float vPosition[3];
        vPosition[0] = params3D.vPosition.x;
        vPosition[1] = params3D.vPosition.y;
        vPosition[2] = -params3D.vPosition.z;
        if (!(pcSource->GetCaps() & 0x2000)) {
            float fLengthSquared = params3D.vPosition.x * params3D.vPosition.x
                                 + (params3D.vPosition.y * params3D.vPosition.y + params3D.vPosition.z * params3D.vPosition.z);
            if (fLengthSquared != 0.0f) {
                float fLength = (float)sqrt(fLengthSquared);
                if (fLength != 0.0f) {
                    float fScale = 1.0f / fLength;
                    vPosition[0] *= fScale;
                    vPosition[1] *= fScale;
                    vPosition[2] *= fScale;
                } else
                    vPosition[1] = 1.0f;
            } else
                vPosition[1] = 1.0f;
        }
        GetOpenAL().SourceFv(m_uiVoice, AL_POSITION, vPosition);
    }
}
