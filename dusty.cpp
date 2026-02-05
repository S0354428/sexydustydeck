//The converted dustydeck to c++
//Luis Santana 

#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

//Not global but kinda like parameter
constexpr int MAXDIM = 50; 

//Prototypes
double  trig(int i, int j);
double conrand(double &seed);
void idcheck(int N, double &check, vector<double> &AV, vector<double> &BV, vector<vector<double>> &ID); 

//CPUtime and WallTime
extern "C"{
	double walltime_();
	double cputime_();
}


int main(){

	//Declaring all our variables as we had in Fortran

	//Vector declarations

	vector<int> IA(MAXDIM+1);
	int N = MAXDIM;
	vector<double> AV(MAXDIM+1);
	vector<double> BV(MAXDIM+1);
	vector<double> CV(MAXDIM+1);

	vector<vector<double>> OP(MAXDIM+1, vector<double>(MAXDIM+1));
	vector<vector<double>> ID(MAXDIM+1, vector<double>(MAXDIM+1));
	vector<vector<double>> AM(MAXDIM+1, vector<double>(MAXDIM+1));
	vector<vector<double>> BM(MAXDIM+1, vector<double>(MAXDIM+1));
	vector<vector<double>> CM(MAXDIM+1, vector<double>(MAXDIM+1));
	vector<vector<double>> DM(MAXDIM+1, vector<double>(MAXDIM+1));

	double check, BOT, TOP, HOLDA, HOLDB, TRACE3;
	float start, finish;
	double seed;
	int ival;
	float sum;

	//WallTime and CPUTime first call
	double wall = walltime_(); 
	double cpu = cputime_();

	seed = 1.00 ;

	//For precision printing
	std::cout << std::fixed << std::setprecision(16);

	//Loop 10 series -- Filling Arrays
	for (int i = 1; i<=N; i++){
		double r = conrand(seed);
		int expo_full = int(10*conrand(seed)); 
		int expo_modN = expo_full % N;              
		double sign = (expo_modN % 2 == 0 ? 1.0 : -1.0);
		double x = r * sign;

		AV[i] = jn(0,x);

	}

	for (int i = 1; i<=N; i++){
		double r = conrand(seed);
		int expo_full = int(10*conrand(seed));
		int expo_modN = expo_full % N;
		double sign = (expo_modN % 2 == 0 ? 1.0 : -1.0);

		double x = r * sign;

		BV[i] = jn(1,x);

	}

	check = 0.0;
	for (int i = 1; i <= N; i++){
		ival = N;
		check = check + AV[i] * BV[i];
		idcheck(ival, check, AV, BV, ID);
	}


	//Compute |AV><BV|

	for(int i = 1; i<=N; i++){
		for(int j = 1; j <= N; j++){
			idcheck(N, check, AV, BV, ID);
			if ( check > 0.5 ) {
				OP[i][j] = AV[i] * BV[j] / BV[i];
			}else{
				OP[i][j] = AV[j] * BV[i] / BV[j];
			}
		}
		IA[i] = i;
	}

	for (int i = 1; i <= N; i++) {
		for(int j = 0; j<=i; j+= 8){
			IA[i] = ((i+j)%N)%N +1;

		}
	}

	//Loop 20

	for(int i = 1; i <= N; i++){
		idcheck(N, check, AV, BV, ID);
		CV[IA[i]] = (AV[IA[i]] + BV[IA[i]]) / check;
	}


	//Loop 30

	for(int i = 2; i <= N; i++){
		idcheck(N, check, AV, BV, ID);
		AV[i] = AV[i-1] * BV[i] + CV[i];
	}


	//Optimized Loop 40
	//Original      
	//Loop 40
#ifndef OPTION_6

	for (int i = 1; i <= N; i++) {
		idcheck(N, check, AV, BV, ID);

		for (int j = 1; j <= N; j++) {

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



#else
	// Loop 40 (Third Optimization)

	for (int i = 1; i <= N; i++) {

		idcheck(N, check, AV, BV, ID);

		// Fortran: is_pos = (check > 0.5)
		bool is_pos = (check > 0.5);

		for (int j = 1; j <= N; j++) {

			double BOT   = OP[i][j];
			double TOP   = AV[j] * BV[j];
			double HOLDA = AV[j];

			// safeguard
			float denom_f = (float)(TOP - BOT);
			double denom  = (double)denom_f;

			if (is_pos) {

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
#endif

	//Loop 50

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {

			CM[i][j] = 0.0;

			for (int k = 1; k <= N; k++) {

				if (i < j) {
					CM[i][j] = CM[i][j] - AM[i][k] * BM[k][j] / check;
				} else {
					CM[i][j] = CM[i][j] + AM[i][k] * BM[k][j] / check;
				}
			}
		}
	}


	//Loop 60

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {

			sum = 0.0;

			for (int k = 1; k <= N; k++) {
				sum += CM[i][k] * AM[j][k];
			}

			DM[i][j] = sum;
		}
	}

	//Improvement 4 - Loop elimination
#ifndef OPTION_8
	//Original

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			CM[i][j] = DM[i][j];
		}
	}


#else
	CM = DM;

#endif

	//Fifth improvement - loop fusion
#ifndef OPTION_10      
	//Origial       
	//Loop 70

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {

			sum = 0.0;

			for (int k = 1; k <= N; k++) {
				sum = sum - CM[i][k] * BM[j][k];
			}

			DM[i][j] = sum;
		}
	}

	HOLDA = std::abs(AM[1][1]);
	HOLDB = std::abs(BM[1][1]);

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			HOLDA = std::max(HOLDA, std::abs(AM[i][j]));
			HOLDB = std::max(HOLDB, std::abs(BM[i][j]));
		}
	}



