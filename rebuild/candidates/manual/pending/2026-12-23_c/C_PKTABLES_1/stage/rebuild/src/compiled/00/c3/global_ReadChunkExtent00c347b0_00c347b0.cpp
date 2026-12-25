// ReadChunkExtent_00c347b0(void*, void*, long*, long*) -- EH-framed `__fastcall`: a 0x48-byte CChunkedFileChunk (vtable 0x012B4FAC over the CWADFile base 0x012B4F9C, words +4/+0xc zeroed inline) is opened on the stack with the two register arguments (@ 0x00C42850, state 0); -1 when the open fails, else the two out words receive (+0x40 - first + +4) and (+0x30 - +8 + +0x40) and 0 is returned; the inlined destructor stores the base vtable and closes the file (@ 0x00C426E0)
// Leaf: ?ReadChunkExtent_00c347b0@@YIJPAX0PAJ1@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C347B0, oracle length 177 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,48h ; xor eax,eax ; push esi ; mov esi,ecx ; mov [esp+8],eax ; mov [esp+10h],eax ; mov dword ptr [esp+4],012B4FACh ; push edx ; push esi ; lea ecx,[esp+0Ch] ; mov [esp+5Ch],eax ; call Open ; test al,al ; mov dword ptr [esp+4],012B4F9Ch ; mov dword ptr [esp+54h],-1 ; jne ok ; lea ecx,[esp+4] ; call Close ; or eax,-1 ; ... ret 8 ; ok: mov eax,[esp+44h] ; mov edx,[esp+8] ; mov ecx,eax ; sub ecx,esi ; mov esi,[esp+0Ch] ; add ecx,edx ; mov edx,[esp+5Ch] ; mov [edx],ecx ; mov ecx,[esp+34h] ; mov edx,[esp+60h] ; sub ecx,esi ; add ecx,eax ; mov [edx],ecx ; lea ecx,[esp+4] ; call Close ; ... xor eax,eax ; ... ret 8
// The derived destructor (@ 0x00C34780, the unwind funclet's target) stores the base vtable and
// tail-jumps to Close; the base vtable store is hoisted above the branch. The manifest label is
// a description; the open callee's label (CCompressorZlib::ParseWaveHeader) is propagated.
#include "libpk/CPKRiffReader.h"

CPKRiffReader::~CPKRiffReader()  // 0x00C34780
{
}

long __fastcall ReadChunkExtent_00c347b0(void* first, void* second, long* outStart, long* outEnd)
{
    CPKRiffReader chunk;
    if (!chunk.Open(first, reinterpret_cast<unsigned long>(second)))
        return -1;
    *outStart = reinterpret_cast<long>(chunk.m_pBuffer) + (chunk.m_dataOffset - (long)first);
    *outEnd = chunk.m_dataSize - chunk.m_position + chunk.m_dataOffset;
    return 0;
}