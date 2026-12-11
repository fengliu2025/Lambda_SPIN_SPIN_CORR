#include "constants.h"

void plot(){

	TFile *fin_Default 		= TFile::Open("./Default_ReplaceOne_0p1_MB_2024/LLbar_Default.root");
	TFile *fin_TopoVaried 	= TFile::Open("./Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.root");
	TFile *fin_PiPtVaried 	= TFile::Open("./Default_ReplaceOne_0p1_MB_2024/LLbar_PiPtVaried.root");
	TFile *fin_BkgSubVaried = TFile::Open("./Default_ReplaceOne_0p1_MB_2024/LLbar_BkgSubVaried.root");

	TGraphErrors *gr_Default 		= (TGraphErrors*) fin_Default		->Get("Graph");
	TGraphErrors *gr_TopoVaried 	= (TGraphErrors*) fin_TopoVaried	->Get("Graph");
	TGraphErrors *gr_PiPtVaried 	= (TGraphErrors*) fin_PiPtVaried	->Get("Graph");
	TGraphErrors *gr_BkgSubVaried 	= (TGraphErrors*) fin_BkgSubVaried	->Get("Graph");
	double* DeltaR = gr_Default->GetX();
	double* C_Default = gr_Default->GetY();
	double* C_error_Default = gr_Default->GetEY();

	double* C_TopoVaried = gr_TopoVaried->GetY();
	double* C_error_TopoVaried = gr_TopoVaried->GetEY();

	double* C_PiPtVaried = gr_PiPtVaried->GetY();
	double* C_error_PiPtVaried = gr_PiPtVaried->GetEY();

	double* C_BkgSubVaried  = gr_BkgSubVaried ->GetY();
	double* C_error_BkgSubVaried  = gr_BkgSubVaried ->GetEY();


	double SystUnc_TopoVaried[Range_Bin];
	double SystUnc_PiPtVaried[Range_Bin];
	double SystUnc_BkgSubVaried[Range_Bin];
	double SystUnc_ME[Range_Bin];
	double SystUnc_alpha[Range_Bin];
	double SystUnc_Total[Range_Bin];


	for(int i =0 ;i < Range_Bin;i++){\
		double diff = TMath::Abs(C_Default[i] - C_TopoVaried[i] ); 
		double diff_error = TMath::Sqrt( TMath::Abs(C_error_Default[i]*C_error_Default[i]-C_error_TopoVaried[i]*C_error_TopoVaried[i]) );
		SystUnc_TopoVaried[i] = (diff > diff_error) ? (diff - diff_error) : 0.;
		//SystUnc_TopoVaried[i] = (diff > diff_error) ? TMath::Sqrt(diff*diff - diff_error*diff_error) : 0.;
		//std::cout<< SystUnc_TopoVaried[i]/ C_Default[i]<<" ";
	}
	//std::cout<<std::endl;

	for(int i =0 ;i < Range_Bin;i++){\
		double diff = TMath::Abs(C_Default[i] - C_PiPtVaried[i] ); 
		double diff_error = TMath::Sqrt( TMath::Abs(C_error_Default[i]*C_error_Default[i]-C_error_PiPtVaried[i]*C_error_PiPtVaried[i]) );
		SystUnc_PiPtVaried[i] = (diff > diff_error) ? (diff - diff_error) : 0.;
		//SystUnc_PiPtVaried[i] = (diff > diff_error) ? TMath::Sqrt(diff*diff - diff_error*diff_error) : 0.;
		//std::cout<< SystUnc_PiPtVaried[i]/ C_Default[i]<<" ";
	}

	//std::cout<<std::endl;

	for(int i =0 ;i < Range_Bin;i++){\
		double diff = TMath::Abs(C_Default[i] - C_BkgSubVaried[i] ); 
		double diff_error = TMath::Sqrt( TMath::Abs(C_error_Default[i]*C_error_Default[i]-C_error_BkgSubVaried[i]*C_error_BkgSubVaried[i]) );
		SystUnc_BkgSubVaried[i] = (diff > diff_error) ? (diff - diff_error) : 0.;
		//SystUnc_BkgSubVaried[i] = (diff > diff_error) ? TMath::Sqrt(diff*diff - diff_error*diff_error) : 0.;
		//std::cout<< SystUnc_BkgSubVaried[i]/ C_Default[i]<<" ";
	}

	//std::cout<<std::endl;
	for(int i =0 ;i < Range_Bin;i++){
		SystUnc_ME[i] = .01;
	}

	double RelativeSystUnc_alpha = TMath::Sqrt( (0.009/0.747)*(0.009/0.747) + (-0.004/0.747)*(-0.004/0.747)  ); 
	for(int i =0 ;i < Range_Bin;i++){
		SystUnc_alpha[i] = RelativeSystUnc_alpha * C_Default[i];
	}

	for(int i =0 ;i < Range_Bin;i++){
		SystUnc_Total[i] = TMath::Sqrt(SystUnc_TopoVaried[i]*SystUnc_TopoVaried[i] 
									 + SystUnc_PiPtVaried[i]*SystUnc_PiPtVaried[i] 
									 + SystUnc_BkgSubVaried[i] * SystUnc_BkgSubVaried[i] 
									 + SystUnc_ME[i] * SystUnc_ME[i] 
									 + SystUnc_alpha[i] * SystUnc_alpha[i] );
	}	






	TGraphErrors *gr_Syst = new TGraphErrors(gr_Default->GetN());

	for (int i = 0; i < gr_Default->GetN(); ++i) {
    	const double x = gr_Default->GetX()[i];
    	const double y = gr_Default->GetY()[i];

    	gr_Syst->SetPoint(i, x, y);
    	gr_Syst->SetPointError(i, 0.05, SystUnc_Total[i]);
	}

	TF1 *pol0 = new TF1("plo2","[0]*exp(-[1]*x)",0.,2.7);
	gr_Default->Fit(pol0);
	gr_Syst->SetFillColorAlpha(kRed, 0.25);
	gr_Syst->SetLineColor(kRed);

	TCanvas *c2 = new TCanvas("c2","c2",1200,600);
    c2->SetFrameLineWidth(3);
    c2->SetTopMargin(0.05);
    c2->SetRightMargin(0.05);



	gr_Default->Draw("AP");   
	gr_Syst->Draw("2 SAME"); 
	gr_Default->Draw("P SAME"); 


	TLine line;
	line.SetLineColor(kGray + 2);
	line.SetLineStyle(2); 
	line.SetLineWidth(2);
	line.DrawLine(0, 0.0,2.7, 0.0);
	
    TLegend* legendc2 = new TLegend(0.70, 0.74, 0.88, 0.88);
	legendc2->SetBorderSize(0);
	legendc2->AddEntry(gr_Default, "Bkg. Sub.", "lep");
	legendc2->Draw();

	TLatex text;
	text.SetNDC();          
	text.SetTextSize(0.04);

	text.DrawLatex(0.23, 0.86, "STAR p+p, Run24 #sqrt{s} = 200 GeV");
	text.DrawLatex(0.23, 0.80, "Mini-Bias");
	text.DrawLatex(0.23, 0.74, "Abs. #sigma_{ME}^{syst} is set be 1%");
	c2->SaveAs("./Default_ReplaceOne_0p1_MB_2024/LLbar.pdf");
	std::cout<<gr_Default->GetY()[0]<<"+/-"<<gr_Default->GetEY()[0]<<"+/-"<<gr_Syst->GetEY()[0]<<std::endl;

}