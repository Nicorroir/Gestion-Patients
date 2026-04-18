#include "BisConsole.h"
#include <time.h>
#include <Windows.h>
#include "Chaine.h"
#include "Fichier.h"

/// <summary>
/// Constructeur par défaut
/// </summary>
CChargeurCsv::CChargeurCsv()
	:m_TailleLigne(0), m_LongueurLigne(0), m_Ligne(NULL)
	, m_TailleChamps(0), m_NombreChamps(0), m_Champs(NULL)
{
}

/// <summary>
/// Destructeur
/// </summary>
CChargeurCsv::~CChargeurCsv()
{
	if (m_Champs != NULL)
	{
		free(m_Champs);
		m_Champs = NULL;
	}
	if (m_Ligne != NULL)
	{
		free(m_Ligne);
		m_Ligne = NULL;
	}
}

/// <summary>
/// Méthode de traitement des champs de chaque ligne lue
/// </summary>
/// <param name="nombreChamps">Nombre de champs de la ligne lue</param>
/// <param name="champs">Tableau des champs de la ligne lue</param>
/// <returns>Vrai pour indiquer que l'on désire continuer le traitement des prochaines lignes du fichier CSV, sinon faux pour indiquer que l'on veut l'arrêt immédiat du chargement des données du fichier CSV</returns>
bool CChargeurCsv::TraiterChamps(size_t nombreChamps, char** champs)
{
	return true;
}

/// <summary>
/// Permet de lire un fichier texte/csv afin de pouvoir en traiter chaque ligne, à travers les appels de la méthode TraiterChamps pour chaque ligne lue
/// </summary>
/// <param name="nomFichier">Nom du fichier à lire</param>
/// <param name="separateur">Caractère séparateur (par défaut le caractère de tabulation)</param>
/// <returns>Vrai si la lecture et le traitement du fichier a pu se faire, sinon faux</returns>
bool CChargeurCsv::Charger(const char* nomFichier, char separateur)
{
	const size_t tailleBuffer = 20;
	char buffer[tailleBuffer + 1];
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	if (separateur == 0) return false;
	FILE* fichier;
	fichier = fopen(nomFichier, "rt");
	if (fichier == NULL) return false;
	m_LongueurLigne = 0;
	bool reussite = true;
	while (true)
	{
		if (fgets(buffer, tailleBuffer, fichier) == NULL)
		{
			reussite = feof(fichier);
			break;
		}
		bool finDeLigne = false;
		size_t longueurBuffer = strlen(buffer);
		if ((longueurBuffer >= 1) && (buffer[longueurBuffer - 1] == '\n'))
		{
			buffer[--longueurBuffer] = 0;
			finDeLigne = true;
		}
		else if (feof(fichier))
		{
			finDeLigne = true;
		}
		size_t nouvelleLongueurLigne = m_LongueurLigne + longueurBuffer;
		if (nouvelleLongueurLigne > m_TailleLigne)
		{
			size_t nouvelleTailleLigne = (nouvelleLongueurLigne + 1) * sizeof(char);
			void* nouvelleAdresse = (m_Ligne == NULL) ? malloc(nouvelleTailleLigne) : realloc(m_Ligne, nouvelleTailleLigne);
			if (nouvelleAdresse == NULL)
			{
				reussite = false;
				break;
			}
			m_Ligne = (char*)nouvelleAdresse;
			m_TailleLigne = nouvelleLongueurLigne;
		}
		strcpy(m_Ligne + m_LongueurLigne, buffer);
		m_LongueurLigne = nouvelleLongueurLigne;
		if (finDeLigne)
		{
			bool dernierChamp = false;
			char* debutChamp = m_Ligne;
			m_NombreChamps = 0;
			for (char* car = m_Ligne; true; car++)
			{
				if ((*car == separateur) || (dernierChamp = (*car == 0)))
				{
					*car = 0;
					size_t nouveauNombreChamps = m_NombreChamps + 1;
					if (nouveauNombreChamps > m_TailleChamps)
					{
						void* nouvelleAdresse = (m_Champs == NULL) ? malloc(nouveauNombreChamps * sizeof(char*)) : realloc(m_Champs, nouveauNombreChamps * sizeof(char*));
						if (nouvelleAdresse == NULL)
						{
							reussite = false;
							break;
						}
						m_Champs = (char**)nouvelleAdresse;
						m_TailleChamps = nouveauNombreChamps;
					}
					m_Champs[m_NombreChamps] = debutChamp;
					m_NombreChamps++;
					if (dernierChamp) break;
					debutChamp = car + 1;
				}
			}
			if (!TraiterChamps(m_NombreChamps, m_Champs)) break;
			m_LongueurLigne = 0;
			m_NombreChamps = 0;
		}
	}
	fclose(fichier);
	return reussite;
}

