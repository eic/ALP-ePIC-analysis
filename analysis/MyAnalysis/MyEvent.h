#ifndef MYEVENT
#define MYEVENT

#include <vector>
#include <map>

#include <TVector3.h>
#include <TLorentzVector.h>

#include <edm4eic/Vertex.h>
#include <edm4hep/MCParticle.h>
#include <edm4eic/ReconstructedParticle.h>
#include <edm4eic/TrackSegmentCollection.h>

#include <edm4eic/Track.h>
#include <edm4eic/TrackPoint.h>
#include <edm4eic/Cluster.h>

using namespace std;

// 0 = init/unIDed, 1 = MC signal, 2 = SR fake track (status == 2001), 3 = bremsstrahlung, 4 = Touschek, 5 = Coulomb
#define REC_TYPE_SIGNAL 1
#define REC_TYPE_SYNRAD 2
#define REC_TYPE_BREMSS 3
#define REC_TYPE_TOUSCH 4
#define REC_TYPE_COULOM 5



class MyCluster : public TObject
{
public:
    //edm4eic::Cluster obj;
    int index;
    unsigned int collectionID;

    int type; // 0 = init/unIDed, 1 = MC signal, 2 = SR fake track (status == 2001), 3 = Brems, 4 = Touschek, 5 = Coulomb
    bool isgood;

    vector<int> isim;
    int irec;
    bool is_ECal;
    bool is_HCal;
    bool is_b;
    bool is_n;
    bool is_p;

    float ene;
    TVector3 pos;
    float radius;
    float dispersion;
    int nhits;

public:
    MyCluster(){Clear();}
    ~MyCluster(){Clear();}
    void Clear()
    {
        index = -1;
        collectionID = 0;

        type = 0;
        isgood = false;

        isim.clear();
        irec = -1;
        is_ECal = false;
        is_HCal = false;
        is_b = false;
        is_n = false;
        is_p = false;

        ene = 0;
        pos = TVector3(0,0,0);
        radius = -1;
        dispersion = -1;
        nhits = 0;
    }

    bool operator==(const MyCluster& other) const
    {
        return (index == other.index) && (collectionID == other.collectionID);
    }

    ClassDef(MyCluster, 1);
};

class MyHit : public TObject
{
public:
    //edm4eic::Cluster obj;
    int index;
    unsigned int collectionID;

    uint64_t cellID;
    TVector3 pos;
    float time;
    float ene;

public:
    MyHit(){Clear();}
    ~MyHit(){Clear();}
    void Clear()
    {
        index = -1;
        collectionID = 0;

        cellID = 0;
        pos = TVector3(0,0,0);
        time = 0;
        ene = 0;
    }

    bool operator==(const MyHit& other) const
    {
        return (index == other.index) && (collectionID == other.collectionID);
    }

    ClassDef(MyHit, 1);
};


class MySecondaryVertex : public TObject
{
public:
    int index;
    unsigned int collectionID;

    TVector3 pos;
    float decaylength;
    float significance;
    float chi2;
    int ndf;
    float xx;
    float yy;
    float zz;
    float tt;
    float xy;
    float xz;
    float xt;
    float yz;
    float yt;
    float zt;

    vector<int> irec;

    MySecondaryVertex(){Clear();}
    ~MySecondaryVertex(){Clear();}

    void Clear()
    {
        index = -1;
        collectionID = 0;

        pos = TVector3(0,0,0);
        decaylength = 0;
        significance = 0;
        chi2 = 0;
        ndf = 0;
        xx = 0;
        yy = 0;
        zz = 0;
        tt = 0;
        xy = 0;
        xz = 0;
        xt = 0;
        yz = 0;
        yt = 0;
        zt = 0;

        irec.clear();
    }

    bool operator==(const MySecondaryVertex& other) const
    {
        return (index == other.index) && (collectionID == other.collectionID);
    }

    ClassDef(MySecondaryVertex, 1);
};



class MyReconstructedParticle : public TObject
{
public:
    //edm4eic::ReconstructedParticle obj;
    int index;
    unsigned int collectionID;
    int trk_index;
    unsigned int trk_collectionID;

    TVector3 p;
    float ene;
    float charge;
    int pdg;
    map<int, vector<float>> scores;
    int pdg_true;
    float chi2;

    int type; // 0 = init/unIDed, 1 = MC signal, 2 = SR fake track (status == 2001), 3 = Brems, 4 = Touschek, 5 = Coulomb

    vector<int> isim;
    int nhits;
    vector<int> hits;
    bool is_track_b;
    bool is_track_n;
    bool is_track_p;
    bool is_track_t;
    bool is_cluster_b;
    bool is_cluster_n;
    bool is_cluster_p;
    unsigned int bitmask;

