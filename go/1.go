package main
import (
"fmt"
"sync"
"time"
"flag"
"math/rand"
"sort"
)
  
func main() {
	var N = flag.Int("N", 0, "первое число")
	var M = flag.Int("M", 0, "второе число")

	flag.Parse()

	var wg sync.WaitGroup
	wg.Add(*N)

	var mu sync.Mutex
	timeMap := make(map[int]time.Duration)

	work := func(id int) {
		defer wg.Done()
		sleepTime := time.Duration(rand.Int63n(int64(*M))) * time.Millisecond
		start := time.Now()
		time.Sleep(sleepTime)
		elapsed := time.Since(start)

		mu.Lock()
		timeMap[id] = elapsed
		mu.Unlock()
	}
	
	for i := 0; i < *N; i++ {
		go work(i)
	}

	wg.Wait() 

	type timeResult struct {
		id int
		sleep time.Duration
	}

	result := make([]timeResult, 0 , len(timeMap))
	for id, sleepTime := range timeMap{
		result = append(result, timeResult{id : id, sleep : sleepTime})
	}

	sort.Slice(result, func(i,j int) bool {
		return result[i].sleep > result[j].sleep
	})

	for _, val := range result{
		ms := val.sleep.Milliseconds()
		fmt.Printf("<%d, %dms>\n", val.id, ms)
	}
}
  