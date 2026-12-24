struct C16BitSamplePtr { int x; ~C16BitSamplePtr(); };
// C16BitSamplePtr::~C16BitSamplePtr() -- empty in Fable.exe (one `ret`); 0x00C47F10 calls it for its C16BitSamplePtr object
// Leaf: ??1C16BitSamplePtr@@QAE@XZ
C16BitSamplePtr::~C16BitSamplePtr(){ }