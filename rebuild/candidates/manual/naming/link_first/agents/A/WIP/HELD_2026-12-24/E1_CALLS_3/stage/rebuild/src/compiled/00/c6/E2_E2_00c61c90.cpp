struct CPKVoiceHandle { int x; ~CPKVoiceHandle(); };
// CPKVoiceHandle::~CPKVoiceHandle() -- empty in Fable.exe (one `ret`); 0x00C44D30 calls it for its CPKVoiceHandle object
// Leaf: ??1CPKVoiceHandle@@QAE@XZ
CPKVoiceHandle::~CPKVoiceHandle(){ }