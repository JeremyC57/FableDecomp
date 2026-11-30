// NUISystem::CHoverable::OnDeactivate() -- clear dragging flag and unregister from the drag list.
// Leaf: ?OnDeactivate@CHoverable@NUISystem@@MAEXXZ
// Naming (NF524, 2026-11-30; RHP28-2 local-model respell, DEBT: engine/CHoverable.h is a generated flat global `struct CHoverable` with no
//   virtuals and no NUISystem namespace, so it cannot model NUISystem::CHoverable's vftable slot (R520-2 (ii)'s checkable reason)): `protected: virtual` on
//   OnDeactivate (slot 141 of the CHoverable vftable; the local model already has its vfptr: a new trailing slot, no member / vfptr /
//   layout change; no vftable is emitted, no ctor).
//   Self ?OnDeactivate@CHoverable@NUISystem@@QAEXXZ -> ?OnDeactivate@CHoverable@NUISystem@@MAEXXZ (Ego_r.pdb + FableWin.pdb).
// Retail0055bde0 is15 bytes, tail jump ends55bdee; int3 at55bdef; following int3 separates unrelated bodies.
// RTTI0124b2d4 slot141; slot133=0055bbf0 removes this from global013b8ad4 list.
// No shared target header exists. Donor CDraggableInto has only opaque padding here.
namespace NUISystem { class CHoverable { public:
virtual ~CHoverable(); //retail slot0=00559040
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void slot65();
virtual void slot66();
virtual void slot67();
virtual void slot68();
virtual void slot69();
virtual void slot70();
virtual void slot71();
virtual void slot72();
virtual void slot73();
virtual void slot74();
virtual void slot75();
virtual void slot76();
virtual void slot77();
virtual void slot78();
virtual void slot79();
virtual void slot80();
virtual void slot81();
virtual void slot82();
virtual void slot83();
virtual void slot84();
virtual void slot85();
virtual void slot86();
virtual void slot87();
virtual void slot88();
virtual void slot89();
virtual void slot90();
virtual void slot91();
virtual void slot92();
virtual void slot93();
virtual void slot94();
virtual void slot95();
virtual void slot96();
virtual void slot97();
virtual void slot98();
virtual void slot99();
virtual void slot100();
virtual void slot101();
virtual void slot102();
virtual void slot103();
virtual void slot104();
virtual void slot105();
virtual void slot106();
virtual void slot107();
virtual void slot108();
virtual void slot109();
virtual void slot110();
virtual void slot111();
virtual void slot112();
virtual void slot113();
virtual void slot114();
virtual void slot115();
virtual void slot116();
virtual void slot117();
virtual void slot118();
virtual void slot119();
virtual void slot120();
virtual void slot121();
virtual void slot122();
virtual void slot123();
virtual void slot124();
virtual void slot125();
virtual void slot126();
virtual void slot127();
virtual void slot128();
virtual void slot129();
virtual void slot130();
virtual void slot131();
virtual void slot132();
virtual void UnregisterDrag(); //slot133
char nativeBase[0x15c];bool Dragging;
protected: virtual void OnDeactivate();
};
void CHoverable::OnDeactivate(){Dragging=false;UnregisterDrag();}
}