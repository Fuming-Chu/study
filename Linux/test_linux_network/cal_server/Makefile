.PHONY:all
all:calserver
calserver:ServerMain.cc
	g++ -o $@ $^ -std=c++14 -lpthread
.PHONY:clean
clean:
	rm -rf calserver