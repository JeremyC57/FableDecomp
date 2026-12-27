?SetHelpBarString@CConsole_Retail@@QAEXXZ 368
sub esp, 0x3c 
push ebx 
push ebp 
push edi 
mov edi, ecx 
lea eax, [edi + 0x20] 
push eax 
lea ecx, [esp + 0x10] 
call 0x15 ??0CCharString@@QAE@ABV0@@Z
push 0 
push -1 
push 0 ??_C@_00CNPNBAHC@?$AA@
lea ecx, [esp + 0x1c] 
call 0x27 ??0CCharString@@QAE@PBDJ@Z
push eax 
push 0 
lea ecx, [esp + 0x18] 
push ecx 
lea ecx, [esp + 0x30] 
call 0x38 ??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z
lea ecx, [esp + 0xc] 
call 0x41 ??1CCharString@@QAE@XZ
lea ecx, [esp + 0x10] 
call 0x4a ??1CCharString@@QAE@XZ
lea ecx, [esp + 0x1c] 
call 0x53 ??0CCharString@@QAE@XZ
lea edx, [esp + 0x14] 
push edx 
lea ecx, [esp + 0x24] 
call 0x61 ?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z
test al, al 
je 0x12f 
cmp dword ptr [esp + 0x14], 2 
jne 0x12f 
lea ecx, [esp + 0x14] 
call 0x7d ?GetString@CParsedItem@@QBEABVCCharString@@XZ
push eax 
mov ecx, edi 
call 0x85 ?FindInput@CConsole_Retail@@QAEPAVCConsoleInputBase@@ABVCCharString@@@Z
mov ebp, eax 
lea eax, [esp + 0x14] 
push eax 
lea ecx, [esp + 0x24] 
call 0x95 ?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z
test al, al 
je 0x10a 
cmp dword ptr [esp + 0x14], 1 
jne 0x10a 
mov eax, dword ptr [0] ?OPEN_BRACKET@?A0xeeadcfd3@@3VCCharString@@A
test eax, eax 
jne 0xb0 
mov eax, 0 ?g_emptyText_0129aaf4@@3QBDB
jmp 0xb2 
mov eax, dword ptr [eax] 
mov bl, byte ptr [eax] 
lea ecx, [esp + 0x14] 
call 0xbd ?GetSymbol@CParsedItem@@QBEABVCCharString@@XZ
mov eax, dword ptr [eax] 
test eax, eax 
je 0x12f 
mov eax, dword ptr [eax] 
push esi 
mov byte ptr [esp + 0x10], bl 
mov byte ptr [esp + 0x11], 0 
lea esi, [esp + 0x10] 
mov dl, byte ptr [eax] 
mov bl, byte ptr [esi] 
mov cl, dl 
cmp dl, bl 
jne 0xfb 
test cl, cl 
je 0xf7 
mov dl, byte ptr [eax + 1] 
mov bl, byte ptr [esi + 1] 
mov cl, dl 
cmp dl, bl 
jne 0xfb 
add eax, 2 
add esi, 2 
test cl, cl 
jne 0xd3 
xor eax, eax 
jmp 0x100 
sbb eax, eax 
sbb eax, -1 
test eax, eax 
sete al 
test al, al 
pop esi 
je 0x12f 
test ebp, ebp 
je 0x12f 
mov eax, dword ptr [ebp] 
lea ecx, [esp + 0x10] 
push ecx 
mov ecx, ebp 
call dword ptr [eax + 0x10] 
push eax 
lea ecx, [edi + 0x3c] 
call 0x124 ??4CCharString@@QAEABV0@ABV0@@Z
lea ecx, [esp + 0x10] 
call 0x12d ??1CCharString@@QAE@XZ
jmp 0x13c 
push 0 ??_C@_00CNPNBAHC@?$AA@
lea ecx, [edi + 0x3c] 
call 0x13c ??4CCharString@@QAEABV0@PBD@Z
lea ecx, [esp + 0x1c] 
call 0x145 ??1CCharString@@QAE@XZ
lea ecx, [esp + 0x34] 
call 0x14e ??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QA
lea ecx, [esp + 0x30] 
call 0x157 ??1CCharString@@QAE@XZ
lea ecx, [esp + 0x2c] 
call 0x160 ??1CCharString@@QAE@XZ
lea ecx, [esp + 0x20] 
call 0x169 ??1CBaseClass@@UAE@XZ
pop edi 
pop ebp 
pop ebx 
add esp, 0x3c 
ret  
