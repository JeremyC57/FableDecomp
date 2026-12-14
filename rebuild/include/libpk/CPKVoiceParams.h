#ifndef FABLE_LIBPK_CPKVOICEPARAMS_H
#define FABLE_LIBPK_CPKVOICEPARAMS_H
// Descriptive libpk parameter object. Native ctorC10A30 and requestC266E0 prove0x50 bytes;
// LoadC27C10 copies settings; members are unaccessed by PlayStreamed and remain opaque.
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23
#include "libpk/CSoundPosition.h"
#include "rebuild_abi.h"
#include <stddef.h>
#endif
struct Input;
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "engine/LHA_CEventPlayOptions.h"
#endif
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
// P50STREAM opt-in (rows 0x00C266E0 CPooledResource::CPooledResource, 0x00C27C10 CPKVoiceParams::Load): the full 0x50-byte record.
// Retail constructs it inline in 0x00C266E0 (the out-of-line copy is 0x00C10A30): the 0x1c-byte head object (0x00C203A0), zeroed
// +0x1c/+0x20, 1.0f at +0x24/+0x28, zeroed +0x2c, the position (0x00C20390) at +0x30, zeroed +0x40/+0x44(short)/+0x48/+0x4c.
// Load 0x00C27C10 copies an LHA::CEventPlayOptions into +0x1c..+0x44 field by field (EmitterId, UserData, Gain, Pitch, Is3D,
// Pos -> Position, HeadRelative -> Position.Relative, Pan, WhichCallbacks), so the members carry that record's names.
// The head object keeps its landed spelling (0x00C203A0's own row; the respell is queued: NAME_FIXES_QUEUE line 597 0x00C203A0).
#include "libpk/CSoundPosition.h"
#include "rebuild_abi.h"
#include <stddef.h>
#ifdef FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"
#endif
struct CMessageListOwner_00c203a0 {
 unsigned char Unrecovered[0x1c];
 CMessageListOwner_00c203a0();                                   // 0x00C203A0
};
#endif
struct CPKVoiceParams {
 CPKVoiceParams();
 void Load(const Input*);
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
 // P50STREAM opt-in (row 0x00C27C10): Load copies an LHA::CEventPlayOptions (engine/LHA_CEventPlayOptions.h, Ego_r record): the
 // landed Input model's every offset is that record's (EmitterId +0 .. WhichPitchSendFaders +0x2c, Params +0x30 .. Probability
 // +0x58). The parameter setters keep the spellings 0x00C27C10 binds today (one address, one name; each address's own landed row
 // carries an unrelated propagated label, pre-existing splits); the three unsigned ones receive the float members' bit patterns.
 void Load(const LHA::CEventPlayOptions& options);                    // 0x00C27C10
 void Set0_00c203c0(unsigned int);                                    // 0x00C203C0 (Params.Gain, WhichParams bit 0)
 void Set1_00c203e0(unsigned int);                                    // 0x00C203E0 (Params.Pitch, bit 1)
 void SetMinDistance(float);                                          // 0x00C20480 (Params.MinDist, bit 2)
 void SetMaxDistance(float);                                          // 0x00C204A0 (Params.MaxDist, bit 3)
 void Set4_00c204c0(unsigned int);                                    // 0x00C204C0 (Params.Priority, bit 4)
 void SetFilter_00c20440(long);                                       // 0x00C20440 (Params.LoopCount, bit 5)
 void Set6_00c20560(unsigned int);                                    // 0x00C20560 (Params.Group, bit 6)
 void Set7_00c20460(bool);                                            // 0x00C20460 (Params.Interruptable, bit 7)
 void Set8_00c20400(unsigned int);                                    // 0x00C20400 (Params.PitchVar, bit 8)
 void SetScale(float);                                                // 0x00C20420 (Params.Probability, bit 9)
 void SetPair0_00c27ba0(unsigned short, unsigned short);              // 0x00C27BA0 (WhichGainSendFaders, Params.GainSendFaders)
 void SetPair1_00c27bf0(unsigned short, unsigned short);              // 0x00C27BF0 (WhichPitchSendFaders, Params.PitchSendFaders)
#endif
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#ifdef FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
 CSoundPlayParameterOverride Overrides;
 bool GetTrackBit0() const;
 bool GetTrackBit1() const;
 bool GetTrackBit2() const;
#else
 CMessageListOwner_00c203a0 m_messages;   // +0x00
#endif
 unsigned int EmitterId;                  // +0x1c
 unsigned int UserData;                   // +0x20
 float Gain;                              // +0x24
 float Pitch;                             // +0x28
 int Is3D;                                // +0x2c
 CSoundPosition Position;                 // +0x30 (Relative +0x3c)
 float Pan;                               // +0x40
 unsigned short WhichCallbacks;           // +0x44
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
 // Inferred: +48 reaches SPKPlaybackRequest::FadeEnd via 00C12940.
 // The second value travels with it through 00C14A80 and 00C34370.
 float Unrecovered48;
 float Unrecovered4c;
#else
 long Unrecovered48;                      // +0x48
 long Unrecovered4c;                      // +0x4c
#endif
#else
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23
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
#endif // FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
};
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23
FABLE_STATIC_ASSERT_AT(25, sizeof(CPKVoiceParams)==0x50);
FABLE_STATIC_ASSERT_AT(26, offsetof(CPKVoiceParams,Position)==0x30);
#endif
#ifdef FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
FABLE_STATIC_ASSERT_AT(40, sizeof(CPKVoiceParams)==0x50);
FABLE_STATIC_ASSERT_AT(41, offsetof(CPKVoiceParams,Position)==0x30);
FABLE_STATIC_ASSERT_AT(42, offsetof(CPKVoiceParams,WhichCallbacks)==0x44);
#ifndef FABLE_RETAIL_VOICE_PARAMS_CALLED_PASS33
// The constructor 0x00C10A30, expanded inline by 0x00C266E0.
inline CPKVoiceParams::CPKVoiceParams()
 : EmitterId(0), UserData(0), Gain(1.0f), Pitch(1.0f), Is3D(0), Pan(0.0f), WhichCallbacks(0), Unrecovered48(0), Unrecovered4c(0)
{
}
#endif
#endif
#endif
