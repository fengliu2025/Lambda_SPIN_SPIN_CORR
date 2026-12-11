#ifndef ntp_Lambda_Analyzer_h 
#define ntp_Lambda_Analyzer_h

//include the header files here 

#include <TFile.h>
#include <TTree.h>
#include <TMath.h>
#include <TLorentzVector.h>
 
#include <vector>
#include <string>
#include <iostream>
#include <numeric>


#include "constants.h"
#include "ntp_Lambda_Calculator.h"
#include "ntp_Lambda_Histogram_v2.h"
#include "ntp_Lambda_Reader.h"
#include "ntp_Lambda_MixTreeReader.h"
#include "ntp_Lambda_EventSelecter.h"
#include "ntp_Lambda_LambdaSelecter.h"


class ntp_Lambda_Analyzer{
public:
	ntp_Lambda_Reader *SameEvent_Reader;
	ntp_Lambda_Reader *MixEvent_Reader;
	ntp_Lambda_MixTreeReader *MixTreeReader;

	ntp_Lambda_EventSelecter *EventSelecter;
	ntp_Lambda_LambdaSelecter *LambdaSelecter;


	ntp_Lambda_Calculator *Calculator;
	ntp_Lambda_Histogram  *SE_Histogramer; 
	ntp_Lambda_Histogram  *ME_Histogramer; 

	std::vector<std::vector<bool>> IsGoodLambda;
	std::vector<std::vector<float>> pair_pt;
	std::vector<std::vector<float>> pair_y;
	std::vector<std::vector<float>> pair_eta;
	std::vector<std::vector<float>> pair_phi;
	std::vector<std::vector<float>> pair_mass;
	std::vector<std::vector<int>>   pair_charge;
	
	

	std::vector<std::vector<float>> p1_pt;
	std::vector<std::vector<float>> p1_eta;
	std::vector<std::vector<float>> p1_phi;
	std::vector<std::vector<float>> p1_ch;

	std::vector<std::vector<float>> p2_pt;
	std::vector<std::vector<float>> p2_eta;
	std::vector<std::vector<float>> p2_phi;


	bool IfAnalyzeUSUS = true;
	bool IfReplaceBoth = false;

	ntp_Lambda_Analyzer();
	ntp_Lambda_Analyzer(ntp_Lambda_Reader *reader1, ntp_Lambda_Reader *reader2, ntp_Lambda_Calculator *calculator, ntp_Lambda_Histogram *SE_hisogram,ntp_Lambda_Histogram *ME_hisogram ,ntp_Lambda_MixTreeReader *mixtreeReader, ntp_Lambda_EventSelecter *eventSelecter, ntp_Lambda_LambdaSelecter *lambdaSelecter  );
	~ntp_Lambda_Analyzer();
	
	void Fill_MixPool(int i_File);
	int Pair_Type_Classifier(int idx1, int idx2);
	std::vector<int> Range_Type_Classifier(TLorentzVector *v1, TLorentzVector *v2);
	std::vector<int> NTrks_Type_Classifier(TLorentzVector *v1, TLorentzVector *v2);
	void FindCounterparts(std::vector<TLorentzVector> *Lambda_counterpart,std::vector<TLorentzVector> *proton_counterpart,std::vector<TLorentzVector> *pion_counterpart,double rapidity,int I_LAMBDA,int I_EVENT,int I_FILE,double MassLow, double MassHigh);
	int Analyze_Pair(int i_lambda,int j_lambda,int i_event,int i_file);
	void Analysis();



};

ntp_Lambda_Analyzer::ntp_Lambda_Analyzer(){

}

ntp_Lambda_Analyzer::ntp_Lambda_Analyzer(ntp_Lambda_Reader *reader1, ntp_Lambda_Reader *reader2, ntp_Lambda_Calculator *calculator, ntp_Lambda_Histogram *SE_hisogram,ntp_Lambda_Histogram *ME_hisogram,ntp_Lambda_MixTreeReader *mixtreeReader, ntp_Lambda_EventSelecter *eventSelecter, ntp_Lambda_LambdaSelecter *lambdaSelecter )
: SameEvent_Reader(reader1),MixEvent_Reader(reader2),Calculator(calculator),SE_Histogramer(SE_hisogram),ME_Histogramer(ME_hisogram) , MixTreeReader(mixtreeReader), EventSelecter(eventSelecter), LambdaSelecter(lambdaSelecter)
{

}

