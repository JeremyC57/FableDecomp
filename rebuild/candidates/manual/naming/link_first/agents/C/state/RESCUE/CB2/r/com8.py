# com8.py : comment lines of C_ACTION_8/_9/_10 rows that described the old local classes
import glob,os,re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'
F={os.path.basename(f)[:8]:f for k in ('8','9','10') for f in glob.glob(R+'C_ACTION_%s/e/00*.cpp'%k)}
def s(a,*p):
    t=open(F[a]).read()
    for o,n in p:
        if o in t: t=t.replace(o,n,1)
        elif not n or n not in t: print('NOT FOUND',a,o[:70])
    open(F[a],'w').write(t)
Q="// Layout: CCombatActionBase header is quarantined. Retail base is0x114 bytes; derived bool+0x114, consistent with donor0x12c after container correction. Opaque base data is not accessed here. The genuine polymorphic model is required for constructor vtable stores; the available derived header is flattened.\n"
for a in ('008adfe0','008cc370'): s(a,(Q,"// Layout: the retail base is 0x114 bytes (PDB 0x12c); the derived bool stands at +0x114.\n"))
for a in ('008bcea0','008bcf20','008bcfb0'): s(a,("// The PDB header (CCreatureAction_TeleportOut.h) flattens the base; modelled locally (CCombatActionBase is 0x114 bytes in retail).\n","// CCombatActionBase is 0x114 bytes in retail.\n"))
s('008b7f80',(";\n//   engine/","; engine/") if 0 else ("//   The action classes stay row-local, as at HEAD (a port onto engine/CCreatureAction_PlayCombatAnimation.h's retail branch was not probed: debt).\n",""))
for a in ('008bfc40','008bfca0','008bfd00','008bfd60'): s(a,("//   The row-local base declaration is unchanged; the target reaches it as the same pointer.\n",""))
s('008c4ea0',("// Layout: engine/CCreatureAction_ScorpionCharge.h places ChargeDistance at +0x12c / StartPos at +0x130 (PDB\n// CCombatActionBase is 0x12c bytes, retail 0x114), so `this` is modelled locally 24 bytes lower.\n","// Layout: ChargeDistance +0x114, StartPos +0x118 (PDB +0x12c / +0x130; the PDB CCombatActionBase is 0x12c bytes, retail 0x114).\n"))
s('008ce340',("being 0x114 bytes), so `this` is modelled\n// locally under #pragma pack(1) at +0x114","being 0x114 bytes), so the members stand\n// at +0x114"))
s('008e6a70',("\n// is 0x114 bytes, so `this` is modelled locally with the member at +0x114.","\n// is 0x114 bytes, so the member stands at +0x114."))
s('008f4ef0',(" and `this` is modelled locally; member","; member"))
s('00953300',(" The string is modelled locally\n// so the literal converts implicitly (fable_string.h has no defaulted length). `ret 8`"," `ret 8`"))
s('00976f30',("// Model: rebuild/include/engine/CCreatureAction_JackShotFloat.h is the flattened PDB layout and sits high against the bytes (CCombatActionBase is 0x12c bytes in the PDB, 0x114 in retail: retail containers are 12 bytes), so `this` is a local model with the retail offsets.\n","// Layout: CCombatActionBase is 0x12c bytes in the PDB and 0x114 in retail (retail containers are 12 bytes), so the members stand 24 bytes lower than in the PDB.\n"))
s('00842370',("; no engine header exists for this class, so `this` is modelled locally.","."))
s('00865940',("; no engine header exists for this class, so `this` is modelled locally.","."))
s('00842740',("; the CCharString\n// class is modelled locally so its copy constructor stays out of line.","; the CCharString\n// copy constructor stays out of line."))
s('0087e7a0',("// The PDB header (CCreatureAction_StabbedToDeath.h) flattens the base; modelled locally (retail CCreatureActionBase is 0xa8 bytes).\n","// Retail CCreatureActionBase is 0xa8 bytes.\n"))
s('008ed650',("// No engine header used (the PDB headers flatten the base); modelled locally (retail CCreatureActionBase is 0xa8 bytes).\n","// Retail CCreatureActionBase is 0xa8 bytes.\n"))
for a in ('0087e7a0','008ed650'): s(a,("both names come from inline helpers returning a CCharString by value, so they are built before any argument","both names are temporaries converted from the literals, so they are built before any argument"))
s('008e4640',(" No engine header declares the class (NF533-1). The target reaches the\n//   base ctor's CThing* parameter through a reinterpret_cast (CThingCreatureBase derives from CThing at offset 0; the types stay\n//   forward-declared, as HEAD's model). Was\n"," Was\n"))
s('008ce290',("//   The base constructor 0x00857F30 keeps its landed PAV/PAV binding (its own fix is a separate catalog name), hence &owner, &target.\n",""),("CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30","CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30"))
