# oldcom.py: the first comment lines of four rows of new/ that named another function or were empty (A's yes of 2026-12-27); comments only
import glob,os
X=os.environ['L']+'/v12/kb2/new/rebuild/src/compiled/'
PORT='//\n// Body ported onto the shared headers'
T={
'00c1e260':"""// CDriver::~CDriver() -- takes the driver out of the list of drivers of its bank
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E260, 25 bytes. Stores the class's own table 0x012B33F0, then calls slot 8 (Remove) of the list at
//   +0x50 (m_drivers) of the bank, which it reaches through its sample: m_pSample (+4), m_pHost (+4 of the sample).
""",
'00c0ead0':"""// CStreamSoundBank::DeleteDriver(CDriver* driver) -- deletes a driver: its destructor, then the memory; a null pointer is let through
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EAD0, 29 bytes (`ret 4`).
// Callees: CDriver::~CDriver 0x00C1E260 (takes the driver out of the bank's list), operator delete 0x00BFE9BC.
""",
'00c1d810':"""// CStreamedSample::GetReadLength() -- how many bytes are read for the sample: the bytes of its first block that stand before it, and its own length
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D810, 13 bytes.
// Callee: CSample::GetStreamBlockPrefix 0x00C1E9C0. The length is the first word of the format, +8 of the sample.
""",
'00c1eb10':"""// CSample::~CSample() -- takes the sample out of the pointer array of its bank
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EB10, 19 bytes. Stores the class's own table 0x012B3404, then removes itself from the array at +0x2C
//   (m_samples) of the bank m_pHost (+4).
"""}
for a,h in T.items():
    p=glob.glob(X+'*/*/*_%s.cpp'%a)[0]; t=open(p,encoding='latin-1',newline='').read(); assert t.count(PORT)==1 and '\r' not in t,a
    t=h+t[t.index(PORT):]; os.remove(p); open(p,'w',encoding='latin-1',newline='').write(t); print(a,max(map(len,h.split('\n'))))
