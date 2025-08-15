#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <iomanip>
#include <fstream>
using namespace std;

struct SimulationParms{
    double s0; //intial stock price
    double mu; //expected return (annualized)
    double sigma; // volatality(annulaized)
    double T; //time period in years
    int numSteps; //number of time steps
    int numPaths; // number of simulation paths
};

vector<vector<double>> simulateStockPrices(const SimulationParms& parms){
    random_device rd;
    mt19937 gen(rd());
    normal_distribution<double> normalDist(0.0,1.0);// genreating a random nuber from the noraml distribution

    double dt = parms.T/parms.numSteps;
    double sqrDt = sqrt(dt);

    vector<vector<double>> stockPaths(parms.numPaths,vector<double>(parms.numSteps+1));


    for(int i=0;i<parms.numPaths;i++){
        stockPaths[i][0]=parms.s0;
    }

    // simulate each path 
    for(int i=0;i<parms.numPaths;i++){
        for(int j = 0;j<parms.numSteps;j++){
            double Z = normalDist(gen);

            //geometric Brownian Motion formula:
            stockPaths[i][j+1]=stockPaths[i][j]*exp((parms.mu-0.5*parms.sigma*parms.sigma)*dt+parms.sigma*sqrDt*Z);
        }
    }

    return stockPaths;


}

// calculate statistics from simulation results
void calculateStatics(const vector<vector<double>>& stockPaths,const SimulationParms& parms){
    vector<double> finalPrices;
    for(const auto& path:stockPaths){
        finalPrices.push_back(path.back());
    }

    double sum = 0.0;
    double sumSq = 0.0;
    double min = finalPrices[0];
    double max = finalPrices[0];

    for(double price: finalPrices){
        sum+=price;
        sumSq+=price*price;
        if(price<min) min = price;
        if(price>max) max = price;


    }


    double mean = sum/parms.numPaths;
    double variance = (sumSq/parms.numPaths)-(mean*mean);
    double stdDev = sqrt(variance);

    //Output Stats
    cout<<"Simulation Statistics:"<<endl;
    cout<<"----------------------"<<endl;
    cout<<"Number of Paths:"<<parms.numPaths<<endl;
    cout<<"Initial price: $"<<parms.s0<<endl;
    cout<<"Time Period: "<<parms.T<<endl;
    cout<<"Mean final price: $"<<fixed<<setprecision(2)<<mean<<endl;
    cout<<"Standard deviation: $"<<fixed<<setprecision(2)<<stdDev<<endl;
    cout<<"Min final price: $"<<fixed<<setprecision(2)<<min<<endl;
    cout<<"Max final price: $"<<fixed<<setprecision(2)<<max<<endl;

    // calculate the theoretical expected price based on GBM properties

    double theoreticalMean = parms.s0*exp(parms.mu*parms.T);
    cout<<"Theoretical expected price: $"<<fixed<<setprecision(2)<<theoreticalMean<<endl;
}

void saveToCSV(const vector<vector<double>>& stockPaths, const SimulationParms& parms,const string& filename){
    ofstream outFile (filename);
    if(!outFile.is_open()){
        cerr<<"Error: Could not open file"<<filename<<endl;
        return;
    }

    //write each path 

    for(int i=0;i<parms.numPaths;i++){
        outFile<<i+1;
        for(int j=0;j<=parms.numSteps;j++){
            outFile<<","<<stockPaths[i][j];

        }
        outFile<<endl;

    }
    outFile.close();
    cout<<"Simulation results saved to"<<filename<<endl;
}





int main(){
    cout<<"Stock price simulation using geometrical brownian motion"<<endl;
    cout<<"---------------"<<endl;

    SimulationParms parms;
    parms.s0 = 100.0;
    parms.mu = 0.05;
    parms.sigma = 0.20;
    parms.T = 1.0;
    parms.numSteps = 252;
    parms.numPaths = 10000;

    vector<vector<double>> stockPaths = simulateStockPrices(parms);
    calculateStatics(stockPaths,parms);

    saveToCSV(stockPaths,parms,"stockprices.csv");


}
