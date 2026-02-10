#Makefile to build lbstime.a library and dirver routines

#Luis Santana

F90 = gfortran
CC = g++
CFLAGS = -O2
FFLAGS = -cpp

TIMINGLIBS = -L./ -llbstime
CLIBS = -lm

OBJS = cputime.o walltime.o

all: dusty77 dusty90 dustycpp \
     dusty90_1 dusty90_3 dusty90_5 dusty90_7 dusty90_9 \
     dustycpp_2 dustycpp_4 dustycpp_6 dustycpp_8 dustycpp_10 \
     dusty90_all dustycpp_all \
     lib


cputime.o : cputime.cc
	$(CC) $(CFLAGS) -c cputime.cc

walltime.o : walltime.cc
	$(CC) $(CFLAGS) -c walltime.cc


#F77 Version 
dusty77.o : dusty.f
	$(F90) $(FFLAGS) $(CFLAGS) -c dusty.f -o dusty77.o

dusty77 : dusty77.o lib $(OBJS)
	$(F90) -o dusty77 dusty77.o $(TIMINGLIBS) -lstdc++


#F90 Version
dusty90.o : dusty.f90
	$(F90) $(FFLAGS) $(CFLAGS) -c dusty.f90 -o dusty90.o
	
dusty90 : dusty90.o lib $(OBJS)
	$(F90) -o dusty90 dusty90.o $(TIMINGLIBS) -lstdc++

# Optimized f90 versions

dusty90_1 : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp -DOPTION_1 -c dusty.f90 -o dusty90_1.o
	$(F90) -o dusty90_1 dusty90_1.o $(TIMINGLIBS) -lstdc++

dusty90_3 : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp -DOPTION_3 -c dusty.f90 -o dusty90_3.o
	$(F90) -o dusty90_3 dusty90_3.o $(TIMINGLIBS) -lstdc++

dusty90_5 : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp -DOPTION_5 -c dusty.f90 -o dusty90_5.o
	$(F90) -o dusty90_5 dusty90_5.o $(TIMINGLIBS) -lstdc++

dusty90_7 : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp -DOPTION_7 -c dusty.f90 -o dusty90_7.o
	$(F90) -o dusty90_7 dusty90_7.o $(TIMINGLIBS) -lstdc++

dusty90_9 : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp -DOPTION_9 -c dusty.f90 -o dusty90_9.o
	$(F90) -o dusty90_9 dusty90_9.o $(TIMINGLIBS) -lstdc++

# Fortran: all optimizations enabled
dusty90_all : dusty.f90 lib $(OBJS)
	$(F90) $(CFLAGS) -cpp \
        -DOPTION_1 -DOPTION_3 -DOPTION_5 -DOPTION_7 -DOPTION_9 \
        -c dusty.f90 -o dusty90_all.o
	$(F90) -o dusty90_all dusty90_all.o $(TIMINGLIBS) -lstdc++


#C++ Version
dustycpp.o : dusty.cpp 
	$(CC) $(CFLAGS) -c dusty.cpp -o dustycpp.o

dustycpp : dustycpp.o lib $(OBJS)
	$(CC) -o dustycpp dustycpp.o $(TIMINGLIBS) -lstdc++

# Optimized C++ versions

dustycpp_2 : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) -DOPTION_2 -c dusty.cpp -o dustycpp_2.o
	$(CC) -o dustycpp_2 dustycpp_2.o $(TIMINGLIBS) -lstdc++

dustycpp_4 : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) -DOPTION_4 -c dusty.cpp -o dustycpp_4.o
	$(CC) -o dustycpp_4 dustycpp_4.o $(TIMINGLIBS) -lstdc++

dustycpp_6 : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) -DOPTION_6 -c dusty.cpp -o dustycpp_6.o
	$(CC) -o dustycpp_6 dustycpp_6.o $(TIMINGLIBS) -lstdc++

dustycpp_8 : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) -DOPTION_8 -c dusty.cpp -o dustycpp_8.o
	$(CC) -o dustycpp_8 dustycpp_8.o $(TIMINGLIBS) -lstdc++

dustycpp_10 : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) -DOPTION_10 -c dusty.cpp -o dustycpp_10.o
	$(CC) -o dustycpp_10 dustycpp_10.o $(TIMINGLIBS) -lstdc++

# C++: all optimizations enabled
dustycpp_all : dusty.cpp lib $(OBJS)
	$(CC) $(CFLAGS) \
        -DOPTION_2 -DOPTION_4 -DOPTION_6 -DOPTION_8 -DOPTION_10 \
        -c dusty.cpp -o dustycpp_all.o
	$(CC) -o dustycpp_all dustycpp_all.o $(TIMINGLIBS) -lstdc++



#Default Targets for Cleaning up the Environment
clean :
	rm *.o
	rm *.a

pristine :
	rm *.o
	rm *.a
	touch *.cc *.f90 *.f
	rm -f dusty dusty77 dusty90 dustycpp \
        dusty90_* dustycpp_*



ctags :
	ctags *.cc *.f90 *.f

# Target for making the library

lib: $(OBJS)
	ar -rc liblbstime.a $(OBJS)
	ranlib liblbstime.a
