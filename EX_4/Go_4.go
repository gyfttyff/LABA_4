package main

import "fmt"

func main() {
	candidates := []string{"A", "B", "C"}
	n := len(candidates)

	// Голоса: срез массивов [2]интерфейс{число, срез_строк}
	// Используем срез структур типа [2]interface{} для аналога pair<int, vector<string>>
	votes := [][2]interface{}{
		{5, []string{"A", "B", "C"}},
		{6, []string{"B", "C", "A"}},
		{4, []string{"C", "A", "B"}},
	}

	// === Метод Борда ===
	bordaScores := make(map[string]int)

	for _, v := range votes {
		count := v[0].(int)        // первое значение пары — число избирателей
		ranking := v[1].([]string) // второе — срез рейтинга
		points := n - 1
		for _, cand := range ranking {
			bordaScores[cand] += points * count
			points--
		}
	}

	fmt.Println("=== Метод Борда ===")
	bordaWinner := ""
	maxScore := -1
	for cand, score := range bordaScores {
		fmt.Printf("%s: %d очков\n", cand, score)
		if score > maxScore {
			maxScore = score
			bordaWinner = cand
		}
	}
	fmt.Printf("Победитель по Борде: %s\n\n", bordaWinner)

	// === Метод Кондорсе ===
	// pairwiseWins[A][B] = сколько избирателей предпочитают A перед B
	pairwiseWins := make(map[string]map[string]int)
	for _, c := range candidates {
		pairwiseWins[c] = make(map[string]int)
	}

	for _, v := range votes {
		count := v[0].(int)
		ranking := v[1].([]string)
		for i := 0; i < len(ranking); i++ {
			for j := i + 1; j < len(ranking); j++ {
				pairwiseWins[ranking[i]][ranking[j]] += count
			}
		}
	}

	fmt.Println("=== Метод Кондорсе ===")
	condorcetWinner := "Не определён"
	for _, c1 := range candidates {
		beatsAll := true
		for _, c2 := range candidates {
			if c1 == c2 {
				continue
			}
			winsC1 := pairwiseWins[c1][c2]
			winsC2 := pairwiseWins[c2][c1]
			if winsC1 <= winsC2 {
				beatsAll = false
				break
			}
		}
		if beatsAll {
			condorcetWinner = c1
			break
		}
	}
	fmt.Printf("Победитель по Кондорсе: %s\n", condorcetWinner)

	if bordaWinner != condorcetWinner && condorcetWinner != "Не определён" {
		fmt.Println("Методы дали разные результаты.")
	}
}
