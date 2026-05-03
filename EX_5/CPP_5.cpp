#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <iomanip>

using namespace std;

// Сигнатура стратегии 
typedef bool (*Strategy)(int round_number, const vector<bool>& self_choices, const vector<bool>& enemy_choices);

// 1. Всегда сотрудничать
bool always_coop(int, const vector<bool>&, const vector<bool>&) { return true; }
// 2. Всегда предавать
bool always_defect(int, const vector<bool>&, const vector<bool>&) { return false; }
// 3. Око за око 
bool tit_for_tat(int round, const vector<bool>&, const vector<bool>& enemy) {
    if (round == 0) return true; // первый раунд - дружим
    return enemy.back();         // дальше повторяем последний ход врага
}

void play_game(Strategy s1, Strategy s2, const string& name1, const string& name2, int rounds) {
    vector<bool> hist1, hist2;
    int score1 = 0, score2 = 0;

    for (int r = 0; r < rounds; ++r) {
        bool c1 = s1(r, hist1, hist2);
        bool c2 = s2(r, hist2, hist1);
        hist1.push_back(c1);
        hist2.push_back(c2);

        // Матрица очков
        if (c1 && c2) { score1 += 24; score2 += 24; }
        else if (c1 && !c2) { score1 += 0; score2 += 20; }
        else if (!c1 && c2) { score1 += 20; score2 += 0; }
        else { score1 += 4; score2 += 4; }
    }
    cout << left << setw(10) << name1 << " vs " << name2 
         << " | Раундов: " << rounds 
         << " | Очки: " << score1 << " : " << score2 << "\n";
}

int main() {
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(100, 200);

    vector<pair<Strategy, string>> strategies = {
        {always_coop, "Добряк"},
        {always_defect, "Хитрюга"},
        {tit_for_tat, "ОкоЗаОко"}
    };

    cout << "=== Турнир Дилеммы Заключённого ===\n";
    // Играем каждый с каждым
    for (size_t i = 0; i < strategies.size(); ++i) {
        for (size_t j = i + 1; j < strategies.size(); ++j) {
            int rounds = dist(rng);
            play_game(strategies[i].first, strategies[j].first, strategies[i].second, strategies[j].second, rounds);
        }
    }
    return 0;
} 