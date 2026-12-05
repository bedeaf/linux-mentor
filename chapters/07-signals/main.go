package main

import (
	"context"
	"fmt"
	"os"
	"os/signal"
	"syscall"
)

func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt, syscall.SIGTERM)
	defer stop()
	fmt.Printf("ready pid=%d; send SIGTERM or press Ctrl+C\n", os.Getpid())
	<-ctx.Done()
	// Gerçek bir serviste burada işleri durdurup açık kaynakları kapatırız.
	fmt.Println("shutdown requested")
	fmt.Println("cleanup complete")
}
