//Minimun requared function to generate muons flux

using namespace std;

class Functions
{
public:


	Functions();
	
	double E_low[90][3000]{};

	/*
	muon flux distribution function 
	(azimun angle, energy of muons)
	*/
	double dIdp(double, double);


	/*
	same like the first one, but with shif of X axis to use it in Newton'method 
	(azimun angle, energy of muons, shift value)
	*/
	double dIdtheta(double, double);

	/*
	generate of random azimut angle according to ~ 2*pi*sin(theta)*cos^2(theta)
	*/
	double gen_theta(vector<double>, vector<double>, vector<double>);

};
