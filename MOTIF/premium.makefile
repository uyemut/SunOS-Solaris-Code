Makefile
#******************************************************************************
#
#    Module        :    Makefile
#    Version       :    1.00
#    Version date  :    2026/07/08
#    Version time  :    12:57:25
#
#    Description   :    This is Makefile for my test/learning X-Windows
#                            MOTIF cpp program
#                       NOTE : this makefile version has not yet been tested
#
#******************************************************************************
# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -O2

# Libraries
# -lXm is for Motif
# -lXt is for X Toolkit
# -lX11 is for Xlib
LIBS = -lXm -lXt -lX11

# Output binary name
TARGET = premium_calc

# Source files
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)
