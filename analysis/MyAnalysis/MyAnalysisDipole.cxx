#include "MyAnalysis.h"



void MyAnalysis::AnalyzeDipole()
{
    // e+p -> e + X Asymmetry
    TVector3 spin_e(0,0,0); TVector3 spin_p(0,0,0);
    TVector3 spin_plane(0,1,0);
    if (nev % 4 == 0) {spin_e = TVector3(0,1,0); spin_p = TVector3(0,1,0);}
    if (nev % 4 == 1) {spin_e = TVector3(0,-1,0); spin_p = TVector3(0,1,0);}
    if (nev % 4 == 2) {spin_e = TVector3(0,1,0); spin_p = TVector3(0,-1,0);}
    if (nev % 4 == 3) {spin_e = TVector3(0,-1,0); spin_p = TVector3(0,-1,0);}

    float phi = -9999;
    float invphi = -9999;
    float phi_true = -9999;
    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr)
    {
        phi = ev->ele_candidate->p.DeltaPhi(spin_plane);
        invphi = phi + TMath::Pi();
        while (invphi > TMath::Pi()) invphi = invphi - 2 * TMath::Pi();
        while (invphi < -TMath::Pi()) invphi = invphi + 2 * TMath::Pi();

        if (spin_p.Y() > 0) h3["Test_Dipole_Inclusive_Up__phi_x_Q2"]->Fill(phi, ev->x, ev->q2);
        if (spin_p.Y() < 0) h3["Test_Dipole_Inclusive_Down__phi_x_Q2"]->Fill(phi, ev->x, ev->q2);

        if (spin_p.Y() > 0) h3["Test_Dipole_Inclusive_Up__invphi_x_Q2"]->Fill(invphi, ev->x, ev->q2);
        if (spin_p.Y() < 0) h3["Test_Dipole_Inclusive_Down__invphi_x_Q2"]->Fill(invphi, ev->x, ev->q2);
    }

    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr && ev->ele != nullptr && *(ev->ele) == *(ev->ele_candidate))
    {
        float phi_true = spin_p.DeltaPhi(ev->eletrue->p);

        h3["Test_Dipole_Inclusive__dphi_x_Q2"]->Fill(phi_true - phi, ev->x, ev->q2);
        h3["Test_Dipole_Inclusive__dcosdphi_x_Q2"]->Fill(TMath::Cos(phi_true) - TMath::Cos(phi), ev->x, ev->q2);
        h3["Test_Dipole_Inclusive__xtruex_x_Q2"]->Fill(ev->xtrue / ev->x, ev->x, ev->q2);
        h3["Test_Dipole_Inclusive__Q2trueQ2_x_Q2"]->Fill(ev->q2true / ev->q2, ev->x, ev->q2);
    }

    h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(0.0, ev->x, ev->q2);
    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr && ev->ele != nullptr)
    {
        h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(1.0, ev->x, ev->q2);
        if (*(ev->ele) == *(ev->ele_candidate)) h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(2.0, ev->x, ev->q2);
    }


    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr)
    {
        for (auto& [key1, rec1] : ev->rec) for (auto& [key2, rec2] : ev->rec)
        {
            if (rec1 == *(ev->ele_candidate)) continue;
            if (rec2 == *(ev->ele_candidate)) continue;
            if (rec1 == rec2) continue;
            if (rec1.charge <= 0) continue;
            if (rec2.charge >= 0) continue;
            if (abs(rec1.pdg) != 211 || abs(rec2.pdg) != 211) continue;
            if (!rec1.isgood || !rec2.isgood) continue;

            auto& sim1 = ev->sim[rec1.isim[0]];
            auto& sim2 = ev->sim[rec2.isim[0]];

            TVector3 r = rec1.p - rec2.p;

        }
    }

}
