#include <iostream>
#include <random>
#include "Generator.hh"
#include "Time.hh"
#include <fstream>
#include "Randomize.hh"

using namespace std;

Generator::Generator(double R, double cut_E)
{

	cut_energy = cut_E;
	R0 = R;

	double area = M_PI * pow(R,2);

	Time *timee = new Time();
	double t_norm  = timee->get_normolize_time(cut_E);

	flux_velocity = t_norm * area;


	for (int i = int(cut_energy * 100.0); i < 100000; i++)
	{
		myVec_en.push_back(i*0.01);
	}

	// for theta generator

	vector<double> myTheta_I0;


	for (int i = 0; i < 90; i++)
	{
		myTheta.push_back(i);
	}

	for (int t = 0; t < 90; t++)
	{
		double s = 0.0;

		double the = t * M_PI / 180.0;

		for (int e = int(cut_energy * 100.0); e < 100000; e++)
		{
			s = s + 0.5 * (inst->dIdp(the, e*0.01) + inst->dIdp(the, e*0.01 + 1.0*0.01)) * 0.01;
		}
		myTheta_I0.push_back(s);
	}


	myTheta_I.push_back(0.0);
	myTheta_edges.push_back(0.0);

	double K = 0.0;

	for (int i = 0; i < myTheta_I0.size() - 1; i++)
	{

		K = K + 0.5 * (myTheta_I0[i] + myTheta_I0[i+1]);
		myTheta_I.push_back(K);

		// if (i == myTheta_I0.size() - 2)
		// {
		// 	myTheta_edges.push_back(K);
		// } 
	}

	myTheta_edges.push_back(K);



}


double Generator::get_E()
{

	// ofstream file("data.txt", ios::app);

	vector<double> myVec_I;
	vector<double> myVec_edges;

	double x1 = 0;
	double x2 = 0;

	double y1 = 0;
	double y2 = 0; 

	double E = 0;

	// double theta_map = ceilf((theta * 180.0 / M_PI) * 100) / 100;
	// double theta_map = 30.0;
	double theta_map = ceilf((theta * 180.0 / M_PI) * 1.0) / 1.0;


	auto res = myMap_I.find(theta_map);

	if (res == myMap_I.end())
	{

		double s = 0.0;
		myVec_I.push_back(s);

		for (int eni = int(cut_energy * 100.0); eni < 100000; eni++)
		{
			s = s + 0.5 * (inst->dIdp(theta, eni*0.01) + inst->dIdp(theta, eni*0.01 + 1.0*0.01)) * 0.01;
			myVec_I.push_back(s);


			if (eni == myVec_en.size() - 1)
			{
				myVec_edges.push_back(0.0);
				myVec_edges.push_back(s);
			}
		}

		myMap_I.emplace(theta_map, myVec_I);
		myMap_edges.emplace(theta_map, myVec_edges);

	}


	auto res_I = myMap_I.find(theta_map);
	auto res_edges = myMap_edges.find(theta_map);

	vector<double> &x_new = myVec_en;
	vector<double> &y_new = res_I->second;
	vector<double> &edges = res_edges->second;

	// random_device rd1;
	// mt19937 gen1(rd1());
	// uniform_real_distribution<double> distribution1(edges[0], edges[1]);




	// double rnd = distribution1(gen1);

	double rnd = edges[0] + (edges[1] - edges[0]) * G4UniformRand();


	for (int i = 0; i < myVec_en.size() - 1; i++)
	{
		if (rnd >= y_new[i] and rnd < y_new[i+1])
		{
			x1 = y_new[i];
			x2 = y_new[i+1];

			y1 = x_new[i];
			y2 = x_new[i+1];
			break;
		}
	}

	// std::cout << x1 << "\t" << x2 << std::endl;
	// std::cout << y1 << "\t" << y2 << std::endl;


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

	E = k * rnd + b;
	

	// std::cout << E << std::endl;

	// file << E << endl;
	// std::cout << theta_map << std::endl;
	// std::cout << edges[1] << std::endl;
		

	return E;
}

vector <double> Generator::get_pos()
{

	// random_device rd;
    // mt19937 gen(rd());
	// uniform_real_distribution<double> distribution(0.0, 1.0);
	// double rv1 = distribution(gen);


	// random_device rd2;
    // mt19937 gen2(rd2());
	// uniform_real_distribution<double> distribution2(0.0, 1.0);
	// double rv2 = distribution(gen2);

	double r = R0 * sqrt(G4UniformRand());
	double phi = 2 * M_PI * G4UniformRand();

	double x = r * cos(phi);
	double y = r * sin(phi);

	vector <double> vec{x, y, 0.0};

	return vec;
}

vector <double> Generator::get_dir()
{

	//ofstream file("data_ang.txt", ios::app);

	theta = inst->gen_theta(myTheta, myTheta_I, myTheta_edges);
	// theta = inst->gen_theta();

	// theta = 10.0 * M_PI / 180.0;



	cout++;
	

	// cout++;

	//file << theta * 180 / M_PI << endl;

	// random_device rd;
    // mt19937 gen(rd());
	// uniform_real_distribution<double> distribution(0.0, 2.0 * M_PI);
	// double phi = distribution(gen);

	double phi = 2.0 * M_PI * G4UniformRand();

	double xd = sin(M_PI-theta) * cos(phi);
	double yd = sin(M_PI-theta) * sin(phi);
	double zd = cos(M_PI-theta);

	vector <double> vec{xd, yd, zd};

	return vec;
}

double Generator::get_time()
{
	double time = cout / flux_velocity;

	return time;
}
