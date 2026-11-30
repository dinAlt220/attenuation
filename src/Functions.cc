#include <iostream>
#include <math.h>
#include <random>
#include "Functions.hh"
#include <fstream>
#include "Randomize.hh"

using namespace std;


Functions::Functions()
{

	ifstream file { "../include/Exy_muon_up.txt" };

	for (int i{}; i != 90; ++i) 
	{
	    for (int j{}; j != 3000; ++j) 
	    {
	        file >> E_low[i][j];
	    }
	}

}


double Functions::dIdp(double theta, double E)
{	
	//if (E > 2.4)
	if (E > 16)
	{
		 double secas = 1 / cos(theta);
		 double a = 18.0 / (E * cos(theta) + 145);
		 double b = pow((E + 2.7 * secas), -2.7); 
		 double c = (E + 5.0) / (E + 5 * secas);
		 return a * b * c * sin(theta) * cos(theta);
		//return 0;
	}
	else
	{
		int ang = ceilf(theta * 180.0 / M_PI);
		int iE_low = E * 100.0;
		return E_low[ang][iE_low];
	}
}


double Functions::dIdtheta(double theta, double E)
{	
	if (E > 16.0)
	{
		double secas = 1 / cos(theta);
		double a = 18.0 / (E * cos(theta) + 145);
		double b = pow((E + 2.7 * secas), -2.7); 
		double c = (E + 5.0) / (E + 5 * secas);
		return a * b * c * 2 * M_PI * sin(theta) * cos(theta);
	}
	else
	{
		int ang = ceilf(theta * 180.0 / M_PI);
		int iE_low = E * 100.0;
		return E_low[ang][iE_low] * 2.0 * M_PI;
	}
}



double Functions::gen_theta(vector<double> myTheta, vector<double> myTheta_I, vector<double> myTheta_edges)
{	

	double x1;
	double x2;

	double y1;
	double y2; 

	double theta = 0.0;

	vector<double> x_new = myTheta;
	vector<double> y_new = myTheta_I;
	vector<double> edges = myTheta_edges;

	// random_device rd1;
	// mt19937 gen1(rd1());
	// uniform_real_distribution<double> distribution1(edges[0], edges[1]);
	// double rnd = distribution1(gen1);

	double rnd = edges[0] + (edges[1] - edges[0]) * G4UniformRand();

	for (int i = 0; i < y_new.size()-1; i++)
	{
		if (rnd >= y_new[i] and rnd < y_new[i+1])
		{
			x1 = y_new[i];
			x2 = y_new[i+1];

			y1 = x_new[i];
			y2 = x_new[i+1];
		}
	}


	double b;
	double k;

	if (x1 != 0)
	{
		b = (y2 * x1 - y1 * x2) / (x1 - x2);
		k = (y1 - b) / x1;
	}
	else
	{
		b = y1;
		k = (y2 - y1) / x2;
	}

	theta = k * rnd + b;

	theta = theta * M_PI / 180.0;

	return theta;

}