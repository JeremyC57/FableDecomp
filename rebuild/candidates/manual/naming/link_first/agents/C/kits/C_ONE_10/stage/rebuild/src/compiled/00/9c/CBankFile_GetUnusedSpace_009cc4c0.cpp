// CBankFile::GetUnusedSpace() const -- the file size less the file information, the header and the data of every live entry
// Leaf: ?GetUnusedSpace@CBankFile@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC4C0, oracle length 38 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov esi,[edi+0A8h] ; call <entry data total> ; mov ecx,[edi+0A4h] ; mov edx,[edi+0A0h] ; sub esi,ecx ; sub esi,edx ; sub esi,eax ; pop edi ; mov eax,esi ; pop esi ; ret
// Unused bytes = FileSize - FileInformationSize - HeaderSize - (total size of entry data).
// The helper at 0x009CC450 is __fastcall with no arguments (manifest label unverified).
// Retail CBankFile layout. In the shipped binary every std::vector / CArray / map / CVectorMap is
// 4 bytes smaller than in Ego_r.pdb (engine/CBankFile.h), so each container before a member moves
// it 4 bytes earlier: the four CArrays before +0x48 give PDB-0x10 from there on, and the three
// maps + CVectorMap + CArray between +0xAC and +0x110 give PDB-0x24 for ProgressCallback and
// WarningFlag. The members below are the PDB names at their retail offsets.
#define FABLE_RETAIL_CBANKFILE_TOTALDATASIZE_ONE
#include "engine/CBankFile.h"

unsigned long CBankFile::GetUnusedSpace() const
{
    unsigned long fileSize = FileSize;
    return fileSize - FileInformationSize - HeaderSize - GetTotalDataSize();
}
