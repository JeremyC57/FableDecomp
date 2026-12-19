// Behaviour test for CTCWillLightning::FrameUpdate (0x007A2640): the body of the row transcribed onto small models (things with a
// dead flag and a CClass type, a counted-pointer beam list, the will-button timer, the creature action calls), callees stubbed.
// Checks: an invalid beam clears BeamsInitialised and re-initialises; the AI hold-down countdown; a dead caster or a JUST_RELEASED
// button deactivates; missing hand effects restart; ACTIVATING / ACTIVE / DEACTIVATING / DEAD state work; the combat timer reload,
// the stamina charge and its deactivation; the random main beams topped up with alternating hands; dead beams erased.
#include <cstdio>
#include <cstdlib>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

enum ELightningState { INACTIVE = 0, DELAYING, ACTIVATING, ACTIVE, DEACTIVATINGCHILDREN, DEACTIVATING, DEAD };
enum EButtonHeldState { BEING_HELD_DOWN, JUST_RELEASED_DELAYED, JUST_RELEASED, RELEASED };
static long g_fps = 30;

struct Thing {
    bool dead; unsigned long type; float x, y; bool hasAbilities, hasStats;
    long stamina; long staminaDelta; bool mutexLocked; long currentAbility; int noises; int buildUps, releases; bool releaseHadItem;
    float facing; int facings;
};
static bool Alive(const Thing* t) { return t != 0 && !t->dead; }

struct Beam {
    ELightningState state; Thing* home; bool targetValid; int frameUpdates; ELightningState nextState;
    bool IsTargetValid() const { return targetValid; }
    void FrameUpdate(Thing* player, unsigned long* seed) { (void)player; (void)seed; ++frameUpdates; state = nextState; }
};
struct Node { Node* next; Node* prev; Beam* data; long* ref; };
struct BeamList {
    Node head;
    BeamList() { head.next = head.prev = &head; }
    void push_back(Beam* b) { Node* n = new Node; n->data = b; n->ref = new long(1); n->prev = head.prev; n->next = &head; head.prev->next = n; head.prev = n; }
    long size() const { long n = 0; for (const Node* p = head.next; p != &head; p = p->next) ++n; return n; }
    Node* erase(Node* n) { Node* nx = n->next; n->prev->next = nx; nx->prev = n->prev; if (--*n->ref == 0) delete n->ref; delete n; return nx; }
};

struct WillLightning {
    Thing* parent; bool aiCasting; bool aiHoldingDown; long aiTimer; EButtonHeldState button; int timerUpdates;
    float m_fTime, m_fTimeBase; BeamList m_lbBeams; ELightningState m_lsState; Thing* m_cbpPlayer; Thing* left; Thing* right;
    Thing* PTargetOverride; Thing* PItemRemoved; bool StartCostingStamina, BeamsInitialised; float m_fActivationTime, m_fDeActivationTime;
    long m_nMinMainBeams; float m_fStaminaPerSecond; long m_CombatMultiplierTimer; float combatIncreaseTime;
    int inits, deactivates, handEffects, loopStops, removed; bool allInactive; int randomBeams[8]; int nRandom;
    void InitialiseBeams() { ++inits; BeamsInitialised = true; }
    void Deactivate() { ++deactivates; }
    void StartHandEffects() { ++handEffects; }
    void StopLoopingSound() { ++loopStops; }
    bool AllBeamsInactive() { return allInactive; }
    void MakeRandomBeam(bool right_hand) { randomBeams[nRandom++] = right_hand; Beam* b = new Beam(); b->state = ACTIVATING; b->nextState = ACTIVATING; b->targetValid = true; m_lbBeams.push_back(b); }
    void ChangeState(ELightningState s) { m_fTimeBase = m_fTime; m_lsState = s; }
    bool IsInactive() { return m_lsState == 0 || m_lsState == 6; }
    void BuildUp() { ++m_cbpPlayer->buildUps; }
    void FrameUpdate();
};

