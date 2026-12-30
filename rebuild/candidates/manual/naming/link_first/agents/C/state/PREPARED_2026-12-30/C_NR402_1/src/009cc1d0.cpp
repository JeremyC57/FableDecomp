// CBankFile::GetEntrySymbol(unsigned long) const -- a copy of the entry's symbol string, or an empty string when the bank has no symbols
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC1D0, oracle length 57 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
//
// Retail bytes:  mov eax,[ecx+8] ; cmp eax,[ecx+0Ch] ; push esi ; mov esi,[esp+8] ; jne S ; push -1 ; push offset "(Unknown)" ; mov ecx,esi ;
//                call CCharString(const char*, long) ; mov eax,esi ; pop esi ; ret 8 ; S: mov ecx,[ecx+8] ; mov edx,[esp+0Ch] ; lea eax,[ecx+edx*4] ;
//                push eax ; mov ecx,esi ; call CCharString(const CCharString&) ; mov eax,esi ; pop esi ; ret 8
// The string is returned through the hidden result pointer (a class with a user copy constructor),
// `ret 8` popping it and the index.  An empty Symbols array (first == last) yields the literal
// "(Unknown)" with the -1 length (the explicit two-argument constructor), otherwise element `index`
// of the 4-byte-element array is copy-constructed into the result.  The first pointer is re-read
// for the element (retail does not CSE it with the emptiness test), the mark of an element reached
// through the array's iterator object (`*(begin() + index)`) rather than a raw subscript.
// Leaf: ?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z
// Flags: /O2 /Oy /W3
// The function stands in the file of FindIndicesByFilename 0x009CCEF0, which expands it; that file is included here and has all of the text.
#include "../src/compiled/00/9c/CBankFile_FindIndicesByFilename_009ccef0.cpp"
