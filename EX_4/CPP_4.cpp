#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

int main() {
    // === ДАННЫЕ: кандидаты и голоса ===
    vector<string> candidates = {"A", "B", "C"};
    int n = candidates.size();  // количество кандидатов
    
    // Голоса: {число избирателей, рейтинг от лучшего к худшему}
    vector<pair<int, vector<string>>> votes = {
        {5, {"A", "B", "C"}},  // 5 человек: A > B > C
        {6, {"B", "C", "A"}},  // 6 человек: B > C > A
        {4, {"C", "A", "B"}}   // 4 человека: C > A > B
    };

    // === МЕТОД БОРДА ===
    // Подсчёт очков: 1-е место = n-1 очков, 2-е = n-2, ..., последнее = 0
    map<string, int> borda_scores;
    
    for (const auto& v : votes) {
        int points = n - 1;  // начинаем с максимального числа очков
        for (const string& cand : v.second) {
            borda_scores[cand] += points;  // добавляем очки кандидату
            points--;  // уменьшаем для следующего места
        }
    }

    cout << "=== Метод Борда ===\n";
    string borda_winner;
    int max_score = -1;
    
    for (const auto& p : borda_scores) {
        cout << p.first << ": " << p.second << " очков\n";
        if (p.second > max_score) {
            max_score = p.second;
            borda_winner = p.first;
        }
    }
    cout << "Победитель по Борде: " << borda_winner << "\n\n";

    // === МЕТОД КОНДОРСЕ ===
    // pairwise_wins[A][B] = сколько избирателей предпочитают A перед B
    map<string, map<string, int>> pairwise_wins;
    
    for (const auto& v : votes) {
        // Сравниваем каждую пару кандидатов в рейтинге одного избирателя
        for (size_t i = 0; i < v.second.size(); ++i) {
            for (size_t j = i + 1; j < v.second.size(); ++j) {
                // v.second[i] предпочтительнее v.second[j]
                pairwise_wins[v.second[i]][v.second[j]] += v.first;
            }
        }
    }

    cout << "=== Метод Кондорсе ===\n";
    string condorcet_winner = "Не определён";
    
    // Проверяем каждого кандидата: побеждает ли он всех остальных в парах?
    for (const auto& c1 : candidates) {
        bool beats_all = true;
        for (const auto& c2 : candidates) {
            if (c1 == c2) continue;
            
            int wins_c1 = pairwise_wins[c1][c2];  // сколько раз c1 > c2
            int wins_c2 = pairwise_wins[c2][c1];  // сколько раз c2 > c1
            
            // Кондорсе-победитель должен СТРОГО побеждать каждого
            if (wins_c1 <= wins_c2) {
                beats_all = false;
                break;
            }
        }
        if (beats_all) {
            condorcet_winner = c1;
            break;
        }
    }
    
    cout << "Победитель по Кондорсе: " << condorcet_winner << "\n";

    // Сравнение результатов
    if (borda_winner != condorcet_winner && condorcet_winner != "Не определён") {
        cout << "Методы дали разные результаты.";
        
    }
    
    return 0;
}