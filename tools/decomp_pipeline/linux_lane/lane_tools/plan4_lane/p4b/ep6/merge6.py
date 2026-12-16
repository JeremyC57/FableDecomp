import hashlib, os
S=os.environ['S']; E=S+'/p4b/ep6/edits'; sha=lambda b: hashlib.sha1(b).hexdigest()
files=sorted(os.path.relpath(os.path.join(r,f),E) for r,_,fs in os.walk(E) for f in fs)
own={'00cbfb7d':open('rebuild/oracles/self_symbols.tsv').read().split('\n00cbfb7d\t')[1].split('\t')[0].split('\n')[0],
     '00e64fb0':'?Main@CChickenMaster@CV_ChickenKickingScript@NScript@@EAEXXZ',
     '00e81b40':'?GetBiggestFishWeight@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEMXZ',
     '006deee0':'?GlobalUpdate@CTCTrophy@@UAEX_N@Z'}
H='?HACK_GameInfoString@@3VCWideString@@A'; G='?g_ScriptFormattedText@@3VCWideString@@A'
ren=[(G,H,a) for a in ('00cbfb7d','00e64fb0','00e81b40','01224c83')]+[
 ('?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUSPendingLoadedGlyph@1@A','?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A','01223fc0'),
 ('?InstructionsText@CTCTrophy@@2PAVCCharString@@A','?InstructionsText@CTCTrophy@@0QBVCCharString@@B','0121e3a0'),
 ('??0?$CCountedPointer@VCGlyphBlock@@@@QAE@XZ','??0?$CCountedPointer@VCBankFileAsyncData@@@@QAE@XZ','01223fc0'),
 ('??1?$CCountedPointer@VCGlyphBlock@@@@QAE@XZ','??1?$CCountedPointer@VCBankFileAsyncData@@@@QAE@XZ','01223fc0'),
 ('??0SPendingLoadedGlyph@NStreamingFontBankGlobals@@QAE@XZ','??0PendingLoadedGlyph@@QAE@XZ','01223fc0'),
 ('??1SPendingLoadedGlyph@NStreamingFontBankGlobals@@QAE@XZ','??1PendingLoadedGlyph@@QAE@XZ','01223fc0'),
 ('?InstructionsText@CTCTrophy@@2PAVCCharString@@A','?InstructionsText@CTCTrophy@@0QBVCCharString@@B','006deee0'),
 ('?NullString@CScriptThing@@2VCCharString@@A','?NullString@CScriptThing@@1VCCharString@@A','01224c50')]
tdel=[(G,'0143e908','00e64fb0','every binder (0x00CBFB7D, 0x00E64FB0, 0x00E81B40, 0x01224C83) was respelt onto the PDB name HACK_GameInfoString'),
 ('?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUSPendingLoadedGlyph@1@A','013c82f8','0122a610','the initializer 0x01223FC0 now spells the PDB symbol (shared engine/PendingLoadedGlyph.h) and the thunk 0x0122A610 is its thin row'),
 ('?InstructionsText@CTCTrophy@@2PAVCCharString@@A','013bab84','0121e3a0','both binders (0x0121E3A0, 0x006DEEE0) take the PDB private const spelling (CTCTrophy.h opt-in)'),
 ('?NullString@CScriptThing@@2VCCharString@@A','0143e8ec','01224c50','the initializer 0x01224C50 now spells the protected static as every other binder does')]
fix={'0122ae6a':'rebuild/src/compiled/01/22/StaticInitialization_E1constructthewidestringat0143e908andregisterits_01224c83.cpp',
     '0122a610':'rebuild/src/compiled/01/22/NStreamingFontBankGlobals_EgPendingLoadedGlyphs_01223fc0.cpp',
     '012294d0':'rebuild/src/compiled/01/21/CTCTrophy_EInstructionsText_0121e3a0.cpp',
     '0122ae60':'rebuild/src/compiled/01/22/staticinit_CScriptThingNullString_01224c50.cpp'}