#else 
	// Fused Loop 70 + HOLDA/HOLDB scan

	HOLDA = std::abs(AM[1][1]);
	HOLDB = std::abs(BM[1][1]);

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {

			sum = 0.0;
			for (int k = 1; k <= N; k++) {
				sum = sum - CM[i][k] * BM[j][k];
			}

			DM[i][j] = sum;

			// fused max‑norm updates
			HOLDA = std::max(HOLDA, std::abs(AM[i][j]));
			HOLDB = std::max(HOLDB, std::abs(BM[i][j]));
		}
	}

	TRACE3 = 0.0;
#endif

	//Loop 80

	for (int i = 1; i <= N; i++) {

		TRACE3 += ( AM[IA[i]][IA[i]] + BM[IA[i]][IA[i]]
				- DM[IA[i]][IA[i]] ) / (HOLDA * HOLDB);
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
	double x = (double)(i) - (double)(j);
	double y = (double)(i) + (double)(j);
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
void idcheck(int N, double &check, vector<double> &AV, vector<double> &BV, vector<vector<double>> &ID){

	double check2 = 0.0;
	const float PI = acosf(-1.0f);

	///*
	//First Optimization
#ifndef OPTION_2
	//Original

	for (int i = 1; i<=N; i++){
		for( int j = 1; j <= N; j++){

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
			else{
				float fi = (2.0f * (float)i * PI) / (float)N;
				float fj = (2.0f * (float) j * PI) / (float)N;
				double ai = check + (double)fi;
				double aj = check + (double)fj;

				ID[i][j] = std::cos(ai) + 2.0 * std::sin(aj);
			}
		}
	}                




#else
	//CSE optimization
	std::vector<double> cos_terms(N + 1);
	std::vector<double> sin_terms(N + 1);

	for (int i = 1; i <= N; i++) {
		float fi = (2.0f * (float)i * PI) / (float)N;
		double ai = check + (double)fi;
		cos_terms[i] = std::cos(ai);
		sin_terms[i] = 2.0 * std::sin(ai);
	}

	//Filling matrix
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			if (i == j) {
				if ((AV[i] < 0) && (BV[j] < 0)) {
					ID[i][j] = 1.0;
				} else if ((AV[i] < 0) && (BV[j] > 0)) {
					ID[i][j] = -1.0;
				} else if ((AV[i] > 0) && (BV[j] < 0)) {
					ID[i][j] = -1.0;
				} else {
					ID[i][j] = 1.0;
				}
			}else {
				ID[i][j] = cos_terms[i] + sin_terms[j];
			}
		}
	}

#endif

	double l2 = 0.0;
	for(int i = 1; i<=N; i++){
		l2 = l2 + AV[i]*AV[i];
	} 

	l2 = sqrt(l2);
	for(int i = 1; i <= N; i++){
		AV[i] = AV[i] / l2;
	}

	l2 = 0.0;
	for(int i = 1; i <= N; i++){
		l2 = l2 + BV[i]*BV[i];
	}


	l2 = sqrt(l2);
	for(int i = 1; i <= N; i++){
		BV[i] = BV[i] / l2;
	}

	//Second Optimization
#ifndef OPTION_4
	//Original

	double a  = 0.0, b = 0.0, c = 0.0, d = 0.0;
	for(int i = 1; i <= N; i++){
		for(int j = 1; j <= N; j++){
			for(int k = 1; k <= N; k++){

				int selector = ((i+j+k)%4)+1;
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

			}


		}


	}



