#Makefile to build lbstime.a library and dirver routines

#Luis Santana

F90 = gfortran
CC = g++
CFLAGS = -O2
FFLAGS =

TIMINGLIBS = -L./ -llbstime
CLIBS = -lm

OBJS = cputime.o walltime.o

all: dusty77 dusty90 dustycpp lib

cputime.o : cputime.cc
	$(CC) $(CFLAGS) -c cputime.cc

walltime.o : walltime.cc
	$(CC) $(CFLAGS) -c walltime.cc


#F77 Version 
dusty77.o : dusty.f
	$(F90) $(CFLAGS) -c dusty.f -o dusty77.o

dusty77 : dusty77.o lib $(OBJS)
	$(F90) -o dusty77 dusty77.o $(TIMINGLIBS) -lstdc++



#F90 Version
dusty90.o : dusty.f90
	$(F90) $(CFLAGS) -c dusty.f90 -o dusty90.o
	
dusty90 : dusty90.o lib $(OBJS)
	$(F90) -o dusty90 dusty90.o $(TIMINGLIBS) -lstdc++



#C++ Version
dustycpp.o : dusty.cpp 
	$(CC) $(CFLAGS) -c dusty.cpp -o dustycpp.o

dustycpp : dustycpp.o lib $(OBJS)
	$(CC) -o dustycpp dustycpp.o $(TIMINGLIBS) -lstdc++

#Default Targets for Cleaning up the Environment
clean :
	rm *.o
	rm *.a

pristine :
	rm *.o
	rm *.a
	touch *.cc *.f90 *.f
	rm -f dusty dusty77 dusty90 dustycpp

ctags :
	ctags *.cc *.f90 *.f

# Target for making the library

lib: $(OBJS)
	ar -rc liblbstime.a $(OBJS)
	ranlib liblbstime.a
