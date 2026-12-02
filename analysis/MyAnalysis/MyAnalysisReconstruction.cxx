#include "MyAnalysis.h"

#include <algorithm>

#include "TVector3.h"

#include "edm4eic/ReconstructedParticle.h"

float find_Enear(MyReconstructedParticle& rec, MyEvent* ev, float drmax);
float find_Enear_ECal(MyReconstructedParticle& rec, MyEvent* ev, float drmax);
float find_empz(MyEvent* ev);
float find_empz_ECal(MyEvent* ev);
int find_multiplicity(MyEvent* ev);
TVector3 find_pmiss(MyEvent* ev);
float find_ETsum(MyEvent* ev);
void get_xyQ2W2(float s, TVector3 pbeam, TVector3 pele, float& x, float& y, float& q2, float& w2);


// *****************************************************************************
// Preselection for event-level quantity reconstruction
bool MyAnalysis::Preselection()
{
    // Truth-level
    for (auto& [key, sim] : ev->sim)
    {
        sim.isgood = true;
        if (sim.status != 1) sim.isgood = false;
        if (sim.pdg == 0) sim.isgood = false;
        if (sim.p.Mag() < cuts.Min_Track_P) sim.isgood = false;
        if (sim.p.Eta() > cuts.Max_Track_Eta || sim.p.Eta() < cuts.Min_Track_Eta) sim.isgood = false;
    }

    // Reconstruction-level
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];

        if (rec.p.Mag() > cuts.Min_Track_P) rec.isgood_momentum = true;
        if (rec.p.Eta() < cuts.Max_Track_Eta && rec.p.Eta() > cuts.Min_Track_Eta) rec.isgood_eta = true;
        if (!rec.is_track_t) rec.isgood_tracker = true;
        if (rec.vtx.Mag() > 0 && abs(rec.vtx.Z()) < cuts.Max_Vertex_Z && abs(rec.vtx.Perp()) < cuts.Max_Vertex_R) rec.isgood_vtx = true;
        if (rec.nhits >= cuts.Min_Track_Nhits) rec.isgood_nhits = true;
        if (rec.cluster != nullptr && rec.cluster->ene > cuts.Min_ECal_Cluster_E) rec.isgood_matched_cluster = true;

        //if (rec.isgood_momentum && rec.isgood_eta && rec.isgood_tracker && rec.isgood_vtx && rec.isgood_nhits && rec.isgood_matched_cluster) rec.isgood = true;
        //if (rec.isgood_momentum && rec.isgood_eta && rec.isgood_tracker && rec.isgood_vtx && rec.isgood_nhits) rec.isgood = true;
        if (rec.isgood_momentum && rec.isgood_eta && rec.isgood_tracker && rec.isgood_nhits) rec.isgood = true;
        if (sim.type == 2) rec.isgood = false;
    }

    return true;
}


// *****************************************************************************
// Preselection for event-level quantity reconstruction
bool MyAnalysis::ElectronSelection()
{
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (!rec.isgood) continue;
        if (!rec.isgood_matched_cluster) continue;

        if (rec.ene > 0) if (rec.ene / rec.p.Mag() < cuts.Max_Lepton_Ep && rec.ene / rec.p.Mag() > cuts.Min_Lepton_Ep) rec.isgood_Ep = true;
        if (rec.ene > 0 && rec.ene/rec.Enear_ECal_07 > cuts.Min_Lepton_Enearfrac) rec.isgood_Enearfrac = true;
        if (rec.pdg == cuts.PDG_Lepton) rec.isgood_pid = true;

        if (rec.isgood_Ep && rec.isgood_Enearfrac) rec.isgood_electron = true;
    }

    // Find electron candidate
    for (auto& [key, rec] : ev->rec)
    {
        if (!rec.isgood || !rec.isgood_electron) continue;
        if (ev->ele_candidate == nullptr) ev->ele_candidate = &rec;
        else if (ev->ele_candidate->p.Pt() < rec.p.Pt()) ev->ele_candidate = &rec;
    }

    return true;
}

bool MyAnalysis::MuonSelection()
{
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (!rec.isgood) continue;
        if (rec.isgood_electron) continue;

        rec.isgood_muon = true;

        if (abs(sim.pdg) == 13 && sim.charge > 0 && (ev->sim[sim.imother].pdg == 0 || ev->sim[sim.imother].pdg == 9000005 || ev->sim[sim.imother].pdg == 6000001)) ev->dec1 = &rec;
        if (abs(sim.pdg) == 13 && sim.charge < 0 && (ev->sim[sim.imother].pdg == 0 || ev->sim[sim.imother].pdg == 9000005 || ev->sim[sim.imother].pdg == 6000001)) ev->dec2 = &rec;
        if (rec.isgood_muon && rec.charge > 0 && (ev->dec1_candidate == nullptr || ev->dec1_candidate->p.Pt() < rec.p.Pt())) ev->dec1_candidate = &rec;
        if (rec.isgood_muon && rec.charge < 0 && (ev->dec2_candidate == nullptr || ev->dec2_candidate->p.Pt() < rec.p.Pt())) ev->dec2_candidate = &rec;
    }

    if (ev->dec1 != nullptr && ev->dec2 != nullptr)
    {
        for (auto& v : ev->decay_vertices)
        {
            if (v.irec.size() != 2) continue;
            if (find(v.irec.begin(), v.irec.end(), ev->dec1->index) != v.irec.end() && find(v.irec.begin(), v.irec.end(), ev->dec2->index) != v.irec.end()) ev->secvtx = &v;
        }
    }
    /*
    dec1true = nullptr;
    dec2true = nullptr;
    dec1 = nullptr;
    dec2 = nullptr;
    dec1_candidate = nullptr;
    dec2_candidate = nullptr;
    */


    return true;
}

