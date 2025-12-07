package main
import (
	"fmt"
	"bufio"
	"os"
	"strings"
	"strconv"
)

func main(){
	scanner := bufio.NewScanner(os.Stdin)
	scanner.Scan()
	slice1 := strings.Fields(scanner.Text())
	for _, val := range slice1 {
		_,err := strconv.Atoi(val)
		if err != nil {
			fmt.Println("Invalid input")
			return
		}
	}

	scanner.Scan()
	slice2 := strings.Fields(scanner.Text())
	for _, val := range slice2 {
	_,err := strconv.Atoi(val)
	if err != nil {
		fmt.Println("Invalid input")
		return
	}
	}

	m := make(map [string] int)

	for _, val := range slice2 {
		m[val]++
	}

	result := ""
	for _, val :=  range slice1 {
		if m[val] > 0 {
			result += val + " "
			m[val]--
		}
	}

	if len(result) > 0 {
		result = result[:len(result)-1]
	} else {
		result = "Empty intersection"
	}

	fmt.Println(result)
}