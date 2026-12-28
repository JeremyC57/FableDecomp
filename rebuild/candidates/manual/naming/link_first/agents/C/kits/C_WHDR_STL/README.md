# C_WHDR_STL: STLport helper headers for the rows that write wrong copies of vector, list, map and tree members (headers only)

Account C link-first kit, wrong copies. 17 headers below `stlport/`: 3 changed, 14 new. No row, no test, no name, no table line. Every new switch is off by default and nothing uses a new
header yet; the rows follow in the kits of the combined order.

**On top.**

- **No landed row changes.** The gate's step 4b compares the preprocessed text of every landed row (source and test) that reaches one of the three changed headers, with the head's headers and with these. Result: 32,156 readers, 0 differ.
- **Scaffolding.** VC7.1 compiles a template member in the optimize state at the end of the file, and an explicit specialisation in the state at its own place. In Fable.exe some of these members are
  size code and others speed code, whatever the calling file is. The new headers give the STLport 4.6 text as inline specialisations in the state of the home, so a file of the other kind writes the copy that
  Fable.exe has. Each says so in its head comment.
- **Inline controls.** Each one has an `// Inline-budget:` line with the place in Fable.exe that shows it. None of them acts while its switch is off or its header is not included.

## Changed headers

| Header | New switch (`FABLE_RETAIL_` left out) | What it does | First row |
|---|---|---|---|
| `fable_containers.h` | STLP_TRUE_TAG_POD | `__true_type` without a constructor, as with CAMERA_ROOT_ASSIGN_PASS33 | 0x00AC2BE0 |
| | STLP_VECTOR_ASSIGN_GROW_FORCEINLINE | operator= expands `_M_allocate_and_copy` and `_M_clear` in its grow arm (0x00433DF0) | 0x00CD3F50 |
| | STLP_VECTOR_FILL_ASSIGN | declares and defines `assign(n, x)` and `_M_fill_assign` | 0x006860F0 |
| | STLP_VECTOR_ERASE_CONST_SOURCE | range erase copies from const pointers (0x0088A520 calls 0x00889830) | 0x008884D0 |
| | STLP_VECTOR_RANGE_INSERT_COPY_PTRS | range insert of pointers ends in `__copy_ptrs` (0x008F28A0); only with STLP_VECTOR_RANGE_INSERT_POINTER_RANGE | 0x008F2280 |
| | STLP_VECTOR_FILL_INSERT_NOINLINE | `_M_fill_insert` stays in sight and is called (0x00440F00 calls 0x00AFE7C0) | 0x00AFCC30 |
| | STLP_SORT_FINAL_INSERTION_FASTCALL_BODY | `__final_insertion_sort` as an ordinary fastcall template (0x00827350) | 0x00821850 |
| | STLP_BOOL_VECTOR_GROW_SIZE_OWNERS | includes `fable_vector_bool_grow_size.h` before the resize of vector<bool> | 0x00AC2BE0 |
| | STRIPIFIER_VECTOR_COPY_CTOR_PLAIN | leaves the forced copy constructor of vector<unsigned short> out (0x00A87090 is called) | 0x00F3E6B0 |
| `fable_map.h` | STLP_RB_GLOBAL_DECREMENT_SIZE_BODY_LIP_SYNC | the size body of `_M_decrement` also in files with PASS22_LIP_SYNC_SAMPLE_READ | 0x00632990 |
| | STLP_STRING_ITERATOR_PREVIOUS_SPEED_OWNER | the iterator of set<CCharString> steps back in speed code (0x004AA220) | 0x00CBFB7D |
| | STLP_TREE_MINSERT_RIGHT_NODE_CALLED | `_M_insert` calls `_M_create_node` in its right arm (0x006DCB4D) | 0x006DCB20 |
| | STLP_SET_CLEAR | declares `set::clear` | 0x009C8990 |
| | STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER | insert of map<unsigned long, unsigned long> as size code (0x004313E9, 0x00431363, 0x00431471) | 0x00A8B990 |
| | STLP_TREE_MFIND_LONG_LONG_SIZE_BODY | `_M_find` of map<long, long> as size code (0x00592F92) | 0x006D0630 |
| `fable_nuisystem_list_owners.h` | STLP_NUISYSTEM_COMPONENT_LIST_DTOR_DEFAULT | the component list keeps the template's own clear and destructor; the range insert 0x0042B4C3 is called | 0x00531EC0 |

These are the 16 new switches. The two old switches named in the table keep their meaning.

## New headers

