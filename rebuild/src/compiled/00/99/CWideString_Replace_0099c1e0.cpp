// CWideString::Replace(const CWideString& What, const CWideString& With) -- every place that has the text of What gets the text of With
// Leaf: ?Replace@CWideString@@QAEXABV1@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099C1E0, 609 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 108-130.
// Callees: wcsstr 0x00BFEB2E, wcslen 0x00BFED94, CWideString(const wchar_t*) 0x0099B6B0, operator+= 0x0099B8D0, MakeOwnCopyOfData 0x0099B560, std::basic_string<unsigned short>::append<const unsigned short*>(first, last, forward_iterator_tag) 0x0099C7E0, AllocStringData 0x0099B3C0, UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
