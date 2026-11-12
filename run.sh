#!/bin/bash
    #./DLSA_Jpsi_Pythia_gen 100000000 0 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_plus_plus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 1 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_plus_minus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 2 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_plus_plus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 3 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_plus_minus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&

    #./DLSA_Jpsi_Pythia_gen 100000000 0 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_minus_plus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 1 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_minus_minus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 2 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_minus_plus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&
    #./DLSA_Jpsi_Pythia_gen 100000000 3 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_minus_minus" 1.0 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 1&

    #./DLSA_Jpsi_Pythia_gen 100000000 0 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_plus_plus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 1 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_plus_minus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 2 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_plus_plus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 3 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_plus_minus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&

    #./DLSA_Jpsi_Pythia_gen 100000000 0 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_minus_plus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 1 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_plus" "pdf_minus_minus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 2 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_minus_plus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    #./DLSA_Jpsi_Pythia_gen 100000000 3 27 1.16 0.003 0.089 0.0126 0.0378 0.0643 "pdf_plus_minus" "pdf_minus_minus" 0.5 "on" "on" "on" "on" "on" "on" "on" "on" "on" "on" 2&
    
    
    #                1E8


    ./bin/EtaGen 0 10000000 250 "pdf_plus_plus" "pdf_plus_plus" 1&
    ./bin/EtaGen 1 10000000 250 "pdf_plus_plus" "pdf_plus_minus" 1&
    ./bin/EtaGen 2 10000000 250 "pdf_plus_minus" "pdf_plus_plus" 1&
    ./bin/EtaGen 3 10000000 250 "pdf_plus_minus" "pdf_plus_minus" 1&
    wait
    ./bin/EtaGen 0 10000000 250 "pdf_plus_plus" "pdf_minus_plus" 1&
    ./bin/EtaGen 1 10000000 250 "pdf_plus_plus" "pdf_minus_minus" 1&
    ./bin/EtaGen 2 10000000 250 "pdf_plus_minus" "pdf_minus_plus" 1&
    ./bin/EtaGen 3 10000000 250 "pdf_plus_minus" "pdf_minus_minus" 1&

    wait

    ./bin/EtaGen 0 10000000 150 "pdf_plus_plus" "pdf_plus_plus" 1&
    ./bin/EtaGen 1 10000000 150 "pdf_plus_plus" "pdf_plus_minus" 1&
    ./bin/EtaGen 2 10000000 150 "pdf_plus_minus" "pdf_plus_plus" 1&
    ./bin/EtaGen 3 10000000 150 "pdf_plus_minus" "pdf_plus_minus" 1&
    wait
    ./bin/EtaGen 0 10000000 150 "pdf_plus_plus" "pdf_minus_plus" 1&
    ./bin/EtaGen 1 10000000 150 "pdf_plus_plus" "pdf_minus_minus" 1&
    ./bin/EtaGen 2 10000000 150 "pdf_plus_minus" "pdf_minus_plus" 1&
    ./bin/EtaGen 3 10000000 150 "pdf_plus_minus" "pdf_minus_minus" 1&

    wait

    ./bin/EtaGen 0 10000000 100 "pdf_plus_plus" "pdf_plus_plus" 1&
    ./bin/EtaGen 1 10000000 100 "pdf_plus_plus" "pdf_plus_minus" 1&
    ./bin/EtaGen 2 10000000 100 "pdf_plus_minus" "pdf_plus_plus" 1&
    ./bin/EtaGen 3 10000000 100 "pdf_plus_minus" "pdf_plus_minus" 1&
    wait
    ./bin/EtaGen 0 10000000 100 "pdf_plus_plus" "pdf_minus_plus" 1&
    ./bin/EtaGen 1 10000000 100 "pdf_plus_plus" "pdf_minus_minus" 1&
    ./bin/EtaGen 2 10000000 100 "pdf_plus_minus" "pdf_minus_plus" 1&
    ./bin/EtaGen 3 10000000 100 "pdf_plus_minus" "pdf_minus_minus" 1&

    wait

    ./bin/EtaGen 0 10000000 300 "pdf_plus_plus" "pdf_plus_plus" 1&
    ./bin/EtaGen 1 10000000 300 "pdf_plus_plus" "pdf_plus_minus" 1&
    ./bin/EtaGen 2 10000000 300 "pdf_plus_minus" "pdf_plus_plus" 1&
    ./bin/EtaGen 3 10000000 300 "pdf_plus_minus" "pdf_plus_minus" 1&
    wait
    ./bin/EtaGen 0 10000000 300 "pdf_plus_plus" "pdf_minus_plus" 1&
    ./bin/EtaGen 1 10000000 300 "pdf_plus_plus" "pdf_minus_minus" 1&
    ./bin/EtaGen 2 10000000 300 "pdf_plus_minus" "pdf_minus_plus" 1&
    ./bin/EtaGen 3 10000000 300 "pdf_plus_minus" "pdf_minus_minus" 1&
