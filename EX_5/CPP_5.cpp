#include <iostream>
#include <vector>
#include <random>
#include <string>

using namespace std;

// Сигнатура стратегии
typedef bool (*Strategy)(int, const vector<bool>&, const vector<bool>&);

// 1. Всегда сотрудничать
bool always_coop(int, const vector<bool>&, const vector<bool>&) {
    return true;
}

// 2. Всегда предавать
bool always_defect(int, const vector<bool>&, const vector<bool>&) {
    return false;
}

// 3. Око за око
bool tit_for_tat(int round, const vector<bool>&, const vector<bool>& enemy) {
    if (round == 0) return true;
    return enemy.back();
}

// Игра между двумя стратегиями
void play_game(Strategy s1, Strategy s2, int rounds, int& score1, int& score2) {
    vector<bool> h1, h2;
    score1 = 0; score2 = 0;

    for (int r = 0; r < rounds; r++) {
        bool c1 = s1(r, h1, h2);
        bool c2 = s2(r, h2, h1);
        h1.push_back(c1);
        h2.push_back(c2);

        if (c1 && c2) { score1 += 24; score2 += 24; }
        else if (c1 && !c2) { score1 += 0; score2 += 20; }
        else if (!c1 && c2) { score1 += 20; score2 += 0; }
        else { score1 += 4; score2 += 4; }
    }
}

int main() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(100, 200);

    // 3 стратегии
    Strategy strats[3] = {always_coop, always_defect, tit_for_tat};
    string names[3] = {"Добряк", "Хитрюга", "ОкоЗаОко"};
    int totals[3] = {0, 0, 0};  // общие очки

    cout << "=== Дилемма заключённого ===\n";

    // Каждая пара играет 3 раза
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            for (int game = 1; game <= 3; game++) {
                int rounds = dist(gen);
                int s1 = 0, s2 = 0;
                play_game(strats[i], strats[j], rounds, s1, s2);
                totals[i] += s1;
                totals[j] += s2;
                cout << names[i] << " vs " << names[j] 
                     << " | Игра " << game 
                     << ": " << s1 << " : " << s2 
                     << " (раундов: " << rounds << ")\n";
            }
            cout << "\n";
        }
    }

    // Простой вывод итогов
    cout << "=== Итоги ===\n";
    for (int i = 0; i < 3; i++) {
        cout << names[i] << ": " << totals[i] << " очков\n";
    }

    // Находим победителя (простой перебор)
    int best = 0;
    for (int i = 1; i < 3; i++) {
        if (totals[i] > totals[best]) best = i;
    }
    cout << "\nПобедитель: " << names[best] << "!\n";

    return 0;
}
