/**
 * Hopital.h
 * Modele de donnees complet pour le systeme de gestion hospitaliere.
 *
 * Hierarchie :
 *   Hopital
 *     -> Aile          (nom unique)
 *          -> Chambre   (numero unique / aile, 1..4 lits, genre homogene)
 *               -> Lit  (numero 1-based, 1 patient max)
 *                    -> Patient (nom unique global, genre M/F)
 *                         -> Prescription (medicament + moment + quantite)
 *     -> Medicament    (code 26 chars A-Z/2-7, nom unique)
 */

#ifndef HOPITAL_H
#define HOPITAL_H

#include <string>
#include <vector>
#include <map>
#include <algorithm>

/* =========================================================
 * MOMENTS DE LA JOURNEE  (ordre chronologique 0..14)
 * Source : enonce.txt tableau des 15 moments
 * ========================================================= */

enum class Moment : int
{
    AvantDejeuner   = 0,   /* avant le dejeuner  */
    AuDejeuner      = 1,   /* au dejeuner         */
    ApresDejeuner   = 2,   /* apres le dejeuner   */
    DansLAvantMidi  = 3,   /* dans l'avant-midi   */
    AvantDiner      = 4,   /* avant le diner      */
    AuDiner         = 5,   /* au diner            */
    ApresDiner      = 6,   /* apres le diner      */
    DansLapresMidi  = 7,   /* dans l'apres-midi   */
    AvantSouper     = 8,   /* avant le souper     */
    AuSouper        = 9,   /* au souper           */
    ApresSouper     = 10,  /* apres le souper     */
    DansLaSoiree    = 11,  /* dans la soiree      */
    EnDebutDeNuit   = 12,  /* en debut de nuit    */
    EnMilieuDeNuit  = 13,  /* en milieu de nuit   */
    EnFinDeNuit     = 14,  /* en fin de nuit      */
    Inconnu         = -1
};

/* =========================================================
 * UTILITAIRES MOMENTS
 * ========================================================= */

/**
 * Convertit une chaine lue dans le fichier (avec accents Windows-1252)
 * vers la valeur Moment correspondante. Retourne Moment::Inconnu si invalide.
 */
Moment momentDepuisChaine(const std::string& s);

/** Retourne le libelle affichable (sans accents) d'un Moment. */
const std::string& momentVersLibelle(Moment m);

/* =========================================================
 * PRESCRIPTION
 * ========================================================= */

struct Prescription
{
    std::string codeMedicament; /**< Code 26 chars, reference dans Medicament */
    Moment      moment;
    int         quantite;       /**< 1..3 */

    Prescription(const std::string& code, Moment m, int q)
        : codeMedicament(code), moment(m), quantite(q) {}
};

/* =========================================================
 * MEDICAMENT (issu de statiques.txt)
 * ========================================================= */

struct Medicament
{
    std::string code; /**< 26 chars exactement, A-Z et 2-7 */
    std::string nom;

    Medicament(const std::string& c, const std::string& n)
        : code(c), nom(n) {}

    /** Valide le code : 26 chars, chacun dans [A-Z, 2-7] */
    static bool codeValide(const std::string& c);
};

/* =========================================================
 * PATIENT
 * ========================================================= */

struct Patient
{
    std::string          nom;
    char                 genre;             /**< 'M' ou 'F' */
    int                  numeroLit;         /**< 1-based */
    std::vector<Prescription> prescriptions; /**< triees par moment */

    Patient(const std::string& n, char g, int lit)
        : nom(n), genre(g), numeroLit(lit) {}

    /** Ajoute une prescription en maintenant l'ordre chronologique. */
    void ajouterPrescription(const Prescription& pr);

    /** Retourne true si ce patient a deja une prescription pour ce moment. */
    bool aMoment(Moment m) const;
};

/* =========================================================
 * CHAMBRE
 * ========================================================= */

class Chambre
{
public:
    int    numero;          /**< Numero unique au sein de l'aile */
    int    nbLits;          /**< 1..4 */
    char   genreChambre;    /**< 'M', 'F' ou '\0' si vide */

    /**
     * Tableau indexe 0..nbLits-1 de pointeurs sur Patient.
     * nullptr = lit vide.
     */
    std::vector<Patient*> lits;

    Chambre(int num, int nb)
        : numero(num), nbLits(nb), genreChambre('\0')
    {
        lits.assign(nb, nullptr);
    }

    ~Chambre();

    /** Tente d'admettre un patient dans le lit specifie (1-based). */
    bool admettrePatient(Patient* p, int numLit);

    /** Retourne true si au moins un lit est occupe. */
    bool estOccupee() const;
};

/* =========================================================
 * AILE
 * ========================================================= */

class Aile
{
public:
    std::string nom;
    std::vector<Chambre*> chambres; /**< triees par numero */

    explicit Aile(const std::string& n) : nom(n) {}
    ~Aile();

    /** Ajoute une chambre en maintenant l'ordre croissant par numero. */
    void ajouterChambre(Chambre* ch);

    /** Cherche une chambre par numero. nullptr si absente. */
    Chambre* trouverChambre(int numero) const;
};

/* =========================================================
 * HOPITAL  (racine du modele)
 * ========================================================= */

class Hopital
{
public:
    std::vector<Aile*>       ailes;
    std::vector<Medicament*> medicaments;

    Hopital()  = default;
    ~Hopital();

    /* ---- Ailes ---- */
    void   ajouterAile(Aile* a);
    Aile*  trouverAile(const std::string& nom) const;

    /* ---- Medicaments ---- */
    void        ajouterMedicament(Medicament* m);
    Medicament* trouverMedicamentParCode(const std::string& code) const;
    Medicament* trouverMedicamentParNom(const std::string& nom)  const;

    /* ---- Patients (recherche globale) ---- */
    Patient* trouverPatient(const std::string& nom) const;

};

#endif /* HOPITAL_H */
