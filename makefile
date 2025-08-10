.DEFAULT:
	make test
.PHONY: test

two-sum.o: two-sum.c makefile
	bear -- clang -std=gnu23 -Wall -Wextra $(OPTIMIZE) $(SANITIZER) -o two-sum.o two-sum.c

test: two-sum.o
	./two-sum.o
