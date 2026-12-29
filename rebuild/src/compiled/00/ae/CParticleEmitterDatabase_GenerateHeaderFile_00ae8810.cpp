// Leaf: ?Save@CParticleEmitterDatabase@NParticleEngine@@IAEXAAVCAFile@@ABVCEmitterDatabaseSerialiseInfo@2@@Z
// CParticleEmitterDatabase::Save(CAFile& file, const CEmitterDatabaseSerialiseInfo& info) -- write the particle database's header text file: the header file name (relative to the .par file), then a BEGIN_EMITTER/END_EMITTER block per emitter (each emitter writes its own entry) inside BEGIN_DATABASE/END_DATABASE, and save the text to the given file
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE8810, length 368 bytes, `ret 8`.
// Callees: CCharString() 0x0099E4B0 / CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
// CPersistContext::CPersistContext(CCharString&) 0x009BAE10 (saving into the string; trivial destructor, as the landed
// CScriptBase::DoScriptDataPersist 0x00CB7CB0), CPersistContext::WriteString(const CCharString&) 0x009BAB50 (text out),
// the static CAFile::GetRelativeFilePath 0x00998570 (compares the two names, returns a CCharString), the emitter's own
// DatabaseSerialise(CPersistContext&, const CEmitterDatabaseSerialiseInfo&) 0x00AEF1F0, CCharString::SaveToFile 0x0099E5F0.
// Strings: "HeaderFilename \"" 0x0129F154, "\"\r\n" 0x01244608, "BEGIN_DATABASE\r\n" 0x0129F140, "BEGIN_EMITTER\r\n"
// 0x0129F130, "END_EMITTER\r\n" 0x0129F120, "END_DATABASE\r\n" 0x0129F110.
// Layout: Ego_r.pdb CParticleEmitterDatabase less 0xC (retail CSymbolMap is narrower): Emitters (CVectorMap<long,
// CCountedPointer<CParticleEmitter>>, 12-byte pairs) +0x28, ParFilename +0x44, HeaderFilename +0x48.
// Shape: each literal is a named CCharString local in its own block (`lea ecx ; push ecx`), the relative path is an
// argument temporary passed straight from the helper's result; the emitter walk is an iterator loop over the map's
// vector (`it != end()` re-read each pass).
// Naming (NF129, 2026-11-20, q4213): 0x009BAB50 is CPersistContext::WriteString(const CCharString&) (Ego_r.pdb 0x00B0F550 + FableWin.pdb
//   0x02FEA160; engine/CPersistContext.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_STRINGSAVE
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_SAVE_DECL
#include "fable_string.h"
#include "engine/NParticleEngine_CParticleEmitterDatabase.h"
#include "engine/CParticleEmitter.h"
#include "engine/CPersistContext.h"
#include "engine/CAFile.h"

void NParticleEngine::CParticleEmitterDatabase::Save(CAFile& file, const CEmitterDatabaseSerialiseInfo& info)
{
    CCharString text;
    CPersistContext context(text);
    {
        CCharString line("HeaderFilename \"");
        context.WriteString(line);
    }
    context.WriteString(CAFile::GetRelativeFilePath(ParFilename, HeaderFilename));
    {
        CCharString line("\"\r\n");
        context.WriteString(line);
    }
    {
        CCharString line("BEGIN_DATABASE\r\n");
        context.WriteString(line);
    }
    for (CVectorMap<long, CCountedPointer<CParticleEmitter> >::iterator it = Emitters.begin(); it != Emitters.end(); ++it) {
        {
            CCharString line("BEGIN_EMITTER\r\n");
            context.WriteString(line);
        }
        it->second->DatabaseSerialise(context, info);
        {
            CCharString line("END_EMITTER\r\n");
            context.WriteString(line);
        }
    }
    {
        CCharString line("END_DATABASE\r\n");
        context.WriteString(line);
    }
    text.SaveToFile(file);
}
