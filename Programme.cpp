/**
 * Programme.cpp
 * Point d'entree du programme de gestion hospitaliere.
 *
 * Usage :
 *   GestionPatients.exe [statiques.txt] [dynamiques.txt] [rapport.html]
 *
 * Defaults :
 *   statiques.txt  -> _enonce/statiques.txt
 *   dynamiques.txt -> _enonce/dynamiques.txt
 *   rapport.html   -> rapport.html
 *
 * Flux :
 *   1. Charger statiques.txt  -> remplir Hopital (ailes, chambres, medicaments)
 *   2. Charger dynamiques.txt -> remplir Hopital (patients, prescriptions)
 *   3. Afficher le bilan console (lignes acceptees / ignorees / total)
 *   4. Generer rapport.html   -> filtrage JS integre, ouvrir dans le navigateur
 *
 * Logs d'erreurs (lignes ignorees) -> stderr
 */

#include "BisConsole.h"
#include "Fichier.h"
#include "Hopital.h"
#include "ChargeurStatiques.h"
#include "ChargeurDynamiques.h"
#include "RapportHtml.h"
#include <cstdio>

/* =========================================================
 * Chemins par defaut
 * ========================================================= */

static const char* DEFAUT_STATIQUES  = "_enonce/statiques.txt";
static const char* DEFAUT_DYNAMIQUES = "_enonce/dynamiques.txt";
static const char* DEFAUT_RAPPORT    = "rapport.html";

/* =========================================================
 * main
 * ========================================================= */

int main(int argc, char* argv[])
{
    /* --- Parametres --- */
    const char* cheminStatiques  = (argc >= 2) ? argv[1] : DEFAUT_STATIQUES;
    const char* cheminDynamiques = (argc >= 3) ? argv[2] : DEFAUT_DYNAMIQUES;
    const char* cheminRapport    = (argc >= 4) ? argv[3] : DEFAUT_RAPPORT;

    BisPrintF("\n=== Gestion Patients Hospitaliers ===\n\n");
    BisPrintF("Fichier statiques  : %s\n", cheminStatiques);
    BisPrintF("Fichier dynamiques : %s\n", cheminDynamiques);
    BisPrintF("Rapport HTML       : %s\n\n", cheminRapport);

    /* --- Creation du modele --- */
    Hopital hopital;

    /* -------------------------------------------------------
     * Phase 1 : Chargement des donnees statiques
     * ----------------------------------------------------- */
    BisPrintF("--- Phase 1 : chargement statiques ---\n");
    fprintf(stderr, "\n--- Parsing de '%s' ---\n", cheminStatiques);

    ChargeurStatiques chargeurStat(hopital, cheminStatiques);
    if (!chargeurStat.Charger(cheminStatiques)) {
        fprintf(stderr, "[ERREUR] Impossible d'ouvrir '%s'\n", cheminStatiques);
        return 1;
    }

    BisPrintF("  -> %zu aile(s) chargees.\n\n", hopital.ailes.size());

    /* -------------------------------------------------------
     * Phase 2 : Chargement des donnees dynamiques
     * ----------------------------------------------------- */
    BisPrintF("--- Phase 2 : chargement dynamiques ---\n");
    fprintf(stderr, "\n--- Parsing de '%s' ---\n", cheminDynamiques);

    ChargeurDynamiques chargeurDyn(hopital, cheminDynamiques);
    if (!chargeurDyn.Charger(cheminDynamiques)) {
        fprintf(stderr, "[ERREUR] Impossible d'ouvrir '%s'\n", cheminDynamiques);
        return 1;
    }

    BisPrintF("  -> Patients et prescriptions charges.\n\n");

    /* -------------------------------------------------------
     * Bilan du chargement
     * ----------------------------------------------------- */
    {
        int totalAnalyses = chargeurStat.nbAnalyses() + chargeurDyn.nbAnalyses();
        int totalAcceptes = chargeurStat.nbAcceptes() + chargeurDyn.nbAcceptes();
        int totalIgnores  = chargeurStat.nbIgnores()  + chargeurDyn.nbIgnores();

        BisPrintF("\n");
        BisConsoleSetTextColor(Cyan);
        BisPrintF("============================================\n");
        BisPrintF("        Bilan du chargement des donnees    \n");
        BisPrintF("============================================\n");
        BisConsoleSetTextColor(White);
        BisPrintF("\n");

        /* --- Statiques --- */
        BisConsoleSetTextColor(Yellow);
        BisPrintF("  Statiques (%s)\n", cheminStatiques);
        BisConsoleSetTextColor(White);
        BisPrintF("    Lignes analysees  : %d\n", chargeurStat.nbAnalyses());
        BisConsoleSetTextColor(Green);
        BisPrintF("    Lignes acceptees  : %d\n", chargeurStat.nbAcceptes());
        BisConsoleSetTextColor(Red);
        BisPrintF("    Lignes ignorees   : %d\n", chargeurStat.nbIgnores());
        BisConsoleSetTextColor(White);
        BisPrintF("\n");

        /* --- Dynamiques --- */
        BisConsoleSetTextColor(Yellow);
        BisPrintF("  Dynamiques (%s)\n", cheminDynamiques);
        BisConsoleSetTextColor(White);
        BisPrintF("    Lignes analysees  : %d\n", chargeurDyn.nbAnalyses());
        BisConsoleSetTextColor(Green);
        BisPrintF("    Lignes acceptees  : %d\n", chargeurDyn.nbAcceptes());
        BisConsoleSetTextColor(Red);
        BisPrintF("    Lignes ignorees   : %d\n", chargeurDyn.nbIgnores());
        BisConsoleSetTextColor(White);
        BisPrintF("\n");

        /* --- Total --- */
        BisConsoleSetTextColor(Cyan);
        BisPrintF("  TOTAL\n");
        BisConsoleSetTextColor(White);
        BisPrintF("    Lignes analysees  : %d\n", totalAnalyses);
        BisConsoleSetTextColor(Green);
        BisPrintF("    Lignes acceptees  : %d\n", totalAcceptes);
        BisConsoleSetTextColor(Red);
        BisPrintF("    Lignes ignorees   : %d\n", totalIgnores);
        BisConsoleSetTextColor(White);
        BisPrintF("\n");

        BisConsoleSetTextColor(DarkGray);
        BisPrintF("  Appuyez sur une touche pour generer le rapport...");
        BisConsoleSetTextColor(White);
        BisGetCh();
        BisPrintF("\n");
    }

    /* -------------------------------------------------------
     * Phase 3 : Generation du rapport HTML (filtrage JS integre)
     * ----------------------------------------------------- */
    BisPrintF("\n--- Phase 3 : generation du rapport HTML ---\n");
    fprintf(stderr, "\n--- Generation du rapport ---\n");

    RapportHtml rapport(hopital);
    if (!rapport.Generer(cheminRapport, "Rapport de M\xE9""dication Hospitalier"))
    {
        fprintf(stderr, "[ERREUR] Impossible de generer '%s'\n", cheminRapport);
        return 1;
    }

    BisPrintF("  -> Rapport genere : %s\n", cheminRapport);
    BisPrintF("  -> Le rapport contient tous les lits (occupes et vides).\n");
    BisPrintF("  -> Utilisez les boutons dans la page pour filtrer.\n\n");

    /* Ouvrir le rapport dans le navigateur par defaut (Windows) */
    Fichier_OuvrirDocument(cheminRapport);

    BisPrintF("=== Programme termine avec succes ===\n");
    return 0;
}