void WillLightning::FrameUpdate()
{
    if (BeamsInitialised) {
        for (Node* it = m_lbBeams.head.next; it != &m_lbBeams.head && BeamsInitialised; it = it->next) {
            if (it->data != 0) {
                Beam& beam = *it->data;
                if (Alive(beam.home) && beam.home == parent && !beam.IsTargetValid())
                    BeamsInitialised = false;
            }
        }
    }
    if (!BeamsInitialised && m_lsState != DEACTIVATINGCHILDREN && m_lsState != DEACTIVATING && m_lsState != DEAD)
        InitialiseBeams();
    if (aiCasting) {
        if (--aiTimer == 0)
            aiHoldingDown = false;
    }
    ++timerUpdates;
    m_fTime += 1.0f / g_fps;
    EButtonHeldState state = button;
    if (!Alive(m_cbpPlayer))
        Deactivate();
    switch (state) {
    case JUST_RELEASED:
        Deactivate();
        break;
    }
    if (m_lsState != DEAD && !Alive(left) && !Alive(right))
        StartHandEffects();
    switch (m_lsState) {
    case ACTIVATING:
        if (m_cbpPlayer->type == 1)
            BuildUp();
        if (m_fTime - m_fTimeBase >= m_fActivationTime)
            ChangeState(ACTIVE);
        break;
    case ACTIVE:
        StartCostingStamina = true;
        if (m_cbpPlayer->type == 1) {
            if (Alive(PTargetOverride)) {
                m_cbpPlayer->facing = PTargetOverride->x - m_cbpPlayer->x + (PTargetOverride->y - m_cbpPlayer->y);
                ++m_cbpPlayer->facings;
            }
            BuildUp();
        }
        break;
    case DEACTIVATING:
        if (m_fTime - m_fTimeBase >= m_fDeActivationTime) {
            if (AllBeamsInactive()) {
                if (m_cbpPlayer->type == 1) {
                    ++m_cbpPlayer->releases;
                    m_cbpPlayer->releaseHadItem = Alive(PItemRemoved);
                }
                ChangeState(DEAD);
                StopLoopingSound();
            } else if (m_cbpPlayer->type == 1) {
                BuildUp();
            }
        } else if (m_cbpPlayer->type == 1) {
            BuildUp();
        }
        break;
    case DEAD:
        if (parent->hasAbilities) { parent->mutexLocked = false; parent->currentAbility = 0; }
        ++removed;
        break;
    }
    if (!IsInactive()) {
        if (--m_CombatMultiplierTimer == 0)
            m_CombatMultiplierTimer = (long)(g_fps * combatIncreaseTime);
        if (StartCostingStamina) {
            if (m_cbpPlayer->hasStats) {
                long d = (long)(m_fStaminaPerSecond / g_fps);
                m_cbpPlayer->stamina += d; m_cbpPlayer->staminaDelta = d;
                if (m_cbpPlayer->stamina <= 0)
                    Deactivate();
            }
        }
        ++m_cbpPlayer->noises;
        for (long i = m_lbBeams.size(); i < m_nMinMainBeams && (m_lsState == ACTIVATING || m_lsState == ACTIVE); ++i)
            MakeRandomBeam((i & 1) != 0);
        for (Node* it = m_lbBeams.head.next; it != &m_lbBeams.head; ) {
            Beam* beam = it->data; ++*it->ref;
            beam->FrameUpdate(m_cbpPlayer, 0);
            long* ref = it->ref;
            if (beam->state == INACTIVE || beam->state == DEAD)
                it = m_lbBeams.erase(it);
            else
                it = it->next;
            if (--*ref == 0) delete ref;
        }
    }
}

static void Reset(WillLightning& w, Thing& caster, Thing& player)
{
    w.parent = &caster; w.aiCasting = false; w.aiHoldingDown = true; w.aiTimer = 0; w.button = BEING_HELD_DOWN; w.timerUpdates = 0;
    w.m_fTime = 0; w.m_fTimeBase = 0; w.m_lsState = ACTIVATING; w.m_cbpPlayer = &player; w.left = &caster; w.right = &caster;
    w.PTargetOverride = 0; w.PItemRemoved = 0; w.StartCostingStamina = false; w.BeamsInitialised = true; w.m_fActivationTime = 0.05f;
    w.m_fDeActivationTime = 0.05f; w.m_nMinMainBeams = 0; w.m_fStaminaPerSecond = -60.0f; w.m_CombatMultiplierTimer = 5; w.combatIncreaseTime = 2.0f;
    w.inits = w.deactivates = w.handEffects = w.loopStops = w.removed = 0; w.allInactive = false; w.nRandom = 0;
}

