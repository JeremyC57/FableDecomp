// CSalKsPin::SetProperty(const GUID& propertySet, unsigned long id, void* value, unsigned long size) -- sets one property of the pin (IOCTL_KS_PROPERTY)
// Leaf: ?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E050, 109 bytes.
// Name: symbol of the GameCODA 2.10 SDK (CODAApi.lib, SalOutputKS.obj, 109 bytes there); CSalKsPin::SetConnectionState 0x00C5E0C0 calls it. No PDB covers this library.
// Callee: DeviceIoControl (IAT 0x0143FEC0), control code 0x002F0003 = IOCTL_KS_PROPERTY; Flags 2 = KSPROPERTY_TYPE_SET.
#define FABLE_RETAIL_CSAL_KS_PIN_PASS22_PROPERTIES
#define FABLE_RETAIL_CSALOUTPUTKS_WRITE_DATA   // the import DeviceIoControl
#include "engine/CSalOutputKS.h"

bool CSalKsPin::SetProperty(const GUID& propertySet, unsigned long id, void* value, unsigned long size)
{
    DWORD bytesReturned = 0;
    KSIDENTIFIER property;   // the request: set, id, flags
    property.Set = propertySet;
    property.Id = id;
    property.Flags = 2;
    return DeviceIoControl(m_hDevice, 0x002F0003, &property, sizeof(property), value, size, &bytesReturned, 0) != 0;
}