void ntp_Lambda_Analyzer::Fill_MixPool(int i_File){
	IsGoodLambda.clear();
	pair_pt.clear();
	pair_y.clear();
	pair_eta.clear();
	pair_phi.clear();
	pair_mass.clear();
	pair_charge.clear();
	
	

	p1_pt.clear();
	p1_eta.clear();
	p1_phi.clear();
	p1_ch.clear();

	p2_pt.clear();
	p2_eta.clear();
	p2_phi.clear();
	//--------------------------------------------ENTER i_mixfile LOOP-----------------------------------------------
	for(int i_mixfile=0;i_mixfile<MixEvent_Reader->InputFiles_MixEvent[i_File].size();i_mixfile++){
		std::cout<<"MixEvent_Reader->InputFiles_MixEvent[i_File].size():"<<MixEvent_Reader->InputFiles_MixEvent[i_File].size()<<std::endl;
		TFile *f_mixevent = TFile::Open(MixEvent_Reader->InputFiles_MixEvent[i_File][i_mixfile].c_str(),"READ");
		if(!f_mixevent){
			std::cout<<"Can not open the mixevent file:"<<MixEvent_Reader->InputFiles[i_mixfile] <<", Skip this." <<std::endl;
			continue;

		}
		TTree *tmp_MixEvent = (TTree *)f_mixevent->Get("ntp_Lambda");
		if(!tmp_MixEvent){
			std::cout<<"Can not get the MixEvent, skip this file."<<std::endl;
			continue;
		}


		MixEvent_Reader->Init(tmp_MixEvent);
		Long64_t N_Events=MixEvent_Reader->fChain->GetEntries();
		std::cout<<"MixEvent_Reader->fChain->GetEntries():"<<N_Events<<std::endl;
		std::vector<bool> IsGoodLambda_tmp;
		std::vector<float> pair_pt_tmp;
		std::vector<float> pair_y_tmp;
		std::vector<float> pair_eta_tmp;
		std::vector<float> pair_phi_tmp;
		std::vector<float> pair_mass_tmp;
		std::vector<int>  pair_charge_tmp;
	
	

		std::vector<float> p1_pt_tmp;
		std::vector<float> p1_eta_tmp;
		std::vector<float> p1_phi_tmp;
		std::vector<float> p1_ch_tmp;

		std::vector<float> p2_pt_tmp;
		std::vector<float> p2_eta_tmp;
		std::vector<float> p2_phi_tmp;
		//--------------------------------------------ENTER i_mixevent Loop-----------------------------------------------
		for(int i_mixevent=0; i_mixevent<N_Events;i_mixevent++){
			MixEvent_Reader->fChain->GetEntry(i_mixevent);
			//LEAVE TEST FOR FUTURE
			std::vector<int> TriggerIDList;TriggerIDList.clear();
			for(int iTrig = 0; iTrig < MixEvent_Reader->mNTrigs;iTrig++){
				TriggerIDList.push_back( MixEvent_Reader->mTrigId[iTrig]);
			}
			if(MixEvent_Reader->NLambda!=1 || !EventSelecter->IsGoodEvent(TriggerIDList,MixEvent_Reader->Vz)  ){
			//if(MixEvent_Reader->NLambda!=1){
				IsGoodLambda_tmp.push_back(0);
				pair_pt_tmp.push_back(0);
				pair_y_tmp.push_back(0);
				pair_eta_tmp.push_back(0);
				pair_phi_tmp.push_back(0);
				pair_mass_tmp.push_back(0);
				pair_charge_tmp.push_back(0);
				p1_pt_tmp.push_back(0);
				p1_eta_tmp.push_back(0);
				p1_phi_tmp.push_back(0);
				p1_ch_tmp.push_back(0);
				p2_pt_tmp.push_back(0);
				p2_eta_tmp.push_back(0);
				p2_phi_tmp.push_back(0);
				continue;
			}

			
			TLorentzVector v;
			v.SetPtEtaPhiM(MixEvent_Reader->pair_pt[0],MixEvent_Reader->pair_eta[0],MixEvent_Reader->pair_phi[0],MixEvent_Reader->pair_mass[0]);


			bool isGoodLambda = ( 
								   LambdaSelecter->IsGoodLambda(MixEvent_Reader->p2_pt[0], MixEvent_Reader->p1_pt[0],
																MixEvent_Reader->p2_eta[0], MixEvent_Reader->p1_eta[0],
																MixEvent_Reader->pair_pt[0], v.Rapidity(),
																MixEvent_Reader->pair_mass[0], MixEvent_Reader->pair_decayL[0],
																MixEvent_Reader->pair_theta[0],MixEvent_Reader->pair_DCAdaughters[0])
				 				//&& LambdaSelecter->IsGoodLambdaCharge(MixEvent_Reader->pair_charge[0]) 
				 				&& LambdaSelecter->IsGoodLambdaDCA(MixEvent_Reader->pair_decayL[0], MixEvent_Reader->pair_theta[0])
				 				&& LambdaSelecter->IsGoodDauDCA(MixEvent_Reader->p1_dca[0],MixEvent_Reader->p2_dca[0])
				 			   );
			if(!isGoodLambda){
				IsGoodLambda_tmp.push_back(0);
				pair_pt_tmp.push_back(0);
				pair_y_tmp.push_back(0);
				pair_eta_tmp.push_back(0);
				pair_phi_tmp.push_back(0);
				pair_mass_tmp.push_back(0);
				pair_charge_tmp.push_back(0);
				p1_pt_tmp.push_back(0);
				p1_eta_tmp.push_back(0);
				p1_phi_tmp.push_back(0);
				p1_ch_tmp.push_back(0);
				p2_pt_tmp.push_back(0);
				p2_eta_tmp.push_back(0);
				p2_phi_tmp.push_back(0);
				continue;
			}

			IsGoodLambda_tmp.push_back(true);
			pair_pt_tmp.push_back(MixEvent_Reader->pair_pt[0]);
			pair_y_tmp.push_back(v.Rapidity());
			pair_eta_tmp.push_back(MixEvent_Reader->pair_eta[0]);
			pair_phi_tmp.push_back(MixEvent_Reader->pair_phi[0]);
			pair_mass_tmp.push_back(MixEvent_Reader->pair_mass[0]);
			pair_charge_tmp.push_back(MixEvent_Reader->pair_charge[0]);
			p1_pt_tmp.push_back(MixEvent_Reader->p1_pt[0]);
			p1_eta_tmp.push_back(MixEvent_Reader->p1_eta[0]);
			p1_phi_tmp.push_back(MixEvent_Reader->p1_phi[0]);
			p1_ch_tmp.push_back(MixEvent_Reader->p1_ch[0]);
			p2_pt_tmp.push_back(MixEvent_Reader->p2_pt[0]);
			p2_eta_tmp.push_back(MixEvent_Reader->p2_eta[0]);
			p2_phi_tmp.push_back(MixEvent_Reader->p2_phi[0]);


			
		}
		//--------------------------------------------END i_mixevent Loop-----------------------------------------------
		IsGoodLambda.push_back(IsGoodLambda_tmp);
		pair_pt.push_back(pair_pt_tmp);
		pair_y.push_back(pair_y_tmp);
		pair_eta.push_back(pair_eta_tmp);
		pair_phi.push_back(pair_phi_tmp);
		pair_mass.push_back(pair_mass_tmp);
		pair_charge.push_back(pair_charge_tmp);
	
	

		p1_pt.push_back(p1_pt_tmp);
		p1_eta.push_back(p1_eta_tmp);
		p1_phi.push_back(p1_phi_tmp);
		p1_ch.push_back(p1_ch_tmp);

		p2_pt.push_back(p2_pt_tmp);
		p2_eta.push_back(p2_eta_tmp);
		p2_phi.push_back(p2_phi_tmp);

		f_mixevent->Close();
		delete f_mixevent;
	}
	//--------------------------------------------END i_mixfile LOOP-----------------------------------------------


}