int main()
{
    Thing caster = Thing(), player = Thing(), target = Thing(), item = Thing();
    player.type = 1; player.hasStats = true; player.stamina = 100; caster.hasAbilities = true; caster.mutexLocked = true; caster.currentAbility = 5;
    WillLightning w; Reset(w, caster, player);
    // invalid beam homed on the caster: re-initialise; valid beams leave it alone
    Beam b1 = Beam(); b1.home = &caster; b1.targetValid = false; b1.state = ACTIVE; b1.nextState = ACTIVE; w.m_lbBeams.push_back(&b1);
    w.FrameUpdate(); CHECK(w.inits == 1); CHECK(b1.frameUpdates == 1); CHECK(player.buildUps == 1); CHECK(w.m_lsState == ACTIVATING);
    b1.targetValid = true; w.FrameUpdate(); CHECK(w.inits == 1); CHECK(w.m_lsState == ACTIVE); CHECK(w.m_fTimeBase == w.m_fTime);
    // AI hold-down countdown
    w.aiCasting = true; w.aiTimer = 2; w.FrameUpdate(); CHECK(w.aiHoldingDown); w.FrameUpdate(); CHECK(!w.aiHoldingDown); CHECK(w.timerUpdates == 4);
    // ACTIVE: stamina charged, facing set toward a live target override
    CHECK(w.StartCostingStamina); CHECK(player.staminaDelta == -2); CHECK(player.stamina == 96);
    target.x = 3; target.y = 4; w.PTargetOverride = &target; w.FrameUpdate(); CHECK(player.facings == 1); CHECK(player.facing == 7.0f);
    // combat timer reload (5 frames in: 5 -> 0 -> fps * 2)
    CHECK(w.m_CombatMultiplierTimer == 60);
    // stamina exhausted deactivates
    player.stamina = 1; w.deactivates = 0; w.FrameUpdate(); CHECK(w.deactivates == 1);
    // dead caster and JUST_RELEASED each deactivate
    player.stamina = 100; w.deactivates = 0; w.button = JUST_RELEASED; w.FrameUpdate(); CHECK(w.deactivates == 1); w.button = BEING_HELD_DOWN;
    // hand effects restart when both are dead
    caster.dead = true; w.FrameUpdate(); CHECK(w.handEffects == 1); caster.dead = false;
    // DEACTIVATING: waits, then (all beams inactive) releases with the removed item and goes DEAD
    w.m_lsState = DEACTIVATING; w.m_fTimeBase = w.m_fTime; int bu = player.buildUps; w.FrameUpdate(); CHECK(player.buildUps == bu + 1);
    w.FrameUpdate(); w.FrameUpdate(); CHECK(player.buildUps == bu + 3); CHECK(player.releases == 0);
    w.allInactive = true; w.PItemRemoved = &item; w.FrameUpdate(); CHECK(player.releases == 1); CHECK(player.releaseHadItem);
    CHECK(w.m_lsState == DEAD); CHECK(w.loopStops == 1);
    // DEAD: unlock the mutex, remove the component, no per-frame work
    int n = player.noises; w.FrameUpdate(); CHECK(!caster.mutexLocked); CHECK(caster.currentAbility == 0); CHECK(w.removed == 1); CHECK(player.noises == n);
    // random main beams: topped up to the minimum while ACTIVATING / ACTIVE, hands alternate from the current count; dead beams erased
    Reset(w, caster, player); w.m_lsState = ACTIVE; b1.nextState = DEAD; w.m_nMinMainBeams = 4;
    w.FrameUpdate(); CHECK(w.nRandom == 3); CHECK(w.randomBeams[0] == 1 && w.randomBeams[1] == 0 && w.randomBeams[2] == 1);
    CHECK(w.m_lbBeams.size() == 3); CHECK(player.noises == n + 1);
    if (fails == 0) printf("007a2640_TEST PASS\n"); else printf("007a2640_TEST FAIL\n");
    return fails;
}
