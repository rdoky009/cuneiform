cuneiform: cuneiform.cpp
	g++ -o cuneiform cuneiform.cpp -lncurses


hello: hello.cpp
	g++ -o hello hello.cpp -lncurses
init: init.cpp
	g++ -o init init.cpp -lncurses