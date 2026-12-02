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

    // kinematic selection
    bool isgood_kinematics = true;
    if (ev->y < 0.01 || ev->y > 0.8) isgood_kinematics = false;
    if (ev->w2 < 20) isgood_kinematics = false;
    if (ev->ele != nullptr && ev->ele->p.Pt() < 1.5) isgood_kinematics = false;

    bool isgood_kinematics_true = true;
    if (ev->ytrue < 0.01 || ev->ytrue > 0.8) isgood_kinematics_true = false;
    if (ev->w2true < 20) isgood_kinematics_true = false;
    if (ev->eletrue != nullptr && ev->eletrue->p.Pt() < 1.5) isgood_kinematics_true = false;

    float phi = -9999;
    float invphi = -9999;
    float phi_true = -9999;
    if (ev->ele != nullptr && !(ev->ele->isgood_electron) && ev->ele->cluster != nullptr)
    {
        h2["Test_Dipole_Inclusive__x_xtrue"]->Fill(ev->x, ev->xtrue);
        h2["Test_Dipole_Inclusive__Q2_Q2true"]->Fill(ev->q2, ev->q2true);

        h1["Test_Dipole_Inclusive__x"]->Fill(ev->x);
        h1["Test_Dipole_Inclusive__Q2"]->Fill(ev->q2);
        h1["Test_Dipole_Inclusive_True__x"]->Fill(ev->xtrue);
        h1["Test_Dipole_Inclusive_True__Q2"]->Fill(ev->q2true);

        int bx = h1["Test_Dipole_Inclusive__x"]->FindBin(ev->x) - 1;
        int bq = h1["Test_Dipole_Inclusive__Q2"]->FindBin(ev->q2) - 1;
        int btx = h1["Test_Dipole_Inclusive__x"]->FindBin(ev->xtrue) - 1;
        int btq = h1["Test_Dipole_Inclusive__Q2"]->FindBin(ev->q2true) - 1;
        if (bx > 0 && bq > 0 && btx > 0 && btq > 0)
        {
            int nxb = 25;
            int b = nxb * bq + bx + 1;
            int bt = nxb * btq + btx + 1;
            float xq = h2["Test_Dipole_Inclusive__xQ2_xQ2true"]->GetXaxis()->GetBinCenter(b);
            float xqt = h2["Test_Dipole_Inclusive__xQ2_xQ2true"]->GetYaxis()->GetBinCenter(bt);
            h2["Test_Dipole_Inclusive__xQ2_xQ2true"]->Fill(xq, xqt);
        }

        phi = ev->ele->p.DeltaPhi(spin_plane);
        invphi = phi + TMath::Pi();
        while (invphi > TMath::Pi()) invphi = invphi - 2 * TMath::Pi();
        while (invphi < -TMath::Pi()) invphi = invphi + 2 * TMath::Pi();

        if (spin_p.Y() > 0)
        {
            if (isgood_kinematics) h3["Test_Dipole_Inclusive_Up__phi_x_Q2"]->Fill(phi, ev->x, ev->q2);
            if (isgood_kinematics) h3["Test_Dipole_Inclusive_Up__invphi_x_Q2"]->Fill(invphi, ev->x, ev->q2);

            if (isgood_kinematics_true) h3["Test_Dipole_Inclusive_Up_True__phi_x_Q2"]->Fill(phi, ev->xtrue, ev->q2true);
            if (isgood_kinematics_true) h3["Test_Dipole_Inclusive_Up_True__invphi_x_Q2"]->Fill(invphi, ev->xtrue, ev->q2true);
        }
        if (spin_p.Y() < 0)
        {
            if (isgood_kinematics) h3["Test_Dipole_Inclusive_Down__phi_x_Q2"]->Fill(phi, ev->x, ev->q2);
            if (isgood_kinematics) h3["Test_Dipole_Inclusive_Down__invphi_x_Q2"]->Fill(invphi, ev->x, ev->q2);

            if (isgood_kinematics_true) h3["Test_Dipole_Inclusive_Down_True__phi_x_Q2"]->Fill(phi, ev->xtrue, ev->q2true);
            if (isgood_kinematics_true) h3["Test_Dipole_Inclusive_Down_True__invphi_x_Q2"]->Fill(invphi, ev->xtrue, ev->q2true);
        }

    }

    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr && ev->ele != nullptr && *(ev->ele) == *(ev->ele_candidate))
    {
        float phi_true = spin_p.DeltaPhi(ev->eletrue->p);

        h3["Test_Dipole_Inclusive__dphi_x_Q2"]->Fill(phi_true - phi, ev->x, ev->q2);
        h3["Test_Dipole_Inclusive__xtruex_x_Q2"]->Fill(ev->xtrue / ev->x, ev->x, ev->q2);
        h3["Test_Dipole_Inclusive__Q2trueQ2_x_Q2"]->Fill(ev->q2true / ev->q2, ev->x, ev->q2);
    }

    h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(0.0, ev->x, ev->q2);
    h3["Test_Dipole_Inclusive_True__matched_x_Q2"]->Fill(0.0, ev->xtrue, ev->q2true);
    if (ev->ele_candidate != nullptr && ev->ele_candidate->cluster != nullptr && ev->ele != nullptr)
    {
        h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(1.0, ev->x, ev->q2);
        h3["Test_Dipole_Inclusive_True__matched_x_Q2"]->Fill(1.0, ev->xtrue, ev->q2true);
        if (*(ev->ele) == *(ev->ele_candidate)) h3["Test_Dipole_Inclusive__matched_x_Q2"]->Fill(2.0, ev->x, ev->q2);
        if (*(ev->ele) == *(ev->ele_candidate)) h3["Test_Dipole_Inclusive_True__matched_x_Q2"]->Fill(2.0, ev->xtrue, ev->q2true);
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
