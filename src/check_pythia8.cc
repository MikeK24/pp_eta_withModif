#include<iostream>
#include "Pythia8/Pythia.h"
#include <Pythia8/SigmaQCD.h>
#include <LHAPDF/LHAPDF.h>
#include<TH1D.h>
#include<TCanvas.h>
#include<TProfile.h>
#include<TFile.h>
#include<TNtuple.h>

using namespace std;
using namespace Pythia8;

int main(int argc, char *argv[])
{
    int type_helisity = atoi(argv[1]);
    int N_events = atoi(argv[2]);
    int e_cm = atoi(argv[3]);
    vector<int> type_particle = {-211, 211, 111, -321, 321, 221};
    string name_pdf_set_1 = argv[4];
    string name_pdf_set_2 = argv[5];
    int generation_number = atoi(argv[6]);

    Pythia pythia;

    Sigma2gg2gg::set_helisity(type_helisity);
    Sigma2gg2qqbar::set_helisity(type_helisity);
    Sigma2qqbar2gg::set_helisity(type_helisity);
    Sigma2qg2qg::set_helisity(type_helisity);
    Sigma2qq2qq::set_helisity(type_helisity);
    
    pythia.readString("Beams:eCM = "+ to_string(e_cm));
    pythia.readString("HardQCD:gg2gg = on");
    pythia.readString("HardQCD:gg2qqbar = on");
    pythia.readString("HardQCD:qqbar2gg = on");
    pythia.readString("HardQCD:qq2qq = on");
    pythia.readString("HardQCD:qg2qg = on");

    pythia.readString("MultipartonInteractions:pT0Ref = 2.2");
    pythia.readString("PartonLevel:FSR = off");
    pythia.readString("PartonLevel:ISR = off");
    pythia.readString("PartonLevel:MPI = off");
    pythia.readString("Random:setSeed = on");
    pythia.readString("Next:numberCount = 1000000");

    LHAPDF::setPaths("/home/vboxuser/DLSA_remaster/");

    pythia.readString("PDF:pSet = LHAPDF6:"+name_pdf_set_1);
    pythia.readString("PDF:pSetB = LHAPDF6:"+name_pdf_set_2);
    pythia.init();

    string output_dir = "/media/sf_Linux/Linux/"; 
    string name_file = output_dir + "file_" + name_pdf_set_1 + "_" + name_pdf_set_2 + "_" + to_string(e_cm) + "_" + to_string(generation_number) + ".root";    
    unique_ptr<TNtuple> ntuple_eta(new TNtuple("ntuple_eta","ntuple","pT:y:total_cross:sH:tH:uH"));
    unique_ptr<TNtuple> ntuple_PIp(new TNtuple("ntuple_PIp","ntuple","pT:y:total_cross:sH:tH:uH"));
    unique_ptr<TNtuple> ntuple_PIm(new TNtuple("ntuple_PIm","ntuple","pT:y:total_cross:sH:tH:uH"));
    unique_ptr<TNtuple> ntuple_PI0(new TNtuple("ntuple_PI0","ntuple","pT:y:total_cross:sH:tH:uH"));
    unique_ptr<TNtuple> ntuple_KAp(new TNtuple("ntuple_KAp","ntuple","pT:y:total_cross:sH:tH:uH"));
    unique_ptr<TNtuple> ntuple_KAm(new TNtuple("ntuple_KAm","ntuple","pT:y:total_cross:sH:tH:uH"));

    TFile* output_file = new TFile(name_file.c_str(),"RECREATE");

    Particle particle, daughter1, daughter2,a,b;
    double total_cross;

    for (int i = 0; i < N_events; ++i)
    {
        if(!pythia.next()) continue;
        
        a = pythia.event[3];
        b = pythia.event[4];
        total_cross = pythia.info.sigmaGen();

        for (int j = 0; j < pythia.event.size(); ++j)
        {
            particle = pythia.event[j];
            if(particle.id() == 311)
            {
                if(particle[j]. pT( ) < 1.5) continue;
                hist->Fill
            }
            
            if(find(type_particle.begin(), type_particle.end(), particle.id())==type_particle.end()) continue;
            if((abs(particle.status()) >= 91) || (abs(particle.status()) < 81)) continue;
            if(particle.pT() < 1) continue;
            
            if(particle.id() == -211) ntuple_PIm->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());
            if(particle.id() ==  211) ntuple_PIp->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());
            if(particle.id() ==  111) ntuple_PI0->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());
            if(particle.id() == -321) ntuple_KAm->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());
            if(particle.id() ==  321) ntuple_KAp->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());
            if(particle.id() ==  221) ntuple_eta->Fill(particle.pT(),particle.y(),total_cross, pythia.info.sHat(), pythia.info.tHat(), pythia.info.uHat());

        }
    }

    output_file->cd();
    ntuple_PIm->Write();
    ntuple_PIp->Write();
    ntuple_PI0->Write();
    ntuple_KAm->Write();
    ntuple_KAp->Write();
    ntuple_eta->Write();

    output_file->Close();

}