for K in ('P4B_EP6','P4B_EP6a'):
    KD=f'{S}/p4b/kits/{K}'; ADV=f'rebuild/candidates/manual/pending/2026-12-15_plan3/{K}'
    with open(KD+'/FILES.tsv','a') as fl:
        for p in files:
            b=open(E+'/'+p,'rb').read(); d=f'{KD}/stage/{p}'; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
            fl.write('\t'.join([p,sha(b),str(b.count(b'\n')),f'{ADV}/stage/{p}','replace',sha(open(p,'rb').read())])+'\n')
    with open(KD+'/OWNERS.tsv','a') as o:
        for a,l in own.items(): o.write(f'{a}\t{l}\n')
    with open(KD+'/RENAME.tsv','w') as o:
        o.write('old\tnew\taddress\tnote\n')
        for x,y,a in ren: o.write(f"{x}\t{y}\t{a}\t{K}: datum respell onto the PDB spelling (pool 3 identity / R10)\n")
    with open(KD+'/TABLE_CHANGES.tsv','a') as o:
        for x,t,w,why in tdel: o.write(f"delete\t{x}\t{t}\t{w}\t{K}: {why}\n")
    with open(KD+'/DESCRIPTIVE.tsv','a') as o:
        o.write(f"delete\t0143e908\t{G}\t-\twas:{G} {K}: retired; the name is HACK_GameInfoString (Ego_r + FableWin `dynamic initializer for 'HACK_GameInfoString'` in dene_scripting_tools.obj, placed by .CRT$XCU order with the row's own name withheld, R10; Ego_d PUB32 data symbol, one PDB)\n")
    for fn in ('DATUM_WITNESSES.tsv','stage/rebuild/oracles/datum_witnesses.tsv'):
        p=f'{KD}/{fn}'
        if not os.path.exists(p): continue
        ls=open(p).read().split('\n')
        thin={l.split('\t')[0]:l.split('\t')[0] for l in open(KD+'/FILES.tsv').read().splitlines()[1:]}
        for i,l in enumerate(ls):
            q=l.split('\t')
            if len(q)>3 and q[0] in fix:
                tp=[x for x in thin if x.startswith('rebuild/src/compiled/') and x.endswith(q[0]+'.cpp')][0]
                q[3]=hashlib.sha1(open(f'{KD}/stage/{tp}','rb').read()+open(f'{E}/{fix[q[0]]}','rb').read()).hexdigest(); ls[i]='\t'.join(q)
        open(p,'w').write('\n'.join(ls))
    fl=open(KD+'/FILES.tsv').read().split('\n')
    for i,l in enumerate(fl):
        q=l.split('\t')
        if q[0]=='rebuild/oracles/datum_witnesses.tsv':
            b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
    open(KD+'/FILES.tsv','w').write('\n'.join(fl))
    lq=[l for l in open(KD+'/LEAFEQ.tsv').read().split('\n') if not (l.startswith('0122ae7e') and 'inline destructor' in l)]
    open(KD+'/LEAFEQ.tsv','w').write('\n'.join(lq))
print('merged',len(files))
# EP6 step 2: the initializer rows' own datum witnesses (they are not the table witness of their datum) and the table adds of the new spellings
iw=[('01224c99','0143e90c','?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A','rebuild/src/compiled/01/22/global_dynamicinitializerforpGlobalScriptDef_01224c99.cpp'),
    ('01224c83','0143e908',H,fix['0122ae6a']),('01223fc0','013c82f8','?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A',fix['0122a610']),
    ('0121e3a0','013bab84','?InstructionsText@CTCTrophy@@0QBVCCharString@@B',fix['012294d0']),('01224c50','0143e8ec','?NullString@CScriptThing@@1VCCharString@@A',fix['0122ae60'])]
tadd=[('add',H,'0143e908','01224c83','the PDB name of the datum (R10 identity; Ego_d PUB32, one PDB), bound by 0x00E64FB0 / 0x00E81B40 / 0x00CBFB7D / 0x01224C83 after the respell'),
      ('add','?InstructionsText@CTCTrophy@@0QBVCCharString@@B','013bab84','0121e3a0','Ego_d PUB32 (one PDB): private static const array; bound by 0x006DEEE0 and 0x0121E3A0 after the respell')]
for K in ('P4B_EP6','P4B_EP6a'):
    KD=f'{S}/p4b/kits/{K}'
    lines=[]
    for r,d,sym,src in []:   # step 4w accepts witness lines for Option S thin rows only: the initializer rows close through table witnesses instead
        p=E+'/'+src if os.path.exists(E+'/'+src) else src
        lines.append('\t'.join([r,d,sym,sha(open(p,'rb').read()),f'{K}: the initializer row\'s compiled _$E1 binds this datum (it is not the table witness); R501-1']))
    for fn in ('DATUM_WITNESSES.tsv','stage/rebuild/oracles/datum_witnesses.tsv'):
        p=f'{KD}/{fn}'
        if not os.path.exists(p): continue
        t=open(p).read().rstrip('\n')+'\n'+'\n'.join(lines)+'\n'; open(p,'w').write(t)
    with open(KD+'/TABLE_CHANGES.tsv','a') as o:
        for a,x,t,w,why in tadd: o.write(f"{a}\t{x}\t{t}\t{w}\t{K}: {why}\n")
    fl=open(KD+'/FILES.tsv').read().split('\n')
    for i,l in enumerate(fl):
        q=l.split('\t')
        if q[0]=='rebuild/oracles/datum_witnesses.tsv':
            b=open(f'{KD}/stage/{q[0]}','rb').read(); q[1]=sha(b); q[2]=str(b.count(b'\n')); fl[i]='\t'.join(q)
    open(KD+'/FILES.tsv','w').write('\n'.join(fl))
print('step 2 done')
import shutil
for K in ('P4B_EP6','P4B_EP6a'):
    for f in ('T3_ADD.tsv','RESIDUAL_OK.tsv'): shutil.copy(f'{S}/p4b/ep6/{f}', f'{S}/p4b/kits/{K}/{f}')
shutil.copy(f'{S}/p4b/ep6/EXPECTED_MOVES.tsv', f'{S}/p4b/kits/P4B_EP6/EXPECTED_MOVES.tsv')
print('extras copied')
for K in ('P4B_EP6','P4B_EP6a'): open(f'{S}/p4b/kits/{K}/HDR_AS_HEAD.txt','w').write('0121f86f\n')
print('hdr_as_head')
for K in ('P4B_EP6','P4B_EP6a'):
    p=f'{S}/p4b/kits/{K}/LEAFEQ.tsv'; t=open(p).read()
    o='0122a610\t_$E2\t_$E2\t\t?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A'
    assert o in t; open(p,'w').write(t.replace(o,'0122a610\t_$E2\t_$E2\t?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUSPendingLoadedGlyph@1@A\t?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A'))
print('leafeq map fixed')
