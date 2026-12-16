#include "include/constants.h"

void PrintMatrix(){
	TFile *fin=TFile::Open("M2_Dec15_Run24HM_ReplaceOne_0p1_Default.root");
	TH1D *h1D_g[9][Range_Bin][3]; // estimate by mix event
	TH1D *h1D_f[9][Range_Bin][3]; // estimate by same event 
	TH1D *h1D_G[9][9][Range_Bin][3]; //estimate by mix event
	std::string unique_label = "SE";
	for(int i=0; i < 9; i++){
		for(int i_ran = 0; i_ran < Range_Bin; i_ran++){
			for(int i_type = 0; i_type < 3; i_type++){
				h1D_g[i][i_ran][i_type] = (TH1D*)fin->Get( Form("h1D_g%d_%d_%d_%s",i,i_ran,i_type,unique_label.c_str() )  ) ; 
				h1D_f[i][i_ran][i_type] = (TH1D*)fin->Get( Form("h1D_f%d_%d_%d_%s",i,i_ran,i_type,unique_label.c_str() )  ) ; 
			}
		}
		
	}

	for(int i=0;i<9;i++){
		for(int j=0;j<9;j++){
			for(int i_ran = 0; i_ran < Range_Bin; i_ran++){
				for(int i_type = 0; i_type < 3; i_type++){
					h1D_G[i][j][i_ran][i_type] = (TH1D*)fin->Get( Form("h1D_G%d%d_%d_%d_%s",i,j,i_ran,i_type,unique_label.c_str() )  ) ; 
				}
			}			
		}
	}

	double g[9];
	double f[9];
	double G[9][9];
	h1D_g[8][0][0]->Draw();
	int range_index =0;
	for(int i=0;i<9;i++){
		g[i] = h1D_g[i][range_index][0]->GetMean();
		f[i] = h1D_f[i][range_index][0]->GetMean();
	}
	for(int i=0;i<9;i++){
		for(int j=0;j<9;j++){
			G[i][j] =h1D_G[i][j][range_index][0]->GetMean();
		}
	}

	for(int i=0;i<9;i++){
		std::cout<<f[i]- g[i]<<"+/-"<< h1D_f[i][range_index][0]->GetMeanError()<<" | ";
		for(int j=0;j<9;j++){
			std::cout<<G[i][j]-f[i]*g[j]<<"	";
		}
		std::cout<<std::endl;
	}

}