# Компилятор
CXX = g++
CXXFLAGS = -std=c++11 -Wall

PROGRAMS = tester proga

all: $(PROGRAMS)

tester: test_fixed.cpp modAlphaCipher.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -o tester test_fixed.cpp modAlphaCipher.cpp -lUnitTest++

proga: main.cpp modAlphaCipher.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -o proga main.cpp modAlphaCipher.cpp

clean:
	rm -f $(PROGRAMS) *.o

help:
	@echo "Использование:"
	@echo "  make tester  - скомпилировать тестовую программу"
	@echo "  make proga   - скомпилировать основную программу"
	@echo "  make clean   - удалить скомпилированные файлы"