// *****************************************************************************
bool MyAnalysis::DecayVertexSelection()
{

    return true;
}

// *****************************************************************************
bool MyAnalysis::EventSelection()
{
    if (ev->multiplicity >= cuts.Min_Event_Multiplicity && ev->multiplicity <= cuts.Max_Event_Multiplicity) ev->isgood_multiplicity = true;
    if (ev->empz >= cuts.Min_Event_EMPZ && ev->empz <= cuts.Max_Event_EMPZ) ev->isgood_empz = true;
    if (ev->pTET >= cuts.Min_Event_pTET) ev->isgood_pTET = true;
    if (ev->clusters_B0.size() + ev->hits_RP.size() + ev->hits_OMD.size() == 0) ev->isgood_farfoward = true;

    ev->bitmask = 0;
    if (ev->isgood_farfoward) ev->bitmask |= (1 << 0);
    if (ev->isgood_multiplicity) ev->bitmask |= (1 << 1);
    if (ev->isgood_empz) ev->bitmask |= (1 << 2);
    if (ev->isgood_pTET) ev->bitmask |= (1 << 3);
    if (ev->ele_candidate != nullptr) ev->bitmask |= (1 << 4);


    return true;
}





// *****************************************************************************
bool MyAnalysis::ReconstructEventQuantities()
{
    // Truth
    float s = 4 * ev->pbeam.Mag() * ev->pion.Mag(); // 110 GeV nucleon
    get_xyQ2W2(s, ev->pbeam, ev->peletrue, ev->xtrue, ev->ytrue, ev->q2true, ev->w2true);
    if (ev->ele != nullptr) get_xyQ2W2(s, ev->pbeam, ev->pele, ev->x, ev->y, ev->q2, ev->w2);
    if (ev->ele_candidate != nullptr) get_xyQ2W2(s, ev->pbeam, ev->ele_candidate->p, ev->xcand, ev->ycand, ev->q2cand, ev->w2cand);

    ev->empz = find_empz(ev);
    ev->empz_ECal = find_empz_ECal(ev);
    ev->pmiss = find_pmiss(ev);
    ev->multiplicity = find_multiplicity(ev);
    float ETsum = find_ETsum(ev);
    if (ETsum > 0) ev->pTsqrtET = ev->pmiss.Pt() / sqrt(ETsum);
    if (ETsum > 0) ev->pTET = ev->pmiss.Pt() / ETsum;

    // Track level
    for (auto& [key, rec] : ev->rec)
    {
        rec.Enear_01 = find_Enear(rec, ev, 0.1);
        rec.Enear_03 = find_Enear(rec, ev, 0.3);
        rec.Enear_04 = find_Enear(rec, ev, 0.4);
        rec.Enear_05 = find_Enear(rec, ev, 0.5);
        rec.Enear_07 = find_Enear(rec, ev, 0.7);
        rec.Enear_09 = find_Enear(rec, ev, 0.9);

        rec.Enear_ECal_01 = find_Enear_ECal(rec, ev, 0.1);
        rec.Enear_ECal_03 = find_Enear_ECal(rec, ev, 0.3);
        rec.Enear_ECal_04 = find_Enear_ECal(rec, ev, 0.4);
        rec.Enear_ECal_05 = find_Enear_ECal(rec, ev, 0.5);
        rec.Enear_ECal_07 = find_Enear_ECal(rec, ev, 0.7);
        rec.Enear_ECal_09 = find_Enear_ECal(rec, ev, 0.9);
    }

    // dphi's
    if (ev->ele != nullptr)
    {
        ev->dphi_e_pmiss = abs(ev->pele.DeltaPhi(ev->pmiss));

        ev->dphi_e_near = -1;
        ev->dR_e_near = -1;
        for (auto& [key, rec] : ev->rec)
        {
            if (!ev->ele->isgood) break;
            if (!rec.isgood) continue;
            if (*(ev->ele) == rec) continue;
            if (ev->dR_e_near <= 0 || ev->dR_e_near > ev->pele.DeltaR(rec.p))
            {
                ev->dR_e_near = ev->pele.DeltaR(rec.p);
                ev->dphi_e_near = abs(ev->pele.DeltaPhi(rec.p));
            }
        }
    }

    return true;
}


