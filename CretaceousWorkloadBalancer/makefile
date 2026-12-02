all: balancer

balancer: workload_balancer.o
	gcc workload_balancer.o -o balancer -lpthread -lrt

workload_balancer.o: workload_balancer.c
	gcc -c workload_balancer.c

clean:
	rm workload_balancer.o balancer

install:
	cp balancer /usr/local/bin

uninstall:
	rm /usr/local/bin/balancer
