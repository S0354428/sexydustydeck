//The converted dustydeck to c++
//Luis Santana 

#include <iostream>
#include <cmath>
#include <stdlib.h>
#include <stdio.h>

using namespace std;

//Not global but kinda like parameter
	constexpr int MAXDIM = 25; 

//Prototypes
	double  trig(int i, int j);
	double conrand(double &seed);
	void idcheck(int N, double &check, double *AV, double *BV, double *ID); 

//CPUtime and WallTime
	extern "C"{
	  double walltime_();
	  double cputime_();
	}


int main(){

//Declaring all our variables as we had in Fortran
	
//Array declarations
	int IA[MAXDIM];
	int N = MAXDIM;
	double AV[MAXDIM];
	double BV[MAXDIM];
	double CV[MAXDIM];

	double OP[MAXDIM][MAXDIM]; 
	double ID[MAXDIM][MAXDIM];
	double AM[MAXDIM][MAXDIM];
	double BM[MAXDIM][MAXDIM];
	double CM[MAXDIM][MAXDIM];
	double DM[MAXDIM][MAXDIM];

	double check, BOT, TOP, HOLDA, HOLDB, TRACE3;
	float start, finish;
	double seed;
	int ival;
	float sum;

//WallTime and CPUTime first call
	double wall = walltime_(); 
	double cpu = cputime_();

	seed = 1.00 ;
	//test
	double b = trig(1,2);
	cout<<b<<endl;

//Loop 10 series -- Filling Arrays
	//for (int i = 0; i<N; i++){
	//	AV[i] = std::cyl_bessel_jn(0, double((conrand(seed)))  
	//}

	


	return 0;
}

//Functions !
//Trig function
double  trig(int i, int j){
	float pi = std::acos(-1.0);  
	double x = static_cast<double>(i) - static_cast<double>(j);
        double y = static_cast<double>(i) + static_cast<double>(j);
	double z = exp(sin(sqrt(std::pow(x, 2) + std::pow(y, 2)) * pi ) );
	double trig = x + y + log10(abs(1+z+(x*y*z))) / (abs(x) + abs(y));

	return trig;
	}

//Conrand function
double conrand(double &seed){
	double a = 16807.00;
	double m = 2147483647.00;
	double temp = a*seed;  
	seed = temp - m * int(temp/m);

	return (seed/m);
	}

//IDCheck function
void idcheck(int N, double &check, double *AV, double *BV, double (*ID)[MAXDIM]){
	  
	for (int i = 0; i<N; i++){
	  for( int j = 0; j < N; j++){
	    if(i ==j ){
	      if (( AV[i] < 0 ) && ( BV[j] < 0)){
                ID[i][j] = 1.0; 
              }else if (( AV[i] < 0 ) && ( BV[j] > 0 )){
                  ID[i][j] = -1.0;
              }else if (( AV[i] > 0 ) && ( BV[j] < 0 )){
                ID[i][j] = -1.0; 
	      }
              else{
                ID[i][j] = 1.0; 
	        }
	      } 
	      else if (i != j){
		ID[i][j] = std::cos((check+2.0*i*std::acos(-1.0)/N)) + 
				2.0*std::sin((check+2.0*j*std::acos(-1.0)/N));
		}
	    }
	  }

	}

