#include<iostream>
#include<TH1D.h>
#include<TNtuple.h>
#include<TFile.h>
#include<TCanvas.h>
#include<TGraphErrors.h>
#include<vector>
#include<TLine.h>
#include "TGraphSmooth.h"
#include<fstream>
#include<TPaveClass.h>
#include<TPaveText.h>
#include<TPad.h>
#include <TVirtualPad.h>
#include<TAxis.h>
#include<TStyle.h>
#include<TLatex.h>

using namespace std;

const double delta_y = 5;

struct Particle
{
    Float_t e;
    Float_t px;
    Float_t py;
    Float_t pz;

    Float_t pT;
    Float_t y;
    Float_t sigma_tot;
};

vector<Particle> Get_Data(TNtuple* ntuple)
{
    Float_t e, px, py, pz, pT, y, sigma_tot;
    vector<Particle> data_vec;
    ntuple->SetBranchAddress("pT",&pT);
    ntuple->SetBranchAddress("E",&e);
    ntuple->SetBranchAddress("px",&px);
    ntuple->SetBranchAddress("py",&py);
    ntuple->SetBranchAddress("pz",&pz);
    ntuple->SetBranchAddress("y",&y);
    ntuple->SetBranchAddress("total_cross",&sigma_tot);
    for (int i = 0; i < ntuple->GetEntries(); i++)
    {
        ntuple->GetEntry(i);
        data_vec.push_back({e, px, py, pz, pT, y, sigma_tot}); 
    }

    return data_vec;
}

TH1D* create_hist(vector<Particle> vec, string name)
{
    TH1D* hist = new TH1D(name.c_str(), name.c_str(), 10, 1, 10);
    double sigma_tot = 0;
    int n = 0;
    for (int i = 0; i < vec.size(); ++i)
    {
        if(abs(vec[i].y) < delta_y)
        {
            hist->Fill(vec[i].pT);
            sigma_tot += vec[i].sigma_tot;
            n++;
        }
    }
    
    /*
    cout << "=== Raw counts for " << name << " ===" << endl;
    for (int i = 1; i <= hist->GetNbinsX(); ++i) {
        cout << "Bin " << i << " [" << hist->GetBinLowEdge(i) << "-" << hist->GetBinLowEdge(i+1) 
             << "]: " << hist->GetBinContent(i) << " entries" << endl;
    }
    */
    

    sigma_tot /= n;
    cout << name + ": sigma_tot = "<< sigma_tot << endl;
    hist->Scale(sigma_tot / vec.size() /(2 * delta_y)/ hist->GetBinWidth(1));
    hist->Scale(1.0 / 2 / 3.14159);
    hist->Scale(1.0 / 2.0);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) 
    {
        double binContent = hist->GetBinContent(i);
        double binCenter = hist->GetBinCenter(i);
        double binError = hist->GetBinError(i);
        hist->SetBinContent(i, binContent / binCenter);
        hist->SetBinError(i, binError / binCenter);  
    }

    return hist;
}


