//The converted dustydeck to c++
//Luis Santana 

#include <iostream>
#include <cmath>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits>
#include <iomanip>

using namespace std;

//Not global but kinda like parameter
	constexpr int MAXDIM = 50; 

//Prototypes
	double  trig(int i, int j);
	double conrand(double &seed);
	void idcheck(int N, double &check, double *AV, double *BV, double (*ID)[MAXDIM]); 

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
	int sum;

//WallTime and CPUTime first call
	double wall = walltime_(); 
	double cpu = cputime_();

	seed = 1.00 ;

//For precision printing
std::cout << std::fixed << std::setprecision(16);

//Loop 10 series -- Filling Arrays
	for (int i = 0; i<N; i++){
	  double r = conrand(seed);
	  int expo_full = int(10*conrand(seed)); 
	  int expo_modN = expo_full % N;              
	  double sign = (expo_modN % 2 == 0 ? 1.0 : -1.0);
	  double x = r * sign;

	  AV[i] = jn(0,x);

	}

	for (int i = 0; i<N; i++){
	  double r = conrand(seed);
	  int expo_full = int(10*conrand(seed));
          int expo_modN = expo_full % N;
          double sign = (expo_modN % 2 == 0 ? 1.0 : -1.0);
	  
	  double x = r * sign;

	  BV[i] = jn(1,x);

        }

	check = 0.0;
	for (int i = 0; i < N; i++){
	  ival = N;
	  check = check + AV[i] * BV[i];
	  idcheck(ival, check, AV, BV, ID);
	}


//Compute |AV><BV|

        for(int i = 0; i<N; i++){
          for(int j = 0; j < N; j++){
            idcheck(N, check, AV, BV, ID);
            if ( check > 0.5 ) {
              OP[i][j] = AV[i] * BV[j] / BV[i];
            }else{
              OP[i][j] = AV[j] * BV[i] / BV[j];
	    }
          }
          IA[i] = i+1;
        }

	for (int i = 0; i < N; ++i) {
	  int ii = i+1;
	for(int j = 0; j<=ii; j+= 8){
	  int val = (ii+j)%N;
	  IA[i] = val+1;


          }
        }

//Loop 20

	for(int i = 0; i < N; i++){
	  idcheck(N, check, AV, BV, ID);
	  int idx = IA[i] - 1;
	  CV[idx] = (AV[idx] + BV[idx]) / check;
	}

	
//Loop 30

	for(int i = 1; i < N; i++){
	  idcheck(N, check, AV, BV, ID);
	  AV[i] = AV[i-1] * BV[i] + CV[i];
	}

//Loop 40

	for (int i = 0; i < N; i++) {
	    idcheck(N, check, AV, BV, ID);

	    for (int j = 0; j < N; j++) {

	        double BOT = OP[i][j];
	        double TOP = AV[j] * BV[j];
	        double HOLDA = AV[j];

		//safe guard
		float denom_f = (float)(TOP-BOT);
		double denom = (double)denom_f;

	        if (check > 0.5) {

	            AV[j] = BV[j] + CV[j] / (TOP - BOT) * ID[i][i];
	            BV[j] = HOLDA + CV[j] / (TOP - BOT) * ID[j][j];

	            AM[i][j] = AV[j] * trig( IA[i], IA[j] );
	            BM[i][j] = BV[j] * trig( IA[j], IA[i] );

	        } else {
	            AV[j] = BV[j] - CV[j] / (TOP - BOT) * ID[j][j];
	            BV[j] = HOLDA - CV[j] / (TOP - BOT) * ID[i][i];

	            AM[i][j] = AV[j] / trig( IA[i], IA[j] );
	            BM[i][j] = BV[j] / trig( IA[j], IA[i] );
	        }
	    }
	}


//Loop 50

	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < N; j++) {

	        CM[i][j] = 0.0;

	        for (int k = 0; k < N; k++) {

	            if (i < j) {
	                CM[i][j] = CM[i][j] - AM[i][k] * BM[k][j] / check;
	            } else {
	                CM[i][j] = CM[i][j] + AM[i][k] * BM[k][j] / check;
	            }
	        }
	    }
	}


//Loop 60

	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < N; j++) {

	        float sum = 0.0;

	        for (int k = 0; k < N; k++) {
	            sum += CM[i][k] * AM[j][k];
	        }

	        DM[i][j] = sum;
	    }
	}

	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < N; j++) {
	        CM[i][j] = DM[i][j];
	    }
	}


//Loop 70

	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < N; j++) {

	        double sum = 0.0;

	        for (int k = 0; k < N; k++) {
	            sum = sum - CM[i][k] * BM[j][k];
	        }

	        DM[i][j] = sum;
	    }
	}

	HOLDA = std::abs(AM[0][0]);
	HOLDB = std::abs(BM[0][0]);

	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < N; j++) {
	        HOLDA = std::max(HOLDA, std::abs(AM[i][j]));
	        HOLDB = std::max(HOLDB, std::abs(BM[i][j]));
	    }
	}

	TRACE3 = 0.0;

//Loop 80

	for (int i = 0; i < N; i++) {

	    int idx = IA[i] - 1; 

	    TRACE3 += ( AM[idx][idx]
	              + BM[idx][idx]
	              - DM[idx][idx] ) / (HOLDA * HOLDB);
	}	

	cpu = cputime_() - cpu;
	wall = walltime_() - wall;

	cout<<"Final trace = "<< TRACE3 << " and IDCKECK "<< check <<endl;
	cout<<"--RUNTIME -> " << cpu << " seconds"<<endl;

	return 0;
}

