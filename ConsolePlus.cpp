#include "BisConsole.h"
#include "Chaine.h"
#include "ConsolePlus.h"

/// <summary>
/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type char (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
char EncoderEntier_Char()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		char valeur;
		if (CChaine::EnEntier(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type short (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
short EncoderEntier_Short()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		short valeur;
		if (CChaine::EnEntier(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type long (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
long EncoderEntier_Long()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		long valeur;
		if (CChaine::EnEntier(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type __int64 (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
__int64 EncoderEntier_Int64()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		__int64 valeur;
		if (CChaine::EnEntier(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur réelle de type float (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type float</returns>
float EncoderReel_Float()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		float valeur;
		if (CChaine::EnReel(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur réelle de type double (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type double</returns>
double EncoderReel_Double()
{
	while (true)
	{
		const char* messageErreur;
		DeclarerEtEncoderTexte(encodage);
		double valeur;
		if (CChaine::EnReel(encodage, valeur, messageErreur)) return valeur;
		AfficherErreur(messageErreur);
	}
}

/// <summary>
/// Permet à l'utilisateur d'encoder un texte, et en le validant par la touche ENTER/RETURN
/// </summary>
/// <param name="encodage">"Buffer" du texte encodé</param>
/// <param name="tailleEncodage">Taille du "buffer" d'encodage (y compris le EOS)</param>
/// <returns>Vrai si l'encodage a pu se faire, sinon faux</returns>
bool EncoderTexte_s(char* encodage, size_t tailleEncodage)
{
	if ((encodage == NULL) || (tailleEncodage < (254 + 1))) return false; // La console .Net permet l'encodage d'un maximum de 254 caractères, mais on réserve un emplacement supplémentaire (+1) pour disposer de l'emplacement nécessaire à l'écriture du marqueur de fin de chaîne (EOS) au cas où l'utilisateur aurait effectivement encodé une chaîne de longueur maximale autorisée
	printf("> ");
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::Cyan);
#endif
	gets(encodage);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
	return true;
}

/// <summary>
/// Permet d'afficher un message d'invite
/// </summary>
/// <param name="messageInvite">Message à afficher</param>
void AfficherInvite(const char* messageInvite)
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::White);
#endif
	printf("%s\n", messageInvite);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
}

/// <summary>
/// Permet d'afficher un message d'erreur
/// </summary>
/// <param name="messageErreur">Message à afficher</param>
void AfficherErreur(const char* messageErreur)
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::Red);
#endif
	printf("%s\n", messageErreur);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
}

/// <summary>
/// Permet d'afficher un message "positif"
/// </summary>
/// <param name="message">Message à afficher</param>
void AfficherPositif(const char* message)
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::Green);
#endif
	printf("%s\n", message);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
}

/// <summary>
/// Permet d'afficher un message "négatif"
/// </summary>
/// <param name="message">Message à afficher</param>
void AfficherNegatif(const char* message)
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::Yellow);
#endif
	printf("%s\n", message);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
}

/// <summary>
/// Permet à l'utilisateur de répondre à une question par oui ou par non
/// </summary>
/// <returns>Vrai si la réponse de l'utilisateur correspond à OUI, sinon faux</returns>
bool RepondreOui()
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_push_cursor();
#endif
	printf(" [O/N] ");
	bool retour;
	while (true)
	{
		int caractere = toupper(getch());
		if (caractere == 'O')
		{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
			console_pop_cursor();
			console_set_textcolor(ColorCode::Green);
#endif
			printf(" Oui   \n");
			retour = true;
			break;
		}
		else if (caractere == 'N')
		{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
			console_pop_cursor();
			console_set_textcolor(ColorCode::Yellow);
#endif
			printf(" Non   \n");
			retour = false;
			break;
		}
	}
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
	return retour;
}

/// <summary>
/// Permet à l'utilisateur de répondre à une question par oui ou par non
/// </summary>
/// <returns>Vrai si la réponse de l'utilisateur correspond à NON, sinon faux</returns>
bool RepondreNon()
{
	return !RepondreOui();
}

/// <summary>
/// Permet à l'utilisateur de sélectionner "quelque chose" en appuyant sur une touche produisant un caractère admissible parmi ceux spécifiés
/// </summary>
/// <param name="caracteresAttendus">Caractères admissibles parmi lesquels doit se trouver celui encoder correctement par l'utilisateur via une frappe de touche</param>
/// <returns>Caractère correct que l'utilisateur a "sélectionné", si possible, sinon le code de caractère 0</returns>
char AttendreTouche(const char* caracteresAttendus)
{
	if ((caracteresAttendus == NULL) || (*caracteresAttendus == 0)) return 0;
	while (true)
	{
		int caractere = getch();
		if (caractere == 0)
		{
			int codeTouche = getch();
			int k = 0;
		}
		if ((caractere != 0) && strchr(caracteresAttendus, caractere) != NULL)
		{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
			ColorCode couleurTexte = console_get_textcolor();
			console_set_textcolor(ColorCode::Yellow);
#endif
			printf("%c\n", caractere);
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
			console_set_textcolor(couleurTexte);
#endif
			return caractere;
		}
	}
}

/// <summary>
/// Affiche un message d'attente d'une touche particulière
/// </summary>
/// <param name="caractereAttendu">Code de caractère correspondant à la touche attendue</param>
/// <param name="messageExplicatif">Dans la phrase "Veuillez appuyer sur la touche xxxx pour yyyy", il s'agit du texte représenté ici par "yyyy"</param>
void AttendreTouche(char caractereAttendu, const char* messageExplicatif)
{
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	ColorCode couleurTexte = console_get_textcolor();
	console_set_textcolor(ColorCode::Gray);
#endif
	printf("\nVeuillez appuyer sur la touche ");
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(ColorCode::Yellow);
#endif
	if ((caractereAttendu >= 0) && (caractereAttendu <= 32))
	{
		switch (caractereAttendu)
		{
		case TOUCHE_ENTER:
			printf("ENTER");
			break;
		case TOUCHE_ESCAPE:
			printf("ESCAPE");
			break;
		case TOUCHE_SPACE:
			printf("SPACEBAR");
			break;
		default:
			break;
		}
	}
	else
	{
		caractereAttendu = toupper(caractereAttendu);
		printf("%c", caractereAttendu);
	}
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(ColorCode::Gray);
#endif
	if (messageExplicatif != NULL)
	{
		printf(" pour %s", messageExplicatif);
	}
	printf(". ");
	while (true)
	{
		int caractere = getch();
		if (caractere == 0)
		{
			caractere = getch();
		}
		else
		{
			caractere = toupper(caractere);
		}
		if (caractere == caractereAttendu) break;
	}
	printf("\n");
#ifdef console_set_textcolor // Test de compilation indiquant que les fonctionnalités de BisConsole sont disponibles
	console_set_textcolor(couleurTexte);
#endif
}
