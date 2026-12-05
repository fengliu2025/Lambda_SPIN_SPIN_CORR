#include <TBox.h>
#include <TCanvas.h>
#include <TGraphErrors.h>
#include <TH1F.h>
#include <TLatex.h>
#include <TLegend.h>
#include <TLine.h>
#include <TString.h>
#include <TVirtualPad.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr int Range_Bin = 5;
constexpr double deltaR[Range_Bin] = {0.25, 0.75, 1.25, 1.75, 2.5};
constexpr double boxHalfWidth[Range_Bin] = {0.25, 0.25, 0.25, 0.25, 0.5};
using RangeValues = std::array<double, Range_Bin>;

// Indexed as [pair type][pt1][pt2][range].
using Grid = std::array<std::vector<std::vector<RangeValues>>, 3>;

struct FitTables {
    Grid Fit_XMean, Fit_XSigma, Fit_YMean, Fit_YSigma;
    Grid Fit_Chi2, Fit_NDF, TotalNumber, SignalNumber;
    Grid MassWindow_XLow, MassWindow_XHigh, MassWindow_YLow, MassWindow_YHigh;
};

const std::map<std::string, Grid FitTables::*> columns = {
    {"Fit_XMean", &FitTables::Fit_XMean}, {"Fit_XSigma", &FitTables::Fit_XSigma},
    {"Fit_YMean", &FitTables::Fit_YMean}, {"Fit_YSigma", &FitTables::Fit_YSigma},
    {"Fit_Chi2", &FitTables::Fit_Chi2}, {"Fit_NDF", &FitTables::Fit_NDF},
    {"TotalNumber", &FitTables::TotalNumber}, {"SignalNumber", &FitTables::SignalNumber},
    {"MassWindow_XLow", &FitTables::MassWindow_XLow},
    {"MassWindow_XHigh", &FitTables::MassWindow_XHigh},
    {"MassWindow_YLow", &FitTables::MassWindow_YLow},
    {"MassWindow_YHigh", &FitTables::MassWindow_YHigh}
};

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
            } else if (rows && columns.count(key)) {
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
        for (const auto& column : columns) {
            if (!table.second.count(column.first)) {
                throw std::runtime_error("Missing " + column.first + " in pT bin pair (" +
                    std::to_string(table.first.first) + "," +
                    std::to_string(table.first.second) + ")");
            }
        }
    }
    return tables;
}

std::vector<double> ReadPtEdges(const char* text, int ptBins)
{
    std::string list = text;
    std::replace(list.begin(), list.end(), ',', ' ');
    std::istringstream input(list);
    std::vector<double> edges;
    std::string token;
    while (input >> token) {
        std::size_t used = 0;
        double edge = std::stod(token, &used);
        if (used != token.size() || !std::isfinite(edge) ||
            (!edges.empty() && edge <= edges.back())) {
            throw std::runtime_error("pT edges must be finite and strictly increasing");
        }
        edges.push_back(edge);
    }
    if (!edges.empty() && edges.size() <= static_cast<std::size_t>(ptBins)) {
        throw std::runtime_error("Supply the lower and upper edges of every pT bin used");
    }
    return edges;
}

void DrawPtLabel(int x, int y, const std::vector<double>& edges)
{
    TLatex label;
    label.SetNDC();
    label.SetTextSize(0.048);
    label.DrawLatex(0.18, 0.943, "#Lambda#bar{#Lambda} pair");
    label.SetTextSize(0.039);
    if (edges.empty()) {
        label.DrawLatex(0.18, 0.879, Form("p_{T,X} bin %d, p_{T,Y} bin %d", x, y));
    } else {
        label.DrawLatex(0.18, 0.879, Form("p_{T,X}: %.1f-%.1f, p_{T,Y}: %.1f-%.1f GeV/c",
                       edges[x], edges[x + 1], edges[y], edges[y + 1]));
    }
}

struct Point { int range; double value; double error; };
using PanelPoints = std::array<std::vector<Point>, 2>;

