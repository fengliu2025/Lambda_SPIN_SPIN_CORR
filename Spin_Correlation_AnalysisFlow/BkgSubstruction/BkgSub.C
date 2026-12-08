
#include "include/constants.h"


void BkgSub(){


	TF2 *fit2D=new TF2("lambda_mass_fit",
          "[0]*exp(-0.5*(pow((x-[1])/[2],2) + pow((y-[3])/[4],2)))",
          1.10, 1.13, 1.10, 1.13);

	fit2D->SetParNames("PeakHeight", "MeanX", "SigmaX", "MeanY", "SigmaY");



	TFile *fin=TFile::Open("./Default_ReplaceOne_0p1_MB_2024/2DMassHM_Default.root");
	//TFile *fin=TFile::Open("./Default_ReplaceOne_0p1_MB_2024/2DMassHM_TopoVaried.root");
	//TFile *fin=TFile::Open("./Default_ReplaceOne_0p1_MB_2024/2DMassHM_PiPtVaried.root");
	//TFile *fin=TFile::Open("./Default_ReplaceOne_0p1_MB_2024/2DMassHM_OpenTrkDCA.root");
	TH2D *h2D_L1L2Mass2D[3][Pt_Bin][Pt_Bin][2][2][Range_Bin];

	double Fit_XMean[3][Pt_Bin][Pt_Bin][Range_Bin];
	double Fit_XSigma[3][Pt_Bin][Pt_Bin][Range_Bin];

	double Fit_YMean[3][Pt_Bin][Pt_Bin][Range_Bin];
	double Fit_YSigma[3][Pt_Bin][Pt_Bin][Range_Bin];

	double Fit_Chi2[3][Pt_Bin][Pt_Bin][Range_Bin];
	double Fit_NDF[3][Pt_Bin][Pt_Bin][Range_Bin];
	double TotalNumber[3][Pt_Bin][Pt_Bin][Range_Bin];
	double SignalNumber[3][Pt_Bin][Pt_Bin][Range_Bin];

	double MassWindow_XLow[3][Pt_Bin][Pt_Bin][Range_Bin];
	double MassWindow_XHigh[3][Pt_Bin][Pt_Bin][Range_Bin];

	double MassWindow_YLow[3][Pt_Bin][Pt_Bin][Range_Bin];
	double MassWindow_YHigh[3][Pt_Bin][Pt_Bin][Range_Bin];

	double Ridge_min = 1.14; 
	double Ridge_max = 1.18;
	double Peak_min  = 1.11;
	double Peak_max  = 1.12;




	for(int i1 = 0; i1 < 3; i1++){
		for(int i2 = 0; i2 <Pt_Bin; i2++){
			for(int i3 = 0; i3 <Pt_Bin; i3++){
				for(int i4 =0; i4 < 2; i4++){
					for(int i5=0; i5<2; i5++){
						for(int i6=0; i6 < Range_Bin; i6++){
							h2D_L1L2Mass2D[i1][i2][i3][i4][i5][i6] = (TH2D*)fin->Get(Form("h2D_L1L2Mass2D_%d_%d_%d_%d_%d_%d",i1,i2,i3,i4,i5,i6));
							h2D_L1L2Mass2D[i1][i2][i3][i4][i5][i6]->Rebin2D(4,4);
							h2D_L1L2Mass2D[i1][i2][i3][i4][i5][i6]->GetXaxis()->SetRangeUser(1.10,1.20);
							h2D_L1L2Mass2D[i1][i2][i3][i4][i5][i6]->GetYaxis()->SetRangeUser(1.10,1.20);
							
						}
					}
				}
			}
		}
	}
	//US-US	
	//h2D_L1L2Mass2D[0][0][0][0][0][0];
	//US-LS
	//h2D_L1L2Mass2D[0][0][0][0][1][0]->Draw(); // X signal , Y bkg
	int type_bin =1;

	//Define the peak and ridge range
	int Bin_Peak_min = h2D_L1L2Mass2D[0][0][0][0][0][0]->GetXaxis()->FindBin(Peak_min);
	int Bin_Peak_max =h2D_L1L2Mass2D[0][0][0][0][0][0]->GetXaxis()->FindBin(Peak_max);

	int Bin_Ridge_min  =h2D_L1L2Mass2D[0][0][0][0][0][0]->GetYaxis()->FindBin(Ridge_min);
	int Bin_Ridge_max =h2D_L1L2Mass2D[0][0][0][0][0][0]->GetYaxis()->FindBin(Ridge_max);

	std::cout<<"The Peak range: "  << h2D_L1L2Mass2D[0][0][0][0][0][0]->GetXaxis()->GetBinLowEdge(Bin_Peak_min)  <<"< M < "<<h2D_L1L2Mass2D[0][0][0][0][0][0]->GetXaxis()->GetBinUpEdge(Bin_Peak_max)  <<std::endl;
	std::cout<<"The Ridge range: " << h2D_L1L2Mass2D[0][0][0][0][0][0]->GetYaxis()->GetBinLowEdge(Bin_Ridge_min) <<"< M < "<<h2D_L1L2Mass2D[0][0][0][0][0][0]->GetXaxis()->GetBinUpEdge(Bin_Ridge_max) <<std::endl;


	for(int pt1_bin = 0 ; pt1_bin < Pt_Bin ; pt1_bin++ ){
		for(int pt2_bin = 0 ; pt2_bin < Pt_Bin ; pt2_bin++ ){
			for(int range_bin = 0 ; range_bin < Range_Bin ; range_bin++){
				//Get the scale coefficient 
				double Ratio_USLS = 1.0*h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Integral(Bin_Peak_min,Bin_Peak_max,Bin_Ridge_min ,Bin_Ridge_max)/h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][1][range_bin]->Integral(Bin_Peak_min,Bin_Peak_max,Bin_Ridge_min ,Bin_Ridge_max);
				double Ratio_LSUS = 1.0*h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Integral(Bin_Ridge_min ,Bin_Ridge_max,Bin_Peak_min,Bin_Peak_max)/h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][1][0][range_bin]->Integral(Bin_Ridge_min ,Bin_Ridge_max,Bin_Peak_min,Bin_Peak_max);
  				double Ratio_LSLS = 1.0*h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Integral(Bin_Ridge_min ,Bin_Ridge_max,Bin_Ridge_min ,Bin_Ridge_max)/h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][1][1][range_bin]->Integral(Bin_Ridge_min ,Bin_Ridge_max,Bin_Ridge_min ,Bin_Ridge_max);
				
				//Get copy of US-US histogram
				TH2D *h2D_copy = (TH2D*)h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Clone(Form("h2D_copy_%d_%d_%d_%d",type_bin,pt1_bin,pt2_bin,range_bin));
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Add(h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][1][range_bin],-Ratio_USLS);
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Add(h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][1][0][range_bin],-Ratio_LSUS);
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Add(h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][1][1][range_bin],Ratio_LSLS);
				//Adjust the axis scale
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetXaxis()->SetRangeUser(1.10,1.13);
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetYaxis()->SetRangeUser(1.10,1.13);
				h2D_copy->GetXaxis()->SetRangeUser(1.10,1.13);
				h2D_copy->GetYaxis()->SetRangeUser(1.10,1.13);
				//Inital the fit function
				fit2D->SetParameters(h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetMaximum(), 1.1157, 0.002, 1.1157, 0.002);
				//Fit
				h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Fit(fit2D);
				//Get the Mean and Sigma
				double mean_X= fit2D->GetParameter(1);	
				double sigma_X= TMath::Abs(fit2D->GetParameter(2));	
				double mean_Y= fit2D->GetParameter(3);	
				double sigma_Y= TMath::Abs(fit2D->GetParameter(4));	
				//Store the Fit info
				Fit_XMean[type_bin][pt1_bin][pt2_bin][range_bin] = mean_X;
				Fit_XSigma[type_bin][pt1_bin][pt2_bin][range_bin]= sigma_X;

				Fit_YMean[type_bin][pt1_bin][pt2_bin][range_bin] = mean_Y;
				Fit_YSigma[type_bin][pt1_bin][pt2_bin][range_bin]= sigma_Y;

				Fit_Chi2[type_bin][pt1_bin][pt2_bin][range_bin]  = fit2D->GetChisquare();
				Fit_NDF[type_bin][pt1_bin][pt2_bin][range_bin]   = fit2D->GetNDF();

				//Find the MassWindow Bin Index
				int bin_X_L = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetXaxis()->FindBin(mean_X-2*sigma_X);
				int bin_X_R = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetXaxis()->FindBin(mean_X+2*sigma_X);

				int bin_Y_L = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetYaxis()->FindBin(mean_Y-2*sigma_Y);
				int bin_Y_R = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetYaxis()->FindBin(mean_Y+2*sigma_Y);

				//Find the total number and signal number 
				TotalNumber[type_bin][pt1_bin][pt2_bin][range_bin]  =  h2D_copy->Integral(bin_X_L,bin_X_R,bin_Y_L,bin_Y_R);
				SignalNumber[type_bin][pt1_bin][pt2_bin][range_bin] =  h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->Integral(bin_X_L,bin_X_R,bin_Y_L,bin_Y_R);
				std::cout<<h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][1][1][range_bin]->Integral(bin_X_L,bin_X_R,bin_Y_L,bin_Y_R)*Ratio_LSLS<<std::endl;
				// Find the True MassWindow used in the counts
				MassWindow_XLow[type_bin][pt1_bin][pt2_bin][range_bin]     = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetXaxis()->GetBinLowEdge(bin_X_L);
				MassWindow_XHigh[type_bin][pt1_bin][pt2_bin][range_bin]    = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetXaxis()->GetBinUpEdge(bin_X_R);
				MassWindow_YLow[type_bin][pt1_bin][pt2_bin][range_bin]     = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetYaxis()->GetBinLowEdge(bin_Y_L);
				MassWindow_YHigh[type_bin][pt1_bin][pt2_bin][range_bin]    = h2D_L1L2Mass2D[type_bin][pt1_bin][pt2_bin][0][0][range_bin]->GetYaxis()->GetBinUpEdge(bin_Y_R);
			}
		}
	}

	//output in a .txt file
	//std::string filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_Default.txt";
	std::string filename = "./Default_ReplaceOne_0p1_MB_2024/LL_Default.txt";
	//std::string filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.txt";
	//std::string filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_PiPtVaried.txt";
	//std::string filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_OpenTrkDCA.txt";
	
	std::ofstream out(filename);
    if (!out) {
    	std::cout<<"Can not open the .txt file"<<std::endl;
        return ;
    }

    out << std::setprecision(std::numeric_limits<double>::max_digits10);

    for (int pairType = 1; pairType < 2; ++pairType) {
        for (int ptX = 0; ptX < Pt_Bin; ++ptX) {
            for (int ptY = 0; ptY < Pt_Bin; ++ptY) {
                out << "# PairType_Bin=" << pairType
                    << "\tLi_PtBin=" << ptX
                    << "\tLj_PtBin=" << ptY << '\n';

                out << "Variable";
                for (int range = 0; range < Range_Bin; ++range) {
                    out << "\trange_" << range;
                }
                out << '\n';

                auto writeRow = [&](const char* name, const double* values) {
                    out << name;
                    for (int range = 0; range < Range_Bin; ++range) {
                        out << '\t' << values[range];
                    }
                    out << '\n';
                };

                writeRow("Fit_XMean",        Fit_XMean[pairType][ptX][ptY]);
                writeRow("Fit_XSigma",       Fit_XSigma[pairType][ptX][ptY]);
                writeRow("Fit_YMean",        Fit_YMean[pairType][ptX][ptY]);
                writeRow("Fit_YSigma",       Fit_YSigma[pairType][ptX][ptY]);
                writeRow("Fit_Chi2",         Fit_Chi2[pairType][ptX][ptY]);
                writeRow("Fit_NDF",          Fit_NDF[pairType][ptX][ptY]);
                writeRow("TotalNumber",      TotalNumber[pairType][ptX][ptY]);
                writeRow("SignalNumber",     SignalNumber[pairType][ptX][ptY]);
                writeRow("MassWindow_XLow",  MassWindow_XLow[pairType][ptX][ptY]);
                writeRow("MassWindow_XHigh", MassWindow_XHigh[pairType][ptX][ptY]);
                writeRow("MassWindow_YLow",  MassWindow_YLow[pairType][ptX][ptY]);
                writeRow("MassWindow_YHigh", MassWindow_YHigh[pairType][ptX][ptY]);

                out << '\n';
            }
        }
    }

    out.close();

	



	
}