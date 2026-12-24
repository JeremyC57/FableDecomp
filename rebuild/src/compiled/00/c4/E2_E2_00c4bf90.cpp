struct CRACBuffer { int x; ~CRACBuffer(); };
// CRACBuffer::~CRACBuffer() -- empty in Fable.exe (one `ret`); 0x00C3BF30 calls it for its CRACBuffer object
// Leaf: ??1CRACBuffer@@QAE@XZ
CRACBuffer::~CRACBuffer(){ }