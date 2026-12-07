#ifndef ntp_Lambda_LambdaSelecter_h
#define ntp_Lambda_LambdaSelecter_h

#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

#include "constants.h"
#include "TMath.h"




class ntp_Lambda_LambdaSelecter{
public:
	//member variables
	//select pion pt, proton pt, Lambda pt 
	//select pion eta, proton eta, Lambda y 
	//select lambda mass 
	//select lambda decayL 
	//select lambda charge
	//select lamdbda DCAdaughters 
	//select lambda theta
	//select lambda DCA 
	double ProtontrackPtMin; 
	double ProtontrackPtMax;
	double PiontrackPtMin; 
	double PiontrackPtMax;
	
	double trackEtaMax;
	double LambdaPtMin;
	double LambdaPtMax;
	double LambdaRapidityMax;
	double LambdaMassMin;
	double LambdaMassMax;
	double LambdaCosThetaMin;
	double LambdaCosThetaMax;
	double LambdaDecayLMin;
	double LambdaDecayLMax;
	double LambdaDauDCAMin;
	double LambdaDauDCAMax;
	double LambdaDCAMin;
	double LambdaDCAMax;

	double PtDiffMax;
	double RapidityDiffMax;
	double PhiDiffMax;

	double proton_DCAMin;
	double pion_DCAMin;


	double MassWindow_XLow[3][Pt_Bin][Pt_Bin][Range_Bin] = {0.};
	double MassWindow_XHigh[3][Pt_Bin][Pt_Bin][Range_Bin]= {0.};

	double MassWindow_YLow[3][Pt_Bin][Pt_Bin][Range_Bin]= {0.};
	double MassWindow_YHigh[3][Pt_Bin][Pt_Bin][Range_Bin]= {0.};


	ntp_Lambda_LambdaSelecter();
	~ntp_Lambda_LambdaSelecter();
	int Find_PtBin(double Pt);
	bool InitPairMassWindow(std::string InFile);

	bool IsGoodDauDCA(double proton_DCA, double pion_DCA);
	bool IsGoodLambda(double pion_Pt,double proton_Pt, double pion_Eta, double proton_Eta, double Lambda_Pt, double Lambda_Rapidity, double Lambda_Mass,double Lambda_DecayL, double Lambda_Theta,double Lambda_DauDCA);
	bool IsGoodLambdaCharge(int Lambda_Charge);
	bool IsGoodLambdaDCA(double Lambda_DecayL,double Lambda_Theta);
	bool IsGoodLambdaCounterpart(double Pt1, double Pt2, double Rapidity1, double Rapidity2, double Phi1, double Phi2,int Charge1, int Chagre2,int proton_Charge1,int proton_Charge2);

	std::map<std::string,double> ReturnPairMassWindow(double L1pt,double L2pt, int type_bin,int range_bin );


};

int ntp_Lambda_LambdaSelecter::Find_PtBin(double Pt){
	int pt_bin =-1;
	for(int i=0;i<Pt_Bin;i++){
		if(Pt > Pt_Low[i] && Pt < Pt_High[i]) pt_bin = i;
	}
	return pt_bin;
}

bool ntp_Lambda_LambdaSelecter::InitPairMassWindow(std::string InFile){
	std::ifstream in(InFile);
    if (!in) return false;

    using Table = double (*)[Pt_Bin][Pt_Bin][Range_Bin];
    const std::map<std::string, Table> windows = {
        {"MassWindow_XLow",  MassWindow_XLow},
        {"MassWindow_XHigh", MassWindow_XHigh},
        {"MassWindow_YLow",  MassWindow_YLow},
        {"MassWindow_YHigh", MassWindow_YHigh}
    };

    int type = -1, pt1 = -1, pt2 = -1;
    bool readAny = false;
    std::string line;
    while (std::getline(in, line)) {
        if (std::sscanf(line.c_str()," # PairType_Bin=%d Li_PtBin=%d Lj_PtBin=%d",&type, &pt1, &pt2) == 3) {
            if (type < 0 || type >= 3 ||pt1 < 0 || pt1 >= Pt_Bin || pt2 < 0 || pt2 >= Pt_Bin) return false;
            continue;
        }

        std::istringstream row(line);
        std::string name, token;
        if (!(row >> name)) continue;

        auto it = windows.find(name);
        if (it == windows.end()) continue;
        if (type < 0) return false;

        auto& values = it->second[type][pt1][pt2];
        for (double& value : values) {
            if (!(row >> token)) return false;
            value = std::stod(token);  
        }
        readAny = true;
    }

    //*tmp directly copy the LLbar into LL and LbarLbar 
    for(int i0 =1;i0<3;i0++){
    	for(int i1 =0;i1<Pt_Bin;i1++){
    		for(int i2 =0; i2 < Pt_Bin;i2++){
    			for(int i3=0;i3 <Range_Bin;i3++){
	    			MassWindow_XLow[i0][i1][i2][i3]  = MassWindow_XLow[0][i1][i2][i3];
					MassWindow_XHigh[i0][i1][i2][i3] = MassWindow_XHigh[0][i1][i2][i3];

					MassWindow_YLow[i0][i1][i2][i3]= MassWindow_YLow[0][i1][i2][i3];
					MassWindow_YHigh[i0][i1][i2][i3] = MassWindow_YHigh[0][i1][i2][i3];

    			}
    		}
    	}
    }
    





    return readAny && !in.bad();
}