int ntp_Lambda_Analyzer::Pair_Type_Classifier(int idx1, int idx2){
	//1: Lambda Lambda_bar 
	if(SameEvent_Reader->p1_ch[idx1] == 1 && SameEvent_Reader->p1_ch[idx2] == -1 ) return  1 ;
	//-1:Lambda_bar 
	if(SameEvent_Reader->p1_ch[idx1] ==-1 && SameEvent_Reader->p1_ch[idx2] ==  1 ) return -1 ;
	//2: Lambda Lambda 	
	if( SameEvent_Reader->p1_ch[idx1] == 1 && SameEvent_Reader->p1_ch[idx2] ==  1 ) return  2 ;
	//3: Lambda_bar Lambda_bar 		
	if( SameEvent_Reader->p1_ch[idx1] ==-1 && SameEvent_Reader->p1_ch[idx2] == -1 ) return  3 ;

	return 0;
	

}

std::vector <int> ntp_Lambda_Analyzer::Range_Type_Classifier(TLorentzVector *v1, TLorentzVector *v2){
	//double delta_phi 		= TMath::ACos(TMath::Cos( v1->Phi()-v2->Phi() ) );
	
	double delta_phi 		= TMath::ACos(TMath::Cos( v1->Phi()-v2->Phi() ) );
	double delta_eta 	= TMath::Abs( v1->Eta() - v2->Eta()   );
	double delta_rapidity 	= TMath::Abs( v1->Rapidity() - v2->Rapidity()   );
	double delta_R  = TMath::Sqrt( delta_phi * delta_phi + delta_rapidity * delta_rapidity  );


	std::vector<int> RangeBinFlag;
	RangeBinFlag.clear();

	for(int i = 0 ; i < Range_Bin ;i ++ ){
		if(delta_R > Range_Low[i] && delta_R < Range_High[i] ){
			RangeBinFlag.push_back(i);
		}
	}
	return RangeBinFlag;

}


