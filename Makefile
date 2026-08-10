CXX = g++
CXXFLAGS = -Wall -Wextra -ggdb3 -std=c++11
LDLIBS = -lcurl

TARGET = Main
OBJS = Main.o DataLoader.o Stock.o Market.o GroupManager.o BootstrapEngine.o Matrix.o CurlLoader.o Menu_support.o gnuplot.o
TEST_TARGETS = testMatrix testGroupManager testBootstrapEngine

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

Main.o: Main.cpp DataLoader.h Stock.h Market.h GroupManager.h BootstrapEngine.h Matrix.h Menu_support.h gnuplot.h
DataLoader.o: DataLoader.h DataLoader.cpp Stock.h CurlLoader.h
Stock.o: Stock.h Stock.cpp Matrix.h
Market.o: Market.h Market.cpp Matrix.h CurlLoader.h
GroupManager.o: GroupManager.h GroupManager.cpp Stock.h
BootstrapEngine.o: BootstrapEngine.h BootstrapEngine.cpp GroupManager.h Stock.h Matrix.h
Matrix.o: Matrix.h Matrix.cpp
CurlLoader.o: CurlLoader.h CurlLoader.cpp
Menu_support.o: Menu_support.h Menu_support.cpp Stock.h
gnuplot.o: gnuplot.h gnuplot.cpp Matrix.h

testMatrix: testMatrix.cpp Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -o $@ testMatrix.cpp Matrix.cpp

testGroupManager: testGroupManager.cpp GroupManager.cpp GroupManager.h Stock.cpp Stock.h Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -o $@ testGroupManager.cpp GroupManager.cpp Stock.cpp Matrix.cpp

testBootstrapEngine: testBootstrapEngine.cpp BootstrapEngine.cpp BootstrapEngine.h GroupManager.cpp GroupManager.h Stock.cpp Stock.h Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -o $@ testBootstrapEngine.cpp BootstrapEngine.cpp GroupManager.cpp Stock.cpp Matrix.cpp

test: $(TEST_TARGETS)
	./testMatrix
	./testGroupManager
	./testBootstrapEngine

clean:
	rm -f $(TARGET) $(OBJS) $(TEST_TARGETS)
	rm -rf $(TARGET).dSYM $(addsuffix .dSYM,$(TEST_TARGETS))