PanelPoints CollectPoints(int plot, const FitTables& data, int x, int y)
{
    PanelPoints points;
    auto add = [&](int series, int range, double value, double error) {
        if (!std::isfinite(value) || !std::isfinite(error) || error < 0) return;
        points[series].push_back({range, value, error});
    };
    auto row = [&](const Grid& grid, int r) { return grid[0][x][y][r]; };
    for (int r = 0; r < Range_Bin; ++r) {
        if (plot == 0) {
            add(0, r, row(data.Fit_XMean, r), row(data.Fit_XSigma, r));
            add(1, r, row(data.Fit_YMean, r), row(data.Fit_YSigma, r));
        } else if (plot == 1) {
            const double ndf = row(data.Fit_NDF, r);
            if (std::isfinite(ndf) && ndf > 0) add(0, r, row(data.Fit_Chi2, r) / ndf, 0);
        } else if (plot == 2) {
            const double total = row(data.TotalNumber, r);
            if (std::isfinite(total) && total > 0) {
                add(0, r, row(data.SignalNumber, r) / total, 0);
            }
        } else {
            const double xLow = row(data.MassWindow_XLow, r);
            const double xHigh = row(data.MassWindow_XHigh, r);
            const double yLow = row(data.MassWindow_YLow, r);
            const double yHigh = row(data.MassWindow_YHigh, r);
            if (xLow < xHigh) add(0, r, (xLow + xHigh) / 2, (xHigh - xLow) / 2);
            if (yLow < yHigh) add(1, r, (yLow + yHigh) / 2, (yHigh - yLow) / 2);
        }
    }

    return points;
}

void DrawPanel(TVirtualPad* pad, int plot, const PanelPoints& points,
               int x, int y, const std::vector<double>& edges,
               double low, double high)
{
    const char* yTitle[] = {"Fitted mass (GeV/c^{2})", "#chi^{2}/NDF",
                           "SignalNumber / TotalNumber", "Mass window (GeV/c^{2})"};
    const int colors[] = {kAzure + 2, kRed + 2};

    pad->cd();
    pad->SetLeftMargin(0.17);
    pad->SetBottomMargin(0.13);
    pad->SetTopMargin(0.164);
    pad->SetRightMargin(0.035);
    pad->SetTicks(1, 1);
    pad->SetFillColor(kWhite);
    const bool empty = points[0].empty() && points[1].empty();
    const double minSpan = (plot == 0 || plot == 3) ? 0.002 : 0.1;
    const double span = std::max(high - low, minSpan);
    auto* frame = pad->DrawFrame(0., low - 0.07 * span, 3., high + 0.07 * span);
    frame->GetXaxis()->SetTitle("#Delta R");
    frame->GetYaxis()->SetTitle(yTitle[plot]);
    frame->GetXaxis()->SetTitleOffset(1.03);
    frame->GetYaxis()->SetTitleOffset(1.35);
    for (auto* axis : {frame->GetXaxis(), frame->GetYaxis()}) {
        axis->SetLabelSize(0.041);
        axis->SetTitleSize(0.046);
        axis->SetNdivisions(505);
    }
    if (plot == 1 || plot == 2) {
        auto* reference = new TLine(0., 1., 3., 1.);
        reference->SetLineColor(kGray + 2);
        reference->SetLineStyle(2);
        reference->SetLineWidth(2);
        reference->SetBit(TObject::kCanDelete);
        reference->Draw();
    }
    DrawPtLabel(x, y, edges);

    if (empty) {
        TLatex note;
        note.SetNDC();
        note.SetTextSize(0.045);
        note.DrawLatex(0.23, 0.55, "No valid points");
        return;
    }

    TLegend* legend = nullptr;
    if (plot == 0 || plot == 3) {
        legend = new TLegend(0.60, 0.918, 0.96, 0.989);
        legend->SetBorderSize(0);
        legend->SetNColumns(2);
        legend->SetTextSize(0.032);
        legend->SetMargin(0.22);
        legend->SetFillStyle(0);
        legend->SetBit(TObject::kCanDelete);
    }
    for (int series = 0; series < 2; ++series) {
        if (points[series].empty()) continue;
        if (plot == 3) {
            TBox* first = nullptr;
            for (const auto& p : points[series]) {
                auto* box = new TBox(deltaR[p.range] - boxHalfWidth[p.range],
                                     p.value - p.error,
                                     deltaR[p.range] + boxHalfWidth[p.range],
                                     p.value + p.error);
                box->SetFillStyle(0);
                box->SetLineColor(colors[series]);
                box->SetLineStyle(series == 0 ? 1 : 2);
                box->SetLineWidth(2);
                box->SetBit(TObject::kCanDelete);
                box->Draw("l");
                if (!first) first = box;
            }
            legend->AddEntry(first, series == 0 ? "X window" : "Y window", "l");
        } else {
            auto* graph = new TGraphErrors();
            graph->SetMarkerStyle(20 + series * 4);
            graph->SetMarkerColor(colors[series]);
            graph->SetMarkerSize(0.85);
            graph->SetLineWidth(2);
            graph->SetLineColor(colors[series]);
            graph->SetBit(TObject::kCanDelete);
            for (const auto& p : points[series]) {
                const int index = graph->GetN();
                graph->SetPoint(index, deltaR[p.range], p.value);
                graph->SetPointError(index, 0., p.error);
            }
            graph->Draw("P SAME");
            if (legend) legend->AddEntry(graph, series == 0 ? "X mean #pm #sigma_{X}"
                                                            : "Y mean #pm #sigma_{Y}", "lep");
        }
    }
    if (legend) legend->Draw();
    pad->RedrawAxis();
}
} // namespace

