package main

import (
	"fmt"
	"math"
)

// f(x) = sin(x+1) - x - 1
func f(x float64) float64 {
	return math.Sin(x+1.0) - x - 1.0
}

// f'(x) = cos(x+1) - 1
func df(x float64) float64 {
	return math.Cos(x+1.0) - 1.0
}

// φ(x) = sin(x+1) - 1
func phi(x float64) float64 {
	return math.Sin(x+1.0) - 1.0
}

func bisection(a, b, eps float64) {
	fmt.Println("\n=== Метод половинного деления ===")
	fmt.Printf("%-5s %-12s %-12s %-15s\n", "N", "a", "b", "b - a")

	var intervals [][2]float64
	k := 0
	for math.Abs(b-a) > eps {
		c := (a + b) / 2.0
		intervals = append(intervals, [2]float64{a, b})
		fmt.Printf("%-5d %-12.5f %-12.5f %-15.5f\n", k, a, b, math.Abs(b-a))
		if f(a)*f(c) < 0 {
			b = c
		} else {
			a = c
		}
		k++
	}

	if len(intervals) > 0 {
		last := intervals[len(intervals)-1]
		fmt.Printf("Последний отрезок: [%.5f; %.5f]\n", last[0], last[1])
	}
	fmt.Printf("Корень ≈ %.5f\n", (a+b)/2.0)
}

func newton(x0, eps float64) {
	fmt.Println("\n=== Метод Ньютона ===")
	fmt.Printf("%-5s %-12s %-12s %-15s\n", "N", "xn", "xn+1", "|diff|")

	var history []float64
	x := x0
	k := 0
	for {
		fx := f(x)
		dfx := df(x)
		if math.Abs(dfx) < 1e-12 {
			dfx = 1e-12
		}
		xNext := x - fx/dfx
		history = append(history, x)
		fmt.Printf("%-5d %-12.5f %-12.5f %-15.5f\n", k, x, xNext, math.Abs(xNext-x))
		x = xNext
		k++
		if k >= 100 || math.Abs(x-history[len(history)-1]) <= eps {
			break
		}
	}
	fmt.Printf("Корень ≈ %.5f\n", x)
}

func simpleIteration(x0, eps float64) {
	fmt.Println("\n=== Метод простых итераций ===")
	fmt.Printf("%-5s %-12s %-12s %-15s\n", "N", "xn", "xn+1", "|diff|")

	x := x0
	k := 0
	var steps []float64
	for {
		xNext := phi(x)
		steps = append(steps, x)
		fmt.Printf("%-5d %-12.5f %-12.5f %-15.5f\n", k, x, xNext, math.Abs(xNext-x))
		x = xNext
		k++
		if k >= 1000 || math.Abs(x-steps[len(steps)-1]) <= eps {
			break
		}
	}
	fmt.Printf("Корень ≈ %.5f\n", x)
}

func main() {
	eps := 1e-4

	bisection(-2.0, 0.0, eps)
	newton(-1.5, eps)
	simpleIteration(-1.5, eps)
}
