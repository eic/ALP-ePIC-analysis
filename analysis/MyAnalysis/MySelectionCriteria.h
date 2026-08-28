#ifndef MYSELECTIONCRITERIA
#define MYSELECTIONCRITERIA

#include <iostream>

class MySelectionCriteria
{
public:
    // PDG ID of final-state lepton, two ALP decay products characterize the event
    int PDG_Lepton;
    int PDG_Decay1;
    int PDG_Decay2;

    // Event
    int Min_Event_Multiplicity;
    int Max_Event_Multiplicity;
    float Min_Event_EMPZ;
    float Max_Event_EMPZ;
    float Min_Event_pTET;

    // Track
    float Max_Track_Eta;
    float Min_Track_Eta;
    float Min_Track_P;
    float Max_Track_P_PID;
    int Min_Track_Nhits;

    // Vertex
    float Max_Vertex_Z;
    float Max_Vertex_R;

    // Decay particles
    float Max_Decay_Eta;
    float Min_Decay_Eta;
    float Min_Decay_Pt;

    // Clusters
    float Min_ECal_Cluster_E;
    float Min_HCal_Cluster_E;

    // Scattered lepton
    float Max_Lepton_Ep;
    float Min_Lepton_Ep;
    float Min_Lepton_Enearfrac;



public:
    MySelectionCriteria(){LoadDefault();}//Loads default (non-decaying ALP) selection cuts}
    ~MySelectionCriteria(){}

    // Defaults to e + A -> e + a with a (= ALP) escaping the detector
    // PDG_Decay = 0 == No ALP decay, = 21 (gluon) == Jet production
    void LoadDefault()
    {
        PDG_Lepton = 11;
        PDG_Decay1 = 0;
        PDG_Decay2 = 0;

        Min_Event_Multiplicity = 1;
        Max_Event_Multiplicity = 1;
        Min_Event_EMPZ = -9999;
        Max_Event_EMPZ = 10;
        Min_Event_pTET = 0.9;

        Max_Decay_Eta = 4.0;
        Min_Decay_Eta = -4.0;
        Min_Decay_Pt = 0.5;

        Max_Track_Eta = 4.0;
        Min_Track_Eta = -4.0;
        //Min_Track_P = 0.5;
        Min_Track_P = 0.2;
        Max_Track_P_PID = 1.0;
        //Min_Track_Nhits = 4;
        Min_Track_Nhits = 5;

        Max_Vertex_Z = 100;
        Max_Vertex_R = 3;

        Min_ECal_Cluster_E = 0.0;
        Min_HCal_Cluster_E = 0.0;

        Max_Lepton_Ep = 1.2;
        Min_Lepton_Ep = 0.8;
        //Min_Lepton_Enearfrac = 0.9;
        Min_Lepton_Enearfrac = 0.0;
    }

    void LoadCuts(int type = 0)
    {
        std::cout << "Loading selection cuts based on event type " << type << "..." << std::endl;

        LoadDefault();
        if (type == 1) // ALP -> mu+ mu-
        {
            PDG_Lepton = 11;
            PDG_Decay1 = -13;
            PDG_Decay2 = 13;

            Min_Event_Multiplicity = 3;
            Max_Event_Multiplicity = 3;
            Min_Event_EMPZ = -99999;
            Max_Event_EMPZ = 99999;
            Min_Event_pTET = 0.0;
        }
    }
};

#endif
