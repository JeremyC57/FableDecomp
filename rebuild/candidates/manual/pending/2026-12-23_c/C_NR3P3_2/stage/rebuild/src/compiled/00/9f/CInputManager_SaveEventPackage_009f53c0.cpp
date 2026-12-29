// CInputManager::SaveEventPackage() -- if any events are stored: sample the mouse position and the first joystick's axes, refresh the internal checksum, and write a package of the stored events (time stamp, checksum, both positions) to the package file
// Leaf: ?SaveEventPackage@CInputManager@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F53C0, length 261 bytes (+ int3 padding), plain `ret`.
// Callees: CalculateInternalChecksum @ 0x009F5170 (public const, unsigned long: NF78 q10952, both PDBs), STLport vector<CInputEvent> copy ctor @ 0x009F66A0,
//   CInputEventPackage::Save(CAFile&) @ 0x009F52A0, ~CInputEvent @ 0x00A03B30, free @ 0x00BFEA14 (the STLport
//   allocator's deallocate); CMouse virtual slot 1 (+0x04, position into a C2DVector), CJoystick virtual slots 3/4
//   (+0x0c/+0x10, axis floats).
// Layout (retail, 12-byte STLport vectors; Ego_r PDB names shifted): EventStore +0x10, NoStoredEvents +0x1c,
//   PMouse +0x24, PJoysticks +0x2c (CCountedPointer<CJoystick>, pointer first), CChecksum Checksum +0x3c (its 4th word
//   at +0x48 takes the internal checksum), TimeStamp +0x5c, CDiskFileWin32 PackageFile +0x60.
//   CInputEventPackage: Events +0x00, TimeStamp +0x0c, Checksum +0x10, MousePos +0x20, JoystickPos +0x28.
// Shape: an inline package constructor taking the time stamp by value (loaded before the vector copy) and the rest by
//   reference; the joystick through vector operator[] and CCountedPointer operator-> each time; the package's inline
//   STLport vector destructor (_Destroy(first, last) by value + free) at the end of the block.
// Classes: engine/CInputManager.h and engine/CInputEventPackage.h (switch FABLE_RETAIL_CINPUTEVENTPACKAGE_SAVE: the constructor from the parts and Save).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE_SAVE
#define FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY
#define FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#define FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CMOUSE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "boost/scoped_ptr.h"
#include "engine/CInputEventPackage.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CCountedPointer.h"
#include "engine/CInkeyBuffer.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CJoystick.h"
#include "engine/CInputManager.h"
void CInputManager::SaveEventPackage()
{
    if (NoStoredEvents == 0)
        return;
    C2DVector mousePos(0.0f, 0.0f);
    C2DVector joystickPos(0.0f, 0.0f);
    if (PMouse.get())
        PMouse->GetPos(&mousePos);
    if (PJoysticks[0].Get()) {
        joystickPos.X = PJoysticks[0]->GetXAxis();
        joystickPos.Y = PJoysticks[0]->GetYAxis();
    }
    Checksum.Checksum4 = CalculateInternalChecksum();
    CInputEventPackage package(EventStore, TimeStamp, Checksum, mousePos, joystickPos);
    package.Save(PackageFile);
}
