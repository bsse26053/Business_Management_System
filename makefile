CXX = g++
CXXFLAGS = -std=c++11

run:
	$(CXX) $(CXXFLAGS) main.cpp auth.cpp transactions.cpp inventory.cpp summary.cpp -o r.out
	./r.out

clean:
	rm -f *.out
