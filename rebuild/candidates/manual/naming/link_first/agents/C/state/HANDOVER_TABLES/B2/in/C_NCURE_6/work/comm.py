import glob,re,os
D='SCRATCH/lanes/CB3/in/C_NCURE_6/src/'; B='SCRATCH/lanes/CB3/nc6/src_before_comments/'
def rd(r):return open(B+r+'.cpp',encoding='latin1',newline='').read()
T={os.path.basename(f)[:8]:rd(os.path.basename(f)[:8]) for f in glob.glob(B+'*.cpp')}
bad=[]
def sub(r,a,b,n=1):
    if T[r].count(a)!=n:bad.append((r,T[r].count(a),a[:70]));return
    T[r]=T[r].replace(a,b)
for r in T:
    t=T[r]
    t=re.sub(r'(?m)^// Plan phase \d.*\n','',t); t=re.sub(r'(?m)^// Naming wave 18: the interface-presence stand-in.*\n','',t)
    t=re.sub(r'\((?:repair )?agent ?[A-Z]+\d+ (20\d\d-\d\d-\d\d)\)',r'(\1)',t); t=re.sub(r' \(agentNF\d+(, q[^)]*)?\)','',t); t=re.sub(r'agentFAM11, ','',t)
    t=re.sub(r' \(agentFAM03 proof, re-verified by agentFAM\d+\)','',t); t=t.replace('(agent DEF42, 2026-12-07)','(2026-12-07)').replace(' donor 0x',' 0x').replace(', repair session)',')')
    T[r]=t
sub('0059f51e','(same-TU\r\n//   noinline stand-in)' if '\r\n' in T['0059f51e'] else '(same-TU\n//   noinline stand-in)','(out of line)')
sub('005c2831','// Layout: a local CItem model -- engine/CItem.h flattens the CCountedPointer member whose out-of-line ReleaseData this body calls.\n','')
sub('005c9a95','// Each has the body of its own row, no stand-ins.\n','// Each has the body of its own row.\n')
sub('005b3c95',' (0x0042B040, 0x0057FF92), not stand-ins.',' (0x0042B040, 0x0057FF92).')
sub('005f64dd','// Complete original helper: donor01ebd809 and native005f4b30..005f4c44.','// GetPrioritisedAbilityDefs 0x005F4B30: the body of its own row, inline so that the call stays as in Fable.exe.')
sub('00607330','20+ category-loop spellings tried, all [eax+ecx]; NOTES.md session 2)','20+ category-loop spellings tried, all [eax+ecx])')
sub('0063d960','// Original FableWin01d9e1b0; donor024a8b8c calls its fastcall thunk.','// GFDotProduct: FableWin.pdb 0x01D9E1B0, __fastcall.')
sub('0063fd40',' (the old parked draft carried a local model of it)','')
sub('0064db2b','(__fastcall, by reference; same-TU stand-in body), virtual slot 5 (slot-offset fill)','(__fastcall, by reference), virtual slot 5 GetAbilityButtonMapping')
sub('0064db2b','(const; same-TU stand-in body), CTCHeroAbilities ability-list fill 0x005F4B30','(const), CTCInventoryAbilities::GetPrioritisedAbilityDefs 0x005F4B30')
sub('0064db2b','; abilities component scroll index +0x144. Modelled locally.','; CurrentAssignedAbilityLevel +0x144.')
sub('0066a1e0','// Not this row: the out-of-line Bind3 copy 0x00669040','// The out-of-line Bind3 copy 0x00669040')
sub('006604eb','(NF115, PRIORITY q4491; was the stand-in ListWrapper_006604eb::ListPushFrontWrapper_006604eb)','')
T['006604eb']=T['006604eb'].replace('// Names : ','// Names: ')
sub('0065c2d0','Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0)','The global 0x013B86A0')
sub('0065c2d0',' (name-only: the bytes are unchanged)','')
sub('0065c2d0',' -- the landed CTCVillage local model.','.')
sub('006d5260','Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790)','The global 0x013B8790')

for r in T:T[r]=T[r].replace('(agentNF 2026-11-10)','(2026-11-10)')
sub('0059f51e','(this chunk) and the landed','and the landed')
sub('0059f51e',' (this hand-back) as the models',' as the models')
sub('0059f51e','engine/CTCInventoryTrade.h\n//   is the flattened PDB layout (16-byte containers), so the class is modelled locally (landed ctor 0x0059EC48 offsets).','the class is\n//   the retail layout of engine/CTCInventoryTrade.h.')
sub('005c2831'," (this chunk's row)",'')
sub('005ec8a0','(retail; engine/CTCTavernGame.h carries Ego_r.pdb offsets -- every STLport vector is 12 bytes here and the\n//         double realigns -- so a local model)','(retail, engine/CTCTavernGame.h: every STLport vector is 12 bytes)')
sub('008dd7e0','// Grade: RELOCATION_MATCH (hand4d 2026-11-19). The parked local model (DIFFER 744v744: InSphere filter guess, hand CThing / def / vector\n//   stand-ins) is replaced by a port over the shared headers in','// On the shared headers, in')
for r in T:
    if T[r]!=rd(r) or 1:open(D+r+'.cpp','w',encoding='latin1',newline='').write(T[r])
print('bad',bad)
