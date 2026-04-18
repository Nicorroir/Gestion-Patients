/**
 * Hopital.cpp
 * Implementations du modele de donnees hospitalier.
 */

#include "Hopital.h"
#include <cctype>
#include <algorithm>
#include <stdexcept>

/* =========================================================
 * TABLEAUX DES MOMENTS
 * ========================================================= */

/* Libelles normalises (accents -> ASCII) correspondant a l'enonce.
 * Ordre EXACT de l'enonce : 15 moments, indices 0..14.            */
static const std::string s_LibellesMoments[] = {
    "avant le dejeuner",   /*  0 - avant le dejeuner  */
    "au dejeuner",         /*  1 - au dejeuner         */
    "apres le dejeuner",   /*  2 - apres le dejeuner   */
    "dans l'avant-midi",   /*  3 - dans l'avant-midi   */
    "avant le diner",      /*  4 - avant le diner      */
    "au diner",            /*  5 - au diner            */
    "apres le diner",      /*  6 - apres le diner      */
    "dans l'apres-midi",   /*  7 - dans l'apres-midi   */
    "avant le souper",     /*  8 - avant le souper     */
    "au souper",           /*  9 - au souper           */
    "apres le souper",     /* 10 - apres le souper     */
    "dans la soiree",      /* 11 - dans la soiree      */
    "en debut de nuit",    /* 12 - en debut de nuit    */
    "en milieu de nuit",   /* 13 - en milieu de nuit   */
    "en fin de nuit"       /* 14 - en fin de nuit      */
};
static const std::string s_LibelleInconnu = "inconnu";
static const int         s_NbMoments      = 15;

/* =========================================================
 * NORMALISATION : accents Windows-1252 -> ASCII minuscule
 * ========================================================= */

static std::string normaliser(const std::string& src)
{
    std::string dst;
    dst.reserve(src.size());
    for (unsigned char c : src) {
        if      (c == 0xE9 || c == 0xE8 || c == 0xEA || c == 0xEB) dst += 'e';
        else if (c == 0xE0 || c == 0xE2)                            dst += 'a';
        else if (c == 0xF4)                                          dst += 'o';
        else if (c == 0xF9 || c == 0xFB)                            dst += 'u';
        else if (c == 0xEE || c == 0xEF)                            dst += 'i';
        else if (c == 0xE7)                                          dst += 'c';
        else if (c == 0xC9 || c == 0xC8 || c == 0xCA || c == 0xCB) dst += 'e';
        else if (c == 0xC0 || c == 0xC2)                            dst += 'a';
        else if (c == 0xD4)                                          dst += 'o';
        else if (c == 0xD9 || c == 0xDB)                            dst += 'u';
        else if (c == 0xCE || c == 0xCF)                            dst += 'i';
        else if (c == 0xC7)                                          dst += 'c';
        else if (c < 128)  dst += static_cast<char>(std::tolower(c));
        /* bytes >= 128 non reconnus : ignores */
    }
    return dst;
}

/* =========================================================
 * MOMENTS
 * ========================================================= */

Moment momentDepuisChaine(const std::string& s)
{
    std::string norm = normaliser(s);
    /* trim espaces avant/apres */
    auto debut = norm.find_first_not_of(" \t");
    auto fin   = norm.find_last_not_of(" \t");
    if (debut == std::string::npos) return Moment::Inconnu;
    norm = norm.substr(debut, fin - debut + 1);

    for (int i = 0; i < s_NbMoments; ++i) {
        if (norm == s_LibellesMoments[i])
            return static_cast<Moment>(i);
    }
    return Moment::Inconnu;
}

const std::string& momentVersLibelle(Moment m)
{
    int idx = static_cast<int>(m);
    if (idx >= 0 && idx < s_NbMoments)
        return s_LibellesMoments[idx];
    return s_LibelleInconnu;
}

/* =========================================================
 * MEDICAMENT
 * ========================================================= */

