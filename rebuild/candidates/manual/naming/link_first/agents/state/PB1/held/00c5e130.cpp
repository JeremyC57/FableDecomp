// CSalEvent::void Close() -- close the Win32 handle at +4 (CloseHandle @ IAT 0x0143FE30) and clear it
// Leaf: ?Close@CSalEvent@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from the shared stand-in
//   ?CloseHandle_00c5e130@CHandleOwner_00c5e130@@QAEXXZ to ?Close@CSalEvent@@QAEXXZ, the spelling the landed caller 0x00C5E650 already binds
//   here (descriptive, one source: caller binding; no PDB, map or header name). Rename-only: the object is bit-identical apart from the
//   symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E130, length 26 bytes.
// The chunk label is propagated; named by its effect (one of two byte-identical bodies). Shape: `ret`.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);   // IAT 0x0143FE30
struct CSalEvent {
    long  m_0;
    void* m_hHandle;                               // +0x04
    void Close();
};

void CSalEvent::Close()
{
    if (m_hHandle) {
        CloseHandle(m_hHandle);
        m_hHandle = 0;
    }
}