std::vector<int> ntp_Lambda_Analyzer::NTrks_Type_Classifier(TLorentzVector *v1, TLorentzVector *v2){

		int NTrks_InWindow = 0 ; 
		
		for(int i_trk = 0 ; i_trk < SameEvent_Reader->track_Number; i_trk++ ){
		 	if( TMath::Abs(SameEvent_Reader->track_dca[i_trk]) < 0.5  ) NTrks_InWindow ++;
		}
		
		std::vector<int> NTrksBinFlag; NTrksBinFlag.clear();
		for(int i = 0 ; i < NTrks_Bin ; i++){
			if( NTrks_InWindow >= NTrks_Low[i] && NTrks_InWindow <= NTrks_High[i] ){
				NTrksBinFlag.push_back(i);
			}
		}
		
		return NTrksBinFlag;

}



void ntp_Lambda_Analyzer::FindCounterparts(std::vector<TLorentzVector> *Lambda_counterpart,std::vector<TLorentzVector> *proton_counterpart,std::vector<TLorentzVector> *pion_counterpart,double rapidity,int I_LAMBDA,int I_EVENT,int I_FILE,double MassLow, double MassHigh){
	
	//------------------------------------------ENTER i_mixfile LOOP-----------------------------------------------
	for(int i_mixfile=0; i_mixfile < MixTreeReader->InputFiles[I_FILE].size() ; i_mixfile ++){
		TFile *f_mixtree = TFile::Open(MixTreeReader->InputFiles[I_FILE][i_mixfile].c_str(),"READ");
		if(!f_mixtree){
			std::cout<<"Can not open the mixtree file:"<<MixEvent_Reader->InputFiles[I_FILE][i_mixfile] <<", Skip this. "<<std::endl;
			continue;
		}

		TTree *tmp_MixTree = (TTree *)f_mixtree->Get("ntp_Lambda_MixTree");
		if(!tmp_MixTree){
			std::cout<<"Can not get the MixTree, skip this file."<<std::endl;
			continue;
		}
		MixTreeReader->Init(tmp_MixTree);
		MixTreeReader->fChain->GetEntry(I_EVENT);

		
		//---------------------------------------ENTER iLamCon Loop----------------------------------------------------------
		for(int iLamCon = MixTreeReader->Start_Index[I_LAMBDA]; iLamCon < MixTreeReader->End_Index[I_LAMBDA]; iLamCon ++){

			int tmp_EventIndex = MixTreeReader->CounterPart_EventIndex[iLamCon];

			
			if(!IsGoodLambda[i_mixfile][tmp_EventIndex]) continue;

			int isGoodCounterPart = LambdaSelecter->IsGoodLambdaCounterpart(pair_pt[i_mixfile][tmp_EventIndex], SameEvent_Reader->pair_pt[I_LAMBDA],
																	  pair_y[i_mixfile][tmp_EventIndex],rapidity,
																	  pair_phi[i_mixfile][tmp_EventIndex], SameEvent_Reader->pair_phi[I_LAMBDA],
																	  pair_charge[i_mixfile][tmp_EventIndex], SameEvent_Reader->pair_charge[I_LAMBDA],
																	  p1_ch[i_mixfile][tmp_EventIndex], SameEvent_Reader->p1_ch[I_LAMBDA] );
			if(!isGoodCounterPart) continue;
			if(pair_mass[i_mixfile][tmp_EventIndex] < MassLow || pair_mass[i_mixfile][tmp_EventIndex] > MassHigh ) continue;
			TLorentzVector lambda; lambda.SetPtEtaPhiM( pair_pt[i_mixfile][tmp_EventIndex] , pair_eta[i_mixfile][tmp_EventIndex] , pair_phi[i_mixfile][tmp_EventIndex] , pair_mass[i_mixfile][tmp_EventIndex] );
			TLorentzVector proton; proton.SetPtEtaPhiM( p1_pt[i_mixfile][tmp_EventIndex]   , p1_eta[i_mixfile][tmp_EventIndex]   , p1_phi[i_mixfile][tmp_EventIndex]   , MASS_PROTON                   );
			TLorentzVector pion;   pion.SetPtEtaPhiM(   p2_pt[i_mixfile][tmp_EventIndex]   , p2_eta[i_mixfile][tmp_EventIndex]   , p2_phi[i_mixfile][tmp_EventIndex]   , MASS_PION                     );

			Lambda_counterpart->push_back(lambda);
			proton_counterpart->push_back(proton);
			pion_counterpart->push_back(pion);

		}
		//---------------------------------------END iLamCon Loop----------------------------------------------------------

		f_mixtree->Close();
		
		delete f_mixtree;
	}
	//------------------------------------------END i_mixfile LOOP-----------------------------------------------



	

}

