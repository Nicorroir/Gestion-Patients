#ifndef CONSOLEPLUS_H
#define CONSOLEPLUS_H

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type char (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
char EncoderEntier_Char();

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type short (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
short EncoderEntier_Short();

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type long (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
long EncoderEntier_Long();

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur entière de type __int64 (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type long</returns>
__int64 EncoderEntier_Int64();

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur réelle de type float (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type float</returns>
float EncoderReel_Float();

/// <summary>
/// Permet à l'utilisateur d'encoder une valeur réelle de type double (au final sans erreur)
/// </summary>
/// <returns>Valeur encodée de type double</returns>
double EncoderReel_Double();

#define EncoderTexte(encodage) EncoderTexte_s(encodage, sizeof(encodage))

#define DeclarerEtEncoderTexte(encodage) char encodage[254 + 1]; EncoderTexte_s(encodage, sizeof(encodage))

/// <summary>
/// Permet à l'utilisateur d'encoder un texte, et en le validant par la touche ENTER/RETURN
/// </summary>
/// <param name="encodage">"Buffer" du texte encodé</param>
/// <param name="tailleEncodage">Taille du "buffer" d'encodage (y compris le EOS)</param>
/// <returns>Vrai si l'encodage a pu se faire, sinon faux</returns>
bool EncoderTexte_s(char* encodage, size_t tailleEncodage);

/// <summary>
/// Permet d'afficher un message d'invite
/// </summary>
/// <param name="messageInvite">Message à afficher</param>
void AfficherInvite(const char* messageInvite);

/// <summary>
/// Permet d'afficher un message d'erreur
/// </summary>
/// <param name="messageErreur">Message à afficher</param>
void AfficherErreur(const char* messageErreur);

/// <summary>
/// Permet d'afficher un message "positif"
/// </summary>
/// <param name="message">Message à afficher</param>
void AfficherPositif(const char* message);

/// <summary>
/// Permet d'afficher un message "négatif"
/// </summary>
/// <param name="message">Message à afficher</param>
void AfficherNegatif(const char* message);

/// <summary>
/// Permet à l'utilisateur de répondre à une question par oui ou par non
/// </summary>
/// <returns>Vrai si la réponse de l'utilisateur correspond à OUI, sinon faux</returns>
bool RepondreOui();

/// <summary>
/// Permet à l'utilisateur de répondre à une question par oui ou par non
/// </summary>
/// <returns>Vrai si la réponse de l'utilisateur correspond à NON, sinon faux</returns>
bool RepondreNon();

/// <summary>
/// Permet à l'utilisateur de sélectionner "quelque chose" en appuyant sur une touche produisant un caractère admissible parmi ceux spécifiés
/// </summary>
/// <param name="caracteresAttendus">Caractères admissibles parmi lesquels doit se trouver celui encoder correctement par l'utilisateur via une frappe de touche</param>
/// <returns>Caractère correct que l'utilisateur a "sélectionné", si possible, sinon le code de caractère 0</returns>
char AttendreTouche(const char* caracteresAttendus);

/// <summary>
/// Code du caractère correspondant à la touche ESCAPE
/// </summary>
#define TOUCHE_ESCAPE 27

/// <summary>
/// Code du caractère correspondant à la touche ENTER/RETURN
/// </summary>
#define TOUCHE_ENTER  13

/// <summary>
/// Code du caractère correspondant à la touche SPACEBAR
/// </summary>
#define TOUCHE_SPACE  32

/// <summary>
/// Affiche un message d'attente d'une touche particulière
/// </summary>
/// <param name="caractereAttendu">Code de caractère correspondant à la touche attendue</param>
/// <param name="messageExplicatif">Dans la phrase "Veuillez appuyer sur la touche xxxx pour yyyy", il s'agit du texte représenté ici par "yyyy"</param>
void AttendreTouche(char caractereAttendu, const char* messageExplicatif);

#endif//CONSOLEPLUS_H
