CASuspendableProcess::CASuspendableProcess(bool b, long, float t)
    : Running(false), StopRunning(false), TerminateUsingExceptions(b), TimeProcessSliceStarted(0),
      TimesliceLength(t) {}
CASuspendableProcess::~CASuspendableProcess() {}
void CASuspendableProcess::SuspendableProcess() { abort(); }
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b, long s, float t)
    : CASuspendableProcess(b, s, t), PMicrothread(0) {}
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() {}
void CSuspendableProcessMicrothread::RunSuspendableProcess() { abort(); }
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() { abort(); }
void CSuspendableProcessMicrothread::Restart() { abort(); }
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString &n, unsigned long id)
    : CSuspendableProcessMicrothread(true, 64, 0.1f), ID(id), Name(n) {}
CSpawnedFuncBase::~CSpawnedFuncBase() {}
void CSpawnedFuncBase::OnInterrupted() { abort(); }
void CSpawnedFuncBase::OnPredicateFail() { abort(); }
