package main

import (
	"fmt"
	"math"
	"os"
	"time"
)

func panicWithMessage(message string) {
	fmt.Fprintf(os.Stderr, "# Panic: %s\n", message)
	os.Exit(1)
}

// Generates the coefficients of (x+1)^n using Pascal's Triangle.
// Uses slices to handle the growing size of the coefficient array.
func generateCoefficients(n int) []float64 {
	if n < 0 {
		return nil
	}

	if n == 0 {
		return []float64{1.0}
	}

	// Initialize with n=1 row: {1, 1}
	prevRow := []float64{1.0, 1.0}

	for i := 2; i <= n; i++ {
		currentSize := i + 1
		currentRow := make([]float64, currentSize)

		currentRow[0] = 1.0

		// Calculate coefficients: C(i, k) = C(i-1, k-1) + C(i-1, k)
		for j := 1; j < i; j++ {
			currentRow[j] = prevRow[j-1] + prevRow[j]
		}

		currentRow[i] = 1.0

		prevRow = currentRow
	}

	return prevRow
}

// --- Display Functions ---

func displayPolynomial(coeffs []float64, n int) {
	fmt.Printf("\nThe polynomial (x+1)^%d is:\n", n)
	for i := 0; i <= n; i++ {
		coeff := coeffs[i]
		exponent := n - i

		if i > 0 && coeff > 0 {
			fmt.Print(" + ")
		}

		switch exponent {
		case 0:
			fmt.Printf("%g", coeff)
		case 1:
			if coeff != 1.0 {
				fmt.Printf("%g", coeff)
			}
			fmt.Print("x")
		default:
			if coeff != 1.0 {
				fmt.Printf("%g", coeff)
			}
			fmt.Printf("x^%d", exponent)
		}
	}
	fmt.Println()
}

func evaluatePolynomialSteps(coeffs []float64, n int, x float64) {
	fmt.Printf("\nStep-by-step calculation for f(%g) = (%g+1)^%d:\n", x, x, n)

	var result float64
	// The coefficients are stored from C(n, 0) (for x^n) to C(n, n) (for x^0)

	for i := 0; i <= n; i++ {
		coeff := coeffs[i]
		exponent := n - i

		// Calculate term: coefficient * x^exponent
		termValue := coeff * math.Pow(x, float64(exponent))

		// Display step
		if i != 0 {
			fmt.Print(" +")
		} else {
			fmt.Print("  ")
		}
		fmt.Printf(" %g * %g^%d = %g\n", coeff, x, exponent, termValue)
		result += termValue
	}

	fmt.Printf("Final result: %g\n", result)

	// Verification
	directResult := math.Pow(x+1, float64(n))
	fmt.Printf("Verification (x+1)^n: %g\n", directResult)
}

func main() {
	var nTest int
	var xTest float64

	fmt.Print("Enter the value for n: ")
	fmt.Scanf("%d", &nTest)

	fmt.Print("Enter the value for x: ")
	fmt.Scanf("%f", &xTest)

	fmt.Println("=======================================================")
	fmt.Printf("             Test Run for n=%d, x=%g (Go)       \n", nTest, xTest)
	fmt.Println("=======================================================")

	// a) Generate coefficients and display polynomial
	coeffsTest := generateCoefficients(nTest)
	fmt.Printf("\na) Coefficients for n=%d:\n", nTest)
	for _, coeff := range coeffsTest {
		fmt.Printf("%g ", coeff)
	}
	fmt.Println()
	displayPolynomial(coeffsTest, nTest)

	// b) Evaluate polynomial step-by-step
	evaluatePolynomialSteps(coeffsTest, nTest, xTest)

	// --- Timing Run for n=100 ---
	nTiming := 100

	fmt.Println("\n=======================================================")
	fmt.Printf("         Timing Run for n=%d (Go)        \n", nTiming)
	fmt.Println("=======================================================")

	start := time.Now()
	coeffsTiming := generateCoefficients(nTiming)
	elapsed := time.Since(start)

	if coeffsTiming != nil {
		fmt.Printf("First 5 coefficients for n=%d: %g, %g, %g, %g, %g...\n",
			nTiming, coeffsTiming[0], coeffsTiming[1], coeffsTiming[2],
			coeffsTiming[3], coeffsTiming[4])

		fmt.Println("Note: For large n, coefficients may lose precision.")
		fmt.Printf("Execution time for coefficient generation (Go): %gms\n", elapsed.Seconds()*1000)
	} else {
		fmt.Printf("Coefficient generation failed for n=%d.\n", nTiming)
	}
}

