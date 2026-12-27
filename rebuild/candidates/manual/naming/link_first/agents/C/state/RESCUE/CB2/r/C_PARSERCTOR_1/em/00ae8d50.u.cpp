// NParticleEngine::CParticleEmitterDatabase::Load(CAFile&,const CEmitterDatabaseSerialiseInfo&) -- loads emitter templates and their header path.
// Leaf: ?Load@CParticleEmitterDatabase@NParticleEngine@@IAEXAAVCAFile@@ABVCEmitterDatabaseSerialiseInfo@2@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLEEMITTER
#include "engine/NParticleEngine_CParticleEmitterDatabase.h"
#include "engine/CParticleEmitter.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CAFile.h"

void NParticleEngine::CParticleEmitterDatabase::Load(CAFile& file,const CEmitterDatabaseSerialiseInfo& info)
{
 CCharString script;
 DeleteAllEmitterTemplates();
 script.LoadFromFile(file,0,-1); ::operator delete(&script);
 CStringParser parser(script);
 while(parser.SkipPastString("BEGIN_EMITTER")) {
  long emitter_handle;
  CParticleEmitter* pemitter=CreateEmitterTemplate(emitter_handle);
  CCharString emitter_script=parser.ReadAsStringUntilString("END_EMITTER");
  CStringParser emitter_parser(emitter_script);
  CPersistContext context(emitter_parser,0,true,0,0,0);
  pemitter->DatabaseSerialise(context,info);
 }
 parser.SetStringPos(0);
 if(parser.SkipPastWholeString("HeaderFilename")) {
  parser.SkipWhitespace();
  parser.SkipPastNextItemIfIs("\"");
  HeaderFilename=parser.ReadAsStringUntilString("\"");
  HeaderFilename=CAFile::GetAbsoluteFilePath(ParFilename,HeaderFilename);
 }
}