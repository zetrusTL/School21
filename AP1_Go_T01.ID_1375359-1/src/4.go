package main 
import (
	"fmt"
	"bufio"
	"os"
)

var visits = make(map [string][]visit)

type visit struct {
	special string
	dateVisit string
}

func main(){
	scanner := bufio.NewScanner(os.Stdin)

	for {
		fmt.Print("Введите команду: ")
        scanner.Scan()
		operation := scanner.Text()

		switch operation {
		case "Save": 
			saveVisit(scanner)
		case "GetHistory":
			checkVisit(scanner)
		case "GetLastVisit":
			checkLastVisit(scanner)
		case "exit": 
			return
		default: fmt.Println("Неверная операция")
		}
	}
}

func saveVisit(scanner *bufio.Scanner){
    fmt.Print("Введите имя пациента: ")
    scanner.Scan()
    name := scanner.Text()
	
    fmt.Print("Введите специалиста: ")
    scanner.Scan()
    special := scanner.Text()

    fmt.Print("Введите дату: ")
    scanner.Scan()
    date := scanner.Text()

    newVisit := visit{
        special: special,
        dateVisit: date,
    }

    visits[name] = append(visits[name], newVisit)
    fmt.Println("Visit saved")
}

func checkVisit(scanner *bufio.Scanner){
	fmt.Println("Введите ФИО пациента")
	scanner.Scan()
	name := scanner.Text()

	patientVisits, exists := visits[name]
	if !exists {
		fmt.Println("patient not found")
		return
	}

	for _, val := range patientVisits{
		fmt.Printf("%s %s\n", val.special, val.dateVisit)
	}

}

func checkLastVisit(scanner *bufio.Scanner){
    fmt.Println("Введите ФИО пациента: ")
    scanner.Scan()
    name := scanner.Text()

    fmt.Println("Введите специалиста: ")
    scanner.Scan()
    special := scanner.Text()

    patientVisits, exists := visits[name]
    if !exists {
        fmt.Println("patient not found")
        return
    }

    lastVisit := ""
    for _, v := range patientVisits {
        if v.special == special {
            if lastVisit == "" || v.dateVisit > lastVisit {
                lastVisit = v.dateVisit
            }
        }
    }

    if lastVisit == "" {
        fmt.Println("Визит не найден.")
    } else {
        fmt.Println(lastVisit)
    }
}