/**
 * RapportHtml.cpp
 * Generation du rapport HTML de medication avec filtrage dynamique JS.
 *
 * Chaque lit est rendu sous forme d'une ligne <tr> :
 *   - lit occupe : <tr class="lit occupe">
 *   - lit vide   : <tr class="lit vide">
 *
 * Le JavaScript en fin de body permet de filtrer sans recharger la page.
 */

#include "RapportHtml.h"

/* =========================================================
 * Constructeur
 * ========================================================= */

RapportHtml::RapportHtml(const Hopital& hopital)
    : m_hopital(hopital)
{}

/* =========================================================
 * nomMedicament
 * ========================================================= */

const std::string& RapportHtml::nomMedicament(const std::string& code) const
{
    const Medicament* m = m_hopital.trouverMedicamentParCode(code);
    if (m) return m->nom;
    m_cacheNomInconnu = code;
    return m_cacheNomInconnu;
}

/* =========================================================
 * GenererCodeCss
 * ========================================================= */

bool RapportHtml::GenererCodeCss()
{
    /* CSS de base fourni par le parent */
    CExportateurHtml::GenererCodeCss();

    /* ---- Mise en page generale ---- */
    Ecrire("body { font-family: Arial, sans-serif; background:#f4f6f8; margin:0; padding:0; }\n");
    Ecrire("h2 { background:#2c3e50; color:#ecf0f1; padding:8px 16px; margin:0 0 12px 0; border-radius:4px; }\n");
    Ecrire("h3 { background:#34495e; color:#ecf0f1; padding:6px 14px; margin:8px 0 6px 0; border-radius:3px; }\n");
    Ecrire(".aile { margin:20px; padding:16px; background:#fff; border-radius:6px; box-shadow:0 2px 4px rgba(0,0,0,0.15); }\n");
    Ecrire(".chambre { margin:10px 0; padding:10px; background:#ecf0f1; border-radius:4px; }\n");
    Ecrire(".chambre-info { color:#7f8c8d; font-size:0.9em; margin-left:6px; }\n");

    /* ---- Tableau ---- */
    Ecrire("table { border-collapse:collapse; width:98%%; margin:6px auto; table-layout:fixed; }\n");
    Ecrire("th { background:#2980b9; color:#fff; padding:7px 10px; text-align:left; }\n");
    Ecrire("td { padding:6px 10px; border-bottom:1px solid #ddd; vertical-align:top; }\n");
    Ecrire("th:nth-child(1), td:nth-child(1) { width:5%%;  text-align:center; }\n"); /* Lit     */
    Ecrire("th:nth-child(2), td:nth-child(2) { width:20%%; }\n");                    /* Patient */
    Ecrire("th:nth-child(3), td:nth-child(3) { width:8%%;  text-align:center; }\n"); /* Genre   */
    Ecrire("th:nth-child(4), td:nth-child(4) { width:35%%; }\n");                    /* Prescriptions */
    Ecrire("th:nth-child(5), td:nth-child(5) { width:5%%;  text-align:center; }\n"); /* Genre admis   */

    /* ---- Lignes de lit ---- */
    Ecrire("tr.occupe td { background:#eaf4fb; }\n");
    Ecrire("tr.occupe:hover td { background:#d4eaf7; }\n");
    Ecrire("tr.vide td { background:#eafaf1; }\n");
    Ecrire("tr.vide:hover td { background:#d4f5e4; }\n");

    /* ---- Badges genre ---- */
    Ecrire(".badge-genre { display:inline-block; padding:2px 8px; border-radius:10px; font-size:0.85em; color:#fff; }\n");
    Ecrire(".badge-M { background:#2980b9; }\n");
    Ecrire(".badge-F { background:#e91e8c; }\n");
    Ecrire(".badge-vide { background:#27ae60; color:#fff; font-style:italic; padding:2px 8px; border-radius:10px; font-size:0.85em; }\n");

    /* ---- Quantite prescription ---- */
    Ecrire(".qte { font-weight:bold; color:#e74c3c; }\n");

    /* ---- Barre de filtre ---- */
    Ecrire("#barre-filtre { position:sticky; top:0; z-index:100; background:#2c3e50; padding:10px 20px; display:flex; align-items:center; gap:10px; flex-wrap:wrap; }\n");
    Ecrire("#barre-filtre b { color:#ecf0f1; font-size:1em; margin-right:4px; }\n");
    Ecrire("#barre-filtre button { padding:6px 16px; border:none; border-radius:20px; cursor:pointer; font-size:0.9em; font-weight:bold; transition:opacity 0.2s; }\n");
    Ecrire("#barre-filtre button:hover { opacity:0.85; }\n");
    Ecrire(".btn-tous    { background:#95a5a6; color:#fff; }\n");
    Ecrire(".btn-occupes { background:#2980b9; color:#fff; }\n");
    Ecrire(".btn-vides   { background:#27ae60; color:#fff; }\n");
    Ecrire("#barre-filtre button.actif { outline:3px solid #f39c12; }\n");

    /* ---- Compteur de stats ---- */
    Ecrire("#stats { background:#34495e; color:#ecf0f1; padding:6px 20px; font-size:0.92em; letter-spacing:0.03em; }\n");
    Ecrire("#stats span { font-weight:bold; margin:0 4px; }\n");

    return true;
}

