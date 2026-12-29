# A_HEAP_1: the object heaps of the light manager get one class text, 19 rows

Account A link-first kit, part of the clean-up before the next test build. Queue subject: the object heaps of the light manager get one class text, 19 rows.

## What was wrong

Fable.exe has six functions of the template CDynamicObjectHeap for each of three sizes: <12,16>, <72,16> and <56,16>. Each of the 18 rows had a class of its own or a part of the text. Two of the deleting destructors (0x00B496E0, 0x00B49710) made a heap with a stand-in constructor that did nothing or passed its argument to the base. That copy has the name of the real constructor (0x00B48CB0, 0x00B48D80), whose rows had stand-in copies of the deleting destructor in turn. So no order of the two objects in a link was right: the pairs stand in rebuild/oracles/link_order_rings.tsv.

## What the kit does

- **One text.** The bodies of the constructor, Alloc, Release and CreateMoreBlocks stand in engine/CDynamicObjectHeap.h, behind the new switch FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES. Only rows of this kit set it. The other readers of the header have the same text as before (132 readers preprocessed, 18 differ, all rows of this kit).
- **One file for each size.** 0x00B48BE0, 0x00B48CB0 and 0x00B48D80 hold the template instance; the other 15 rows include them (OPTION_S.tsv). All six functions of a size come from one object, each equal to Fable.exe.
- **CreateMoreBlocks** writes the link of an entry twice, as Fable.exe does (0x00B48F55 and 0x00B48F5E). The rows had a helper FreeObject for that, a name that no PDB has. The helper is gone; the two stores stand in the loop.
- **One name.** 0x00B49010 is private in FableWin.pdb: `?CreateMoreBlocks@?$CDynamicObjectHeap@$0DI@$0BA@@@AAEXXZ`. The row, 0x00B49660 and the caller 0x00B480E0 had the public spelling. In 0x00B480E0 the declaration of its local class moves under `private:`; nothing else changes there.
- **Tests.** The 18 tests ran models with other classes (0x00B495F0 only printed its line). They now run the bodies of the shared header on a real heap.

No home change: all 18 functions are pick-any before and after. No function of the kit changes its bytes. No device, no new class.

## After landing

The lines of 0x00B48BE0/0x00B496B0, 0x00B48CB0/0x00B496E0 and 0x00B48D80/0x00B49710 leave rebuild/oracles/link_order_rings.tsv.
