package main
import "fmt"

func main() {
	var num1,num2,res float64
	var math string 
	var err error

	for {
		fmt.Println("Введите первое число:")
		_,err = fmt.Scan(&num1)
			if err != nil {
				fmt.Printf("Invalid input: %v\n", err)
				fmt.Printf("Введите значение снова!\n")
				var discard string
				fmt.Scanln(&discard)
				continue
			} else {
				break
			}
	}

	for { 
		fmt.Println("Введите действие:")
		_,err = fmt.Scan(&math)
		if err != nil {
				fmt.Printf("Invalid input: %v\n", err)
				fmt.Printf("Введите значение снова!\n")
				var discard string
				fmt.Scanln(&discard)
				continue
			} else {
				break
			}
	}

	for {
		fmt.Println("Введите второе чилло:")
		_,err = fmt.Scan(&num2)
		if err != nil {
				fmt.Printf("Invalid input: %v\n", err)
				fmt.Printf("Введите значение снова!\n")
				var discard string
				fmt.Scanln(&discard)
				continue
			} else {
				break
			}
	}

	switch rune(math[0]) {
		case '+': 
			res = num1 + num2
			fmt.Printf("Результат: %.3f\n", res)
		case '-': 
			res = num1 - num2
			fmt.Printf("Результат: %.3f\n", res)
		case '*': 
			res = num1 * num2
			fmt.Printf("Результат: %.3f\n", res)
		case '/': 
			if num2 == 0 {
				fmt.Println("На ноль делить нельзя!")
				return
			}
			res = num1 / num2
			fmt.Printf("Результат: %.3f\n", res)
		default:
			fmt.Println("Invalid input")
	}
}
