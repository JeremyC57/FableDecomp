// NParticleEngine::CParticleEmitterManager::DumpInfo(const CWideString& fileName) -- write a text dump of every live emitter (name, position, and a Dead/Alive line per particle system) to the named file
// Leaf: ?DumpInfo@CParticleEmitterManager@NParticleEngine@@QAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEAC90, length 546 bytes (`ret 4`, 8-byte aligned frame).
// Callees: CCharString() @ 0x0099E4B0, ~CCharString @ 0x0099EAE0, operator+=(const CCharString&) @ 0x0099F0A0,
//   operator+=(const char*) @ 0x0099F100, operator+(const char*, const CCharString&) @ 0x0099F690,
//   operator+(const CCharString&, const char*) @ 0x0099F600, operator+(const CCharString&, const CCharString&) @ 0x0099F570,
//   GFFloatToCharString @ 0x009A08B0 (all __fastcall, hidden result in ecx), CParticleEmitter::GetNoParticles
//   @ 0x00AEDCA0, CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) @ 0x0099AD80 and its inline
//   destructor (class table 0x0122D06C, Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300),
//   CCharString::SaveToFile(CAFile&) @ 0x0099E5F0.
// Shape: the calls of FableWin.exe 0x02EF6520 in their order (Begin, End, GetName, GetCurrentPos three times, GetNoParticles, GetParticleSystem, IsDead);
//   Fable.exe expands all but GetNoParticles. The classes come from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS_INLINE
#define FABLE_RETAIL_EMITTER_NAME_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DUMPINFO
#define FABLE_RETAIL_CPARTICLESYSTEM_ISDEAD
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_KEYFRAME_MATRIX_ROWS_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticleEmitterManager.h"
// 0x009A08B0: Ego_r.pdb + FableWin.pdb ?GFFloatToCharString@@YI?AVCCharString@@NJ@Z
CCharString __fastcall GFFloatToCharString(double n, long precision);
CCharString __fastcall operator+(const CCharString& a, const CCharString& b);   // 0x0099F570
CCharString __fastcall operator+(const CCharString& a, const char* b);          // 0x0099F600
CCharString __fastcall operator+(const char* a, const CCharString& b);          // 0x0099F690

namespace NParticleEngine {
void CParticleEmitterManager::DumpInfo(const CWideString& fileName)
{
    CCharString info;
    for (CParticleEmitterList::EmitterList::const_iterator it = ActiveEmitters.Begin(); it != ActiveEmitters.End(); ++it) {
        CParticleEmitter& emitter = **it;
        info += "Emitter " + emitter.GetName();
        info += " Pos(" + GFFloatToCharString(emitter.GetCurrentPos().X, 6) + ", " + GFFloatToCharString(emitter.GetCurrentPos().Y, 6)
            + ", " + GFFloatToCharString(emitter.GetCurrentPos().Z, 6) + ")\r\n";
        long count = emitter.GetNoParticles();
        for (long i = 0; i < count; ++i) {
            CParticleSystem& system = emitter.GetParticleSystem(i);
            info += "\tSystem\r\n";
            if (system.IsDead())
                info += "\t\tDead\r\n";
            else
                info += "\t\tAlive\r\n";
        }
    }
    CDiskFileWin32 file(fileName, FILE_ACCESS_CREATE, 2);
    info.SaveToFile(file);
}
}