int ntp_Lambda_Analyzer::Analyze_Pair(int i_lambda,int j_lambda,int i_event,int i_file){
		if(SameEvent_Reader->p1_InEventID[i_lambda] == SameEvent_Reader->p1_InEventID[j_lambda] || 
		   SameEvent_Reader->p1_InEventID[i_lambda] == SameEvent_Reader->p2_InEventID[i_lambda] || 
		   SameEvent_Reader->p1_InEventID[i_lambda] == SameEvent_Reader->p2_InEventID[j_lambda] || 
		   SameEvent_Reader->p1_InEventID[j_lambda] == SameEvent_Reader->p2_InEventID[i_lambda] || 
		   SameEvent_Reader->p1_InEventID[j_lambda] == SameEvent_Reader->p2_InEventID[j_lambda] ||
		   SameEvent_Reader->p2_InEventID[i_lambda] == SameEvent_Reader->p2_InEventID[j_lambda] ) return 0;

		//---------------------------Event Type Classification-------------------------------
		int Pair_Type = 0 ; 
		int id_Lambda1= i_lambda ; 
		int id_Lambda2= j_lambda ;

		

		Pair_Type = Pair_Type_Classifier(i_lambda,j_lambda);


		if(Pair_Type == 1){
			id_Lambda1 = i_lambda;id_Lambda2 = j_lambda;
		}

		else if(Pair_Type == -1){
			id_Lambda1 = j_lambda;id_Lambda2 = i_lambda;
		}

		else if(Pair_Type == 2){
			id_Lambda1 = i_lambda;id_Lambda2 = j_lambda;
		}
		else if(Pair_Type == 3){
			id_Lambda1 = i_lambda;id_Lambda2 = j_lambda;
		}
		else{
			std::cout<<"Something went wrong with the pair type classifier"<<std::endl;
			return 0;
		}

		Pair_Type = TMath::Abs(Pair_Type)-1;
		
		//---------------------------Create Same-Event Pairs-------------------------------
		TLorentzVector Lambda1; Lambda1.SetPtEtaPhiM( SameEvent_Reader->pair_pt[id_Lambda1], SameEvent_Reader->pair_eta[id_Lambda1], SameEvent_Reader->pair_phi[id_Lambda1], SameEvent_Reader->pair_mass[id_Lambda1]  );
		TLorentzVector proton1; proton1.SetPtEtaPhiM( SameEvent_Reader->p1_pt[id_Lambda1]  , SameEvent_Reader->p1_eta[id_Lambda1]  , SameEvent_Reader->p1_phi[id_Lambda1]  , MASS_PROTON                              );
		TLorentzVector pion1  ;   pion1.SetPtEtaPhiM( SameEvent_Reader->p2_pt[id_Lambda1]  , SameEvent_Reader->p2_eta[id_Lambda1]  , SameEvent_Reader->p2_phi[id_Lambda1]  , MASS_PION                                );

		TLorentzVector Lambda2; Lambda2.SetPtEtaPhiM( SameEvent_Reader->pair_pt[id_Lambda2], SameEvent_Reader->pair_eta[id_Lambda2], SameEvent_Reader->pair_phi[id_Lambda2], SameEvent_Reader->pair_mass[id_Lambda2]  );
		TLorentzVector proton2; proton2.SetPtEtaPhiM( SameEvent_Reader->p1_pt[id_Lambda2]  , SameEvent_Reader->p1_eta[id_Lambda2]  , SameEvent_Reader->p1_phi[id_Lambda2]  , MASS_PROTON                              );
		TLorentzVector pion2;     pion2.SetPtEtaPhiM( SameEvent_Reader->p2_pt[id_Lambda2]  , SameEvent_Reader->p2_eta[id_Lambda2]  , SameEvent_Reader->p2_phi[id_Lambda2]  , MASS_PION                                );
		//---------------------------Range Type Classification-------------------------------
		std::vector<int> Range_Type  = Range_Type_Classifier(&Lambda1,&Lambda2);
		std::vector<int> NTrks_Type  = NTrks_Type_Classifier(&Lambda1,&Lambda2);
		if(Range_Type.size()==0 ||NTrks_Type.size()==0 ) return 0;
		
		//select the pair mass here 

		std::map<std::string,double> massWindow = LambdaSelecter->ReturnPairMassWindow(SameEvent_Reader->pair_pt[id_Lambda1],SameEvent_Reader->pair_pt[id_Lambda2],Pair_Type,Range_Type[0]);
		if(Lambda1.M() < massWindow["XLow"] || Lambda1.M() > massWindow["XHigh"] ) return 0;
		if(Lambda2.M() < massWindow["YLow"] || Lambda2.M() > massWindow["YHigh"] ) return 0;

		

		

		
		//----------------------------Create Mixed-Event Pairs-------------------------------
		std::vector<TLorentzVector> Lambda1_counterpart;
		std::vector<TLorentzVector> proton1_counterpart;
		std::vector<TLorentzVector> pion1_counterpart;
		std::vector<TLorentzVector> Lambda2_counterpart;
		std::vector<TLorentzVector> proton2_counterpart;
		std::vector<TLorentzVector> pion2_counterpart;
		

		FindCounterparts(&Lambda2_counterpart,&proton2_counterpart,&pion2_counterpart,Lambda2.Rapidity(), id_Lambda2,i_event, i_file, massWindow["YLow"], massWindow["YHigh"]);
		FindCounterparts(&Lambda1_counterpart,&proton1_counterpart,&pion1_counterpart,Lambda1.Rapidity(), id_Lambda1,i_event, i_file, massWindow["XLow"], massWindow["XHigh"]);
		



		if(Lambda1_counterpart.size()==0 && Lambda2_counterpart.size()==0 ) return 0;
		double contribution  =0.5 ; 
		if(Lambda1_counterpart.size()==0 || Lambda2_counterpart.size()==0) contribution = 1.0;



		Calculator->Reset(&Lambda1,&proton1,&pion1,&Lambda2,&proton2,&pion2);
		Calculator->Calculation();

		for(int ir =0 ; ir < Range_Type.size(); ir++ ){
			//Fill the pair plots 
			for(int it=0; it < NTrks_Type.size();it++){
				//Fill Density Matrix Histgrams
				SE_Histogramer->Fill_DensityMatrix(Pair_Type,NTrks_Type[it],Range_Type[ir]);
				SE_Histogramer->Fill_PairPlots(&Lambda1,&Lambda2,Pair_Type,NTrks_Type[it],Range_Type[ir]); 

			}
		}

		//std::cout<<"test5"<<std::endl;

		if(IfReplaceBoth){
			//-----------replacing both lambda at the same time-----------------------------
			for(int k1_lambda = 0; k1_lambda < Lambda1_counterpart.size();k1_lambda++){
				for(int k2_lambda = 0; k2_lambda < Lambda2_counterpart.size();k2_lambda++){
					//Calculate the Density Matrix
					Calculator->Reset(&Lambda1_counterpart[k1_lambda],&proton1_counterpart[k1_lambda],&pion1_counterpart[k1_lambda],&Lambda2_counterpart[k2_lambda],&proton2_counterpart[k2_lambda],&pion2_counterpart[k2_lambda]);
					Calculator->Calculation();
					for(int ir = 0; ir <Range_Type.size();ir++){
						//Fill the pair plots 
						for(int it =0;it<NTrks_Type.size();it++){
							ME_Histogramer->Fill_PairPlots(&Lambda1_counterpart[k1_lambda],&Lambda2_counterpart[k2_lambda],Pair_Type,NTrks_Type[it],Pair_Type, 1.0/(Lambda2_counterpart.size()*Lambda1_counterpart.size() ) );
							ME_Histogramer->Fill_DensityMatrix(Pair_Type,NTrks_Type[it],Range_Type[ir],1.0/(Lambda2_counterpart.size()*Lambda1_counterpart.size() ) );
						}
					}
					
				}
			}
			//-----------replacing both lambda at the same time-----------------------------
		}

		else{
			//-------------------------Default--------------------------------
			for(int k_lambda = 0; k_lambda < Lambda2_counterpart.size();k_lambda++){
				//Calculate the Density Matrix
				Calculator->Reset(&Lambda1,&proton1,&pion1,&Lambda2_counterpart[k_lambda],&proton2_counterpart[k_lambda],&pion2_counterpart[k_lambda]);
				Calculator->Calculation();
				for(int ir = 0; ir <Range_Type.size();ir++){
					//Fill the pair plots 
					for(int it =0;it<NTrks_Type.size();it++){
						ME_Histogramer->Fill_PairPlots(&Lambda1,&Lambda2_counterpart[k_lambda],Pair_Type,NTrks_Type[it],Range_Type[ir], contribution/Lambda2_counterpart.size() );
						ME_Histogramer->Fill_DensityMatrix(Pair_Type,NTrks_Type[it],Range_Type[ir],contribution/Lambda2_counterpart.size() );
					}
				}
				
			}

			for(int k_lambda = 0; k_lambda < Lambda1_counterpart.size();k_lambda++){
				
				//Calculate the Density Matrix
				Calculator->Reset(&Lambda1_counterpart[k_lambda],&proton1_counterpart[k_lambda],&pion1_counterpart[k_lambda],&Lambda2,&proton2,&pion2);
				Calculator->Calculation();
				for(int ir = 0; ir <Range_Type.size();ir++){
					for(int it=0;it<NTrks_Type.size();it++){
							ME_Histogramer->Fill_PairPlots(&Lambda1_counterpart[k_lambda],&Lambda2,Pair_Type,NTrks_Type[it],Range_Type[ir], contribution/Lambda1_counterpart.size() );
							ME_Histogramer->Fill_DensityMatrix(Pair_Type,NTrks_Type[it],Range_Type[ir],contribution/Lambda1_counterpart.size() );
					}
				}
			}
			//-------------------------Default--------------------------------
		}
		

		
		return 1;

}



