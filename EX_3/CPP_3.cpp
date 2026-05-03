#include <iostream>
#include <vector>
#include <string>
#include <algorithm>  

using namespace std;

// ГЛОБАЛЬНОЕ СОСТОЯНИЕ RC4
// Таблица подстановки (S-box) на 256 байт
vector<unsigned char> S(256);
// Индексы для алгоритма PRGA
int rc4_i = 0, rc4_j = 0;

// KSA: Инициализация по ключу 
void rc4_init(const string& key) {
    for (int k = 0; k < 256; ++k) {
        S[k] = static_cast<unsigned char>(k);
    }
    
    // перемешивание S с использованием ключа
    int k_idx = 0;
    for (int k = 0; k < 256; ++k) {
        // Добавление текущего элемента S и байт ключа 
        k_idx = (k_idx + S[k] + static_cast<unsigned char>(key[k % key.length()])) % 256;
        swap(S[k], S[k_idx]);
    }
}

//PRGA: Генерация следующего байта
unsigned char rc4_generate() {
    // Обновляем индекс i
    rc4_i = (rc4_i + 1) % 256;
    rc4_j = (rc4_j + S[rc4_i]) % 256;
    swap(S[rc4_i], S[rc4_j]);
    // Вычисляем индекс для возврата
    int t = (S[rc4_i] + S[rc4_j]) % 256;
    return S[t];
}

int main() {
    // Параметры генерации
    int N = 20;                    // количество байт для генерации
    string key = "MySecretKey123"; // ключ шифрования
    
    // Инициализация генератора ключом
    rc4_init(key);
    

    cout << "Генерация " << N << " псевдослучайных байтов с помощью RC4:\n";
    
    // Генерируем и сохраняем последовательность
    vector<int> results;
    for (int k = 0; k < N; ++k) {
        unsigned char byte = rc4_generate();
        results.push_back(static_cast<int>(byte)); // Байты в инты
    }
    
    cout << "Последовательность: ";
    for (int val : results) {
        cout << val << " ";
    }
    cout << "\n";
    
    return 0;
}