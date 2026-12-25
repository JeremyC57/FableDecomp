// struct B { B(CThingCreatureBase&, float); virtual ~B(); }; struct A : B { CCountedPointer<NCreatureMode::CModeSitBase> P; A(CThingCreatureBase& c, CCountedPointer<NCreatureMode::CModeSitBase> s); };
A::A(CThingCreatureBase& c, CCountedPointer<NCreatureMode::CModeSitBase> s) : B(c, -1.0f), P(s) { }
