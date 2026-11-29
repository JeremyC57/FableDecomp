# NF506 item 2: the tp datum binders (F505-1, F505-2)

## D1: 0x00436FB0 (the one stand-in binder of 0x013BA854, CTBaseSingleton<CEngineManager>)
- Edit (tools/datum506.py, datum505's B2 form, one-row unit): the row's local `CTBaseSingleton` model declares the datum as the public
  static `Instance`; it becomes `private: static CCountedPointer<T> PClass; public:` and the three uses in Get are renamed. Get stays a
  public static (its symbol is unchanged). New spelling ?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A:
  Ego_d carved (one PDB set), engine/CTBaseSingleton.h's member, bound by the landed 0x00507650 / 0x00435530 / 0x004FEB70 / 0x00507C30.
- The standalone test models the class and reads the member from main: same rename, `friend int main();` keeps main's reads (R490-3).
- **Unscoped census (R505-1, coordinator):** tools/tpcensus506.py: every landed row whose source or test names CEngineManager (62), plus
  every row including a header that names it (closure: engine/CEngineManager.h, CTBaseSingleton.h, CConsole.h, CFileInstaller.h,
  CSkeletalMorphResourceManager.h): 83 rows compiled at HEAD (tcensus504 cem, 0 NO_OBJ), every symbol naming
  CTBaseSingleton@VCEngineManager read (evidence/TCENSUS_HITS.tsv):
  - old `?Instance@...2V...A`: only 0x00436FB0 itself (UND);
  - new `?PClass@...0V...A`: UND in 0x00435530, 0x004FEB70, 0x00507650, 0x00507C30; DEFINED only by the initializer TU 0x0121DF10 and
    its Option S member 0x01229190 (one TU, the datum's own definition). No other definer, no conflict.
- Gates (chainD_506): vland HEAD = new RELOCATION_MATCH PASS; r449d strict HEADER_POLICY on both sides (not worse, RHP6-1: debt by class
  CTBaseSingleton<CEngineManager>, the row's local model of a class engine/CTBaseSingleton.h declares); objgate ALL_EQ under the
  Instance -> PClass rename; name_gate NO_WORSE; pk 0 NEQ; callee differential / absolute PASS, definers PASS, control flags (rgate504).
  The batch /FORCE linkgate reads "new names defined 0/1" because the datum's definer (the initializer TU 0x0121DF10) is not a batch row
  (NF505's B2 read the same); the definer link (deflink506 with 0x0121DF10 and the four PClass binders) is the gate.
- Table: the row's ?Instance@... line at 0x013BA854 is `delete`d (the table already binds the PDB spelling there, witness 0x00507650);
  the row's binding becomes a DATUM_WITNESSES.tsv line (R501-1; hash = naming_status.row_sha1 = raw sha1 of the new row; the row had no
  line). Tracker dry run (tracker/compare/trkcmp_D1.txt): 0x013BA854 split_fixable -> agree_pdb, and its tp unit 0x0121DF10 /
  0x01229190 standin -> agree_std; nothing else moves, 0 new splits.

## D2: the Instance-form binders of 0x013CAA40 (CConsole) and 0x013CAA68 (CCodeSectionManager), F505-2
- **The unscoped census found 5 binders TP_DATUM_BINDERS.tsv does not list** (tcensus504 d2 over 136 rows: every row naming CConsole or
  CCodeSectionManager plus the header closure, evidence/TCENSUS_HITS.tsv): the old spelling ?Instance@?$CTBaseSingleton@VCConsole@@@@2V...A
  is bound by 0x00413C50, 0x00414C90, 0x00419D90, 0x00634510, and ?Instance@?$CTBaseSingleton@VCCodeSectionManager@@@@2V...A by
  0x009BCF70, 0x009BCFC0, 0x009BD020. All seven model CTBaseSingleton locally with the same public static `Instance` line, so the batch
  takes all seven (datum506g, one unit per datum, as B2 took both of 0x013CA818's binders): after it no landed row binds either Instance
  spelling. The PDB spellings are defined only by each datum's initializer TU (0x012241C0 / 0x0122A900 for CConsole, 0x01224230 /
  0x0122A960 for CCodeSectionManager) and bound by 0x00435530, 0x004B3CE0, 0x004B4260.
- Tests: the same rename; a member read outside the class stays public in the test (TEST_NOTES.tsv; a test binary binds nothing in the
  table).
- Left for later (not B2 form): 0x00687F80 (?g_pConsole@@3UCCountedPointer_CConsole@@A), 0x00414CE0 / 0x004B3A20 / 0x00CB5B90
  (CCodeSectionManager stand-in pointer structs), 0x00406E30 / 0x009A60D0 (0x013CAA28 CDriveManager) and the 19 binders of 0x013B8790
  (CPlayerGui): each declares a global of a stand-in or CCountedPointer type and reads it from a free function or another class's member.
  The PDB datum is a private static of CTBaseSingleton(NoDefaultAlloc)<T>, so these are R481-1 class-port respells (the class type has a
  header): a local `CTBaseSingleton...<T>` model with the private static plus `friend` for the reading function, or the shared header's
  accessor. That is a different shape from B2's (the binder is not a member of the singleton) and needs its own pilot.