// ptEdges is a comma-separated list of pT bin edges in GeV/c.
void PlotLLbar(const char* filename = "./Default_ReplaceOne_0p1_MB_2024/LLbar_TopoVaried.txt", const char* ptEdges = "0.5,1.5,5.0")
{
    try {
        const auto tables = ReadTables(filename);
        int Pt_Bin = 0;
        for (const auto& table : tables) {
            Pt_Bin = std::max(Pt_Bin, 1 + std::max(table.first.first, table.first.second));
        }
        const auto edges = ReadPtEdges(ptEdges, Pt_Bin);
        if (edges.empty()) {
            std::cerr << "PlotLLbar: no pT edges supplied; pad labels use pT indices.\n";
        }

        FitTables data;
        RangeValues missing;
        missing.fill(std::numeric_limits<double>::quiet_NaN());
        for (const auto& column : columns) {
            (data.*column.second)[0].assign(Pt_Bin, std::vector<RangeValues>(Pt_Bin, missing));
        }
        for (const auto& table : tables) {
            for (const auto& row : table.second) {
                (data.*columns.at(row.first))[0][table.first.first][table.first.second] = row.second;
            }
        }

        static unsigned run = 0;
        auto* canvas = new TCanvas(Form("LLbar_%u", ++run),
                                   "Lambda-Lambda_bar pair", 1600, 1200);
        canvas->Divide(4, 4, 0.001, 0.001);
        for (int plot = 0; plot < 4; ++plot) {
            std::array<PanelPoints, 4> panels;
            double low = std::numeric_limits<double>::infinity();
            double high = -low;
            int column = 0;
            for (const auto& table : tables) {
                const auto& pt = table.first;
                auto& panel = panels[column++];
                panel = CollectPoints(plot, data, pt.first, pt.second);
                for (const auto& series : panel) {
                    for (const auto& point : series) {
                        low = std::min(low, point.value - point.error);
                        high = std::max(high, point.value + point.error);
                    }
                }
            }
            if (!std::isfinite(low)) {
                low = 0.;
                high = 1.;
            }
            if (plot == 1 || plot == 2) {
                low = std::min(low, 1.);
                high = std::max(high, 1.);
            }
            column = 0;
            for (const auto& table : tables) {
                const auto& pt = table.first;
                DrawPanel(canvas->cd(4 * plot + column + 1), plot, panels[column],
                          pt.first, pt.second, edges, low, high);
                ++column;
            }
        }
        canvas->Modified();
        canvas->Update();
    } catch (const std::exception& e) {
        std::cerr << "PlotLLbar: " << e.what() << '\n';
    }
}