bool Medicament::codeValide(const std::string& c)
{
    if (c.size() != 26) return false;
    for (char ch : c) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= '2' && ch <= '7')))
            return false;
    }
    return true;
}

/* =========================================================
 * PATIENT
 * ========================================================= */

void Patient::ajouterPrescription(const Prescription& pr)
{
    /* Insertion triee par valeur numerique du moment */
    auto it = std::lower_bound(
        prescriptions.begin(), prescriptions.end(), pr,
        [](const Prescription& a, const Prescription& b) {
            return static_cast<int>(a.moment) < static_cast<int>(b.moment);
        });
    prescriptions.insert(it, pr);
}

bool Patient::aMoment(Moment m) const
{
    for (const auto& pr : prescriptions)
        if (pr.moment == m) return true;
    return false;
}

/* =========================================================
 * CHAMBRE
 * ========================================================= */

Chambre::~Chambre()
{
    for (Patient* p : lits)
        delete p;
}

bool Chambre::admettrePatient(Patient* p, int numLit)
{
    if (!p) return false;
    int idx = numLit - 1; /* 0-based */
    if (idx < 0 || idx >= nbLits) return false;
    if (lits[idx] != nullptr)    return false; /* lit deja occupe */
    if (genreChambre != '\0' && genreChambre != p->genre) return false; /* mixite */

    lits[idx]    = p;
    if (genreChambre == '\0') genreChambre = p->genre;
    return true;
}

bool Chambre::estOccupee() const
{
    for (const Patient* p : lits)
        if (p != nullptr) return true;
    return false;
}

/* =========================================================
 * AILE
 * ========================================================= */

Aile::~Aile()
{
    for (Chambre* ch : chambres)
        delete ch;
}

void Aile::ajouterChambre(Chambre* ch)
{
    if (!ch) return;
    /* Insertion triee par numero */
    auto it = std::lower_bound(
        chambres.begin(), chambres.end(), ch,
        [](const Chambre* a, const Chambre* b) {
            return a->numero < b->numero;
        });
    chambres.insert(it, ch);
}

Chambre* Aile::trouverChambre(int numero) const
{
    /* Les chambres sont triees par numero (cf. ajouterChambre) : recherche binaire */
    Chambre cle(numero, 1); /* objet temporaire pour la comparaison */
    auto it = std::lower_bound(
        chambres.begin(), chambres.end(), &cle,
        [](const Chambre* a, const Chambre* b) { return a->numero < b->numero; });
    if (it != chambres.end() && (*it)->numero == numero)
        return *it;
    return nullptr;
}

/* =========================================================
 * HOPITAL
 * ========================================================= */

Hopital::~Hopital()
{
    for (Aile* a       : ailes)       delete a;
    for (Medicament* m : medicaments) delete m;
}

/* ---- Ailes ---- */

void Hopital::ajouterAile(Aile* a)
{
    if (a) ailes.push_back(a);
}

Aile* Hopital::trouverAile(const std::string& nom) const
{
    std::string normNom = normaliser(nom);
    for (Aile* a : ailes)
        if (normaliser(a->nom) == normNom) return a;
    return nullptr;
}

/* ---- Medicaments ---- */

void Hopital::ajouterMedicament(Medicament* m)
{
    if (m) medicaments.push_back(m);
}

Medicament* Hopital::trouverMedicamentParCode(const std::string& code) const
{
    for (Medicament* m : medicaments)
        if (m->code == code) return m;
    return nullptr;
}

Medicament* Hopital::trouverMedicamentParNom(const std::string& nom) const
{
    std::string normNom = normaliser(nom);
    for (Medicament* m : medicaments)
        if (normaliser(m->nom) == normNom) return m;
    return nullptr;
}

/* ---- Patients ---- */

Patient* Hopital::trouverPatient(const std::string& nom) const
{
    std::string normNom = normaliser(nom);
    for (const Aile* a : ailes)
        for (const Chambre* ch : a->chambres)
            for (Patient* p : ch->lits)
                if (p && normaliser(p->nom) == normNom)
                    return p;
    return nullptr;
}

