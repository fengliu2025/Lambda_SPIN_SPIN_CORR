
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




void BkgSubVaried(){

	TFile *fin_SE_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec1_MB_USUS.root","READ");
	TFile *fin_ME_USUS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec1_MB_USUS.root","READ");
	TFile *fin_SE_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/SameEvent_Dec1_MB_USLS.root","READ");
	TFile *fin_ME_USLS = TFile::Open("Default_ReplaceOne_0p1_MB_2024/MixEvent_Dec1_MB_USLS.root","READ");

	std::string OutPut = "../SystUnc/Default_ReplaceOne_0p1_MB_2024/LLbar_BkgSubVaried.root";
	TH1D *h1D_SE_USUS[Range_Bin];
	TH1D *h1D_ME_USUS[Range_Bin];
	TH1D *h1D_SE_USLS[Range_Bin];
	TH1D *h1D_ME_USLS[Range_Bin];

	TH1D *h1D_SE_BkgSub[Range_Bin];
	TH1D *h1D_ME_BkgSub[Range_Bin];
	TH1D *h1D_BkgSub[Range_Bin];
	int type_bin = 0 ;
	int NTrk_bin = 3;




	std::array<double, 5> fractions = ReadSignalFractions("../BkgSubstruction/Default_ReplaceOne_0p1_MB_2024/LLbar_Default.txt");

	for(int i=0; i < Range_Bin;i++){
		h1D_SE_USUS[i] =(TH1D *)fin_SE_USUS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_SE",i,NTrk_bin,type_bin));
		h1D_ME_USUS[i] =(TH1D *)fin_ME_USUS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_ME",i,NTrk_bin,type_bin));
		h1D_SE_USLS[i] =(TH1D *)fin_SE_USLS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_SE",i,NTrk_bin,type_bin));
		h1D_ME_USLS[i] =(TH1D *)fin_ME_USLS->Get(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_ME",i,NTrk_bin,type_bin));

		h1D_SE_USUS[i] ->Rebin(5);
		h1D_ME_USUS[i] ->Rebin(5);
		h1D_SE_USLS[i] ->Rebin(5);
		h1D_ME_USLS[i] ->Rebin(5);

		//std::cout<<h1D_SE_USUS[i]->Integral()<<"/"<<h1D_ME_USUS[i]->Integral()<<std::endl;

		h1D_SE_USUS[i]->Scale(1./h1D_SE_USUS[i] ->Integral() );
		h1D_ME_USUS[i]->Scale(1./h1D_ME_USUS[i] ->Integral() ) ;
		h1D_SE_USLS[i]->Scale(1./h1D_SE_USLS[i] ->Integral() ) ;
		h1D_ME_USLS[i]->Scale(1./h1D_ME_USLS[i] ->Integral() ) ;



		h1D_SE_BkgSub[i] = (TH1D*)h1D_SE_USUS[i]->Clone(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_SE_BkgSub",i,NTrk_bin,type_bin));
		h1D_ME_BkgSub[i] = (TH1D*)h1D_ME_USUS[i]->Clone(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_ME_BkgSub",i,NTrk_bin,type_bin));
		
		h1D_SE_BkgSub[i]->Add(h1D_SE_USLS[i],-(1. - fractions[i]  ) );
		h1D_ME_BkgSub[i]->Add(h1D_ME_USLS[i],-(1. - fractions[i]  ) );

		//std::cout<<h1D_SE_BkgSub[i]->Integral()<<" "<<h1D_ME_BkgSub[i]->Integral()<<" "<<fractions[i]<<std::endl;
		h1D_BkgSub[i] = (TH1D*)h1D_SE_BkgSub[i]->Clone(Form("h1D_cos_theta_star_PairRest_%d_%d_%d_BkgSub",i,NTrk_bin,type_bin) );
		h1D_BkgSub[i]->Divide(h1D_ME_BkgSub[i]);


	}





	TF1 *pol1 = new TF1("plo1","[0]*(1+[1]*x)",-1.0,1.0);


	
	



	std::vector<double> deltaR = {0.25,0.75,1.25,1.75,2.5};

	std::vector<double> C_BkgSub;
	std::vector<double> C_error_BkgSub;


	double alpha = 0.747;
	double alpha_bar = -0.757;

	for(int i=0; i<Range_Bin;i++){
		pol1->SetParameters(1,1);
		h1D_BkgSub[i]->Fit(pol1,"R");
		C_BkgSub.push_back(pol1->GetParameter(1)/(alpha*alpha_bar));
		C_error_BkgSub.push_back(pol1->GetParError(1)/(TMath::Abs(alpha*alpha_bar)));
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


	TLine line;
	line.SetLineColor(kGray + 2);
	line.SetLineStyle(2); 
	line.SetLineWidth(2);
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