// *****************************************************************************
void get_xyQ2W2(float s, TVector3 pbeam, TVector3 pele, float& x, float& y, float& q2, float& w2)
{
    float theta = pele.Angle(pbeam);

    q2 = 2.0 * pele.Mag() * pbeam.Mag() * (1.0 - cos(theta));
    y = 1.0 - pele.Mag() / pbeam.Mag() * (1.0 + cos(theta)) / 2.0;
    x = 0;
    if (y > 0) x = q2 / (s * y);
    w2 = s * y - q2;
}


// *****************************************************************************
float find_Enear(MyReconstructedParticle& rec, MyEvent* ev, float drmax)
{
    float Enear = 0;
    vector<int> irec_used;
    for (auto& [key2, rec2] : ev->rec)
    {
        if (!rec2.isgood) continue;
        if (rec.p.DeltaR(rec2.p) > drmax) continue;
        Enear += rec2.p.Dot(rec.p) / rec.p.Mag();
        irec_used.push_back(key2);

        //if (drmax < 0.2 && rec.pdg_true == 11) cout << setw(15) << "trk" << setw(15) << rec2.index << setw(15) << rec2.p.Mag() << setw(15) << rec2.p.Eta() << setw(15) << rec2.p.Phi() << endl;
    }

    TVector3 pos_trk = rec.pos_ECal;
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue; // only good clusters
        if (c.pos.DeltaR(pos_trk) > drmax) continue; // check the dR condition
        bool found = false; // if it is associated with a track, just get the track, not this cluster
        for (auto& irec : irec_used) if (irec == c.irec) {found = true; break;}
        if (found) continue;

        TVector3 pc = c.pos - rec.vtx;
        pc.SetMag(c.ene);
        Enear += pc.Dot(rec.p) / rec.p.Mag();
    }

    return Enear;
}

float find_Enear_ECal(MyReconstructedParticle& rec, MyEvent* ev, float drmax)
{
    if (rec.cluster == nullptr) return 0;

    float Enear = 0;
    TVector3 pos_ECal = rec.cluster->pos - rec.vtx;
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue; // only good clusters
        TVector3 pos = c.pos - rec.vtx;
        TVector3 pc = pos;
        pc.SetMag(c.ene);
        if (abs(pos.DeltaR(pos_ECal)) > drmax) continue;

        Enear += pc.Dot(pos_ECal) / pos_ECal.Mag();
    }

    return Enear;
}



int find_multiplicity(MyEvent* ev)
{
    int mult = 0;
    // Track loop
    for (auto& [key, par] : ev->rec) if (par.isgood) mult++;
    return mult;
}

float find_empz(MyEvent* ev)
{
    float empz = 0;
    TVector3 vp = ev->ele == nullptr ? TVector3(0,0,0) : ev->ele->vtx;
    // Track loop
    for (auto& [key, par] : ev->rec) if (par.isgood) empz += par.p.Mag() - par.p.Pz();
    // Cluster loop
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue;
        if (c.irec >= 0) continue; // cluster matched to a track
        TVector3 pc = c.pos - vp;
        pc.SetMag(c.ene);
        empz += pc.Mag() - pc.Pz();
    }
    return empz;
}

float find_empz_ECal(MyEvent* ev)
{
    float empz = 0;
    TVector3 vp = ev->ele == nullptr ? TVector3(0,0,0) : ev->ele->vtx;
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue;
        TVector3 pc = c.pos - vp;
        pc.SetMag(c.ene);
        empz += pc.Mag() - pc.Pz();
    }
    return empz;
}


TVector3 find_pmiss(MyEvent* ev)
{
    TVector3 pmiss(0,0,0);
    TVector3 vp = ev->ele == nullptr ? TVector3(0,0,0) : ev->ele->vtx;
    // Track loop
    for (auto& [key, par] : ev->rec) if (par.isgood) pmiss = pmiss + par.p;
    // Cluster loop
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue;
        if (c.irec >= 0) continue; // cluster matched to a track
        TVector3 pc = c.pos - vp;
        pc.SetMag(c.ene);
        pmiss = pmiss + pc;
    }
    return -pmiss;
}

float find_ETsum(MyEvent* ev)
{
    float ETsum = 0;
    TVector3 vp = ev->ele == nullptr ? TVector3(0,0,0) : ev->ele->vtx;
    // Track loop
    for (auto& [key, par] : ev->rec) if (par.isgood) ETsum += par.p.Pt();
    // Cluster loop
    for (auto& c : ev->clusters)
    {
        if (!c.isgood) continue;
        if (c.irec >= 0) continue; // cluster matched to a track
        TVector3 pc = c.pos - vp;
        pc.SetMag(c.ene);
        ETsum += pc.Pt();
    }
    return ETsum;
}
