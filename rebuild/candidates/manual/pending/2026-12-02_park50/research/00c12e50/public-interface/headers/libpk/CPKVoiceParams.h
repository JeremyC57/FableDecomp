#ifndef FABLE_LIBPK_CPKVOICEPARAMS_H
#define FABLE_LIBPK_CPKVOICEPARAMS_H
// Descriptive libpk parameter object. Native ctorC10A30 and requestC266E0 prove0x50 bytes;
// LoadC27C10 copies settings; members are unaccessed by PlayStreamed and remain opaque.
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23
#include "libpk/CSoundPosition.h"
#include "rebuild_abi.h"
#include <stddef.h>
#endif
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
#include "libpk/CSoundPlayParameterOverride.h"
#include "libpk/CSoundPosition.h"
#include "rebuild_abi.h"
#include <stddef.h>
#endif
namespace LHA { class CEventPlayOptions; }
struct CPKVoiceParams {
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST_INLINE
 CPKVoiceParams() : m_emitterId(0), m_userData(0), m_volume(1.0f), m_pitch(1.0f), m_is3D(0), m_pan(0), m_callbacks(0), m_owner(0), m_user(0) {}
#else
 CPKVoiceParams();
#endif
 void SetGain(float);
 void SetPitch(float);
 void SetMinDistance(float);
 void SetMaxDistance(float);
 void SetPriority(unsigned int);
 void SetLoopCount(int);
 void SetGroup(unsigned int);
 void SetInterruptable(bool);
 void SetPitchVariation(float);
 void SetProbability(float);
 void SetGainFaderSends(unsigned short, unsigned short);
 void SetPitchFaderSends(unsigned short, unsigned short);
 void Load(const LHA::CEventPlayOptions&);
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
 CSoundPlayParameterOverride m_override;
 unsigned int m_emitterId;
 unsigned int m_userData;
 float m_volume;
 float m_pitch;
 int m_is3D;
 CSoundPosition Position;
 float m_pan;
 unsigned short m_callbacks;
 long m_owner;
 long m_user;
#elif defined(FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23)
 // Native C10A30 and independent request ctorC266E0 construct C20390 at+30.
 // Native LoadC27C10 copies XYZ to+30/+34/+38 and Relative to+3c.
 unsigned char UnrecoveredPrefix[0x30];
 CSoundPosition Position;
 unsigned char UnrecoveredTail[0x10];
#else
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_TRACKBITS
 // NF165 (rows 0x00C27B70 / 0x00C27B80 / 0x00C27B90): bits 0..2 of the byte at +0x44, which StartEvent 0x00C12940 passes to
 // CSoundEvent::Initialise as its three track flags (+0xAE bits 1 / 2 / 4). Descriptive names (libpk has no PDB).
 unsigned char UnrecoveredState[0x44];
 unsigned char TrackFlags;                     // +0x44
 unsigned char UnrecoveredState45[0x0b];
 bool GetTrackBit0() const;                    // 0x00C27B70
 bool GetTrackBit1() const;                    // 0x00C27B80
 bool GetTrackBit2() const;                    // 0x00C27B90
#else
 unsigned char UnrecoveredState[0x50];
#endif
#endif
};
#if defined(FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23) || defined(FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST)
FABLE_STATIC_ASSERT_AT(25, sizeof(CPKVoiceParams)==0x50);
FABLE_STATIC_ASSERT_AT(26, offsetof(CPKVoiceParams,Position)==0x30);
#endif
#endif