#else
	//Another CSE

	double a = 0.0, b = 0.0, c = 0.0, d = 0.0;

	for(int i = 1; i <= N; i++){
		for(int j = 1; j <= N; j++){

			double prod_AiBj = AV[i] * BV[j];
			double prod_AjBi = AV[j] * BV[i];

			int ij_sum = i + j;
			int start_case = ( (ij_sum + 1) % 4 ) + 1;

			int N_blocks8 = N / 8;

			switch(start_case){

				case 1:   // Pattern [1,2,3,4] repeated twice
					for(int block = 0; block < N_blocks8; block++){
						int k = block * 8 + 1;

						// First cycle
						a += prod_AiBj * ID[j][k];
						check += a;

						b += prod_AjBi * ID[k+1][j];
						check -= b;

						c -= prod_AiBj * ID[k+2][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+3];
						check2 = a + b + c + d;

						// Second cycle
						a += prod_AiBj * ID[j][k+4];
						check += a;

						b += prod_AjBi * ID[k+5][j];
						check -= b;

						c -= prod_AiBj * ID[k+6][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+7];
						check2 = a + b + c + d;
					}
					break;

				case 2:   // Pattern [2,3,4,1] repeated twice
					for(int block = 0; block < N_blocks8; block++){
						int k = block * 8 + 1;

						// First cycle
						b += prod_AjBi * ID[k][j];
						check -= b;

						c -= prod_AiBj * ID[k+1][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+2];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+3];
						check += a;

						// Second cycle
						b += prod_AjBi * ID[k+4][j];
						check -= b;

						c -= prod_AiBj * ID[k+5][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+6];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+7];
						check += a;
					}
					break;

				case 3:   // Pattern [3,4,1,2] repeated twice
					for(int block = 0; block < N_blocks8; block++){
						int k = block * 8 + 1;

						// First cycle
						c -= prod_AiBj * ID[k][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+1];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+2];
						check += a;

						b += prod_AjBi * ID[k+3][j];
						check -= b;

						// Second cycle
						c -= prod_AiBj * ID[k+4][j];
						check = std::sqrt(b*b + c*c);

						d -= prod_AjBi * ID[j][k+5];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+6];
						check += a;

						b += prod_AjBi * ID[k+7][j];
						check -= b;
					}
					break;

				case 4:   // Pattern [4,1,2,3] repeated twice
					for(int block = 0; block < N_blocks8; block++){
						int k = block * 8 + 1;

						// First cycle
						d -= prod_AjBi * ID[j][k];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+1];
						check += a;

						b += prod_AjBi * ID[k+2][j];
						check -= b;

						c -= prod_AiBj * ID[k+3][j];
						check = std::sqrt(b*b + c*c);

						// Second cycle
						d -= prod_AjBi * ID[j][k+4];
						check2 = a + b + c + d;

						a += prod_AiBj * ID[j][k+5];
						check += a;

						b += prod_AjBi * ID[k+6][j];
						check -= b;

						c -= prod_AiBj * ID[k+7][j];
						check = std::sqrt(b*b + c*c);
					}
					break;
			}


			// Handle remaining blocks of 4

			int N_blocks4 = N / 4;

			for(int block = N_blocks8 * 2; block < N_blocks4; block++){
				int k = block * 4 + 1;

				int sc = start_case;

				if(sc == 1){
					a += prod_AiBj * ID[j][k];
					check += a;

					b += prod_AjBi * ID[k+1][j];
					check -= b;

					c -= prod_AiBj * ID[k+2][j];
					check = std::sqrt(b*b + c*c);

					d -= prod_AjBi * ID[j][k+3];
					check2 = a + b + c + d;
				}
				else if(sc == 2){
					b += prod_AjBi * ID[k][j];
					check -= b;

					c -= prod_AiBj * ID[k+1][j];
					check = std::sqrt(b*b + c*c);

					d -= prod_AjBi * ID[j][k+2];
					check2 = a + b + c + d;

					a += prod_AiBj * ID[j][k+3];
					check += a;
				}
				else if(sc == 3){
					c -= prod_AiBj * ID[k][j];
					check = std::sqrt(b*b + c*c);

					d -= prod_AjBi * ID[j][k+1];
					check2 = a + b + c + d;

					a += prod_AiBj * ID[j][k+2];
					check += a;

					b += prod_AjBi * ID[k+3][j];
					check -= b;
				}
				else{ // sc == 4
					d -= prod_AjBi * ID[j][k];
					check2 = a + b + c + d;

					a += prod_AiBj * ID[j][k+1];
					check += a;

					b += prod_AjBi * ID[k+2][j];
					check -= b;

					c -= prod_AiBj * ID[k+3][j];
					check = std::sqrt(b*b + c*c);
				}
			}


			// Final 0–3 leftover iterations
			for(int k = N_blocks4 * 4 + 1; k <= N; k++){
				int case_num = ( (ij_sum + k) % 4 ) + 1;

				if(case_num == 1){
					a += prod_AiBj * ID[j][k];
					check += a;
				}
				else if(case_num == 2){
					b += prod_AjBi * ID[k][j];
					check -= b;
				}
				else if(case_num == 3){
					c -= prod_AiBj * ID[k][j];
					check = std::sqrt(b*b + c*c);
				}
				else{
					d -= prod_AjBi * ID[j][k];
					check2 = a + b + c + d;
				}
			}

		}
	}

#endif

	check = (min(fabs(check2), fabs(check))) /( max(fabs(check2),fabs(check))); 

	return; 

}

