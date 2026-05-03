#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x) { return sin(x + 1.0) - x - 1.0; }
double df(double x) { return cos(x + 1.0) - 1.0; }
double phi(double x) { return sin(x + 1.0) - 1.0; }

void bisection(double a, double b, double eps) {
    cout << "\n=== Метод половинного деления ===\n";
    cout << left << setw(5) << "N" << setw(12) << "a" << setw(12) << "b" << setw(15) << "b - a\n";
    vector<pair<double, double>> intervals;
    int k = 0;
    while (abs(b - a) > eps) {
        double c = (a + b) / 2.0;
        intervals.emplace_back(a, b);
        cout << setw(5) << k << setw(12) << fixed << setprecision(5) << a 
             << setw(12) << b << setw(15) << abs(b - a) << "\n";
        if (f(a) * f(c) < 0) b = c;
        else a = c;
        k++;
    }
    // Исправлено: выводим последний отрезок корректно
    if (!intervals.empty()) {
        auto last = intervals.back();
        cout << "Последний отрезок: [" << last.first << "; " << last.second << "]\n";
    }
    cout << "Корень ≈ " << (a + b) / 2.0 << "\n";
}

void newton(double x0, double eps) {
    cout << "\n=== Метод Ньютона ===\n";
    cout << left << setw(5) << "N" << setw(12) << "xn" << setw(12) << "xn+1" << setw(15) << "|diff|\n";
    vector<double> history; 
    double x = x0;
    int k = 0;
    do {
        double fx = f(x);
        double dfx = df(x);
        if (abs(dfx) < 1e-12) dfx = 1e-12;
        double x_next = x - fx / dfx;
        history.push_back(x);  // сохраняем текущее перед обновлением
        cout << setw(5) << k << setw(12) << fixed << setprecision(5) << x 
             << setw(12) << x_next << setw(15) << abs(x_next - x) << "\n";
        x = x_next;
        k++;
    } while (k < 100 && abs(x - history.back()) > eps);
    cout << "Корень ≈ " << x << "\n";
}

void simple_iteration(double x0, double eps) {
    cout << "\n=== Метод простых итераций ===\n";
    cout << left << setw(5) << "N" << setw(12) << "xn" << setw(12) << "xn+1" << setw(15) << "|diff|\n";
    double x = x0;
    int k = 0;
    vector<double> steps;
    do {
        double x_next = phi(x);
        steps.push_back(x);
        cout << setw(5) << k << setw(12) << fixed << setprecision(5) << x 
             << setw(12) << x_next << setw(15) << abs(x_next - x) << "\n";
        x = x_next;
        k++;
    } while (k < 1000 && abs(x - steps.back()) > eps);
    cout << "Корень ≈ " << x << "\n";
}

int main() {
    double eps = 1e-4;
    cout << fixed << setprecision(5);
    
    bisection(-2.0, 0.0, eps);
    newton(-1.5, eps);
    simple_iteration(-1.5, eps);
    
    return 0;
}