void Draw_spectrum(TH1D* hist, bool isExp, int e_cm, string type_particle, string type_hist, double y_min, double y_max, double x_min, double x_max,string label)
{
    int n = hist->GetNbinsX();
    vector<double> x(n), y_center(n), y_up(n), y_down(n);
    
    for (int i = 1; i <= n; ++i) {

        x[i-1] = hist->GetBinCenter(i);
        double content = hist->GetBinContent(i);

        double error = hist->GetBinError(i);
        y_center[i-1] = content;
        y_up[i-1] = content + 0.5*abs(error);
        y_down[i-1] = content - 0.5*abs(error);
    }
    
    vector<double> x_fill, y_fill;
    for (int i = 0; i < n; ++i) {
        x_fill.push_back(x[i]);
        y_fill.push_back(y_up[i]);
    }
    for (int i = n-1; i >= 0; --i) {
        x_fill.push_back(x[i]);
        y_fill.push_back(y_down[i]);
    }


    TGraph* gr_fill = new TGraph(x_fill.size(), x_fill.data(), y_fill.data());
    gr_fill->SetFillColorAlpha(kBlue, 0.1);   
    gr_fill->SetFillStyle(3001);
    
    TGraph* gr_center = new TGraph(n, x.data(), y_center.data());
    gr_center->SetLineColor(kRed);
    gr_center->SetLineWidth(4);
    
    TGraph* gr_up = new TGraph(n, x.data(), y_up.data());
    TGraph* gr_down = new TGraph(n, x.data(), y_down.data());
    gr_up->SetLineColor(kRed);
    gr_up->SetLineWidth(3);
    gr_up->SetLineStyle(2);
    gr_down->SetLineColor(kRed);
    gr_down->SetLineWidth(3);
    gr_down->SetLineStyle(2);
    gr_fill->SetTitle(0);
    gr_fill->GetYaxis()->SetRangeUser(y_min, y_max);
    gr_fill->GetXaxis()->SetRangeUser(x_min, x_max);

    TH1F *frame = gPad->DrawFrame(x_min, y_min, x_max, y_max);
    frame->GetYaxis()->SetNdivisions(505);   // реже числовые значения на оси Y

    // Убираем наложение цифр в начале координат
    frame->GetYaxis()->SetLabelOffset(0.02);  // отодвигает метки оси Y влево
    frame->GetXaxis()->SetLabelOffset(0.02);  // опускает метки оси X вниз

    gr_fill->Draw("F Same");   
    //hist->Draw("Same E");
    if(isExp)
    {
        ifstream file_exp_data("file_exp_data_" + type_particle + "_" + to_string(e_cm) +"_" + type_hist + ".txt");
        vector<double> pT;
        vector<double> pT_1;
        vector<double> pT_2;
        vector<double> pT_3;
        vector<double> data;
        vector<double> data_1;
        vector<double> data_2;
        vector<double> data_3;
        vector<double> err_pT;
        vector<double> err_pT_1;
        vector<double> err_pT_2;
        vector<double> err_pT_3;
        vector<double> err_data;
        vector<double> err_data_1;
        vector<double> err_data_2;
        vector<double> err_data_3;
        

        if (file_exp_data.is_open())
        {
            double x, y, err_x, err_y;
            int type_data;
            if((e_cm == 200) && (type_particle == "PI0"))
            {
                while (file_exp_data >> x >> y >> err_x >> err_y >> type_data)
                {   
                    if(type_data == 1)
                    {
                        pT_1.push_back(x);
                        data_1.push_back(y);
                        err_pT_1.push_back(err_x);
                        err_data_1.push_back(err_y);
                    }
                    if(type_data == 2)
                    {
                        pT_2.push_back(x);
                        data_2.push_back(y);
                        err_pT_2.push_back(err_x);
                        err_data_2.push_back(err_y);
                    }
                    if(type_data == 3)
                    {
                        pT_3.push_back(x);
                        data_3.push_back(y);
                        err_pT_3.push_back(err_x);
                        err_data_3.push_back(err_y);
                    }
                }
            }
            else 
                while (file_exp_data >> x >> y >> err_x >> err_y)
                {
                    pT.push_back(x);
                    data.push_back(y);
                    err_pT.push_back(err_x);
                    err_data.push_back(err_y);
                }


        } 
        else
        {
            cout << "Warning: experimental data file not found!" << endl;
        }
        if((e_cm == 200) && (type_particle == "PI0"))
        {
            TGraphErrors* exp_data_graph_1 = new TGraphErrors(pT_1.size(), pT_1.data(), data_1.data(),err_pT_1.data(), err_data_1.data());
            TGraphErrors* exp_data_graph_2 = new TGraphErrors(pT_2.size(), pT_2.data(), data_2.data(),err_pT_2.data(), err_data_2.data());
            TGraphErrors* exp_data_graph_3 = new TGraphErrors(pT_3.size(), pT_3.data(), data_3.data(),err_pT_3.data(), err_data_3.data());

            exp_data_graph_1->SetLineColor(kBlack);
            exp_data_graph_1->SetLineWidth(4);
            exp_data_graph_1->SetMarkerStyle(20);
            exp_data_graph_1->SetMarkerSize(1.5);
            exp_data_graph_1->SetMarkerColor(kBlack);
            exp_data_graph_1->Draw("Same PE");

            exp_data_graph_2->SetLineColor(kViolet);
            exp_data_graph_2->SetLineWidth(4);
            exp_data_graph_2->SetMarkerStyle(21);
            exp_data_graph_2->SetMarkerSize(1.5);
            exp_data_graph_2->SetMarkerColor(kViolet);
            exp_data_graph_2->Draw("Same PE");

            exp_data_graph_3->SetLineColor(kOrange);
            exp_data_graph_3->SetLineWidth(4);
            exp_data_graph_3->SetMarkerStyle(22);
            exp_data_graph_3->SetMarkerSize(1.5);
            exp_data_graph_3->SetMarkerColor(kOrange);
            exp_data_graph_3->Draw("Same PE");

        }
        else
        {
            TGraphErrors* exp_data_graph = new TGraphErrors(pT.size(), pT.data(), data.data(),err_pT.data(), err_data.data());
            exp_data_graph->SetLineColor(kBlack);
            exp_data_graph->SetLineWidth(4);
            exp_data_graph->SetMarkerStyle(20);
            exp_data_graph->SetMarkerSize(1.5);

            exp_data_graph->Draw("Same PE");
        }


        //delete exp_data_graph;

    }


    gr_center->Draw("L same");
    gr_up->Draw("L same");
    gr_down->Draw("L same");

    TLatex latex;
    latex.SetNDC(); 
    latex.SetTextSize(0.05);
    latex.SetTextFont(62);
    latex.DrawLatex(0.84, 0.04, "#it{p_{T}}, GeV/#it{c}");
    latex.DrawLatex(0.045, 0.92, "#it{A_{LL}}");
    latex.DrawLatex(0.15, 0.83, ("#it{" + label + "})").c_str());

    double x_min_plot = x_min;
    double x_max_plot = x_max;
    TLine *zero_line = new TLine(x_min_plot, 0, x_max_plot, 0);
    zero_line->SetLineColor(kGray+2);
    zero_line->SetLineWidth(4);
    zero_line->SetLineStyle(2);
    zero_line->Draw("same L");

    ifstream data_PI0_file("cross_section.txt");
    vector<double> analitical_pT_vec;
    vector<double> analitical_ALL_PI0_vec;
    if((type_particle == "PI0") && (e_cm == 200))
    {
        double pT, ALL;
        while (data_PI0_file >> pT >> ALL)   
        {
            analitical_pT_vec.push_back(pT);
            analitical_ALL_PI0_vec.push_back(ALL);
        }
        TGraph* analitical_ALL_PI0_gr = new TGraph(analitical_pT_vec.size(), analitical_pT_vec.data(), analitical_ALL_PI0_vec.data());
        TGraphSmooth *gs = new TGraphSmooth("normal");
        TGraph *gr_smooth = gs->Approx(analitical_ALL_PI0_gr, "linear", 200);
        gr_smooth->SetLineColor(kGreen);
        gr_smooth->SetLineWidth(4);
      //  gr_smooth->Draw("Same L");
    }


    TAxis *x_axis = frame->GetXaxis();
    TAxis *y_axis = frame->GetYaxis();

    double x_max_new = x_max - 0.001 * (x_max - x_min);
    x_axis->SetRangeUser(x_min, x_max_new);

    double y_max_new = y_max - 0.001 * (y_max - y_min);
    y_axis->SetRangeUser(y_min, y_max_new);




    //delete gr_fill; delete gr_center; delete gr_up; delete gr_down; delete zero_line;

    
}

