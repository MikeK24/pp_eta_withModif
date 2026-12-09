#include<iostream>

#include "Pythia8/Pythia.h"
#include <Pythia8/SigmaQCD.h>

#include <LHAPDF/LHAPDF.h>

#include <TH1D.h>
#include <TCanvas.h>
#include <TProfile.h>
#include <TFile.h>
#include <TNtuple.h>

using namespace std;
using namespace Pythia8;


int main(int argc, char *argv[])
{
    int type_helisity = atoi(argv[1]);
    int N_events = atoi(argv[2]);
    int e_cm = atoi(argv[3]);
    vector<int> type_particle = {221};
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

    LHAPDF::setPaths("./PDF");

    pythia.readString("PDF:pSet = LHAPDF6:"+name_pdf_set_1);
    pythia.readString("PDF:pSetB = LHAPDF6:"+name_pdf_set_2);

    //pythia.readString("PDF:pSet = LHAPDF6:NNPDF31_nlo_as_0118");

    pythia.init();


    string output_dir = "Data/Data_100_300/"; 
    string name_file = output_dir + name_pdf_set_1 + "_" + name_pdf_set_2 + "_" + to_string(e_cm) + "_" + to_string(generation_number) + ".root";    
    unique_ptr<TNtuple> ntuple_eta(new TNtuple("ntuple_eta","ntuple","E:px:py:pz:pT:y:total_cross:q1:q2:q3:q4:pz1:pz2:pz3:pz4"));

    TFile* output_file = new TFile(name_file.c_str(),"RECREATE");

    Particle particle, daughter1, daughter2, q1, q2, q3, q4;
    double total_cross;

    cout << "New PDF" << endl;

    int n = 0;
    for (int i = 0; i < N_events; ++i)
    {
        if(!pythia.next()) continue;

        total_cross = pythia.info.sigmaGen();
        
        Particle q[4];
        q[0] = pythia.event[3];
        q[1] = pythia.event[4];
        q[2] = pythia.event[5];
        q[3] = pythia.event[6];


        for (int j = 0; j < pythia.event.size(); ++j)
        {
            particle = pythia.event[j];
            
            if(find(type_particle.begin(), type_particle.end(), particle.id())==type_particle.end()) continue;
            if((abs(particle.status()) >= 91) || (abs(particle.status()) < 81)) continue;
            if(particle.pT() < 1) continue;
            
            if(particle.id() ==  221)
            {
                ntuple_eta->Fill(particle.e(), particle.px(), particle.py(), particle.pz() ,particle.pT(),particle.y(), total_cross,
                 q[0].id(), q[1].id(), q[2].id(), q[3].id(), q[0].pz(), q[1].pz(), q[2].pz(), q[3].pz());
                n++;
            }

        }
        if (n >= 1000000) break;
    }

    output_file->cd();
    ntuple_eta->Write();
    output_file->Close();

    return 0;
}