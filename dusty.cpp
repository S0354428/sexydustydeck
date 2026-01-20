//The converted dustydeck to c++
//Luis Santana 

#include <iostream>
#include <cmath>
#include <stdlib.h>
#include <stdio.h>

using namespace std;

//Prototypes
	double  trig(int i, int j);
	double conrand(double &seed);
	void idcheck(int N, double &check, double *AV, double *BV, double *ID); 

//CPUtime and WallTime
	extern "C"{
	  double walltime();
	  double cputime();
	}


int main(){

//Declaring all our variables as we had in Fortran
	const int MAXDIM = 25;
	
//Array declarations using calloc
	int IA[];


	int IA[MAXDIM];
	int N = MAXDIM;
	double AV[MAXDIM], BV[MAXDIM], CV[MAXDIM]; 
	double OP[MAXDIM][MAXDIM], ID[MAXDIM][MAXDIM], AM[MAXDIM][MAXDIM], 
	       BM[MAXDIM][MAXDIM], CM[MAXDIM][MAXDIM], DM[MAXDIM][MAXDIM];
	double check, BOT, TOP, HOLDA, HOLDB, TRACE3;
	float start, finish;
	double seed = 1.0;
	float sum;

//WallTime and CPUTime first call
	double wall = walltime(); 
	double cpu = cputime();

//Loop 10 series -- Filling Arrays
	for (int i = 0; i<N; i++){
	  
	}

	


	return 0;
}

//Functions !
//Trig function
        double  trig(int i, int j){
	  double test = 1; 
	  return test;
	}

//Conrand function
        double conrand(double &seed){
	  double test = 1;
	  return test;
	}

//IDCheck function
        void idcheck(
          int N,
          double &check,
          double AV[MAXDIM],
          double BV[MAXDIM],
          double ID[MAXDIM][MAXDIM]){
	  
		double MAXDIM = 2;

	}

