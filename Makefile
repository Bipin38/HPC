###############################################################################
#
# Makefile to produce the LPC/HPC class library (C++)
#
# Craig C. Douglas (ccd)
#
# History of modification:
#   V0  Mon Feb  2 10:52:38 MST 2026    ccd     home
#   V1  Thu Feb  5 11:41:07 MST 2026    ccd     home
#   V2  Tue Feb 10 15:26:43 MST 2026    ccd     home
#
# How to use this: from a terminal or command line window:
#
#   make                Compile and link all of the programs.
#   make clean          Remove files related to making the example programs.
#   make distclean      Try to get back to what the directory looked like
#                       when it was first created.
#   make zip            Create a zip file with the minimum number of files
#                       needed to build the executables and test each.
#
###############################################################################

SHELL = /bin/sh
CPP=/opt/homebrew/opt/llvm/bin/clang++
CPPFLAGS = -O3 -fopenmp
LFLAGS = -O3 -fopenmp -L/opt/homebrew/opt/llvm/lib

# Replace firstnameonly below:
YOURNAME = Bipin

PROJECT = HPC-serial
VERSION = v3
HEADERS = HPCmatrix.h HPCvector.h Stopwatch.h
CPPFILES = HPCmatrix.cpp exmatrix.cpp       \
           HPCvector.cpp                    \
           Stopwatch.cpp exstopwatch.cpp
OBJFILES = HPCmatrix.o   exmatrix.o         \
           HPCvector.o                      \
           Stopwatch.o
EXECUTABLES = exmatrix exstopwatch
ZIPFILES = Makefile $(HEADERS) $(CPPFILES)
REMOVABLES = $(EXECUTABLES)

###############################################################################
#
# Project program rules
#
###############################################################################

TARGETS = $(OBJFILES) $(EXECUTABLES)

all:	$(TARGETS)

###############################################################################
#
# Class program rules
#
###############################################################################

HPCmatrix.o:	HPCmatrix.h HPCmatrix.cpp HPCvector.h Makefile
	$(CPP) -c $(CPPFLAGS) HPCmatrix.cpp

HPCvector.o:	HPCvector.h HPCvector.cpp Makefile
	$(CPP) -c $(CPPFLAGS) HPCvector.cpp

Stopwatch.o:	Stopwatch.h Stopwatch.cpp Makefile
	$(CPP) -c $(CPPFLAGS) Stopwatch.cpp

###############################################################################
#
# Example program rules
#
###############################################################################

exmatrix.o:	exmatrix.cpp HPCmatrix.h HPCvector.h Stopwatch.h Makefile
	$(CPP) -c $(CPPFLAGS) exmatrix.cpp

exstopwatch.o:	exstopwatch.cpp Stopwatch.h Makefile
	$(CPP) -c $(CPPFLAGS) exstopwatch.cpp

###############################################################################
#
# Example executables rules
#
###############################################################################

exmatrix:	exmatrix.o HPCmatrix.o HPCvector.o Stopwatch.o
	$(CPP) $(LFLAGS) -o exmatrix exmatrix.o HPCmatrix.o HPCvector.o Stopwatch.o

exstopwatch:	exstopwatch.o Stopwatch.o
	$(CPP) $(LFLAGS) -o exstopwatch exstopwatch.o Stopwatch.o

###############################################################################
#
# Cleaning up and packing
#
###############################################################################

clean:
	- /bin/rm -f *.o $(TARGETS) $(REMOVABLES)

distclean:	clean
	- /bin/rm -f $(PROJECT)*.zip

zip:	clean
	zip -r $(PROJECT)-$(VERSION)-$(YOURNAME).zip $(ZIPFILES)

###############################################################################
#
# C'est finis!
#
###############################################################################
