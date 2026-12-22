# HEAP_SCRIPT: the heap helpers of the active entity script map (pair<unsigned __int64,CCountedPointer<CActiveEntityScriptBase> >)
Nothing was compiled. 3 rows edited; homes 00CBB3B0, 00CBBB70, 00CBC470.
00CBB3B0 (__adjust_heap) and 00CBBB70 (__make_heap) have the right self and body already; what was missing is binders with the same name. 00CBC470 is std::sort_heap of the same element. Sources: the landed 00CBBB70, 00CBB3B0 and 00CBD700 agree on element and compare types (CKeyPairCompareLess); helper names are STLport's.
| row | change |
|---|---|
| 00CBC470 | self -> std::sort_heap; the invented Pair_/CountedPointer_/Compare_ types and own AdjustHeap/PushHeap copies go. Retail inlines the pop (counted pointer release included) and calls 00CBB3B0, so __adjust_heap is only declared: SORT_HEAP_BODY without _HEAP |
| 00CBBA60 | self -> std::__pop_heap, distance int; calls the pair's operator= 00CBA520 and 00CBB3B0 |
| 00CBCFC0 | self -> the std::__partial_sort name 00CBD700 already binds; leave namespace N00cbcfc0, declare (not define) __make_heap, __adjust_heap, sort_heap: this drops three private copies |
| 00CBB3B0, 00CBBB70, 00CBD700, 00CBABA0 | nothing |
## Decisions
- 00CBCFC0 loop: retail inlines pop_heap there with __adjust_heap called; take the declaration block of 00A72380 with this element. If the inline operator delete order differs, keep the GetControl detail of the present body inside the shared engine/CCountedPointer.h opt-in the sibling 00CBB3B0 uses, not a local pointer.
- 00CBA520 (pair operator=) has the stand-in self `SCountedRecord_00cba520`; five rows bind `??4?$pair@_K...` and 00CBBA60 joins them here. Its own rename (a compiler-generated operator= of the pair) is not on my list and not needed for this kit.

STATUS: READY TO TRY (compile 00CBC470, 00CBBA60, 00CBCFC0)
