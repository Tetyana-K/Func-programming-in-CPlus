// 02-immutable data (player state).cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>

// ѕриклад демонструЇ п≥дх≥д з незм≥нним станом (Immutable State)
// стан гравц€
struct PlayerState {
	int health; // здоров'€ гравц€, макс. 100
	int stamina; // енерг≥€, витрачаЇтьс€ на д≥њ
    int y;  // позиц≥€ по вертикал≥
};

// под≥њ, що впливають на стан гравц€
struct JumpEvent { int height; };
struct DamageEvent { int amount; };
struct HealEvent { int amount; };

// немаЇ модиф≥кац≥й зовн≥шн≥х зм≥нних Ч повертаЇтьс€ новий стан грац€

PlayerState applyEvent(const PlayerState& s, const JumpEvent& e) {
    PlayerState newState = s;   // коп≥€ Ч старий стан не зм≥нюЇтьс€
    if (newState.stamina >= 10) {
        newState.y += e.height;
        newState.stamina -= 10;
    }
    return newState;
}

PlayerState applyEvent(const PlayerState& s, const DamageEvent& e) {
    PlayerState newState = s;
    newState.health -= e.amount;
    return newState;
}

PlayerState applyEvent(const PlayerState& s, const HealEvent& e) {
    PlayerState newState = s;
    newState.health += e.amount;
    if (newState.health > 100) newState.health = 100;
    return newState;
}
int main() {
    PlayerState state{ 100, 100, 0 };  // початковий стан

    // —творюЇмо список под≥й
    std::vector<JumpEvent> jumps = { {5}, {3} };
    std::vector<DamageEvent> hits = { {20}, {50} };
    std::vector<HealEvent> heals = { {10} };

    // FP-процес обробки под≥й
    for (auto& j : jumps)  state = applyEvent(state, j);
    for (auto& h : hits)   state = applyEvent(state, h);
    for (auto& hl : heals) state = applyEvent(state, hl);

    std::cout << "Health: " << state.health
        << ", Stamina: " << state.stamina
        << ", Y: " << state.y << "\n";
}