//Functions !
//Trig function
double  trig(int i, int j){
	float pi = std::acos(-1.0);  
	double x = static_cast<double>(i) - static_cast<double>(j);
        double y = static_cast<double>(i) + static_cast<double>(j);
	double z = exp(sin(sqrt(std::pow(x, 2) + std::pow(y, 2)) * pi ) );
	double trig = x + y + log10(std::abs(1+z+(x*y*z))) / (std::abs(x) + std::abs(y));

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

// !!! DEBUG CHECKPOINT 0 : ENTRY
 printf("--- CHECKPOINT 0 (ENTRY) ---\n");
 printf("check(in) = %.16e\n", check);
 for (int i = 0; i < N; i++) {
     printf("i=%d AV=%.16e BV=%.16e\n", i+1, AV[i], BV[i]);
          }
     

	double check2 = 0.0;
 
	for (int i = 0; i<N; i++){
	  for( int j = 0; j < N; j++){

	  //To match fotran indexing
	  int fi = i+1;
	  int fj = j+1;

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
		ID[i][j] = std::cos((check+2.0*fi*std::acos(-1.0)/N)) + 
				2.0*std::sin((check+2.0*fj*std::acos(-1.0)/N));
		}
	    }
	  }

// !!! DEBUG CHECKPOINT 1 : ID MATRIX SUMMARY
 double IDsum = 0.0;
 double IDdiag = 0.0;

 for (int i = 0; i < N; i++) {
     for (int j = 0; j < N; j++) {
             IDsum += ID[i][j];
                     if (i == j) IDdiag += ID[i][j];
                         }
                         }

                         printf("--- CHECKPOINT 1 (ID MATRIX) ---\n");
                         printf("IDsum  = %.16e\n", IDsum);
                         printf("IDdiag = %.16e\n", IDdiag);
                         

	double l2 = 0.0;
	for(int i = 0; i<N; i++){
	  l2 = l2 + AV[i]*AV[i];
	}

// !!! DEBUG CHECKPOINT 2 : AV NORMALIZATION
 double AVnorm = 0.0;
 for (int i = 0; i < N; i++) AVnorm += AV[i]*AV[i];

 printf("--- CHECKPOINT 2 (AV NORM) ---\n");
 printf("||AV||^2 = %.16e\n", AVnorm);
 

	l2 = sqrt(l2);
	for(int i = 0; i < N; i++){
	  AV[i] = AV[i] / l2;
	}

	l2 = 0.0;
	for(int i = 0; i < N; i++){
	  l2 = l2 + BV[i]*BV[i];
	}

// !!! DEBUG CHECKPOINT 2 : AV NORMALIZATION
 double BVnorm = 0.0;
 for (int i = 0; i < N; i++) BVnorm += BV[i]*BV[i];

 printf("--- CHECKPOINT 2 (BV NORM) ---\n");
 printf("||BV||^2 = %.16e\n", BVnorm);


	l2 = sqrt(l2);
	for(int i = 0; i < N; i++){
	  BV[i] = BV[i] / l2;
	}


	// !!! DEBUG CHECKPOINT 3 SETUP
	 int iter = 0;
	

	double a  = 0.0, b = 0.0, c = 0.0, d = 0.0;
	for(int i = 0; i < N; i++){
	  for(int j = 0; j < N; j++){
	    for(int k = 0; k < N; k++){

	    //Using fi, fj, fk to match fortran
	    int fi = i + 1;
	    int fj = j + 1;
	    int fk = k + 1;

	    int selector = ((fi+fj+fk)%4)+1;
		switch(selector){
		  case 1:{
			a = a + AV[i] * BV[j] * ID[j][k];
			check = check + a;
		    break;
		  }

		  case 2: {
			b = b + AV[j] * BV[i] * ID[k][j];
			check = check - b;
		    break;
		  }

		  case 3: {
			c = c - AV[i] * BV[j] * ID[k][j];
			check = std::sqrt(b*b + c*c);
		    break;
		  }	

		  case 4: {
			d = d - AV[j] * BV[i] * ID[j][k];
			check2 = a + b + c + d;
	  	    break;
		  }


		  default:
		    cout<<"Invalid day number"<<endl;
		    break;

		}
iter++;
if (iter == 1 || iter == 10 || iter == 100 || iter == 1000) {
    printf("--- CHECKPOINT 3 ITER=%d ---\n", iter);
    printf("a=%.16e b=%.16e c=%.16e d=%.16e\n", a, b, c, d);
    printf("check=%.16e check2=%.16e\n", check, check2);
}


	    }


	  }


	}

// !!! DEBUG CHECKPOINT 4 : PRE FINAL
 printf("--- CHECKPOINT 4 (PRE FINAL) ---\n");
 printf("check = %.16e\n", check);
 printf("check2 = %.16e\n", check2);

	
	check = min(fabs(check2), fabs(check)) / max(fabs(check2),fabs(check)); 

// !!! DEBUG CHECKPOINT 5 : EXIT
 printf("--- CHECKPOINT 5 (EXIT) ---\n");
 printf("check(out) = %.16e\n", check);


	return; 
	
	}