void ntp_Lambda_Analyzer::Analysis(){
	//Start looping over all inputfiles of Same_Event_Reader 
	unsigned long N_Inputfiles_SE = SameEvent_Reader->InputFiles.size();
	//-------------------------------Enter i_file loop---------------------------------
	for(unsigned i_file = 0 ;i_file < N_Inputfiles_SE ;i_file++){
		std::cout<<"i_file="<<i_file<<std::endl;
		TFile *fin= TFile::Open(SameEvent_Reader->InputFiles[i_file].c_str(),"READ");
		if(fin==0){
			std::cout<<"Can not open the file:"<< SameEvent_Reader->InputFiles[i_file] <<", Skip this" << std::endl;
			continue;
		}
		TTree *tmp_tree = (TTree *)fin->Get("ntp_Lambda");
		if(tmp_tree==0){
			std::cout<<"Can not get the tree, skip this file."<<std::endl;
			continue;
		} 
		SameEvent_Reader->Init(tmp_tree);
		//Get the number of entries in current tree
		Long64_t N_Events=SameEvent_Reader->fChain->GetEntries();
		Fill_MixPool(i_file);
		//---------------------------Ener i_event loop----------------------------
		for(Long64_t i_event=0;i_event< N_Events;i_event++){
			if(i_event%1000==0)std::cout<<"i_event"<<i_event<<std::endl;
			SameEvent_Reader->fChain->GetEntry(i_event);

			std::vector<int> TriggerIDList;TriggerIDList.clear();
			for(int iTrig = 0; iTrig < SameEvent_Reader->mNTrigs;iTrig++){
				TriggerIDList.push_back( SameEvent_Reader->mTrigId[iTrig]);
			}

			
			//------------------------Make some selections on the events-----------------------------
			if( !EventSelecter->IsGoodEvent(TriggerIDList,SameEvent_Reader->Vz ) ) continue;
			//------------------------Make some selections on the events-----------------------------

			
			//------------------------Identify Goood Lambda-----------------------------
			std::vector<int> GoodLambdaFlag;
			for(int i_lambda = 0; i_lambda<SameEvent_Reader->NLambda;i_lambda++){
				TLorentzVector v;
				v.SetPtEtaPhiM(SameEvent_Reader->pair_pt[i_lambda],SameEvent_Reader->pair_eta[i_lambda],SameEvent_Reader->pair_phi[i_lambda],SameEvent_Reader->pair_mass[i_lambda]);

				int isGoodLambda = ( 
									LambdaSelecter->IsGoodLambda(SameEvent_Reader->p2_pt[i_lambda], SameEvent_Reader->p1_pt[i_lambda],
																SameEvent_Reader->p2_eta[i_lambda], SameEvent_Reader->p1_eta[i_lambda],
																SameEvent_Reader->pair_pt[i_lambda], v.Rapidity(),
																SameEvent_Reader->pair_mass[i_lambda], SameEvent_Reader->pair_decayL[i_lambda],
																SameEvent_Reader->pair_theta[i_lambda],SameEvent_Reader->pair_DCAdaughters[i_lambda])
				 				//&& LambdaSelecter->IsGoodLambdaCharge(SameEvent_Reader->pair_charge[i_lambda]) 
				 				&& LambdaSelecter->IsGoodLambdaDCA(SameEvent_Reader->pair_decayL[i_lambda], SameEvent_Reader->pair_theta[i_lambda] )
				 				&& LambdaSelecter->IsGoodDauDCA(SameEvent_Reader->p1_dca[i_lambda],SameEvent_Reader->p2_dca[i_lambda])
				 				   );
				GoodLambdaFlag.push_back(isGoodLambda);
			}
			
			int NGoodLambda = std::accumulate(GoodLambdaFlag.begin(), GoodLambdaFlag.end(), 0);
			if(NGoodLambda < 2) continue;
			//------------------------Identify Goood Lambda-----------------------------

			

			//Fill Histograms of QA plot;
			SE_Histogramer->Fill_QAplots(GoodLambdaFlag);

			for(int i_lambda=0;i_lambda<SameEvent_Reader->NLambda;i_lambda++){
				if(GoodLambdaFlag[i_lambda]==0)continue;
			}

			
			for(int i_lambda=0;i_lambda < SameEvent_Reader->NLambda;i_lambda++){
				if( GoodLambdaFlag[i_lambda] == 0) continue;
				for(int j_lambda=i_lambda+1;j_lambda < SameEvent_Reader->NLambda;j_lambda++){
					if( GoodLambdaFlag[j_lambda] == 0 ) continue;
					
					if(IfAnalyzeUSUS) {
						if(SameEvent_Reader->pair_charge[i_lambda] !=0 || SameEvent_Reader->pair_charge[j_lambda] !=0 ) continue; // US-US enters analysis
					}
					else {
						if(SameEvent_Reader->pair_charge[i_lambda] ==0 && SameEvent_Reader->pair_charge[j_lambda] ==0 ) continue; // US-US is skipped 
						if(SameEvent_Reader->pair_charge[i_lambda] !=0 && SameEvent_Reader->pair_charge[j_lambda] !=0 ) continue; // LS-LS is skipped
					}
					Analyze_Pair(i_lambda,j_lambda,i_event,i_file);
				}
			}
			

		}
		//---------------------------End i_event loop----------------------------
		fin->Close();
		delete fin;

	}
	//-------------------------------Enter i_file loop---------------------------------

}





#endif
