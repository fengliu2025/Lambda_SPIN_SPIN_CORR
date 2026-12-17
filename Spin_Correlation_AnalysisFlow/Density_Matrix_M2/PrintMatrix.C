#include "include/constants.h"
#include <TMatrixD.h>
#include <TVectorD.h>
#include <TDecompLU.h>
#include <stdexcept>



void PrintMatrix(){
	TFile *fin=TFile::Open("M2_Dec15_Run24HM_ReplaceOne_0p1_Default.root");
	//TFile *fin=TFile::Open("M2_Dec15_Run24HM_ReplaceOne_0p1_Default_MatchVz.root");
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

	double g[9][Range_Bin];
	double f[9][Range_Bin];
	double f_error[9][Range_Bin];
	double G[9][9][Range_Bin];
	

	
	for(int i_range=0;i_range< Range_Bin;i_range++){
		for(int i=0;i<9;i++){
			g[i][i_range] = h1D_g[i][i_range][0]->GetMean();
			f[i][i_range] = h1D_f[i][i_range][0]->GetMean();
			f_error[i][i_range] = h1D_f[i][i_range][0]->GetMeanError();
		}
	}
	
	for(int i_range=0;i_range< Range_Bin;i_range++){
		for(int i=0;i<9;i++){
			for(int j=0;j<9;j++){
				G[i][j][i_range] =h1D_G[i][j][i_range][0]->GetMean();
			}
		}
	}
	/*
	int rindex=3;
	for(int i =0 ; i < 9;i++){
		std::cout<<f[i][rindex]-g[i][rindex]<<"+/-"<<h1D_f[i][rindex][0]->GetMeanError()<< "| " ; 
		for(int j =0 ; j < 9; j++){
			std::cout<<G[i][j][rindex]-f[i][rindex]*g[j][rindex]<<"	";
		}
		std::cout<<std::endl;
	}
	*/

	double A[Range_Bin][9][9];
	double a[Range_Bin][9];


	

	for(int i_range=0;i_range<Range_Bin;i_range++){
		for(int i=0;i<9;i++){
			a[i_range][i] = f[i][i_range]-g[i][i_range];
		}
	}
	
	for(int i_range=0;i_range<Range_Bin;i_range++){
		for(int i=0;i<9;i++){
			for(int j=0;j<9;j++){
				A[i_range][i][j] = G[i][j][i_range]-f[i][i_range]*g[j][i_range];
			}
		}
	}

	double C_ij[9][Range_Bin];
	double C_ij_error[9][Range_Bin];
	double alpha = 0.747;
	double alpha_bar = -0.757;
	
	
	for(int i_range=0;i_range<Range_Bin;i_range++){

		TMatrixD M(9, 9, &A[i_range][0][0]);
		TVectorD m(9, a[i_range]);
		M.Invert();
		TVectorD sol =  M * m;

		double sol_error[9] = {0.};
		for(int i=0; i < 9;i++){
			for(int j =0 ;j < 9; j++){
				sol_error[i] = sol_error[i] + TMath::Power( M(i,j) * f_error[j][i_range] ,2);
			}
			sol_error[i] =  TMath::Sqrt( sol_error[i] );
		}
		



		for(int i =0 ;i <9 ;i++){
			C_ij[i][i_range] = sol(i)/(alpha * alpha_bar);
			C_ij_error[i][i_range] = sol_error[i]/(TMath::Abs(alpha_bar*alpha));
		}

	}
	
	
	TGraphErrors *gr_Cij[9];
	double deltaR[5]= {0.25,0.75,1.25,1.75,2.5};
	for(int i=0;i<9;i++){
		gr_Cij[i] = new TGraphErrors(Range_Bin,deltaR,C_ij[i],0,C_ij_error[i]);
	}
	
		TCanvas *c = new TCanvas("c1","c1",1000,800);
	c->Divide(3,3);
	for(int i=0;i < 9; i++){
		c->cd(i+1);
		gr_Cij[i]->SetMarkerStyle(20);
		gr_Cij[i]->SetMarkerSize(1.1);
		gr_Cij[i]->GetYaxis()->SetRangeUser(-0.1,0.1);
		gr_Cij[i]->SetTitle(Form("LLbar_Run24HM_C%d%d",i/3+1,i%3+1));
		gr_Cij[i]->SetName(Form("LLbar_Run24HM_C%d%d",i/3+1,i%3+1));
		gr_Cij[i]->GetYaxis()->SetTitle(Form("C%d%d",i/3+1, i%3+1));
		gr_Cij[i]->Draw("AP");

	}
	fin->Close();
	TFile *fout= TFile::Open("M2_Dec15_Run24HM_ReplaceOne_0p1_Default_CijLLbar.root","RECREATE");

	for(int i=0;i < 9; i++){
		gr_Cij[i]->Write();
	}
	
	fout->Close();

}