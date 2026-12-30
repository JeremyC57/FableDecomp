// std::map<unsigned long, CFileObject*>::operator[](const unsigned long& key) -- the file-object-by-UID map's subscript: lower_bound the key, insert {key, null} at that hint when absent, return a reference to the mapped pointer
// Grade: RELOCATION_MATCH -- chunk-422 recipe: insert_unique(hint, v) 0x00991030 receives the pair temporary's address; a same-TU noinline stand-in that never keeps it lets VC7.1 store the pair's zero second after the hidden-result push, as retail (the "pair zero-store scheduling" residue earlier passes called a lane gap).
// Leaf: ??A?$map@KPAVCFileObject@CThreadedFileManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@@4@@std@@QAEAAPAVCFileObject@CThreadedFileManager@@ABK@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009913D0, length 128 bytes (115 + int3 padding), `ret 4`.
// Callees: std::_Rb_tree<unsigned long, pair<const unsigned long, CFileObject*>, ...>::insert_unique(iterator, const
// value_type&) @ 0x00991030 (the hint insert; manifest "map_operator_square_bracket_uint"), iterator through the hidden
// pointer -- homed on this function's dead key-argument slot.
// Identity: CThreadedFileManager::Objects (+0x13C retail) = map<unsigned long, CThreadedFileManager::CFileObject*> (PDB);
// the twin for the device queues' map<CPendingObjectSortKey, CFileObject*> is 0x00991350. The manifest's
// "CThreadedFileManager_AddObject" is propagated from the caller.
// Shape: STLport 4.6 map::operator[] -- `i = lower_bound(k); if (i == end() || key_comp()(k, i->first)) i = insert(i,
// value_type(k, T())); return i->second;` with _M_lower_bound inlined (key hoisted into ebx after the root test).
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_FIND_TEMPLATES   // _Rb_tree::find 0x009902D0 is a member template
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_CFILEOBJECT_PUBLIC
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"

// Only operator[] is instantiated: with the whole class the object also held an unused copy of find (0x009902D0) under its former name.
template CThreadedFileManager::CFileObject*& std::map<unsigned long, CThreadedFileManager::CFileObject*>::operator[](const unsigned long&);
