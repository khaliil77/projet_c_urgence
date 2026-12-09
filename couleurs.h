#ifndef COULEURS_H
#define COULEURS_H

/* ---------------------------------------------------------------- */
/*  Codes ANSI pour la mise en forme du terminal                    */
/* ---------------------------------------------------------------- */

#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"
#define ROUGE       "\033[1;31m"
#define VERT        "\033[1;32m"
#define JAUNE       "\033[1;33m"
#define BLEU        "\033[1;34m"
#define MAGENTA     "\033[1;35m"
#define CYAN        "\033[1;36m"
#define BLANC       "\033[1;37m"

#define BG_NOIR     "\033[40m"
#define BG_ROUGE    "\033[41m"
#define BG_VERT     "\033[42m"
#define BG_JAUNE    "\033[43m"
#define BG_BLEU     "\033[44m"
#define BG_MAGENTA  "\033[45m"
#define BG_CYAN     "\033[46m"
#define BG_BLANC    "\033[47m"

#define TITRE           "\033[1;37;44m"
#define TITRE_ACCENT    "\033[1;33;44m"
#define TEXTE_SUR_BLEU  "\033[0;37;44m"
#define TEXTE_SOMBRE    "\033[0;30;47m"
#define ALERTE          "\033[1;37;41m"
#define SUCCES          "\033[1;30;42m"
#define ATTENTION       "\033[1;30;43m"

#endif /* COULEURS_H */
