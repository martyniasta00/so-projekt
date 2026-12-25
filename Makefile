.PHONY: all clean

all: dyrektor kandydat komisja egzaminator

dyrektor: dyrektor.cpp wspolne.h
	g++ -Wall -o dyrektor dyrektor.cpp

kandydat: kandydat.cpp
	g++ -Wall -o kandydat kandydat.cpp

komisja: komisja.cpp wspolne.h
	g++ -Wall -o komisja komisja.cpp
	
egzaminator: egzaminator.cpp wspolne.h
	g++ -Wall -o egzaminator egzaminator.cpp

clean:
	rm -f dyrektor kandydat komisja egzaminator
