// CAIStateGroup_MazeTutorialBattleRespondToLightning::CAIStateGroup_MazeTutorialBattleRespondToLightning() -- base CAIStateGroup_MazeBase() then this class's vtable
// Leaf: ??0CAIStateGroup_MazeTutorialBattleRespondToLightning@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090085D, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],offset CAIStateGroup_MazeTutorialBattleRespondToLightning::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00900720 runs, then the compiler stores this class's vtable (0x0128C314
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Naming kit n08: the base is CAIStateGroup_MazeBase (retail RTTI: this class's direct base; 0x00900720 stores the MazeBase
// vftable 0x0128C1AC and is the landed ??0CAIStateGroup_MazeBase@@QAE@XZ). The row named it CAIStateGroupBehaviourBase (0x009009A7).
struct CAIStateGroup_MazeBase {
    virtual void v00();
    CAIStateGroup_MazeBase();                           // 0x00900720
};

struct CAIStateGroup_MazeTutorialBattleRespondToLightning : CAIStateGroup_MazeBase {
    virtual void v00();                    // this class has its own vtable
    CAIStateGroup_MazeTutorialBattleRespondToLightning();
};

CAIStateGroup_MazeTutorialBattleRespondToLightning::CAIStateGroup_MazeTutorialBattleRespondToLightning()
    : CAIStateGroup_MazeBase()
{
}