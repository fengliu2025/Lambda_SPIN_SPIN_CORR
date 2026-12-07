#ifndef ntp_Lambda_LambdaSelecter_h
#define ntp_Lambda_LambdaSelecter_h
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



	ntp_Lambda_LambdaSelecter();
	~ntp_Lambda_LambdaSelecter();


	bool IsGoodDauDCA(double proton_DCA, double pion_DCA);
	bool IsGoodLambdaMass(double Pt, double Mass);
	bool IsGoodLambda(double pion_Pt,double proton_Pt, double pion_Eta, double proton_Eta, double Lambda_Pt, double Lambda_Rapidity, double Lambda_Mass,double Lambda_DecayL, double Lambda_Theta,double Lambda_DauDCA);
	bool IsGoodLambdaCharge(int Lambda_Charge);
	bool IsGoodLambdaDCA(double Lambda_DecayL,double Lambda_Theta);
	bool IsGoodLambdaCounterpart(double Pt1, double Pt2, double Rapidity1, double Rapidity2, double Phi1, double Phi2,int Charge1, int Chagre2,int proton_Charge1,int proton_Charge2);


};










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

bool ntp_Lambda_LambdaSelecter::IsGoodLambdaMass(double Pt, double Mass){
	double mean = 1;
	double sigma = 100;


	if(Pt < 1.5){
		mean = 1.115702;
		sigma = 0.00134;
	}

	else {
		mean = 1.115765;
		sigma = 0.001915; 
	}

	if( Mass > (mean -2 *sigma )  && Mass < (mean + 2*sigma) ){
		return true;
	}

	else return false;

}

bool ntp_Lambda_LambdaSelecter::IsGoodLambda(double pion_Pt,double proton_Pt, double pion_Eta, double proton_Eta, double Lambda_Pt, double Lambda_Rapidity, double Lambda_Mass, double Lambda_DecayL, double Lambda_Theta,double Lambda_DauDCA)
{
	bool goodness = true;
	if(pion_Pt < PiontrackPtMin || proton_Pt < ProtontrackPtMin ) goodness = false;
	if(pion_Eta < (-trackEtaMax) || pion_Eta > trackEtaMax || proton_Eta <(-trackEtaMax) || proton_Eta >trackEtaMax ) goodness = false;
	if(Lambda_Pt < LambdaPtMin  || Lambda_Pt > LambdaPtMax ||  Lambda_Rapidity < (-LambdaRapidityMax) || Lambda_Rapidity > LambdaRapidityMax ) goodness = false;
	//if(Lambda_Mass < LambdaMassMin || Lambda_Mass > LambdaMassMax  ) goodness = false;
	//if( ! IsGoodLambdaMass(Lambda_Pt,Lambda_Mass) ) goodness = false;
	if(Lambda_DecayL < LambdaDecayLMin || Lambda_DecayL > LambdaDecayLMax ) goodness = false;
	if(TMath::Cos(Lambda_Theta) < LambdaCosThetaMin ) goodness = false;
	if(Lambda_DauDCA > LambdaDauDCAMax ) goodness = false;

	return goodness;


}

bool ntp_Lambda_LambdaSelecter::IsGoodLambdaCharge(int Lambda_Charge){
	if(Lambda_Charge ==0 ) return true;
	else return false;
}



bool ntp_Lambda_LambdaSelecter::IsGoodLambdaDCA(double Lambda_DecayL,double Lambda_Theta){
	double LambdaDCA = Lambda_DecayL * TMath::Sin(Lambda_Theta);
	if(LambdaDCA < LambdaDCAMax ) return true;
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




#endif
