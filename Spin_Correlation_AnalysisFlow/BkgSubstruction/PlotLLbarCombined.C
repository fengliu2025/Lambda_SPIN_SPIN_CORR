#include <TCanvas.h>
#include <TGraph.h>
#include <TH1F.h>
#include <TLatex.h>
#include <TLine.h>
#include <TString.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace llbar_combined {
constexpr int Range_Bin = 5;
constexpr double deltaR[Range_Bin] = {0.25, 0.75, 1.25, 1.75, 2.5};
using RangeValues = std::array<double, Range_Bin>;
using PtPair = std::pair<int, int>;
using Rows = std::map<std::string, RangeValues>;

int ReadIndex(const std::string& token, const std::string& prefix)
{
    if (token.compare(0, prefix.size(), prefix) != 0) {
        throw std::runtime_error("Expected " + prefix);
    }
    const auto suffix = token.substr(prefix.size());
    std::size_t used = 0;
    const int index = std::stoi(suffix, &used);
    if (used != suffix.size() || index < 0) {
        throw std::runtime_error("Invalid index: " + token);
    }
    return index;
}

std::map<PtPair, Rows> ReadTables(const char* filename)
{
    std::ifstream input(filename);
    if (!input) throw std::runtime_error(std::string("Cannot open ") + filename);

    std::map<PtPair, Rows> tables;
    Rows* rows = nullptr;
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        std::istringstream stream(line);
        std::string key;
        if (!(stream >> key)) continue;

        try {
            if (key == "#") {
                if (!(stream >> key) || key.compare(0, 13, "PairType_Bin=") != 0) {
                    continue;
                }
                rows = nullptr;
                if (ReadIndex(key, "PairType_Bin=") != 0) continue;

                std::string pt1, pt2;
                stream >> pt1 >> pt2;
                PtPair pair{ReadIndex(pt1, "Li_PtBin="), ReadIndex(pt2, "Lj_PtBin=")};
                auto inserted = tables.emplace(pair, Rows{});
                if (!inserted.second) throw std::runtime_error("Duplicate pT table");
                rows = &inserted.first->second;
            } else if (rows && key == "Variable") {
                for (int r = 0; r < Range_Bin; ++r) {
                    std::string field;
                    stream >> field;
                    if (field != "range_" + std::to_string(r)) {
                        throw std::runtime_error("Expected columns range_0 through range_4");
                    }
                }
                if (stream >> key) throw std::runtime_error("Too many range columns");
            } else if (rows && (key == "SignalNumber" || key == "TotalNumber")) {
                RangeValues values;
                for (double& value : values) {
                    std::string token;
                    if (!(stream >> token)) throw std::runtime_error("Too few values for " + key);
                    std::size_t used = 0;
                    value = std::stod(token, &used);
                    if (used != token.size()) throw std::runtime_error("Invalid number: " + token);
                }
                std::string extra;
                if (stream >> extra) throw std::runtime_error("Too many values for " + key);
                if (!rows->emplace(key, values).second) {
                    throw std::runtime_error("Duplicate variable: " + key);
                }
            }
        } catch (const std::exception& e) {
            throw std::runtime_error("Line " + std::to_string(lineNumber) + ": " + e.what());
        }
    }
    if (input.bad()) throw std::runtime_error("Error reading input file");
    if (tables.size() != 4) {
        throw std::runtime_error("Expected four PairType_Bin=0 tables, found " +
                                 std::to_string(tables.size()));
    }
    for (const auto& table : tables) {
        if (!table.second.count("SignalNumber") || !table.second.count("TotalNumber")) {
            throw std::runtime_error("A pT table is missing SignalNumber or TotalNumber");
        }
    }
    for (int x = 0; x < 2; ++x) {
        for (int y = 0; y < 2; ++y) {
            if (!tables.count({x, y})) {
                throw std::runtime_error("Expected pT bin pairs (0,0), (0,1), (1,0), (1,1)");
            }
        }
    }
    return tables;
}
} // namespace llbar_combined

void PlotLLbarCombined(const char* filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.txt")
{
    try {
        const auto tables = llbar_combined::ReadTables(filename);
        TGraph fraction;
        double low = 1.;
        double high = 1.;
        std::cout << "DeltaR\tSumSignal\tSumTotal\tSignal/Total\n";
        for (int r = 0; r < llbar_combined::Range_Bin; ++r) {
            double signal = 0.;
            double total = 0.;
            for (const auto& table : tables) {
                signal += table.second.at("SignalNumber")[r];
                total += table.second.at("TotalNumber")[r];
            }
            const double ratio = total > 0. ? signal / total : 0.;
            if (!std::isfinite(signal) || !std::isfinite(total) ||
                total <= 0. || !std::isfinite(ratio)) {
                std::cerr << "Skipping DeltaR=" << llbar_combined::deltaR[r]
                          << ": invalid count or nonpositive total.\n";
                continue;
            }
            fraction.SetPoint(fraction.GetN(), llbar_combined::deltaR[r], ratio);
            low = std::min(low, ratio);
            high = std::max(high, ratio);
            std::cout << llbar_combined::deltaR[r] << '\t' << signal << '\t'
                      << total << '\t' << ratio << '\n';
        }

        if (fraction.GetN() == 0) {
            throw std::runtime_error("No Delta R bins have a valid ratio");
        }

        static unsigned run = 0;
        auto* canvas = new TCanvas(Form("LLbarCombined_%u", ++run),
                                   "Combined Lambda-Lambda_bar signal fraction", 820, 570);
        canvas->SetFillColor(kWhite);
        canvas->SetMargin(0.13, 0.04, 0.13, 0.17);
        canvas->SetTicks(1, 1);
        const double padding = 0.10 * std::max(high - low, 0.10);
        auto* frame = canvas->DrawFrame(0., low - padding, 3., high + padding);
        frame->GetXaxis()->SetTitle("#Delta R");
        frame->GetYaxis()->SetTitle("Signal / Total");
        frame->GetYaxis()->SetTitleOffset(1.35);
        frame->GetXaxis()->SetNdivisions(506);

        TLine reference;
        reference.SetLineColor(kGray + 2);
        reference.SetLineStyle(2);
        reference.SetLineWidth(2);
        reference.DrawLine(0., 1., 3., 1.);

        fraction.SetMarkerStyle(20);
        fraction.SetMarkerColor(kAzure + 2);
        fraction.SetMarkerSize(1.25);
        fraction.DrawClone("P SAME");

        TLatex label;
        label.SetNDC();
        label.SetTextSize(0.045);
        label.DrawLatex(0.14, 0.943, "#Lambda#bar{#Lambda} pair");
        label.SetTextSize(0.037);
        label.DrawLatex(0.14, 0.881, "0.5 < p_{T} < 5.0 GeV/c (both candidates)");
        canvas->RedrawAxis();
        canvas->Modified();
        canvas->Update();
    } catch (const std::exception& e) {
        std::cerr << "PlotLLbarCombined: " << e.what() << '\n';
    }
}
