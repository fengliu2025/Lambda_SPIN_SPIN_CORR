#include "constants.h"


#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>

std::array<double, 5> ReadSignalFractions(const std::string& filename);



void plot(){


	
	
	
	
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USUS_OpenTrkDCA.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USUS_OpenTrkDCA.root","READ");
	//std::array<double, 5> fractions = ReadSignalFractions("../BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_OpenTrkDCA.txt");

	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USUS_TrkDCA0p5.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USUS_TrkDCA0p5.root","READ");
	/*
	TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USUS_PiPtVaried.root","READ");
	TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USUS_PiPtVaried.root","READ");
	TFile *fin_SE_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USLS_PiPtVaried.root","READ");
	TFile *fin_ME_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USLS_PiPtVaried.root","READ");
	std::array<double, 5> fractions = ReadSignalFractions("../BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_PiPtVaried.txt");
	*/
	
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec1_MB_USUS.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec1_MB_USUS.root","READ");
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p05_MB_2024/SameEvent_Dec11_MB_USUS_Default.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p05_MB_2024/MixEvent_Dec11_MB_USUS_Default.root","READ");
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p03_MB_2024/SameEvent_Dec11_MB_USUS_Default_MustMatch.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p03_MB_2024/MixEvent_Dec11_MB_USUS_Default_MustMatch.root","READ");
	
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p03_MB_2024/SameEvent_Dec11_MB_USUS_CorrContri.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p03_MB_2024/MixEvent_Dec11_MB_USUS_CorrContri.root","READ");
	//TFile *fin_SE_USUS = TFile::Open("Default_ReplaceBoth_0p1_MB_2024/SameEvent_Dec11_MB_USUS_Default.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("Default_ReplaceBoth_0p1_MB_2024/MixEvent_Dec11_MB_USUS_Default.root","READ");

	//TFile *fin_SE_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/SameEvent_Dec12_MB_USUS_Default_CorrContr.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/MixEvent_Dec12_MB_USUS_Default_CorrContr.root","READ");

	//TFile *fin_SE_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/SameEvent_Dec12_HM_USUS_Default_CorrContr.root","READ");
	//TFile *fin_ME_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/MixEvent_Dec12_HM_USUS_Default_CorrContr.root","READ");

	TFile *fin_SE_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/SameEvent_Dec12_MB_USUS_Default_CorrContr.root","READ");
	TFile *fin_ME_USUS = TFile::Open("2026Dec12/Default_0p1_ReplaceOne_2024/MixEvent_Dec12_MB_USUS_Default_CorrContr.root","READ");


	TFile *fin_SE_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec1_MB_USLS.root","READ");
	TFile *fin_ME_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec1_MB_USLS.root","READ");
	std::string OutPut = "../SystUnc/Default_ReplaceOne_0p1_MB_2024/LLbar_Default.root";
	std::array<double, 5> fractions = ReadSignalFractions("../BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_Default.txt");
	
	/*
	TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USUS_TopoVaried.root","READ");
	TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USUS_TopoVaried.root","READ");
	TFile *fin_SE_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec7_MB_USLS_TopoVaried.root","READ");
	TFile *fin_ME_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec7_MB_USLS_TopoVaried.root","READ");
	std::string OutPut = "../SystUnc/Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.root";
	std::array<double, 5> fractions = ReadSignalFractions("../BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.txt");
	*/
	
	TH1D *h1D_SE_USUS[Range_Bin];
	TH1D *h1D_ME_USUS[Range_Bin];
	TH1D *h1D_SE_USLS[Range_Bin];
	TH1D *h1D_ME_USLS[Range_Bin];

	TH1D *h1D_USUS[Range_Bin];
	TH1D *h1D_USLS[Range_Bin];

	int type_bin = 0 ;
	int NTrk_bin = 3;


	for(int i=0; i < Range_Bin;i++){
		h1D_SE_USUS[i] =(TH1D *)fin_SE_USUS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_SE",i,NTrk_bin,type_bin));
		h1D_ME_USUS[i] =(TH1D *)fin_ME_USUS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_ME",i,NTrk_bin,type_bin));
		h1D_SE_USLS[i] =(TH1D *)fin_SE_USLS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_SE",i,NTrk_bin,type_bin));
		h1D_ME_USLS[i] =(TH1D *)fin_ME_USLS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_ME",i,NTrk_bin,type_bin));

		h1D_SE_USUS[i] ->Rebin(5);
		h1D_ME_USUS[i] ->Rebin(5);
		h1D_SE_USLS[i] ->Rebin(5);
		h1D_ME_USLS[i] ->Rebin(5);
		std::cout<<h1D_SE_USUS[i]->Integral()<<"/"<<h1D_ME_USUS[i]->Integral()<<std::endl;
		//std::cout<<h1D_SE_USUS[i]->GetEntries()<<"/"<<h1D_ME_USUS[i]->GetEntries()<<std::endl;
		h1D_USUS[i] = (TH1D*)h1D_SE_USUS[i]->Clone(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_USUS",i,NTrk_bin,type_bin));
		h1D_USLS[i] = (TH1D*)h1D_SE_USLS[i]->Clone(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_USLS",i,NTrk_bin,type_bin));
		h1D_USUS[i]->Divide(h1D_ME_USUS[i]);
		h1D_USLS[i]->Divide(h1D_ME_USLS[i]);

	}


	TF1 *pol1 = new TF1("plo1","[0]*(1+[1]*x)",-1.0,1.0);

	std::vector<double> deltaR = {0.25,0.75,1.25,1.75,2.5};

	std::vector<double> C_USUS;
	std::vector<double> C_error_USUS;

	std::vector<double> C_USLS;
	std::vector<double> C_error_USLS;


	double alpha = 0.747;
	double alpha_bar = -0.757;


	for(int i=0; i<Range_Bin;i++){
		pol1->SetParameters(1,1);
		h1D_USUS[i]->Fit(pol1,"R");
		C_USUS.push_back(pol1->GetParameter(1)/(alpha*alpha_bar));
		C_error_USUS.push_back(pol1->GetParError(1)/(TMath::Abs(alpha*alpha_bar)));
	}

	for(int i=0; i<Range_Bin;i++){
		pol1->SetParameters(1,1);
		h1D_USLS[i]->Fit(pol1,"R");
		C_USLS.push_back(pol1->GetParameter(1)/(alpha*alpha_bar));
		C_error_USLS.push_back(pol1->GetParError(1)/(TMath::Abs(alpha*alpha_bar)));
	}

	TGraphErrors *gr_USUS = new TGraphErrors(deltaR.size(),deltaR.data(),C_USUS.data(),0,C_error_USUS.data());
	TGraphErrors *gr_USLS = new TGraphErrors(deltaR.size(),deltaR.data(),C_USLS.data(),0,C_error_USLS.data());
	

	TLine line;
	line.SetLineColor(kGray + 2);
	line.SetLineStyle(2); 
	line.SetLineWidth(2);
	
	TCanvas *c = new TCanvas("c1","c1",800,1200);
	c->Divide(1,3);
	for (int i = 1; i <= 3; ++i) {
   		 auto* pad = c->cd(i);     
    	pad->SetFrameLineWidth(3);
    	pad->SetTopMargin(0.05);
    	pad->SetRightMargin(0.05);
    	
	}
	c->cd(1);
	gr_USUS->SetMarkerSize(1.5);
	gr_USUS->SetMarkerStyle(24);
	gr_USUS->SetMarkerColor(kRed);
	gr_USUS->SetLineColor(kRed);
	gr_USUS->SetLineWidth(2);
	gr_USUS->SetTitle("");
	gr_USUS->GetXaxis()->SetTitle("#Delta R");
	gr_USUS->GetXaxis()->CenterTitle();
	gr_USUS->GetXaxis()->SetTitleOffset(0.70);
	gr_USUS->GetXaxis()->SetTitleSize(0.05);
	gr_USUS->GetYaxis()->SetTitle("P_{#Lambda_{1},#Lambda_{2}}");
	gr_USUS->GetYaxis()->CenterTitle();
	gr_USUS->GetYaxis()->SetTitleOffset(0.40);
	gr_USUS->GetYaxis()->SetTitleSize(0.09);
	gr_USUS->GetYaxis()->SetRangeUser(-0.05,0.15);
	gr_USUS->Draw("AP");
	line.DrawLine(0, 0.0,2.7, 0.0);
	

	auto* legend1 = new TLegend(0.70, 0.74, 0.88, 0.88);
	legend1->SetBorderSize(0);
	legend1->AddEntry(gr_USUS, "US-US", "lep");
	legend1->Draw();


	
	c->cd(2);
	gr_USLS->SetMarkerSize(1);
	gr_USLS->SetMarkerStyle(24);
	gr_USLS->SetMarkerColor(kBlack);
	gr_USLS->SetLineColor(kBlack);
	gr_USLS->SetLineWidth(1);
	gr_USLS->SetTitle("");
	gr_USLS->GetXaxis()->SetTitle("#Delta R");
	gr_USLS->GetXaxis()->CenterTitle();
	gr_USLS->GetXaxis()->SetTitleOffset(0.70);
	gr_USLS->GetXaxis()->SetTitleSize(0.05);
	gr_USLS->GetYaxis()->SetTitle("P_{#Lambda_{1},#Lambda_{2}}");
	gr_USLS->GetYaxis()->CenterTitle();
	gr_USLS->GetYaxis()->SetTitleOffset(0.40);
	gr_USLS->GetYaxis()->SetTitleSize(0.09);
	gr_USLS->Draw("AP");
	line.DrawLine(0, 0.0,2.7, 0.0);
	TF1 *pol0 = new TF1("plo2","[0]",0.,2.7);

	TFitResultPtr fit = gr_USLS->Fit(pol0, "RSN");

	if (int(fit) == 0) {
	    double x[] = {0.0, 2.7};
	    double y[] = {pol0->Eval(x[0]), pol0->Eval(x[1])};
	    double ey[2] = {};

	    fit->GetConfidenceIntervals(2, 1, 1, x, ey, 0.6827);

	    auto* band = new TGraphErrors(2, x, y, nullptr, ey);
	    band->SetFillColorAlpha(kGray+2, 0.20);
	    band->Draw("3 SAME");
	    pol0->Draw("SAME");
	}

	auto* legend2 = new TLegend(0.70, 0.74, 0.88, 0.88);
	legend2->SetBorderSize(0);
	legend2->AddEntry(gr_USLS, "US-LS", "lep");
	legend2->AddEntry(pol0, "const. fit", "lep");
	legend2->Draw();


	c->cd(3);
	
	TGraphErrors *SignalFraction = new TGraphErrors(deltaR.size(),deltaR.data(),fractions.data(),0,0);
	SignalFraction->SetMarkerSize(1);
	SignalFraction->SetMarkerStyle(20);
	SignalFraction->SetMarkerColor(kBlack);
	SignalFraction->SetLineColor(kBlack);
	SignalFraction->SetLineWidth(1);
	SignalFraction->SetTitle("");
	SignalFraction->GetXaxis()->SetTitle("#Delta R");
	SignalFraction->GetXaxis()->CenterTitle();
	SignalFraction->GetXaxis()->SetTitleOffset(0.70);
	SignalFraction->GetXaxis()->SetTitleSize(0.05);
	SignalFraction->GetYaxis()->SetTitle("N_{Sig.}/N_{Tot.}");
	SignalFraction->GetYaxis()->CenterTitle();
	SignalFraction->GetYaxis()->SetTitleOffset(0.70);
	SignalFraction->GetYaxis()->SetTitleSize(0.05);
	SignalFraction->GetYaxis()->SetRangeUser(0.88,1.01);
	SignalFraction->Draw("AP");

	//**************************************

	std::vector<double> C_BkgSub;
	std::vector<double> C_error_BkgSub;
	for(int i=0;i<Range_Bin;i++){
		C_BkgSub.push_back( (C_USUS[i]-(1. - fractions[i])*C_USLS[i])/fractions[i] );
		double tmp1 = C_error_USUS[i]/fractions[i];
		double tmp2 = C_error_USLS[i]* (1- fractions[i])*fractions[i];
		C_error_BkgSub.push_back( TMath::Sqrt(tmp1*tmp1 + tmp2 *tmp2)  );
		std::cout<< C_BkgSub[i] <<"+/-"<<C_error_BkgSub[i]<<std::endl;
	}

	TGraphErrors *gr_BkgSub = new TGraphErrors(deltaR.size(),deltaR.data(),C_BkgSub.data(),0,C_error_BkgSub.data());
	TCanvas *c2 = new TCanvas("c2","c2",1200,600);
    c2->SetFrameLineWidth(3);
    c2->SetTopMargin(0.05);
    c2->SetRightMargin(0.05);
    gr_BkgSub->SetMarkerSize(1.5);
	gr_BkgSub->SetMarkerStyle(20);
	gr_BkgSub->SetMarkerColor(kRed);
	gr_BkgSub->SetLineColor(kRed);
	gr_BkgSub->SetLineWidth(2);
	gr_BkgSub->SetTitle("");
	gr_BkgSub->GetXaxis()->SetTitle("#Delta R");
	gr_BkgSub->GetXaxis()->CenterTitle();
	gr_BkgSub->GetXaxis()->SetTitleOffset(0.75);
	gr_BkgSub->GetXaxis()->SetTitleSize(0.06);
	gr_BkgSub->GetYaxis()->SetTitle("P_{#Lambda_{1},#Lambda_{2}}");
	gr_BkgSub->GetYaxis()->CenterTitle();
	gr_BkgSub->GetYaxis()->SetTitleOffset(0.75);
	gr_BkgSub->GetYaxis()->SetTitleSize(0.06);
	gr_BkgSub->GetYaxis()->SetRangeUser(-0.05,0.15);
	gr_BkgSub->Draw("AP");
	//gr_BkgSub->Fit(pol0);
	line.DrawLine(0, 0.0,2.7, 0.0);
	
    auto* legendc2 = new TLegend(0.70, 0.74, 0.88, 0.88);
	legendc2->SetBorderSize(0);
	legendc2->AddEntry(gr_BkgSub, "Bkg. Sub.", "lep");
	legendc2->Draw();
	

	fin_SE_USUS ->Close();
	fin_ME_USUS ->Close();
	fin_SE_USLS ->Close();
	fin_ME_USLS ->Close();
	TFile *fout=TFile::Open(OutPut.c_str(),"RECREATE");
	gr_BkgSub->Write();
	fout->Close();




}





std::array<double, 5> ReadSignalFractions(
    const std::string& filename)
{
    constexpr int nRange = 5;
    const double nan = std::numeric_limits<double>::quiet_NaN();

    std::array<double, nRange> fraction;
    fraction.fill(nan);

    std::ifstream in(filename);
    if (!in) return fraction;

    // 每一行存同一组 pT 下的 5 个 Delta R bin。
    double signal[4][nRange];
    double total[4][nRange];
    for (auto& row : signal)
        for (double& value : row) value = nan;
    for (auto& row : total)
        for (double& value : row) value = nan;

    int ptPair = -1;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream row(line);
        std::string name;
        if (!(row >> name)) continue;

        if (name == "#") {
            int type, pt1, pt2;
            ptPair = -1;
            if (std::sscanf(line.c_str(),
                            " # PairType_Bin=%d Li_PtBin=%d Lj_PtBin=%d",
                            &type, &pt1, &pt2) == 3 &&
                type == 0 && pt1 >= 0 && pt1 < 2 && pt2 >= 0 && pt2 < 2) {
                ptPair = 2 * pt1 + pt2;
            }
            continue;
        }

        if (ptPair < 0 || (name != "SignalNumber" && name != "TotalNumber"))
            continue;

        auto& values = (name == "SignalNumber") ? signal[ptPair] : total[ptPair];
        std::string token;
        for (double& value : values) {
            if (!(row >> token)) break;
            char* end = nullptr;
            const double number = std::strtod(token.c_str(), &end);
            value = (*end == '\0' && std::isfinite(number)) ? number : nan;
        }
    }

    if (in.bad()) return fraction;

    for (int r = 0; r < nRange; ++r) {
        double sumSignal = 0.0;
        double sumTotal = 0.0;
        for (int pt = 0; pt < 4; ++pt) {
            sumSignal += signal[pt][r];
            sumTotal  += total[pt][r];
        }

        if (std::isfinite(sumSignal) && std::isfinite(sumTotal) && sumTotal > 0.0) {
            const double ratio = sumSignal / sumTotal;
            if (std::isfinite(ratio)) fraction[r] = ratio;
        }
    }

    return fraction;
}



