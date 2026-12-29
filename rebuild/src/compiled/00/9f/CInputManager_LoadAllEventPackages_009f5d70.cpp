// CInputManager::LoadAllEventPackages(const CVersion& version, CAFile& file) -- read a recorded-input file: skip its 12-byte version header, then pull event packages out of it one after another until the file position reaches its length, appending each to LoadedEventPackages; a package that fails to load stops the loop; finally rewind playback to the first package
// Leaf: ?LoadAllEventPackages@CInputManager@@IAEXABVCVersion@@AAVCAFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F5D70, length 156 bytes including the catch funclet @ 0x009F5DE9
// (`mov eax,009F5DEFh ; ret`); the catalogue row 009f5d70 (121 bytes) stopped at the funclet and was split via the
// skipped-row ledger, chunk 908. Caller: CInputManager::StreamInputsFromFile @ 0x009F5E10 (landed).
// Callees: CAFile virtual slots 3 Read(void*, long, CASuspendableProcess*) (+0x0c), 7 GetPosition (+0x1c), 9 GetLength
// (+0x24) (CDiskFileWin32 vtable 0x0122D06C: 0x0099A960 / 0x0099ABD0 / 0x00401670), CInputEventPackage::CInputEventPackage(CAFile&)
// @ 0x009F5690 (manifest label "Save", propagated), vector<CInputEventPackage>::push_back @ 0x009F6FE0,
// ~CInputEventPackage @ 0x009F6A70 (implicit; this file emits it, and the row 0x009F6A70 includes the file).
// Layout: retail CInputManager (0x80 bytes, 12-byte vectors; GOTCHAS wave 24m): LoadedEventPackages +0x4c,
// CurrentFilePackageIndex +0x58. CInputEventPackage is 48 bytes (Events +0, TimeStamp +0xc, Checksum +0x10,
// MousePos +0x20, JoystickPos +0x28). CVersion is the one local class: no shared header has it yet. The `version` argument is never read.
// Shape: the module is built WITHOUT /EHsc (the try/catch compiles with C4530, no unwind semantics -- under /EHsc the
// lane schedules the `this` home store after the header Read and the state-0 store after `push esi`); EH frame (state
// -1 at entry); the try block starts at function entry, so `this` is spilled to [ebp-14h]
// right after the prologue for the catch continuation; GetLength is called before GetPosition (right operand
// first) and kept in ebx. The try state 0 is first stored just before the package constructor, the package needs no state
// of its own, and -1 is restored right after its destructor. The catch body is empty: its continuation
// (0x009F5DEF) reloads `this` and falls into the index reset after the loop.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
#define FABLE_RETAIL_CINPUTMANAGER_EVENTQUEUE
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#include "boost/scoped_ptr.h"
#include "engine/CInputEventPackage.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CCountedPointer.h"
#include "engine/CMouse.h"
#include "engine/CKeyboard.h"
#include "engine/CJoystick.h"
#include "engine/CInputManager.h"

#include "engine/CAFile.h"
class CVersion { public:                                  // 12 bytes, read straight from the file
    long Major;
    long Minor;
    long Build;
};

void CInputManager::LoadAllEventPackages(const CVersion& version, CAFile& file)
{
    CVersion fileVersion;
    file.Read(&fileVersion, sizeof(CVersion), 0);
    while (file.GetPosition() < file.GetLength()) {
        try {
            CInputEventPackage package(file);
            LoadedEventPackages.push_back(package);
        }
        catch (...) {
            break;                                 // a bad package ends the load
        }
    }
    CurrentFilePackageIndex = 0;
}
