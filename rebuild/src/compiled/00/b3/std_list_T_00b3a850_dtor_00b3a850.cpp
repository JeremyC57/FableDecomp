// std::list<T_00b3a850>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x00B3A760) then free the sentinel node
// Leaf: ??1list_T_00b3a850@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/b3/CActiveFile_OnReadFinished_00b3a850.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x00B3A760) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3A850, 25 bytes.

extern "C" void __cdecl free(void*);
class CEngineInternalAttachedPrimitiveInfo;
namespace std {
template <class> class allocator; template <class, class> class _List_base; template <> class _List_base<class CEngineInternalAttachedPrimitiveInfo, class std::allocator<class CEngineInternalAttachedPrimitiveInfo> > { public: void clear(); }; typedef _List_base<class CEngineInternalAttachedPrimitiveInfo, class std::allocator<class CEngineInternalAttachedPrimitiveInfo> > BaseOf_list_T_00b3a850;   // 0x00B3A760 (_List_base::clear, out of line)
struct list_T_00b3a850 : public BaseOf_list_T_00b3a850  {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)

    ~list_T_00b3a850();
};
}
std::list_T_00b3a850::~list_T_00b3a850()
{
    clear();
    if (_M_node)
        free(_M_node);
}