    TVector3 vtx; // Track::getPosition() == Poionts to the position of track near the vertex
    TVector3 ref; // ReconstructedParticle::getReferencePoint() == Points to the MCParticle vertex position
    TVector3 pos_ECal; // Position at ECal surface
    TVector3 pos_ECal_true; // Position at ECal surface
    TVector3 pos_ECal0; // Position at ECal surface
    TVector3 pos_ECal1; // Position at ECal surface
    TVector3 pos_ECal2; // Position at ECal surface
    TVector3 pos_ECal3; // Position at ECal surface
    TVector3 pos_HCal; // Position at HCal surface
    TVector3 pos_HCal_true; // Position at ECal surface
    TVector3 pos_HCal0; // Position at HCal surface
    vector<TVector3> pos;
    vector<pair<uint32_t,uint64_t>> det;

    float Enear_01; // consider track + ECal
    float Enear_03;
    float Enear_04;
    float Enear_05;
    float Enear_07;
    float Enear_09;
    float Enear_ECal_01; // only consider ECal
    float Enear_ECal_03;
    float Enear_ECal_04;
    float Enear_ECal_05;
    float Enear_ECal_07;
    float Enear_ECal_09;


    vector<MyCluster*> clusters_true; // truth matched clusters
    MyCluster* cluster; // most energetic cluster amongst geom-matched clusters
    MyCluster* cluster_true; // most energetic cluster amongst truth-matched clusters
    MyCluster* cluster0;
    MyCluster* cluster1;
    MyCluster* cluster2;
    MyCluster* cluster3;

    vector<MyCluster*> clusters_HCal_true;
    MyCluster* cluster_HCal;
    MyCluster* cluster_HCal_true;
    MyCluster* cluster_HCal0;

    // selection
    bool isgood;
    bool isgood_momentum;
    bool isgood_eta;
    bool isgood_tracker;
    bool isgood_vtx;
    bool isgood_nhits;
    bool isgood_matched_cluster;

    bool isgood_electron;
    bool isgood_Ep;
    bool isgood_Enearfrac;
    bool isgood_pid;

    bool isgood_muon;


public:
    MyReconstructedParticle(){Clear();}
    ~MyReconstructedParticle()
    {
        Clear();
    }

    void Clear()
    {
        index = -1;
        collectionID = 0;
        trk_index = -1;
        trk_collectionID = 0;

        p = TVector3(0,0,0);
        ene = 0;
        charge = 0;

        pdg = 0;
        scores.clear();
        pdg_true = 0;
        chi2 = -1;

        ref = TVector3(0,0,0);
        pos_ECal = TVector3(0,0,0);
        pos_ECal_true = TVector3(0,0,0);
        pos_ECal0 = TVector3(0,0,0);
        pos_ECal1 = TVector3(0,0,0);
        pos_ECal2 = TVector3(0,0,0);
        pos_ECal3 = TVector3(0,0,0);
        pos_HCal = TVector3(0,0,0);
        pos_HCal_true = TVector3(0,0,0);
        pos_HCal0 = TVector3(0,0,0);
        pos.clear();
        det.clear();
        Enear_01 = 0;
        Enear_03 = 0;
        Enear_04 = 0;
        Enear_05 = 0;
        Enear_07 = 0;
        Enear_09 = 0;
        Enear_ECal_01 = 0;
        Enear_ECal_03 = 0;
        Enear_ECal_04 = 0;
        Enear_ECal_05 = 0;
        Enear_ECal_07 = 0;
        Enear_ECal_09 = 0;

        type = 0;

        isim.clear();
        is_track_b = false;
        is_track_n = false;
        is_track_p = false;
        is_track_t = false;
        is_cluster_b = false;
        is_cluster_n = false;
        is_cluster_p = false;
        bitmask = 0;

        nhits = 0;
        hits.clear();

        cluster = nullptr;
        cluster0 = nullptr;
        cluster1 = nullptr;
        cluster2 = nullptr;
        cluster3 = nullptr;
        cluster_true = nullptr;
        clusters_true.clear();

        cluster_HCal = nullptr;
        cluster_HCal_true = nullptr;
        cluster_HCal0 = nullptr;
        clusters_HCal_true.clear();

        isgood = false;
        isgood_momentum = false;
        isgood_eta = false;
        isgood_tracker = false;
        isgood_vtx = false;
        isgood_nhits = false;
        isgood_matched_cluster = false;

        isgood_electron = false;
        isgood_Ep = false;
        isgood_Enearfrac = false;
        isgood_pid = false;

        isgood_muon = false;
    }

    bool operator==(const MyReconstructedParticle& other) const
    {
        return (index == other.index) && (collectionID == other.collectionID);
    }

    ClassDef(MyReconstructedParticle, 1);
};




class MyGeneratedParticle : public TObject
{
public:
    //edm4hep::MCParticle obj;
    int index;
    unsigned int collectionID;

