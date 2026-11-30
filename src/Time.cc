#include <iostream>
#include <vector>
#include <math.h>
#include "Time.hh"
#include "Functions.hh"


using namespace std;

double Time::get_normolize_time(double cutoff)
{	

	Functions *funcs = new Functions();

	double de = 0.01;
	double dt = 1.0 * M_PI / 180.0;

	vector<double> E;
	vector<double> theta;

	E.push_back(cutoff);
	for (int i = 0; *(E.end()-1) < 1e3; i++)
	{
		E.push_back(E[i] + de);
	}


	theta.push_back(0.0);
	for (int i = 0; i < 89; i++)
	{
		theta.push_back(theta[i] + dt);
	}


	vector<double> Itheta;
	for (int i = 0; i < E.size() - 1; i++)
	{
		double I0 = 0;
		for (int j = 0; j < theta.size() - 1; j++)
		{
			I0 = I0 + 0.5 * ( funcs->dIdtheta(theta[j], E[i]) + funcs->dIdtheta(theta[j+1], E[i]) ) * dt;
		}
		Itheta.push_back(I0);
	}

	double I = 0;
	for (int i = 0; i < Itheta.size() - 1; i++)
	{
		I = I + 0.5 * (Itheta[i] + Itheta[i+1]) * de;
	}

	delete funcs;
	return I;
}
