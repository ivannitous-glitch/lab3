CXX = g++
CXXFLAGS = -std=c++11 -Wall

TARGETS = route_test check_route

all: $(TARGETS)

route_test: test_routeCipher.cpp routeCipher.cpp routeCipher.h
	$(CXX) $(CXXFLAGS) -o route_test test_routeCipher.cpp routeCipher.cpp -lUnitTest++

check_route: main_route.cpp routeCipher.cpp routeCipher.h
	$(CXX) $(CXXFLAGS) -o check_route main_route.cpp routeCipher.cpp

clean:
	rm -f $(TARGETS) *.o

test: route_test
	./route_test

run: check_route
	./check_route

help:
	@echo "Команды:"
	@echo "  make all    - собрать все программы"
	@echo "  make test   - собрать и запустить тесты"
	@echo "  make run    - собрать и запустить программу"
	@echo "  make clean  - удалить собранные файлы"

.PHONY: all clean test run help