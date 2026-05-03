#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

int main() {
   
    vector<string> candidates = {"A", "B", "C"};
    int n = candidates.size();  // количество кандидатов

    
    // Формат: {число избирателей, рейтинг от лучшего к худшему}
    vector<pair<int, vector<string>>> votes = {
                {1, {"A", "B"}},
    {1, {"B", "A"}}
    };


    // Принцип: 1-е место = (n-1) очков, 2-е = (n-2), ..., последнее = 0
    map<string, int> bordaScores;  // карта: кандидат → суммарные очки

    // Перебираем каждую группу голосов
    for (const auto& vote : votes) {
        int voterCount = vote.first;           // сколько человек в группе
        const vector<string>& ranking = vote.second;  // их рейтинг кандидатов
        int points = n - 1;                    // начинаем с максимального числа очков

        // Начисляем очки каждому кандидату согласно его позиции
        for (const string& cand : ranking) {
            bordaScores[cand] += points * voterCount;
            points--;  // уменьшаем очки для следующей позиции
        }
    }

    // Вывод результатов по методу Борда
    cout << "=== Метод Борда ===\n";
    string bordaWinner;
    int maxScore = -1;

    // Находим кандидата с максимальным количеством очков
    for (const auto& entry : bordaScores) {
        cout << entry.first << ": " << entry.second << " очков\n";
        if (entry.second > maxScore) {
            maxScore = entry.second;
            bordaWinner = entry.first;
        }
    }
    cout << "Победитель по Борде: " << bordaWinner << "\n\n";


    // pairwiseWins[A][B] = сколько избирателей предпочитают A перед B
    map<string, map<string, int>> pairwiseWins;

    // Инициализируем внутренние карты для каждого кандидата
    for (const string& cand : candidates) {
        pairwiseWins[cand] = map<string, int>();
    }

    // Подсчитываем попарные предпочтения
    for (const auto& vote : votes) {
        int voterCount = vote.first;
        const vector<string>& ranking = vote.second;

        // Сравниваем каждую пару кандидатов в рейтинге
        for (size_t i = 0; i < ranking.size(); ++i) {
            for (size_t j = i + 1; j < ranking.size(); ++j) {
                // ranking[i] предпочтительнее ranking[j]
                pairwiseWins[ranking[i]][ranking[j]] += voterCount;
            }
        }
    }

    // Вывод результатов по методу Кондорсе
    cout << "=== Метод Кондорсе ===\n";
    string condorcetWinner = "Не определён";

    // Проверяем каждого кандидата: побеждает ли он всех остальных в парах?
    for (const string& c1 : candidates) {
        bool beatsAll = true;

        for (const string& c2 : candidates) {
            if (c1 == c2) continue;  // не сравниваем кандидата с самим собой

            int winsC1 = pairwiseWins[c1][c2];  // сколько раз c1 > c2
            int winsC2 = pairwiseWins[c2][c1];  // сколько раз c2 > c1

            // Кондорсе-победитель должен СТРОГО побеждать каждого соперника
            if (winsC1 <= winsC2) {
                beatsAll = false;
                break;
            }
        }

        if (beatsAll) {
            condorcetWinner = c1;
            break;  // нашли победителя, можно завершать поиск
        }
    }

    cout << "Победитель по Кондорсе: " << condorcetWinner << "\n";


    if (bordaWinner != condorcetWinner && condorcetWinner != "Не определён") {
        cout << "Методы дали разные результаты.\n";
        cout << "Причина: Борда учитывает позицию в каждом списке,\n";
        cout << "а Кондорсе — только парные сравнения.\n";
    }

    return 0;
}
