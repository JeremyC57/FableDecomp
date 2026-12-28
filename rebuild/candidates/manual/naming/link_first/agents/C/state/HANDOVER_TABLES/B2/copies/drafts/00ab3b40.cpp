// CVertexShaderInput::AddStream(unsigned long streamIndex, const CVertexStreamFormat& format, bool generateDeclaration) -- append a {stream index, format copy} description to the input's stream list (+4), then optionally rebuild the D3D declaration
// Leaf: ?AddStream@CVertexShaderInput@@QAEXKABVCVertexStreamFormat@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3B40, length 160 bytes, `ret 0Ch`.
// Callees: vector<CVertexStreamFormat::CDataElement>::vector(const vector&) @ 0x00A5E0A0 (twice: the temporary and the
//   placement copy), vector<CStreamInfo>::_M_insert_overflow @ 0x00AB4540 (landed), CRT free @ 0x00BFEA14 (the
//   temporary's element array), CBaseClass::~CBaseClass @ 0x0099A2E0, CVertexShaderInput::GenerateD3DDeclaration
//   @ 0x00AB3870 (private).
// Identity: Ego_r.pdb `?AddStream@CVertexShaderInput@@QAEXKABVCVertexStreamFormat@@_N@Z` with
//   `??0CStreamInfo@CVertexShaderInput@@QAE@KABVCVertexStreamFormat@@@Z`; callers are the landed
//   CVertexShaderInputStatic/Animated::Initialise (0x00A905FC / 0x00A906D3), which already name 0x00AB3B40. The
//   manifest's "CVertexShaderInput_InsertElementAt" is descriptive.
// Layout: CVertexShaderInput = vptr word +0, DataStreams (12-byte CArray<CStreamInfo>) +4; CStreamInfo 20 bytes
//   (StreamIndex, CVertexStreamFormat); CVertexStreamFormat 16 bytes (vptr 0x0129D578, DataElements +4).
// Shape: `DataStreams.push_back(CStreamInfo(streamIndex, format))` -- the 20-byte temporary on the frame (index, derived
//   vtable, array copy), STLport push_back inlined (placement copy or _M_insert_overflow with the tag homed on the
//   flag's argument slot), then the temporary's compiler-generated destructor (inline array free, out-of-line base
//   destructor, no vtable re-store); the flag is tested last. The tag lands on the (live) flag slot only when the
//   overflow body is in the TU (the shared header's, out of line) and never reads its tag (declaration-only homes it on the dead
//   streamIndex slot: `lea edx,[esp+28h]` v retail `[esp+30h]`).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
void CVertexShaderInput::AddStream(unsigned long streamIndex, const CVertexStreamFormat& format, bool generateDeclaration)
{
    DataStreams.push_back(CStreamInfo(streamIndex, format));
    if (generateDeclaration)
        GenerateD3DDeclaration();
}