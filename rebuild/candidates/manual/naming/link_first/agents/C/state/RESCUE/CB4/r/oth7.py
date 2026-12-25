exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
H='''#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CSYSTEMMANAGER_LIFETIME_PASS23
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME
#include "fable_string.h"
#include "engine/CSystemManager.h"

'''
put('009a7440','??0CSystemManager@@QAE@XZ',H+'CSystemManager::CSystemManager()\n{\n}\n')
put('009a5800','??1CSystemManager@@UAE@XZ',H+'CSystemManager::~CSystemManager()\n{\n}\n')
h=open('rebuild/include/engine/CSystemManager.h').read(); m=' unsigned char ApplicationName[4]; // CCharString ApplicationName at0x168.\n'; assert h.count(m)==1
h=h.replace(m,'#ifdef FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME   // opt-in (rows 0x009A5800, 0x009A7440): the member with its type\n CCharString ApplicationName;                                           // +0x168\n#else\n'+m+'#endif\n')
open(K+'hdr/CSystemManager.h','w').write(h)
put('00a445d0','??0CASuspendableProcess@@QAE@_NJM@Z','''#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CASuspendableProcess.h"

CASuspendableProcess::CASuspendableProcess(bool terminate_using_exceptions, long, float timeslice_length)
    : Running(false)
    , StopRunning(false)
    , TerminateUsingExceptions(terminate_using_exceptions)
    , TimesliceLength(timeslice_length)
{
}
''')