| Header | Members | Rows that wait for it |
|---|---|---|
| `fable_component_list_size.h` | list<CComponent*>, eight members, size code (0x0042ABAF, 0x0042ABCA, 0x0042A18F, 0x0042A008, 0x0042AB8A, 0x0042B4C3, 0x0042B945, 0x0042BF06) | 0x0061B610 0x00622A00 |
| `fable_vector_bool_fill_ctor_size.h` | vector<bool>(n, x) 0x00451583, its base 0x00450CCC | 0x00B3BE10 0x00B3C5D0 |
| `fable_vector_bool_grow_size.h` | vector<bool>: 0x004676EF, 0x00467831 | 0x00AC2BE0 0x00F3E120, through the switch above |
| `fable_vector_bool_overflow_size.h` | vector<bool>: 0x00467831 alone | 0x0053822B |
| `fable_vector_byte_size.h` | vector<unsigned char>: 0x00485B6C, 0x00485F3A, 0x004861DF, 0x00485B18, 0x00486189 | 0x004A21F0 0x009A3640 0x009FED30 0x00B3BE10 0x00B3C5D0 |
| `fable_vector_c3dvector_grow.h` | vector<C3DVector>: 0x0066E370 | 0x0066CF00 0x0074A5D0 0x007DDA30 0x00A91640 |
| `fable_vector_ccharstring_dtor.h` | declares the destructor of vector<CCharString>, 0x00414EA0 | 0x00455DFF 0x004564EB 0x005954AD |
| `fable_vector_ccharstring_grow_speed.h` | vector<CCharString>, speed code: 0x00414EA0, 0x0044BFF0, 0x00433530, 0x00433040 | 0x0058AF10 0x00597228 0x005F6E40 |
| `fable_vector_counted_component_speed.h` | vector<CCountedPointer<CComponent> >, speed code: 0x00535900, 0x005359D0, 0x00535AD0, 0x00535420, 0x00534760, 0x005347A0 | 0x005B76D1 0x005B8743 |
| `fable_vector_float_copy_size.h` | vector<float> copy constructor 0x00477428 with 0x00450E3A and 0x0045EFE5 | 0x0045709B 0x0045773E 0x00678760 |
| `fable_vector_long_assign_size.h` | vector<long>::operator= 0x00454886 | 0x007FECB0 0x00828710 0x00F37660 |
| `fable_vector_long_speed.h` | vector<long>, speed code: 0x00440590, 0x00440990, 0x00440F00, 0x004428F0 | 0x00597228 0x005C71AA 0x005F6793 0x005F6E40 |
| `fable_vector_save_list_size.h` | 0x004861F7, 0x0048623F, 0x00485D1A, 0x00485FE8 | 0x0047FE83 0x00597DF7 |
| `fable_vector_ulong_size.h` | vector<unsigned long>: 0x00464ACE, 0x0046496F, 0x00464931 | 0x00B3C5D0 |

`fable_vector_bool_grow_size.h` and `fable_vector_bool_overflow_size.h` define the same member; each stops with `#error` when the other is there.

## Evidence

- **Trial.** The 61 prepared rows that use one of these switches or headers were compiled with them, together with the prepared engine headers of the order. In 60 the row's own function equals Fable.exe over its
  whole length (0x009A3640 was compared with the object of the head, which it equals; its name holds a hash of the file, so the tool does not find it by name).
- **One row does not come right with its prepared text, and not because of a header:** 0x00CBFB7D has 74884 bytes for 74778. That text adds a naming change to the finished draft; the draft alone,
  with the same headers, equals Fable.exe. It is work of C_NFAULT_1.
- **Before the gate:** none of the 16 new switches stands in any file below `rebuild/include`, `rebuild/src` or `rebuild/tests` at the head.

## Not checked

- Whether every copy that these 61 rows write is right: that is the work of their kits, each of which is measured by itself.
- The game was not run.

**Gate.** The full gate passed on FullDecomp-C 8cec4f35e9; stage sha 5634b6de11e04227b42a7609ee18b10fd51745f4.

## Landing

- Queue subject: `tools: STLport helper headers for the rows that write wrong copies (3 changed, 14 new, every switch off by default, no row changes)`
- Body: `Wrong-copy work (account C). stlport/fable_containers.h, fable_map.h and fable_nuisystem_list_owners.h get 16 opt-in switches, and 14 new headers give members of vector and list in the optimize state that Fable.exe has them in. No landed row's preprocessed text changes. The rows follow in the kits of the combined order.`
