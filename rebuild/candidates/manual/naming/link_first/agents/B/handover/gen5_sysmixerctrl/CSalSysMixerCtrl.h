#ifndef FABLE_CSALSYSMIXERCTRL_H
#define FABLE_CSALSYSMIXERCTRL_H
// GameCODA CSalSysMixerCtrl: the class and its five members are defined by the SDK's SalSysMixerCtrl.obj (2.10 CODAApi.lib). Layout: the landed bodies 0x00C71420..0x00C716C0. Member names descriptive.
struct HMIXER__;
struct CSalMixerControlA {   // the Windows SDK's MIXERCONTROLA, 0x94 bytes
    unsigned long cbStruct, dwControlID, dwControlType, fdwControl, cMultipleItems;
    char szShortName[16];
    char szName[64];
    unsigned long Bounds[6];
    unsigned long Metrics[6];
};
class CSalSysMixerCtrl {
public:
    CSalSysMixerCtrl();   // 0x00C71420
    ~CSalSysMixerCtrl();   // 0x00C716C0
    bool Create(const char* deviceName);   // 0x00C71430
    void Release();   // 0x00C715D0
    void SetWaveOutVolume(float level);   // 0x00C71640
    HMIXER__* Mixer;   // +0x00
    CSalMixerControlA VolumeControl;   // +0x04
    unsigned long SavedVolume;   // +0x98
};
#endif
