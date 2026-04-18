/**
 * Utils.h
 * Utilitaires de parsing communs aux chargeurs.
 */

#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <cstdlib>

/** Retire les espaces/tabs/\r\n en debut et fin de chaine. */
inline std::string trim(const char* s)
{
    if (!s) return {};
    std::string r(s);
    while (!r.empty() && (r.back() == ' ' || r.back() == '\t' || r.back() == '\r' || r.back() == '\n'))
        r.pop_back();
    size_t start = 0;
    while (start < r.size() && (r[start] == ' ' || r[start] == '\t'))
        ++start;
    return r.substr(start);
}

/** Retourne true si la chaine contient au moins un caractere non-espace. */
inline bool estSignificatif(const std::string& s)
{
    for (char c : s)
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') return true;
    return false;
}

/** Convertit une chaine en entier long. Retourne false si invalide. */
inline bool versEntier(const std::string& s, long& valeur)
{
    if (s.empty()) return false;
    char* end = nullptr;
    valeur = std::strtol(s.c_str(), &end, 10);
    return (end != nullptr && *end == '\0' && end != s.c_str());
}

#endif /* UTILS_H */
