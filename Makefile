.PHONY: all clean

all: dyrektor kandydat

dyrektor: dyrektor.cpp wspolne.h
	g++ -Wall -o dyrektor dyrektor.cpp

kandydat: kandydat.cpp
	g++ -Wall -o kandydat kandydat.cpp

clean:
	rm -f dyrektor kandydat