/// <summary>
/// Buffer des tabulations servant d'indentation du code HTML/CSS
/// </summary>
const char* CExportateurHtml::s_Indent = "\1\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t";

/// <summary>
/// Constructeur par défaut
/// </summary>
CExportateurHtml::CExportateurHtml()
	:m_Fichier(NULL), m_DebutIndent(NULL)
{
}

/// <summary>
/// Destructeur
/// </summary>
CExportateurHtml::~CExportateurHtml()
{
	if (m_Fichier != NULL)
	{
		fclose((FILE*)m_Fichier);
		m_Fichier = NULL;
	}
}

/// <summary>
/// Permet d'augmenter le niveau d'indentation
/// </summary>
void CExportateurHtml::IncIndent()
{
	if (m_DebutIndent[-1] == '\t') m_DebutIndent--;
}

/// <summary>
/// Permet de diminuer le niveau d'indentation
/// </summary>
void CExportateurHtml::DecIndent()
{
	if (*m_DebutIndent != 0) m_DebutIndent++;
}

/// <summary>
/// Permet d'écrire une indentation durant la génération du contenu HTML du corps de ce document
/// </summary>
void CExportateurHtml::EcrireIndent()
{
	if (m_Fichier == NULL) return;
	fprintf((FILE*)m_Fichier, "%s", m_DebutIndent);
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Permet d'écrire du contenu HTML dans le corps de ce document
/// </summary>
/// <param name="format">Format d'écriture</param>
/// <param name="">Valeurs des parties variables du format</param>
void CExportateurHtml::Ecrire(const char* format, ...)
{
	if (m_Fichier == NULL) return;
	if (format == NULL) return;
	va_list args;
	va_start(args, format);
	vfprintf((FILE*)m_Fichier, format, args);
	va_end(args);
}
__pragma(warning(pop))

/// <summary>
/// Méthode de génération du code CSS au sein de l'entête du document (contenu de la balise html>head>style)
/// </summary>
/// <returns>Vrai si la génération du code CSS a pu être réalisé complètement sans erreur, sinon faux</returns>
bool CExportateurHtml::GenererCodeCss()
{
	if (m_Fichier == NULL) return false;
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "html, body { width:100%; height:100%; margin:0px; padding:0px; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>* { margin:0px; padding:0px; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body { display:table; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>* { display:table-row; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>*:nth-child(2) { height:100%; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>header { background-color:rgba(0,0,0,0.25); }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>footer { background-color:rgba(0,0,0,0.25); }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>header>* { text-align:center; }");
	fprintf((FILE*)m_Fichier, "%s%s\n", m_DebutIndent, "body>footer>* { text-align:center; }");
	return true;
}

/// <summary>
/// Méthode de génération du code HTML du corps du document (contenu de la balise html>body>main)
/// </summary>
/// <returns>Vrai si la génération du corps du document a pu être réalisé complètement sans erreur, sinon faux</returns>
bool CExportateurHtml::GenererCorps()
{
	if (m_Fichier == NULL) return false;
	return true;
}

