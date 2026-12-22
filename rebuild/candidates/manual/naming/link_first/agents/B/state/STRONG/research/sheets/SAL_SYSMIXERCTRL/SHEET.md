# SAL_SYSMIXERCTRL: GameCODA CSalSysMixerCtrl (SalSysMixerCtrl.obj), one class under four stand-in names

## Names
- 00c71420 ??0CSalSysMixerCtrl@@QAE@XZ. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalSysMixerCtrl.obj defines exactly these five functions; the listings equal retail (Release, the constructor and the destructor compared in full, Create and SetWaveOutVolume by their import calls and order), and SalOpenAL.obj calls them at the same five places as the retail callers. Only 00c716c0 is in the 586 list (B claim of today): claim the other four.
- 00c71430 ?Create@CSalSysMixerCtrl@@QAE_NPBD@Z. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalSysMixerCtrl.obj defines exactly these five functions; the listings equal retail (Release, the constructor and the destructor compared in full, Create and SetWaveOutVolume by their import calls and order), and SalOpenAL.obj calls them at the same five places as the retail callers. Only 00c716c0 is in the 586 list (B claim of today): claim the other four.
- 00c715d0 ?Release@CSalSysMixerCtrl@@QAEXXZ. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalSysMixerCtrl.obj defines exactly these five functions; the listings equal retail (Release, the constructor and the destructor compared in full, Create and SetWaveOutVolume by their import calls and order), and SalOpenAL.obj calls them at the same five places as the retail callers. Only 00c716c0 is in the 586 list (B claim of today): claim the other four.
- 00c71640 ?SetWaveOutVolume@CSalSysMixerCtrl@@QAEXM@Z. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalSysMixerCtrl.obj defines exactly these five functions; the listings equal retail (Release, the constructor and the destructor compared in full, Create and SetWaveOutVolume by their import calls and order), and SalOpenAL.obj calls them at the same five places as the retail callers. Only 00c716c0 is in the 586 list (B claim of today): claim the other four.
- 00c716c0 ??1CSalSysMixerCtrl@@QAE@XZ. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalSysMixerCtrl.obj defines exactly these five functions; the listings equal retail (Release, the constructor and the destructor compared in full, Create and SetWaveOutVolume by their import calls and order), and SalOpenAL.obj calls them at the same five places as the retail callers. Only 00c716c0 is in the 586 list (B claim of today): claim the other four.

## Rows to edit (9; symbols and opt-ins: rows.tsv)
- 00c716c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c716c0.cpp): the real destructor; new self.
- 00c71420 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c71420.cpp): port to the shared header; new self.
- 00c71430 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c71430.cpp): port to the shared header; new self.
- 00c715d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c715d0.cpp): port to the shared header; new self.
- 00c71640 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c71640.cpp): port to the shared header; new self.
- 00c55cd0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c55cd0.cpp): the member is the shared class; Init may not throw (see below).
- 00c56370 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c56370.cpp): the +0x110 member is the shared class.
- 00c56490 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c56490.cpp): calls CSalSysMixerCtrl::Release on the +0x110 member.
- 00c56a40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SAL_SYSMIXERCTRL/src/00c56a40.cpp): the +0x110 member is the shared class.

## Settled: do not decide again
- Why Init gets throw(): retail 00c55cd0 stores no EH state after the member constructor although the member has a destructor (00c56370 calls it). So retail knows the later call does not throw. The specification does not change the symbol. If the bytes differ, the other way is a row opt-in that hides the destructor declaration.
- By the same SDK archive the owner class CAudioContext / CParticleTypePair_00c55cd0 is CSalOpenAL: 00c55cd0 ??0CSalOpenAL@@QAE@XZ, 00c56370 ??1CSalOpenAL@@UAE@XZ, 00c56490 ?Release@CSalOpenAL@@UAEXXZ, 00c56a40 ?Create@CSalOpenAL@@UAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z; engine/CSalOpenAL.h exists. Not part of this kit (their own binders: 00c565d0, 01224bc0).

## Read or inferred
- Read: retail and SDK listings, all nine sources.
- Inferred: szName[0] as the +0x28 byte (offset 4 + 0x24 = 0x28).

## Check against the present HEAD (SR26)
- No source changed since. 00c56370 is in A_INFLIGHT: BUILD_NOTES of 13:18 gives it to A's kit NE3_NR6_D.
- engine/CSalSysMixerCtrl.h is still absent at HEAD: the kit writes it (text in tables.tsv).
- After A has landed: 0122ae30 binds 00c56370 as ?Invoke_00c56370@AutoTinyThunkTarget@@QAEXXZ; compare what A made of it before you edit 00c56370.

STATUS: WAITS for A's kit NE3_NR6_D (00c56370); then READY TO TRY (compile all nine; 00c55cd0 has a shape question)
CHECKED AT 5af3fec296
