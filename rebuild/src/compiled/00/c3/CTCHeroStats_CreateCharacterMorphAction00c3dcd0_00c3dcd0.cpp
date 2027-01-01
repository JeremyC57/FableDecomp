// CCodaContext::CreateListener() -- take a listener from the free chain or make a new one, create it and put it into the list; error -9 when there is none
// Leaf: ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DCD0, 260 bytes, thiscall, plain `ret`. Its caller is CODA_ListenerCreate 0x00C33810.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ: the same steps on the same members
//   (m_nMaxListeners +0x74, m_Listeners +0x44); one source.
// Callees: CCodaObjectList::GetFree 0x00C3C9A0, CodaMalloc 0x00C3C360, CCodaObject::CCodaObject 0x00C4CF20, CCodaListener::Create 0x00C40410,
//   ReleaseListener 0x00C3D660, CCodaObjectList::RemoveFree 0x00C3CA30, CCodaObjectList::Add 0x00C3C9B0. SetError is expanded in line
// Option S thin row: the unit is the row of CCodaContext::Create 0x00C3DFD0.
#include "../src/compiled/00/c3/CCodaContext_Create_00c3dfd0.cpp"
