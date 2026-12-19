#ifndef FABLE_CDSOUNDACCELERATIONQUERY_H
#define FABLE_CDSOUNDACCELERATIONQUERY_H
#if defined(FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23) || defined(FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE)
struct _GUID;
// Descriptive existing name, not a recovered PDB name. Native C5DB40 obtains the
// device interface path; C5DAA0 copies at most259bytes then terminatesbyte259.
// C5DD70 reads DirectSound\Mixer Defaults/Acceleration and returns its level.
#ifdef FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE
// Opt-in (rows 0x00C5DB40 FindDeviceInterface / 0x00C5DAA0 FindDeviceInterfaceCallback, kit LF2_DSACCEL_1): the device-interface lookup
// (descriptive names, descriptive_names.tsv; GameCODA / libpk: no PDB or RTTI). The callback takes dsound.h's
// _DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA by its tag (the landed dsEnumDevices 0x00C5E220 spells it so) and the enumeration context
// {device GUID, owner} FindDeviceInterface builds on its frame. Requires (includer): a complete _GUID before this header.
// Declarations only (plus the context type); no layout change.
struct _DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA;
#endif
class CDSoundAccelerationQuery {
public: CDSoundAccelerationQuery();int GetAccelerationLevel(const _GUID*);
#ifdef FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE
    struct SEnumContext {
        _GUID                     DeviceGuid;            // +0x00 the requested device (all zero: the first render device)
        CDSoundAccelerationQuery* Owner;                 // +0x10
    };
    void FindDeviceInterface(const _GUID* deviceGuid);                                                          // 0x00C5DB40
    static int __stdcall FindDeviceInterfaceCallback(_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA* description, void* context);   // 0x00C5DAA0
#endif
private: char m_deviceInterfacePath[260];
};
#endif
#endif