    int type; // 0 = init/unIDed, 1 = MC signal, 2 = SR fake track (status == 2001), 3 = Brems, 4 = Touschek, 5 = Coulomb
    TVector3 p;
    float ene;
    float charge;
    int pdg;
    TVector3 vtx;

    vector<int> irec;
    int status;

    int imother;
    int status_mother;

    bool isgood;

public:
    MyGeneratedParticle(){Clear();}
    ~MyGeneratedParticle(){Clear();}
    void Clear()
    {
        index = -1;
        collectionID = 0;

        type = 0;

        p = TVector3(0,0,0);
        ene = 0;
        charge = 0;
        pdg = 0;
        vtx = TVector3(0,0,0);

        irec.clear();
        status = 0;
        imother = -1;
        status_mother = 0;

        isgood = false;
    }

    bool operator==(const MyGeneratedParticle& other) const
    {
        return (index == other.index) && (collectionID == other.collectionID);
    }

    ClassDef(MyGeneratedParticle, 1);
};



class MyEvent : public TObject
{
public:
    // New
    int id;
    map<int, MyGeneratedParticle> sim;
    map<int, MyReconstructedParticle> rec;
    vector<MyCluster> clusters;
    vector<MyCluster> clusters_HCal;

    vector<MyCluster> clusters_B0;
    vector<MyCluster> clusters_ZDC;
    vector<MyHit> hits_OMD;
    vector<MyHit> hits_RP;

    vector<MySecondaryVertex> decay_vertices;//AMVF
    MySecondaryVertex* secvtx;

    vector<MySecondaryVertex> decay_vertices_helix;//Helix
    MySecondaryVertex* secvtx_helix;

    MyGeneratedParticle* beam;
    MyGeneratedParticle* ion;
    MyGeneratedParticle* alp;
    MyGeneratedParticle* eletrue;
    MyReconstructedParticle* ele;
    MyReconstructedParticle* ele_candidate;
    MyGeneratedParticle* dec1true;
    MyGeneratedParticle* dec2true;
    MyReconstructedParticle* dec1;
    MyReconstructedParticle* dec2;
    MyReconstructedParticle* dec1_candidate;
    MyReconstructedParticle* dec2_candidate;


    TVector3 pele;//rec
    TVector3 peletrue;
    TVector3 pbeam;//true
    TVector3 pion;//true
    TVector3 palp;//true

    unsigned int bitmask;
    bool isgood;
    bool isgood_farfoward;
    bool isgood_multiplicity;
    bool isgood_empz;
    bool isgood_pTET;

    float q2; // - (p_l - p_l`)^2
    float x;
    float y;
    float w2;
    TVector3 pmiss;
    float q2cand; // - (p_l - p_l`)^2
    float xcand;
    float ycand;
    float w2cand;
    float q2true;
    float xtrue;
    float ytrue;
    float w2true;
    TVector3 pmisstrue;

    int multiplicity;
    float empz;
    float empz_ECal;
    float pTsqrtET;
    float pTET;

    float dphi_e_near;
    float dR_e_near;
    float dphi_e_pmiss;

    MyEvent()
    {
        Clear();
    }

    ~MyEvent()
    {
        Clear();
    }

    void Clear()
    {
        sim.clear();
        rec.clear();

        id = -1;
        clusters.clear();
        clusters_HCal.clear();

        clusters_B0.clear();
        clusters_ZDC.clear();
        hits_OMD.clear();
        hits_RP.clear();
        decay_vertices.clear();
        secvtx = nullptr;
        decay_vertices_helix.clear();
        secvtx_helix = nullptr;

        eletrue = nullptr;
        ele = nullptr;
        ele_candidate = nullptr;
        beam = nullptr;
        ion = nullptr;
        alp = nullptr;
        dec1true = nullptr;
        dec2true = nullptr;
        dec1 = nullptr;
        dec2 = nullptr;
        dec1_candidate = nullptr;
        dec2_candidate = nullptr;

        pele = TVector3(0,0,0);
        peletrue = TVector3(0,0,0);
        pbeam = TVector3(0,0,0);
        pion = TVector3(0,0,0);
        palp = TVector3(0,0,0);

        bitmask = 0;
        isgood = false;
        isgood_farfoward = false;
        isgood_multiplicity = false;
        isgood_empz = false;
        isgood_pTET = false;


        q2 = 0;
        x = 0;
        y = 0;
        w2 = 0;
        q2cand = 0;
        xcand = 0;
        ycand = 0;
        w2cand = 0;
        pmiss = TVector3(0,0,0);
        q2true = 0;
        xtrue = 0;
        ytrue = 0;
        w2true = 0;
        pmisstrue = TVector3(0,0,0);
        multiplicity = 0;
        empz = 0;
        empz_ECal = 0;
        pTsqrtET = 0;
        pTET = 0;

        dphi_e_near = -1;
        dR_e_near = -1;
        dphi_e_pmiss = -1;
    }

    ClassDef(MyEvent, 1);
};


#endif