ntp_Lambda_LambdaSelecter::ntp_Lambda_LambdaSelecter()
{

	ProtontrackPtMin  = ProtonTRACK_PtMin;
	ProtontrackPtMax  = ProtonTRACK_PtMax;
	PiontrackPtMin = PionTRACK_PtMin;
	PiontrackPtMax = PionTRACK_PtMax;
	trackEtaMax = TRACK_EtaMax;
	LambdaPtMin = LAMBDA_PtMin;
	LambdaPtMax = LAMBDA_PtMax;
	LambdaRapidityMax =LAMBDA_RapidityMax;
	LambdaMassMin = LAMBDA_MassMin;//Lambda_mass_lowCut;//1.110;//1.10;  //GeV/c62
	LambdaMassMax = LAMBDA_MassMax;//Lambda_mass_highCut;//1.122;//1.13;  //GeV/c^2
	LambdaCosThetaMin = LAMBDA_CosThetaMin;
	LambdaCosThetaMax = LAMBDA_CosThetaMax;
	LambdaDecayLMin = LAMBDA_DecayLMin ; 
	LambdaDecayLMax = LAMBDA_DecayLMax; 
	LambdaDauDCAMin = LAMBDA_DauDCAMin; 
	LambdaDauDCAMax = LAMBDA_DauDCAMax; 
	LambdaDCAMin = LAMBDA_DCAMin;  
	LambdaDCAMax = LAMBDA_DCAMax; 

	proton_DCAMin=  PROTON_DCAMin; 
	pion_DCAMin = PION_DCAMin ; 


	PtDiffMax = MIX_PtDiffMax;
	RapidityDiffMax = MIX_RapidityDiffMax;
	PhiDiffMax = MIX_PhiDiffMax;


}

ntp_Lambda_LambdaSelecter::~ntp_Lambda_LambdaSelecter(){

}



bool ntp_Lambda_LambdaSelecter::IsGoodDauDCA(double proton_DCA,double pion_DCA){
	bool goodness = true;
	if(proton_DCA < proton_DCAMin) goodness= false;
	if(pion_DCA < pion_DCAMin ) goodness = false;
	return goodness;

}



bool ntp_Lambda_LambdaSelecter::IsGoodLambda(double pion_Pt,double proton_Pt, double pion_Eta, double proton_Eta, double Lambda_Pt, double Lambda_Rapidity, double Lambda_Mass, double Lambda_DecayL, double Lambda_Theta,double Lambda_DauDCA)
{
	bool goodness = true;
	if(pion_Pt < PiontrackPtMin || proton_Pt < ProtontrackPtMin ) goodness = false;
	if(pion_Eta < (-trackEtaMax) || pion_Eta > trackEtaMax || proton_Eta <(-trackEtaMax) || proton_Eta >trackEtaMax ) goodness = false;
	if(Lambda_Pt < LambdaPtMin  || Lambda_Pt > LambdaPtMax ||  Lambda_Rapidity < (-LambdaRapidityMax) || Lambda_Rapidity > LambdaRapidityMax ) goodness = false;
	if(Lambda_Mass < LambdaMassMin || Lambda_Mass > LambdaMassMax  ) goodness = false;
	if(Lambda_DecayL < LambdaDecayLMin || Lambda_DecayL > LambdaDecayLMax ) goodness = false;
	if(TMath::Cos(Lambda_Theta) < LambdaCosThetaMin ) goodness = false;
	if(Lambda_DauDCA > LambdaDauDCAMax ) goodness = false;

	return goodness;


}

bool ntp_Lambda_LambdaSelecter::IsGoodLambdaCharge(int Lambda_Charge){
	//if(Lambda_Charge ==0 ) return true; // unlike-sign pair 
	//if(Lambda_Charge !=0 ) return true;   // like-sign pair 
	//else return false;

	return true;
}



bool ntp_Lambda_LambdaSelecter::IsGoodLambdaDCA(double Lambda_DecayL,double Lambda_Theta){
	double LambdaDCA = Lambda_DecayL * TMath::Sin(Lambda_Theta);
	if(LambdaDCA < LambdaDCAMax && LambdaDCA > LambdaDCAMin  ) return true;
	//if(LambdaDCA > LambdaDCAMin ) return true;
	else return false;
}


bool ntp_Lambda_LambdaSelecter::IsGoodLambdaCounterpart(double Pt1, double Pt2, double Rapidity1, double Rapidity2, double Phi1, double Phi2,int Charge1, int Chagre2,int proton_Charge1,int proton_Charge2){
	bool goodness = true;
	if( TMath::Abs(Pt1-Pt2) > PtDiffMax ) goodness = false;
	if( TMath::Abs(Rapidity1-Rapidity2) > RapidityDiffMax ) goodness = false;
	if( TMath::ACos(TMath::Cos(Phi1-Phi2) ) > PhiDiffMax) goodness = false;
	if(Charge1 != Chagre2) goodness = false;
	if(proton_Charge1!=proton_Charge2) goodness = false;
	return goodness;

}

std::map<std::string,double> ntp_Lambda_LambdaSelecter::ReturnPairMassWindow(double L1pt,double L2pt, int type_bin,int range_bin){
	int pt1_bin = Find_PtBin(L1pt);
	int pt2_bin = Find_PtBin(L2pt);

	std::map<std::string,double> PairMassWindow;

	PairMassWindow["XLow"] = MassWindow_XLow[type_bin][pt1_bin][pt2_bin][range_bin] ;
	PairMassWindow["XHigh"] = MassWindow_XHigh[type_bin][pt1_bin][pt2_bin][range_bin]; 

	PairMassWindow["YLow"] = MassWindow_YLow[type_bin][pt1_bin][pt2_bin][range_bin] ;
	PairMassWindow["YHigh"] = MassWindow_YHigh[type_bin][pt1_bin][pt2_bin][range_bin] ;
	return PairMassWindow;

}





#endif