/* =========================================================
 * GenererCorps
 * ========================================================= */

bool RapportHtml::GenererCorps()
{
    /* ----------------------------------------------------------
     * Barre de filtre (sticky en haut de page)
     * ---------------------------------------------------------- */
    EcrireIndent();
    Ecrire("<div id=\"barre-filtre\">\n");
    IncIndent();
    EcrireIndent();
    Ecrire("<b>Afficher :</b>\n");
    EcrireIndent();
    Ecrire("<button class=\"btn-tous    actif\" onclick=\"filtrer('tous',    this)\">Tous les lits</button>\n");
    EcrireIndent();
    Ecrire("<button class=\"btn-occupes\"       onclick=\"filtrer('occupes', this)\">Lits occup&eacute;s</button>\n");
    EcrireIndent();
    Ecrire("<button class=\"btn-vides\"         onclick=\"filtrer('vides',   this)\">Lits vides</button>\n");
    DecIndent();
    EcrireIndent();
    Ecrire("</div>\n");

    /* Bandeau de statistiques */
    EcrireIndent();
    Ecrire("<div id=\"stats\"></div>\n\n");

    /* ----------------------------------------------------------
     * Corps : toutes les ailes > chambres > lits
     * ---------------------------------------------------------- */
    int aileIdx = 0;

    for (const Aile* aile : m_hopital.ailes)
    {
        ++aileIdx;

        EcrireIndent();
        Ecrire("<section class=\"aile\">\n");
        IncIndent();

        EcrireIndent();
        Ecrire("<h2>Aile %d &mdash; %s</h2>\n", aileIdx, aile->nom.c_str());

        /* --- Chambres (deja triees par numero) --- */
        for (const Chambre* ch : aile->chambres)
        {
            /* Libelle du genre admis */
            const char* labelGenre  = "";
            const char* genreAdmis  = "Mixte";
            if      (ch->genreChambre == 'M') { labelGenre = " &mdash; Hommes"; genreAdmis = "H"; }
            else if (ch->genreChambre == 'F') { labelGenre = " &mdash; Femmes"; genreAdmis = "F"; }

            EcrireIndent();
            Ecrire("<div class=\"chambre\">\n");
            IncIndent();

            EcrireIndent();
            Ecrire("<h3>Chambre %d <span class=\"chambre-info\">(%d lit%s%s)</span></h3>\n",
                   ch->numero,
                   ch->nbLits,
                   ch->nbLits > 1 ? "s" : "",
                   labelGenre);

            /* Tableau unique pour tous les lits de la chambre */
            EcrireIndent();
            Ecrire("<table>\n");
            IncIndent();

            EcrireIndent();
            Ecrire("<tr>"
                   "<th>Lit</th>"
                   "<th>Patient</th>"
                   "<th>Genre</th>"
                   "<th>Prescriptions (moment &mdash; m&eacute;dicament &mdash; qte)</th>"
                   "<th>Admis</th>"
                   "</tr>\n");

            /* --- Ligne par lit (occupe OU vide) --- */
            for (int i = 0; i < ch->nbLits; ++i)
            {
                const Patient* p = ch->lits[i];

                if (p)
                {
                    /* ---- LIT OCCUPE ---- */
                    EcrireIndent();
                    Ecrire("<tr class=\"lit occupe\">\n");
                    IncIndent();

                    /* Colonne : numero de lit */
                    EcrireIndent();
                    Ecrire("<td>%d</td>\n", i + 1);

                    /* Colonne : nom patient */
                    EcrireIndent();
                    Ecrire("<td>%s</td>\n", p->nom.c_str());

                    /* Colonne : badge genre */
                    EcrireIndent();
                    Ecrire("<td><span class=\"badge-genre badge-%c\">%c</span></td>\n",
                           p->genre, p->genre);

                    /* Colonne : prescriptions */
                    EcrireIndent();
                    if (p->prescriptions.empty())
                    {
                        Ecrire("<td><em style=\"color:#7f8c8d;\">(aucune prescription)</em></td>\n");
                    }
                    else
                    {
                        Ecrire("<td>\n");
                        IncIndent();
                        for (const Prescription& pr : p->prescriptions)
                        {
                            const std::string& libMoment = momentVersLibelle(pr.moment);
                            const std::string& libMed    = nomMedicament(pr.codeMedicament);
                            EcrireIndent();
                            Ecrire("%s &mdash; %s &mdash; <span class=\"qte\">x%d</span><br>\n",
                                   libMoment.c_str(), libMed.c_str(), pr.quantite);
                        }
                        DecIndent();
                        EcrireIndent();
                        Ecrire("</td>\n");
                    }

                    /* Colonne : genre admis */
                    EcrireIndent();
                    Ecrire("<td>%s</td>\n", genreAdmis);

                    DecIndent();
                    EcrireIndent();
                    Ecrire("</tr>\n");
                }
                else
                {
                    /* ---- LIT VIDE ---- */
                    EcrireIndent();
                    Ecrire("<tr class=\"lit vide\">\n");
                    IncIndent();

                    /* Colonne : numero de lit */
                    EcrireIndent();
                    Ecrire("<td>%d</td>\n", i + 1);

                    /* Colonne : patient (vide) */
                    EcrireIndent();
                    Ecrire("<td><span class=\"badge-vide\">Disponible</span></td>\n");

                    /* Colonne : genre (vide) */
                    EcrireIndent();
                    Ecrire("<td>&mdash;</td>\n");

                    /* Colonne : prescriptions (vide) */
                    EcrireIndent();
                    Ecrire("<td>&mdash;</td>\n");

                    /* Colonne : genre admis */
                    EcrireIndent();
                    Ecrire("<td>%s</td>\n", genreAdmis);

                    DecIndent();
                    EcrireIndent();
                    Ecrire("</tr>\n");
                }
            }

            DecIndent();
            EcrireIndent();
            Ecrire("</table>\n");

            DecIndent();
            EcrireIndent();
            Ecrire("</div>\n"); /* .chambre */
        }

        DecIndent();
        EcrireIndent();
        Ecrire("</section>\n\n");
    }

    /* ----------------------------------------------------------
     * Script JavaScript de filtrage dynamique
     * ---------------------------------------------------------- */
    EcrireIndent();
    Ecrire("<script>\n");
    IncIndent();

    EcrireIndent();
    Ecrire("function filtrer(type, btn)\n");
    EcrireIndent();
    Ecrire("{\n");
    IncIndent();

    /* Retirer la classe "actif" de tous les boutons */
    EcrireIndent();
    Ecrire("document.querySelectorAll('#barre-filtre button')\n");
    EcrireIndent();
    Ecrire("    .forEach(function(b) { b.classList.remove('actif'); });\n");
    EcrireIndent();
    Ecrire("if (btn) btn.classList.add('actif');\n\n");

    /* Afficher/masquer les lignes */
    EcrireIndent();
    Ecrire("let lits = document.querySelectorAll('.lit');\n");
    EcrireIndent();
    Ecrire("lits.forEach(function(lit)\n");
    EcrireIndent();
    Ecrire("{\n");
    IncIndent();
    EcrireIndent();
    Ecrire("lit.style.display = 'table-row';\n");
    EcrireIndent();
    Ecrire("if (type === 'occupes' && !lit.classList.contains('occupe'))\n");
    EcrireIndent();
    Ecrire("    lit.style.display = 'none';\n");
    EcrireIndent();
    Ecrire("if (type === 'vides' && !lit.classList.contains('vide'))\n");
    EcrireIndent();
    Ecrire("    lit.style.display = 'none';\n");
    DecIndent();
    EcrireIndent();
    Ecrire("});\n\n");

    /* Masquer les sections (aile/chambre) qui n'ont plus aucune ligne visible */
    EcrireIndent();
    Ecrire("document.querySelectorAll('.chambre').forEach(function(chambre)\n");
    EcrireIndent();
    Ecrire("{\n");
    IncIndent();
    EcrireIndent();
    Ecrire("let visible = chambre.querySelectorAll('.lit:not([style*=\"none\"])');\n");
    EcrireIndent();
    Ecrire("chambre.style.display = visible.length ? '' : 'none';\n");
    DecIndent();
    EcrireIndent();
    Ecrire("});\n");
    EcrireIndent();
    Ecrire("document.querySelectorAll('.aile').forEach(function(aile)\n");
    EcrireIndent();
    Ecrire("{\n");
    IncIndent();
    EcrireIndent();
    Ecrire("let visible = aile.querySelectorAll('.chambre:not([style*=\"none\"])');\n");
    EcrireIndent();
    Ecrire("aile.style.display = visible.length ? '' : 'none';\n");
    DecIndent();
    EcrireIndent();
    Ecrire("});\n\n");

    EcrireIndent();
    Ecrire("calculerStats();\n");

    DecIndent();
    EcrireIndent();
    Ecrire("}\n\n");

    /* Fonction calculerStats */
    EcrireIndent();
    Ecrire("function calculerStats()\n");
    EcrireIndent();
    Ecrire("{\n");
    IncIndent();
    EcrireIndent();
    Ecrire("let total   = document.querySelectorAll('.lit').length;\n");
    EcrireIndent();
    Ecrire("let occupes = document.querySelectorAll('.lit.occupe').length;\n");
    EcrireIndent();
    Ecrire("let vides   = document.querySelectorAll('.lit.vide').length;\n");
    EcrireIndent();
    Ecrire("document.getElementById('stats').innerHTML =\n");
    EcrireIndent();
    Ecrire("    'Total lits\u00a0: <span>' + total   + '</span>'\n");
    EcrireIndent();
    Ecrire("  + ' &nbsp;|&nbsp; Occup\u00e9s\u00a0: <span style=\"color:#5dade2\">' + occupes + '</span>'\n");
    EcrireIndent();
    Ecrire("  + ' &nbsp;|&nbsp; Libres\u00a0: <span style=\"color:#58d68d\">'  + vides   + '</span>';\n");
    DecIndent();
    EcrireIndent();
    Ecrire("}\n\n");

    /* Appel initial au chargement */
    EcrireIndent();
    Ecrire("calculerStats();\n");

    DecIndent();
    EcrireIndent();
    Ecrire("</script>\n");

    return true;
}
