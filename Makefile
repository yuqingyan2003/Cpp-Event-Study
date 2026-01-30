CC = g++
CFLAGS = -Wall -ggdb3 -std=c++11
LIBS = -lcurl

# Object files list
OBJS = Main.o DataLoader.o Stock.o Market.o GroupManager.o BootstrapEngine.o Matrix.o CurlLoader.o Menu_support.o gnuplot.o

# Output executable name
TARGET = Main

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

# Compile source files to object files (Pattern Rule)
%.o: %.cpp
	$(CC) $(CFLAGS) -c $<

# File Dependencies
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

# Clean build files
clean:
	rm -rf $(TARGET) *.o