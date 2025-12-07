package main
import (
	"fmt"
	"bufio"
	"os"
	"sort"
	"strings"
	"strconv"
)

func main() {

	scanner := bufio.NewScanner(os.Stdin)
	scanner.Scan()
	words := strings.Fields(scanner.Text())

	scanner.Scan()
	K, err := strconv.Atoi(scanner.Text())
		if err != nil {
			fmt.Printf("ERROR: %v\n", err)
			return
		}

freqMap := make(map[string]int)
	for _, word := range words {
		freqMap[word]++
	}

	uniqueWords := make([]string, 0, len(freqMap))
	for word := range freqMap {
		uniqueWords = append(uniqueWords, word)
	}

	sort.Slice(uniqueWords, func(i, j int) bool {
		if freqMap[uniqueWords[i]] != freqMap[uniqueWords[j]] {
			return freqMap[uniqueWords[i]] > freqMap[uniqueWords[j]]
		}
		return uniqueWords[i] < uniqueWords[j]
	})

	if K > len(uniqueWords) {
		K = len(uniqueWords)
	}

	result := make([]string, K)
	for i := 0; i < K; i++ {
		result[i] = uniqueWords[i]
	}

	fmt.Println(strings.Join(result, " "))
}