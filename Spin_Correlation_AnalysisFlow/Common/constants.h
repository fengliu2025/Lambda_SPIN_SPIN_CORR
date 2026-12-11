#ifndef constants_h
#define constants_h








const double ProtonTRACK_PtMin  = 0.15;   //GeV/c
const double ProtonTRACK_PtMax  = 10000.; //GeV/c

const double PionTRACK_PtMin  = 0.15;   //GeV/c
const double PionTRACK_PtMax  = 10000.; //GeV/c

const double TRACK_EtaMax = 1.5;  //1.5;
const double LAMBDA_PtMin = 0.5;  //GeV/c
const double LAMBDA_PtMax = 5.0;  //GeV/c
const double LAMBDA_RapidityMax =1.0; //1.5;
const double LAMBDA_MassMin = 1.09;//Lambda_mass_lowCut;//1.110;//1.10;  //GeV/c62
const double LAMBDA_MassMax = 1.14;//Lambda_mass_highCut;//1.122;//1.13;  //GeV/c^2
const double LAMBDA_CosThetaMin = 0.996;
const double LAMBDA_CosThetaMax = 100.;
const double LAMBDA_DecayLMin = 2. ; //cm
const double LAMBDA_DecayLMax = 25.; //cm
const double LAMBDA_DauDCAMin = -1.; //cm
const double LAMBDA_DauDCAMax = 1.0; //cm
const double LAMBDA_DCAMin = -1;  //cm
const double LAMBDA_DCAMax = 1.0; //cm 

const double PROTON_DCAMin= 0.1; //cm;
const double PION_DCAMin = 0.3; //cm;


const double MIX_PtDiffMax = 0.05;
const double MIX_RapidityDiffMax = 0.05;
const double MIX_PhiDiffMax = 0.05;





//track number bin 
// NTrks_Low<= * <= NTrks_High
//const int NTrks_Bin = 10 ;
//const int NTrks_Low[NTrks_Bin]  = {0 ,0  ,0 , 0   ,0 , 5   ,10 , 15 , 20  , 30};
//const int NTrks_High[NTrks_Bin] = {5 ,10 ,15, 20  ,30, 100 ,100, 100, 100 , 100};

const int NTrks_Bin = 4 ;
const int NTrks_Low[NTrks_Bin]  = {0  ,9  ,14 ,0};
const int NTrks_High[NTrks_Bin] = {8  ,13 ,100,100};
//const int NTrks_Bin = 3 ;
//const int NTrks_Low[NTrks_Bin]  = {0  ,7   ,11 };
//const int NTrks_High[NTrks_Bin] = {6  ,11  ,100};


const int Pt_Bin = 2; 
const double Pt_Low[Pt_Bin]  = {0.5, 1.5};
const double Pt_High[Pt_Bin] = {1.5, 5.0};



const int Range_Bin = 5; 
const double Range_Low[Range_Bin]  = {0.  , 0.5 , 1.0, 1.5 , 2.0};
const double Range_High[Range_Bin] = {0.5 , 1.0 , 1.5, 2.0 , 3.0};


//physics constants 
double MASS_PROTON = 0.93827208816;//GeV/c^2
double MASS_PION   = 0.13957039;   //GeV/c^2
#endif