/// Permet de générer un fichier texte/html
/// </summary>
/// <param name="nomFichier">Nom du fichier à générer</param>
/// <param name="titre">Titre de fenêtre et de page</param>
/// <returns>Vrai si la génération du document HTML a pu se faire complètement, sinon faux</returns>
bool CExportateurHtml::Generer(const char* nomFichier, const char* titre)
{
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	if (m_Fichier != NULL)
	{
		fclose((FILE*)m_Fichier);
		m_Fichier = NULL;
	}
	FILE* fichier = fopen(nomFichier, "w+t");
	if (fichier == NULL) return false;
	m_Fichier = fichier;
	m_DebutIndent = s_Indent + strlen(s_Indent);

	fprintf(fichier, "<!doctype html>\n\n");
	fprintf(fichier, "%s<html lang=\"fr\">\n\n", m_DebutIndent);

	IncIndent();
	fprintf(fichier, "%s<head>\n", m_DebutIndent);
	IncIndent();
	fprintf(fichier, "%s<meta charset=\"windows-1252\">\n", m_DebutIndent);
	fprintf(fichier, "%s<meta http-equiv=\"content-type\" content=\"text/html;charset=windows-1252\">\n", m_DebutIndent);
	if (titre != NULL)
	{
		fprintf(fichier, "%s<title>%s</title>\n", m_DebutIndent, titre);
	}
	fprintf(fichier, "%s<style>\n", m_DebutIndent);
	GenererCodeCss();
	fprintf(fichier, "%s</style>\n", m_DebutIndent);
	DecIndent();

	fprintf(fichier, "%s</head>\n\n", m_DebutIndent);
	DecIndent();

	IncIndent();
	fprintf(fichier, "%s<body>\n", m_DebutIndent);

	IncIndent();
	fprintf(fichier, "%s<header>\n", m_DebutIndent);
	if (titre != NULL)
	{
		IncIndent();
		fprintf(fichier, "%s<h1>%s</h1>\n", m_DebutIndent, titre);
		DecIndent();
	}
	fprintf(fichier, "%s</header>\n", m_DebutIndent);
	DecIndent();

	IncIndent();
	fprintf(fichier, "%s<main>\n", m_DebutIndent);

	IncIndent();
	if (!GenererCorps())
	{
		fclose(fichier);
		m_Fichier = NULL;
		return false;
	}
	DecIndent();

	fprintf(fichier, "%s</main>\n", m_DebutIndent);
	DecIndent();

	IncIndent();
	fprintf(fichier, "%s<footer>\n", m_DebutIndent);
	IncIndent();
	__time64_t maintenant;
	_time64(&maintenant);
	__pragma(warning(push))
		__pragma(warning(disable:4996))
		tm* dt = _localtime64(&maintenant);
	__pragma(warning(pop))
		fprintf(fichier, "%s<p>Document généré le %d/%02d/%d à %d:%02d:%02d</p>\n", m_DebutIndent, dt->tm_mday, 1 + dt->tm_mon, 1900 + dt->tm_year, dt->tm_hour, dt->tm_min, dt->tm_sec);
	DecIndent();
	fprintf(fichier, "%s</footer>\n", m_DebutIndent);
	DecIndent();

	fprintf(fichier, "%s</body>\n\n", m_DebutIndent);
	DecIndent();

	fprintf(fichier, "%s</html>\n", m_DebutIndent);

	fclose(fichier);
	m_Fichier = NULL;
	return true;
}

/// <summary>
/// Tente d'ouvrir le document spécifié
/// <para>Ne fonctionne que sous Windows</para>
/// </summary>
/// <param name="nomFichier">Nom du fichier à ouvrir comme document</param>
/// <returns>Vrai si la tentative d'ouverture a pu être réalisée, sinon faux</returns>
bool Fichier_OuvrirDocument(const char* nomFichier)
{
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	CChaine commande;
	if (!commande.DefinirF("explorer.exe %s", nomFichier)) return false;
	for (char* c = (char*)commande.Contenu(); *c != 0; c++)
	{
		if (*c == '/') *c = '\\';
	}
	{
		__pragma(warning(push))
			__pragma(warning(disable:28159))
			WinExec(commande.Contenu(), SW_NORMAL);
		__pragma(warning(pop))
	}
	return true;
}
