# CXD_C10_TargetingAndImpulses_1

Base: 33016ed00552d43dd5f6f190f26f7c63841f03ee

## Scope and coordination

Six proposals only. The two ForEachIf debug signatures use _Vector_iterator. The retail functions use CThing**. No matching shared debug iterator model is available. Do not add a stand-in or use the debug iterator in a retail body. Resolve their signatures together with caller 0080c590. The other four operations are below kit minimum alone.

## Evidence

Use the P1 leads as recorded. The ring and line specializations have distinct calls at 0080c661 and 0080c6a4. The projectile filter is bound at 0080a550 with the const reference form. TargetingPlayerSupport.h already provides the direction query constructor. The hash 58ed6966 identifies the targeting namespace in FableWin. Only compare the anonymous hashes after the branch normalization. Use the typed comparator from 024ddb90. Check the other declarations in the 0080af70 family before porting from struct to class.

- 008059f0  00804020 constructs the search at 008050cb. The shared TargetingPlayerSupport.h passes both vectors by const reference. Retail flattens the line and normalises the direction. FableWin 024d3970.

- 008077b0  symbol map P1: cf,ref1

- 008081b0  The heap callers at 00808437 and 00808cb7 pass a copied CIntelligentPointer<CThing>, a predicate and a distance tag. FableWin 024ddbd0 confirms CDoNotUseBinaryPredicate is a class. VC7.1 retail probe.

- 0080b4f0  00803b20 calls at 00803c0f. Its 8-byte elements feed 0080af70 with the same predicate. FableWin 024d7790 confirms the sort type. Use a retail pointer iterator. VC7.1 retail probe.

- 0080e530  symbol map P1: cf,ref1

- 0080e5d0  symbol map P1: cf,ref1,cdxr

## Unresolved

- 008000b0  Hidden-return wrapper over the first word only. No code caller. Both apparent pointer hits are numeric data, with no retail vtable or owner.
