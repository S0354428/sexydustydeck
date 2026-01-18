#Makefile to build lbstime.a library and dirver routines

#Luis Santana

F90 = gfortran
CC = g++
CFLAGS = -O0
FFLAGS =

TIMINGLIBS = -L./ -llbstime
CLIBS = -lm

OBJS = cputime.o walltime.o

all: dusty lib

cputime.o : cputime.cc
	$(CC) $(CFLAGS) -c cputime.cc

walltime.o : walltime.cc
	$(CC) $(CFLAGS) -c walltime.cc

dusty.o : dusty.f90
	$(F90) $(CFLAGS) -c dusty.f90
	
dusty : dusty.o lib $(OBJS)
	$(F90) -o dusty dusty.o $(TIMINGLIBS) -lstdc++

#Default Targets for Cleaning up the Environment
clean :
	rm *.o
	rm *.a

pristine :
	rm *.o
	rm *.a
	touch *.cc *.f90
	test -f dusty && rm dusty

ctags :
	ctags *.cc *.f90

# Target for making the library

lib: $(OBJS)
	ar -rc liblbstime.a $(OBJS)
	ranlib liblbstime.a
