#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <map>
#include <iomanip>

using namespace std;

// использование по варианту ranlux48_base
ranlux48_base gen(random_device{}());

int main() {
    // 1. Массив [150, 300], n >= 10
    int n = 15;
    vector<int> arr(n);
    uniform_int_distribution<int> dist(150, 300);
    for (int& x : arr) x = dist(gen);

    cout << "Исходный массив: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // 2. Самая длинная убывающая последовательность
    int max_len = 1, cur_len = 1, best_start = 0, cur_start = 0;
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i-1]) cur_len++;
        else { cur_len = 1; cur_start = static_cast<int>(i); }
        if (cur_len > max_len) { 
            max_len = cur_len; 
            best_start = cur_start - cur_len + 1; 
        }
    }
    vector<int> dec_seq(arr.begin() + best_start, arr.begin() + best_start + max_len);
    cout << "\nДлинная убывающая: размер " << max_len << ", элементы: ";
    for (int x : dec_seq) cout << x << " ";

    // 3. Среднее и элементы меньше среднего
    double avg = accumulate(arr.begin(), arr.end(), 0.0) / arr.size();
    vector<int> below_avg;
    for (int x : arr) if (x < avg) below_avg.push_back(x);
    cout << "\nСреднее: " << avg << ". Элементы < среднего: ";
    for (int x : below_avg) cout << x << " ";

    // 4. Циклический сдвиг влево на 2
    if (arr.size() > 2) {
        rotate(arr.begin(), arr.begin() + 2, arr.end());
        cout << "\nПосле сдвига влево на 2: ";
        for (int x : arr) cout << x << " ";
    }

    // 5. Новый массив [100, 120], сортировка, поиск моды
    int m = 25;
    vector<int> arr2(m);
    uniform_int_distribution<int> dist2(100, 120);
    for (int& x : arr2) x = dist2(gen);
    
    sort(arr2.begin(), arr2.end(), greater<int>());
    
    map<int, int> freq;
    for (int x : arr2) freq[x]++;
    
    int mode = arr2[0], max_freq = 0;
    for (const auto& p : freq) {
        if (p.second > max_freq) { 
            max_freq = p.second; 
            mode = p.first; 
        } 
    }

    cout << "\nОтсортированный массив [100-120]: ";
    for (int x : arr2) cout << x << " ";
    cout << "\nЧаще всего встречается: " << mode << " (" << max_freq << " раз)\n";

    return 0;
}