TH1D* add_hist(string name_particle, int e_cm)
{
    bool isExp = false;
    if((e_cm == 200) && (name_particle == "PIm")) isExp = true;
    if((e_cm == 200) && (name_particle == "PIp")) isExp = true;
    if((e_cm == 200) && (name_particle == "eta")) isExp = true;
    if((e_cm == 200) && (name_particle == "PI0")) isExp = true;
    if((e_cm == 510) && (name_particle == "PIm")) isExp = true;
    if((e_cm == 510) && (name_particle == "PIp")) isExp = true;
    if((e_cm == 510) && (name_particle == "PI0")) isExp = true;

    
    TFile* file_pppp = TFile::Open(("./../Data/Data_100_300/pdf_plus_plus_pdf_plus_plus_" + to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_pppm = TFile::Open(("./../Data/Data_100_300/pdf_plus_plus_pdf_plus_minus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_pmpp = TFile::Open(("./../Data/Data_100_300/pdf_plus_minus_pdf_plus_plus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_pmpm = TFile::Open(("./../Data/Data_100_300/pdf_plus_minus_pdf_plus_minus_"+ to_string(e_cm) + "_1" + ".root").c_str());

    TFile* file_ppmp = TFile::Open(("./../Data/Data_100_300/pdf_plus_plus_pdf_minus_plus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_ppmm = TFile::Open(("./../Data/Data_100_300/pdf_plus_plus_pdf_minus_minus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_pmmp = TFile::Open(("./../Data/Data_100_300/pdf_plus_minus_pdf_minus_plus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    TFile* file_pmmm = TFile::Open(("./../Data/Data_100_300/pdf_plus_minus_pdf_minus_minus_"+ to_string(e_cm) + "_1" + ".root").c_str());
    
    /*
    sigma_tot:
    1: 12.4395,
    2: 8.72909,
    3: 8.72661,
    4: 9.17406,
    5: 10.7094,
    6: 10.2775,
    7: 7.37081,
    8: 10.7134,
    */
    /*
    TFile* file_pppp = TFile::Open(("./../Data/FakeData/Test_1_" + to_string(e_cm) + ".root").c_str());
    TFile* file_pppm = TFile::Open(("./../Data/FakeData/Test_2_" + to_string(e_cm) + ".root").c_str());
    TFile* file_pmpp = TFile::Open(("./../Data/FakeData/Test_3_" + to_string(e_cm) + ".root").c_str());
    TFile* file_pmpm = TFile::Open(("./../Data/FakeData/Test_4_" + to_string(e_cm) + ".root").c_str());

    TFile* file_ppmp = TFile::Open(("./../Data/FakeData/Test_5_" + to_string(e_cm) + ".root").c_str());
    TFile* file_ppmm = TFile::Open(("./../Data/FakeData/Test_6_" + to_string(e_cm) + ".root").c_str());
    TFile* file_pmmp = TFile::Open(("./../Data/FakeData/Test_7_" + to_string(e_cm) + ".root").c_str());
    TFile* file_pmmm = TFile::Open(("./../Data/FakeData/Test_8_" + to_string(e_cm) + ".root").c_str());
    */

    if (!file_pppp || !file_pppm || !file_pmpp || !file_pmpm ||
        !file_ppmp || !file_ppmm || !file_pmmp || !file_pmmm) 
    {
        cout << "Error opening files!" << endl;
        return nullptr;
    }

    TNtuple* ntuple_pppp = (TNtuple*)file_pppp->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_pppm = (TNtuple*)file_pppm->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_pmpp = (TNtuple*)file_pmpp->Get(("ntuple_" + name_particle).c_str());
    //TNtuple* ntuple_pmpm = (TNtuple*)file_pmpm->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_pmpm = ntuple_pppp;

    TNtuple* ntuple_ppmp = (TNtuple*)file_ppmp->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_ppmm = (TNtuple*)file_ppmm->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_pmmp = (TNtuple*)file_pmmp->Get(("ntuple_" + name_particle).c_str());
    TNtuple* ntuple_pmmm = (TNtuple*)file_pmmm->Get(("ntuple_" + name_particle).c_str());

    vector<Particle> particle_data_pppp;
    vector<Particle> particle_data_pppm;
    vector<Particle> particle_data_pmpp;
    vector<Particle> particle_data_pmpm;

    vector<Particle> particle_data_ppmp;
    vector<Particle> particle_data_ppmm;
    vector<Particle> particle_data_pmmp;
    vector<Particle> particle_data_pmmm;

    particle_data_pppp = Get_Data(ntuple_pppp);
    particle_data_pppm = Get_Data(ntuple_pppm);
    particle_data_pmpp = Get_Data(ntuple_pmpp);
    particle_data_pmpm = Get_Data(ntuple_pmpm);

    particle_data_ppmp = Get_Data(ntuple_ppmp);
    particle_data_ppmm = Get_Data(ntuple_ppmm);
    particle_data_pmmp = Get_Data(ntuple_pmmp);
    particle_data_pmmm = Get_Data(ntuple_pmmm);

    file_pppp->Close();
    file_pppm->Close();
    file_pmpp->Close();
    file_pmpm->Close();
    file_ppmp->Close();
    file_ppmm->Close();
    file_pmmp->Close();
    file_pmmm->Close();

    TH1D* spectrum_particle_pppp = create_hist(particle_data_pppp,(name_particle + "_pppp").c_str()); //1
    TH1D* spectrum_particle_pppm = create_hist(particle_data_pppm,(name_particle + "_pppm").c_str()); //2
    TH1D* spectrum_particle_pmpp = create_hist(particle_data_pmpp,(name_particle + "_pmpp").c_str()); //3
    TH1D* spectrum_particle_pmpm = create_hist(particle_data_pmpm,(name_particle + "_pmpm").c_str()); //4

    TH1D* spectrum_particle_ppmp = create_hist(particle_data_ppmp,(name_particle + "_ppmp").c_str()); //5
    TH1D* spectrum_particle_ppmm = create_hist(particle_data_ppmm,(name_particle + "_ppmm").c_str()); //6
    TH1D* spectrum_particle_pmmp = create_hist(particle_data_pmmp,(name_particle + "_pmmp").c_str()); //7
    TH1D* spectrum_particle_pmmm = create_hist(particle_data_pmmm,(name_particle + "_pmmm").c_str()); //8

    TH1D* spectrum_particle_pp = (TH1D*)spectrum_particle_pppp->Clone("spectrum_particle_pp"); 
    spectrum_particle_pp->Add(spectrum_particle_pppm);
    spectrum_particle_pp->Add(spectrum_particle_pmpp);
    spectrum_particle_pp->Add(spectrum_particle_pmpm);


    TH1D* spectrum_particle_pm = (TH1D*)spectrum_particle_ppmp->Clone("spetctrum_particle_pm"); 
    spectrum_particle_pm->Add(spectrum_particle_ppmm);
    spectrum_particle_pm->Add(spectrum_particle_pmmp);
    spectrum_particle_pm->Add(spectrum_particle_pmmm);

    TH1D* spectrum_particle_unpol = (TH1D*)spectrum_particle_pp->Clone("spetctrum_particle_unpol");
    spectrum_particle_unpol->Add(spectrum_particle_pm);
    spectrum_particle_unpol->Scale(0.25);
    spectrum_particle_unpol->SetLineColor(kBlue);
    spectrum_particle_unpol->SetLineWidth(4);
    spectrum_particle_unpol->SaveAs("../unpol.root");

    TH1D* spectrum_particle_pol = (TH1D*)spectrum_particle_pp->Clone("spetctrum_particle_pol");
    spectrum_particle_pol->Add(spectrum_particle_pm,-1);
    spectrum_particle_pol->Scale(0.25);
    spectrum_particle_pol->SetLineColor(kBlue);
    spectrum_particle_pol->SetLineWidth(4);
    spectrum_particle_pol->SaveAs("../pol.root");

    TH1D* DLSA_particle = (TH1D*)spectrum_particle_pol->Clone("spetctrum_particle_pol");
    DLSA_particle->Divide(spectrum_particle_unpol);
    DLSA_particle->SetLineColor(kBlue);
    DLSA_particle->SetLineWidth(4);
    DLSA_particle->Smooth();
    DLSA_particle->SaveAs("../DLSA.root");

    return DLSA_particle;
}

int main() {
   
    gStyle->SetLabelSize(0.07, "X");
    gStyle->SetLabelSize(0.07, "Y");

    gStyle->SetStripDecimals(kFALSE);

    struct Sample
    {
        string particle;
        int e_cm;
        bool isExp;
        double y_min, y_max; 
        double x_min, x_max;
        string lable;
    };
    
    vector<Sample> samples = {
        {"PIm", 510, true,  -0.1, 0.1, 0, 10, "a"},
        {"PIp", 510, true,  -0.1, 0.1, 0, 8, "b"},
        {"PI0", 510, true,  -0.1, 0.1, 0, 7, "c"},
        {"eta", 510, false,  -0.02, 0.06, 0, 5, "d"},
        {"KAm", 510, false,  -0.04, 0.06, 0, 5.5, "e"},
        {"KAp", 510, false,  -0.02, 0.06, 0, 4.5, "f"}
    };

    vector<Sample> samples2 = {
        {"PIm", 200, true,  -0.1, 0.1, 0, 8, "a"},
        {"PIp", 200, true,  -0.1, 0.1, 0, 9, "b"},
        {"PI0", 200, true,  -0.1, 0.1, 0, 10, "c"},
        {"eta", 200, true,  -0.1, 0.05, 0, 10, "d"},
        {"KAm", 200, false,  -0.1, 0.1, 0, 6, "e"},
        {"KAp", 200, false,  -0.1, 0.1, 0, 6, "f"}
    };

    vector<Sample> samples3 = {
        {"PIm", 27, false,  -0.1, 0.1, 0, 5, "a"},
        {"PIp", 27, false,  -0.1, 0.1, 0, 5, "b"},
        {"PI0", 27, false,  -0.1, 0.1, 0, 5, "c"},
        {"eta", 27, false,  -0.1, 0.05, 0, 5, "d"},
        {"KAm", 27, false,  -0.1, 0.1, 0, 5, "e"},
        {"KAp", 27, false,  -0.1, 0.1, 0, 5, "f"}
    };

    vector<Sample> samples4 = {
        {"eta", 200, false, -0.1, 0.1, 0, 10, "a"}
    };
    
    vector<TH1D*> hists1;
    for (auto& s : samples4) {
        TH1D* h = add_hist(s.particle, s.e_cm);
        if (h) hists1.push_back(h);
    }

    if (hists1.empty()) return 1;

    int ncols = 1;
    int nrows = (hists1.size() + ncols - 1) / ncols;
    
    TCanvas* canvas = new TCanvas("canvas", "DLSA Asymmetries 510", 1920, 1080);
    canvas->Divide(ncols, nrows);

    for (size_t i = 0; i < hists1.size(); ++i) {
        canvas->cd(i+1); 
        
        Sample& s = samples4[i];
        Draw_spectrum(hists1[i], s.isExp, s.e_cm, s.particle, "ALL", s.y_min, s.y_max, s.x_min, s.x_max, s.lable);
    }

    canvas->SaveAs(("../all_DLSA_" + to_string(samples4[0].e_cm) + ".png").c_str());
    //canvas->SaveAs(("../Test_all_DLSA_" + to_string(samples4[0].e_cm) + ".pdf").c_str());

    //for (auto h : hists1) delete h;
    //delete canvas;
    return 0;
}