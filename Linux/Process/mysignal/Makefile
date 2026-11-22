.PHONY:all
all:test process
test:test.cc
	g++ -o $@ $^ -std=c++11 -g
process:process.cc
	g++ -o $@ $^ -std=c++11 -g
.PHONY:clean
clean:
	rm -rf test process