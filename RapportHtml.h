/**
 * RapportHtml.h
 * Generateur du rapport HTML de medication, heritant de CExportateurHtml.
 *
 * Structure du rapport :
 *   - Barre de filtres (Tous / Occupes / Vides) + compteur JS
 *   - Section par aile
 *       Sous-section par chambre (triee par numero)
 *         Tableau de TOUS les lits (occupes ET vides)
 *           <tr class="lit occupe"> ou <tr class="lit vide">
 *   - Script JS de filtrage dynamique en fin de body
 */

#ifndef RAPPORT_HTML_H
#define RAPPORT_HTML_H

#include "Fichier.h"
#include "Hopital.h"

class RapportHtml : public CExportateurHtml
{
public:
    /**
     * Construit le generateur de rapport.
     * @param hopital  Reference const sur l'hopital entierement charge.
     */
    explicit RapportHtml(const Hopital& hopital);
    ~RapportHtml() override = default;

protected:
    /** Surcharge : CSS specifique au rapport hospitalier. */
    bool GenererCodeCss() override;

    /** Surcharge : corps HTML (ailes/chambres/tous les lits + JS filtre). */
    bool GenererCorps() override;

private:
    const Hopital& m_hopital;

    /** Retourne le nom du medicament depuis son code, ou le code brut si inconnu. */
    const std::string& nomMedicament(const std::string& code) const;

    /** Cache pour les codes medicament inexistants. */
    mutable std::string m_cacheNomInconnu;
};

#endif /* RAPPORT_HTML_H */
