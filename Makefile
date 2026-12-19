GXX := g++
CXXFLAGS := -Wall -g
sources := main.cpp # list of source files

# Executable file for the program
exe: $(files)
	$(GXX) $(CXXFLAGS) -o exe $(sources)

clean:
	rm -f exe # remove executable
