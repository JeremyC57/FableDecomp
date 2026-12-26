C={}; exec(open(M+'cb4_C_OTHTAB_2/readme_items.py').read(),C)
TITLE='animation states and entity events write whole class tables, NROWS rows'
SUBJECT=C['SUBJECT']; BODY=C['BODY']
PROBLEM='Most of these rows were landed with small local classes. The base class of the entity events had one slot in them where Fable.exe has five, the animation states had one or two of six, and some callees had a made-up name.'
I=C['ITEMS']
ITEMS=I[1:4]+['''**Homes that become pick-any (rule of 2026-12-19).** All five are on the MAY list of home_change.py.

- 0x00710900 `~C3DAnimationTransitionState`, 0x00A3D460 `~CSharedData` and 0x009825C0 `~CEventVillagerInteraction`: the type records of Ego_r.pdb and FableWin.pdb mark the destructor as made by the compiler, and the source has the implicit form.
- 0x009156C0, the constructor of `CEventChildHurtGoToMother`: a function of the class body. FableWin.pdb has the functions of the .cpp file first, up to `SendMessageToMother`, and then this constructor among the functions of the class body; Fable.exe has the same order. Nothing in Fable.exe refers to it. As a plain constructor in the .cpp file it is not expanded in 0x00915290 (129 to 141 bytes, Fable.exe has 185).
- 0x00982320, the constructor of `CEventVillagerInteraction`: a function of the class body. In FableWin.pdb it stands directly behind `AIAction_InteractWith` (0x00981410), in Fable.exe among the functions made on demand (0x00981FB0 to 0x00982390). Nothing in Fable.exe refers to it. 0x00981410 has it expanded at 0x0098165C to 0x009816A7, store by store like the home.''',
'''**A cured helper of the animation states.** 0x00A3BF10 (`C3DAnimationBlendState::CreateInterpolate`) comes into the kit for its copy of the deleting destructor of `C3DAnimationTransitionState`, which is now the body of 0x007108E0. The class table it writes was right.''']
OPEN='''0x0084B010 (constructor of `CEventExpressionPerformedTo`) and 0x009041A0 still write table 0x01274240 without `GetLifeTime` 0x00810EE0; 0x008116D0, 0x0084AEE0 and 0x00812130 hold the table of `CEventShownItem` 0x012723D8. Both classes follow in the next table kit, with 0x0084B690 and 0x0084B670.'''
X='the class on the base `CEventBase` with its five slots, and its own virtual functions'
WHAT={'FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA_ACCESS':'the private class `CSharedData` can be named by the helper that makes the compiler write its destructor','FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL':'the declaration of the constructor 0x00B81E00',
'FABLE_RETAIL_CEVENTCHILDHURTGOTOMOTHER_CTOR_FORCEINLINE':'the constructor 0x009156C0 is expanded in 0x00915290, as in Fable.exe','FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE':X,'FABLE_RETAIL_CEVENTFIREDSHOT_CANONICAL_BASE':X,'FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE':X,
'FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR':'the empty destructor of `CEventBase` in the class; 0x00811BE0 and 0x009825C0 have it expanded','FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR':'the destructor is left to the compiler'}
