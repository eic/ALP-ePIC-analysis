// *****************************************************************************
// MyAnalysis.h
// Jae Nam, jnam@bnl.gov
// Analysis framework for ALP@ePIC studies.
// Expects a PODIO file from EICRecon with ePIC geometry as input.
// It returns (currently) root file containing analysis histograms,
// and (eventually) root tree file with ALP events.
// v0.20260331
// Right now this analysis (efficiency, resolution/smearing, cluster matching) rely on truth-matching of the scatter lepton.
// This needs to be updated once a robust lepton identification strategy is developed.
// *****************************************************************************

#ifndef MYANALYSIS
#define MYANALYSIS

#include <iostream>
#include <string>
#include <map>
#include <vector>

#include "TFile.h"
#include "TH1.h"
#include "TH2.h"
#include "TH3.h"

#include <podio/Frame.h>
#include <podio/ROOTReader.h>
#include <edm4eic/MCRecoClusterParticleAssociationCollection.h>
#include <edm4eic/TrackClusterMatchCollection.h>
#include <edm4eic/TrackSegmentCollection.h>

#include <edm4hep/MCParticleCollection.h>
#include <edm4eic/TrackCollection.h>
#include <edm4eic/TrackerHitCollection.h>
#include <edm4eic/ClusterCollection.h>
#include <edm4eic/ReconstructedParticleCollection.h>
#include <edm4eic/MCRecoParticleAssociationCollection.h>
#include <edm4eic/MCRecoTrackParticleAssociationCollection.h>
#include <edm4eic/VertexCollection.h>
#include <edm4hep/ParticleIDCollection.h>
#include <edm4hep/utils/kinematics.h>

#include "MyEvent.h"
#include "MySelectionCriteria.h"


// Check definitions.xml and make sure these values are correct in 10 years
#define BEMC_SYSTEM_ID 101
#define NEMC_SYSTEM_ID 103
#define PEMC_SYSTEM_ID 102

#define BHCAL_SYSTEM_ID 111
#define NHCAL_SYSTEM_ID 113
#define PHCAL_SYSTEM_ID 116

const vector<int> TRACK_HIT_BARREL_DETECTOR_IDS = {31, 32, 33, 59, 60, 61, 62, 63, 64, 65, 66, 67, 90, 91, 92};
const vector<int> TRACK_HIT_NEGATIVE_DETECTOR_IDS = {34, 35, 36, 68, 69, 70, 71, 72, 73, 74, 75, 76, 131, 132};
const vector<int> TRACK_HIT_POSITIVE_DETECTOR_IDS = {37, 38, 39, 77, 78, 79, 80, 81, 82, 83, 120, 121, 122};
const vector<int> TRACK_HIT_TAGGER_DETECTOR_IDS = {198, 199};

using namespace std;

class MyAnalysis
{
private:
    // IO
    string mInFileName;
    string mOutFileName;
    string mTreeFileName;
    bool mMakeTree;
    podio::ROOTReader* mReader;
    TFile* mOutFile;
    TFile* mTreeFile;
    TTree* mTree;

    int mEventSelectionType;

public:
    // Event Instances
    podio::Frame frame;
    MyEvent* ev;
    unsigned int nev;


    // Selection Cuts
    // MySelectionCriteria.h
    MySelectionCriteria cuts;

    // Histograms
    map<string,TH1*> h1;
    map<string,TH2*> h2;
    map<string,TH3*> h3;

public:
    MyAnalysis();
    MyAnalysis(int event_type, string ifname, string ofname, string treefname = "");
    ~MyAnalysis();

    bool Run();

    // MyAnalysis.cxx
private:
    bool Init();
    bool Next();
    bool End();

    bool InitTree();
    bool FillTree();
    bool SaveTree();

    void TestingSpace();

    // MyAnalysisHistogram.cxx
private:
    void ReserveHistograms();

    // MyAnalysisReadPODIO.cxx
private:
    bool ReadPODIO();

    // MyAnalysisReconstruction.cxx
private:
    bool Preselection();
    bool ReconstructEventQuantities(); //Truth-matched calculation
    bool ElectronSelection();
    bool MuonSelection();
    bool DecayVertexSelection();
    bool EventSelection();

    // MyAnalysisQA.cxx
private:
    void AnalyzeQA();
    void AnalyzeEfficiency();
    void AnalyzeResolution();
    void AnalyzeMatching();
    void AnalyzeBackground();

    // MyAnalysisSignal.cxx
private:
    void AnalyzeElectronCandidate();
    void AnalyzeDecayCandidate();
    void AnalyzeEvent();

    // MyAnalysisDipole.cxx
private:
    void AnalyzeDipole();
};

#endif
