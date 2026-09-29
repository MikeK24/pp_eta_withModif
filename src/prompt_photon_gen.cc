#include "Pythia8/Pythia.h"

#include <iostream>
#include <TNtuple.h>
#include <TFile.h>
#include <signal.h>
#include <sys/stat.h>
#include <errno.h>
#include <fstream>
#include <string>
#include <cstring>
#include <Pythia8/SigmaQCD.h>

using namespace std;
using namespace Pythia8;

TFile *output_file = nullptr;

volatile sig_atomic_t keep_running = 1;

void my_handler(int) {
    keep_running = 0;
}

int main(int argc, char* argv[]) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = my_handler;
    sa.sa_flags   = 0;  
    sigaction(SIGINT, &sa, nullptr);

    sigset_t block_mask, old_mask;
    sigemptyset(&block_mask);
    sigaddset(&block_mask, SIGINT);

    Pythia pythia;

    int n_events      = atoi(argv[1]);
    int helisity      = atoi(argv[2]);
    double e_cm       = atof(argv[3]);
    
    string name_pdf_set_1 = argv[4];
    string name_pdf_set_2 = argv[5];

    Sigma2qg2qg::set_helisity(helisity);
    Sigma2qqbar2gg::set_helisity(helisity);

    double K_scale    = atof(argv[6]);
    int generation_number = atoi(argv[7]);

    pythia.readString("Beams:eCM = " + to_string(e_cm));
    pythia.readString("PartonLevel:ISR = on");
    pythia.readString("PartonLevel:FSR = on");
    pythia.readString("PartonLevel:MPI = off");

    pythia.readString("PromptPhoton:qg2qgamma = on");
    pythia.readString("PromptPhoton:qqbar2ggamma = on");
    pythia.readString("PromptPhoton:ffbar2gammagamma = on");

    pythia.readString("Random:setSeed = on");
    pythia.readString("Random:seed = 0");
    pythia.readString("SigmaProcess:factorMultFac = " + to_string(K_scale));
    pythia.readString("Next:numberCount = 100000");

    LHAPDF::setPaths("/home/vboxuser/Double_spin_asymmetry_version_3_0_disser/pdf_lo_for_photons");
    pythia.readString("PDF:pSet = LHAPDF6:" + name_pdf_set_1);
    pythia.readString("PDF:pSetB = LHAPDF6:" + name_pdf_set_2);
    pythia.init();

    string outDir = "/media/sf_Linux/Linux/gen_" + to_string(generation_number);
    if (mkdir(outDir.c_str(), 0755) != 0 && errno != EEXIST) {
        cerr << "Ошибка создания папки " << outDir << endl;
        return 1;
    }

    string name_file = outDir + "/file_prompt_photon_LO_" +
                       name_pdf_set_1 + "_" + name_pdf_set_2 + "_" +
                       to_string(helisity) + "_" + to_string(e_cm) + "_" +
                       to_string(generation_number) + ".root";
    output_file = TFile::Open(name_file.c_str(), "RECREATE");

    unique_ptr<TNtuple> ntuple_total(
        new TNtuple("ntuple_total","ntuple","pT:y:total_cross:sH:tH:uH:p:E"));
    unique_ptr<TNtuple> ntuple_qg2gammaq(
        new TNtuple("ntuple_qg2gammaq","ntuple","pT:y:total_cross:sH:tH:uH:p:E"));
    unique_ptr<TNtuple> ntuple_qqbar2ggamma(
        new TNtuple("ntuple_qqbar2gammag","ntuple","pT:y:total_cross:sH:tH:uH:p:E"));
    unique_ptr<TNtuple> ntuple_qqbar2gammagamma(
        new TNtuple("ntuple_qqbar2gammagamma","ntuple","pT:y:total_cross:sH:tH:uH:p:E"));

    Particle a, b, c, d, p, daughter1, daughter2;
    double total_cross;

    for (int i = 0; i < n_events && keep_running; ++i) {
        sigprocmask(SIG_BLOCK, &block_mask, &old_mask);
        bool ok = pythia.next();
        sigprocmask(SIG_SETMASK, &old_mask, nullptr);

        if (!ok) continue;

    
        if (!keep_running) break;

        a = pythia.event[3];
        b = pythia.event[4];
        c = pythia.event[5];
        d = pythia.event[6];

        for (int j = 0; j < pythia.event.size(); ++j) {
            p = pythia.event[j];
            if (abs(p.y()) > 3.0) continue;
            if (p.name() != "gamma") continue;
            if (abs(p.status()) != 62) continue;

            if (b.id() == 21)
            {
                total_cross = pythia.info.sigmaGen(201);
                ntuple_qg2gammaq->Fill(p.pT(), p.y(), total_cross,
                                       pythia.info.sHat(), pythia.info.tHat(),
                                       pythia.info.uHat(), p.pAbs(), p.e());
            } else if ((c.id() == 22) && (d.id() == 22)) {
                total_cross = pythia.info.sigmaGen(204);
                ntuple_qqbar2gammagamma->Fill(p.pT(), p.y(), total_cross,
                                              pythia.info.sHat(), pythia.info.tHat(),
                                              pythia.info.uHat(), p.pAbs(), p.e());
            } else {
                total_cross = pythia.info.sigmaGen(202);
                ntuple_qqbar2ggamma->Fill(p.pT(), p.y(), total_cross,
                                          pythia.info.sHat(), pythia.info.tHat(),
                                          pythia.info.uHat(), p.pAbs(), p.e());
            }

            ntuple_total->Fill(p.pT(), p.y(), total_cross,
                               pythia.info.sHat(), pythia.info.tHat(),
                               pythia.info.uHat(), p.pAbs(), p.e());
        }
    }

    output_file->cd();
    ntuple_total->Write();
    ntuple_qg2gammaq->Write();
    ntuple_qqbar2ggamma->Write();
    ntuple_qqbar2gammagamma->Write();
    ntuple_total.reset();
    ntuple_qg2gammaq.reset();
    ntuple_qqbar2ggamma.reset();
    ntuple_qqbar2gammagamma.reset();

    output_file->Close();

    cout << "Программа завершена, файл сохранён." << endl;
    return 0;
}