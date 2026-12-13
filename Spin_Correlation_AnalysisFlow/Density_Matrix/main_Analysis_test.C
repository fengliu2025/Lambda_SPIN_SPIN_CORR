#include "include/ntp_Lambda_Analyzer_v5.h"
#include "include/ntp_Lambda_Calculator.h"
#include "include/ntp_Lambda_Histogram_v2.h"
#include "include/ntp_Lambda_Reader.h"
#include "include/ntp_Lambda_EventSelecter.h"
#include "include/ntp_Lambda_LambdaSelecter.h"
#include "include/ntp_Lambda_MixTreeReader.h"
#include <fstream>
#include <numeric>
int main(int argc, char*argv[]){


	if(argc!=2 ){
		std::cout<<"Usage: "<<argv[0]<<"file_index"<<std::endl;
		return 1;
	}
	int file_Index = std::stoi(argv[1]);


	bool ifAnalyzeUSUS = true;
	bool ifReplaceBoth = false;


	std::vector<std::string> FileList;
	std::vector<std::string> FileName;
	


	std::string filelist_directory ;
	std::string directory; 
	std::string MixTreeDir;

	if(ifAnalyzeUSUS){
		filelist_directory = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MiddleTree/filelist.txt";
		directory="/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MiddleTree/";
		MixTreeDir = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MiddleTree_MixTree/";
		/*
		filelist_directory = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MBTree/filelist.txt";
		directory="/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MBTree/";
		MixTreeDir = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/MBTree_MixTree/";
		*/
	}

	else {
		filelist_directory = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/LSTree/filelist.txt";
		directory="/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/LSTree/";
		MixTreeDir = "/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024data_Aug09_v2/LSTree_MixTree/";
	}
	


	std::ifstream filelist(filelist_directory);
	if (!filelist.is_open()) {
		std::cerr <<"can't open the file" <<std::endl;
	}

	std::string line;
	
	while (std::getline(filelist,line)){
		FileList.push_back(directory+line);
		FileName.push_back(line);
	}



	std::vector<std::string> s1_tmp; 
	std::vector<std::string> s2_tmp; 
	
	int MidIndex = file_Index;
	if(MidIndex < 2) MidIndex = 2; 
	if(MidIndex > (FileList.size() -3) ) MidIndex = FileList.size() -3; 

	if(ifAnalyzeUSUS){
		s1_tmp.push_back(FileList[file_Index]);
		/*
		for(int i=-2 ; i < 3;i ++){
			s1_tmp.push_back(FileList[MidIndex+i]);
		}
		*/
	}
	else{
		for(int i=-2 ; i < 3;i ++){
			s1_tmp.push_back(FileList[MidIndex+i]);
		}
	}
	
	

	
	std::string s1 = FileName[file_Index];
	std::size_t pos = s1.rfind(".root");
	if (pos != std::string::npos) {
    		s1.erase(pos);
	}

	if(ifAnalyzeUSUS){
		std::string s2 = FileName[file_Index];
		s2_tmp.push_back(MixTreeDir+s1+"/"+s2);
		/*
		for(int i=-2 ; i < 3;i ++){
			std::string s2 = FileName[MidIndex+i];
			s2_tmp.push_back(MixTreeDir+s1+"/"+s2);
		}
		*/
	}

	else {
		for(int i=-2 ; i < 3;i ++){
			std::string s2 = FileName[MidIndex+i];
			s2_tmp.push_back(MixTreeDir+s1+"/"+s2);
		}
	}



	std::vector<std::string> InputFile_SameEvent; 
	std::vector<std::vector<std::string> > InputFile_MixEvent;
	std::vector<std::vector<std::string> > InputFile_MixTree;
	//-----------
	InputFile_SameEvent.push_back(FileList[file_Index]); 
	//-----------
	InputFile_MixEvent.push_back(s1_tmp);
	InputFile_MixTree.push_back(s2_tmp);

	
	std::string ME_OutPutFile = std::string("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024Result/MixEvent/") + Form("MixEvent_%d.root",file_Index) ; //Mix Event 
	std::string SE_OutPutFile = std::string("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/2024Result/SameEvent/") + Form("SameEvent_%d.root",file_Index) ; //Same Event 
	

	



	ntp_Lambda_Reader *mySameEventReader = new ntp_Lambda_Reader(InputFile_SameEvent);
	ntp_Lambda_Reader *myMixEventReader  = new ntp_Lambda_Reader(InputFile_MixEvent);
	ntp_Lambda_MixTreeReader *myMixTreeReader = new ntp_Lambda_MixTreeReader(InputFile_MixTree);

	ntp_Lambda_Calculator *myCalculator = new ntp_Lambda_Calculator();
	ntp_Lambda_Histogram *mySE_Histogram = new ntp_Lambda_Histogram(mySameEventReader,myCalculator,SE_OutPutFile,"SE");
	ntp_Lambda_Histogram *myME_Histogram = new ntp_Lambda_Histogram(mySameEventReader,myCalculator,ME_OutPutFile,"ME");
	mySE_Histogram->InitHitogram();
	myME_Histogram->InitHitogram();

	ntp_Lambda_EventSelecter *myEventSelecter = new ntp_Lambda_EventSelecter();
	//myEventSelecter->AllowedTriggerId.push_back(910001);
	//myEventSelecter->AllowedTriggerId.push_back(910003);
	//myEventSelecter->AllowedTriggerId.push_back(910013);
	myEventSelecter->AllowedTriggerId.push_back(910802);
	myEventSelecter->AllowedTriggerId.push_back(910804);

	ntp_Lambda_LambdaSelecter *myLambdaSelecter = new ntp_Lambda_LambdaSelecter();
	//myLambdaSelecter->InitPairMassWindow("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/Lambda_SPIN_SPIN_CORR/Spin_Correlation_AnalysisFlow/BkgSubstruction/LLbar.txt");
	myLambdaSelecter->InitPairMassWindow("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/Lambda_SPIN_SPIN_CORR/Spin_Correlation_AnalysisFlow/BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_Default.txt");
	//myLambdaSelecter->InitPairMassWindow("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/Lambda_SPIN_SPIN_CORR/Spin_Correlation_AnalysisFlow/BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.txt");
	//myLambdaSelecter->InitPairMassWindow("/gpfs01/star/pwg/fliu/LL_Spin_Correlation/Lambda_SPIN_SPIN_CORR/Spin_Correlation_AnalysisFlow/BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_PiPtVaried.txt");

 	

	
	ntp_Lambda_Analyzer *myAnalyzer = new ntp_Lambda_Analyzer(mySameEventReader,myMixEventReader,myCalculator,mySE_Histogram,myME_Histogram,myMixTreeReader,myEventSelecter,myLambdaSelecter);
	myAnalyzer->IfAnalyzeUSUS = ifAnalyzeUSUS;
	myAnalyzer->IfReplaceBoth = ifReplaceBoth;
	myAnalyzer->Analysis();

	mySE_Histogram->WriteAll();
	myME_Histogram->WriteAll();
	return 0;
}
