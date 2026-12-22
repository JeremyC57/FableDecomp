#ifndef FABLE_CSALSYSMIXERCTRL_H
#define FABLE_CSALSYSMIXERCTRL_H
// GameCODA CSalSysMixerCtrl, the wave-out volume control of the sound device (member +0x110 of CSalOpenAL).
// Names: GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj defines exactly these five functions, and SalOpenAL.obj calls them at the places where retail calls
//   0x00C71420..0x00C716C0; the member names and the size 0x9C are those of the type record in CODAApiDbg.lib. The debug record has Create, Release and the two
//   special members in this order.
struct HMIXER__;
typedef HMIXER__* HMIXER;
typedef struct tagMIXERCONTROLA {                 // mmsystem.h, 0x94 bytes
 unsigned long cbStruct,dwControlID,dwControlType,fdwControl,cMultipleItems;
 char szShortName[16];
 char szName[64];
 union {struct {long lMinimum,lMaximum;};struct {unsigned long dwMinimum,dwMaximum;};unsigned long dwReserved[6];} Bounds;
 union {unsigned long cSteps,cbCustomData,dwReserved[6];} Metrics;
} MIXERCONTROLA;
typedef struct tMIXERCONTROLDETAILS {             // mmsystem.h, 0x18 bytes
 unsigned long cbStruct,dwControlID,cChannels,cMultipleItems,cbDetails;
 void* paDetails;
} MIXERCONTROLDETAILS;
#define MIXER_OBJECTF_HMIXER 0x80000000L
class CSalSysMixerCtrl {
public:
 CSalSysMixerCtrl();                              // 0x00C71420
 ~CSalSysMixerCtrl();                             // 0x00C716C0
 bool Create(const char* deviceName);             // 0x00C71430
 void Release();                                  // 0x00C715D0
 void SetWaveOutVolume(float volume);             // 0x00C71640
private:
 HMIXER m_hMixer;                                 // +0x00
 MIXERCONTROLA m_WaveOutMxc;                      // +0x04
 unsigned long m_dwWaveVolume;                    // +0x98 the volume found by Create, put back by Release
};
#endif
