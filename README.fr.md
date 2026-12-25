# libft

[English](README.md) | Français

Une bibliothèque statique en C, `libft.a`, qui réimplémente un ensemble de fonctions de la bibliothèque standard du C et ajoute des utilitaires pour les chaînes et l'affichage.

## Contexte

C'est un projet du cursus de l'école 42. Chaque fonction publique porte le préfixe `ft_` et est déclarée dans `libft.h`.

## Fonctionnement

Chaque fonction est dans son propre fichier `.c`. Le Makefile les compile et archive les objets dans `libft.a`.

| Groupe                       | Fonctions                                                                                        |
| ---------------------------- | ------------------------------------------------------------------------------------------------ |
| Caractères                   | `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`, `ft_toupper`, `ft_tolower` |
| Mémoire                      | `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`, `ft_calloc`        |
| Chaînes                      | `ft_strlen`, `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strncmp`, `ft_strnstr`   |
| Conversion                   | `ft_atoi`, `ft_itoa`                                                                             |
| Nouvelles chaînes            | `ft_strdup`, `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_strmapi`                   |
| Fonction appliquée sur place | `ft_striteri`                                                                                    |
| Écriture sur un descripteur  | `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd`                                 |

- `ft_memmove` copie depuis la fin quand la destination est située après la source, ce qui évite d'écraser des octets d'une zone qui se chevauche avant de les avoir lus.
- `ft_split` compte les mots, alloue le tableau, puis copie chaque mot. Si une allocation échoue, elle libère ce qui a déjà été alloué.
- `ft_itoa` compte les chiffres, alloue la chaîne et la remplit depuis la fin. Elle travaille sur un `long`, ce qui permet de changer le signe du plus petit `int`.
- `ft_putnbr_fd` affiche les chiffres par récursion et traite le plus petit `int` comme un cas à part.

Les chaînes et les tableaux renvoyés par les fonctions qui allouent sont libérés par l'appelant.

## Dépendances

- Un compilateur C accessible sous le nom `cc`
- `make`
- `ar`

## Compilation et utilisation

```sh
make
```

`make clean` supprime les fichiers objets, `make fclean` supprime aussi `libft.a` et `make re` recompile tout.

Pour utiliser la bibliothèque, enregistrez ce programme sous le nom `example.c` à la racine du dépôt. Il découpe une phrase en mots, puis convertit une chaîne en entier.

```c
#include "libft.h"

int main(void)
{
    char    **words;
    size_t  i;

    words = ft_split("  split   this line ", ' ');
    if (!words)
        return (1);
    i = 0;
    while (words[i])
    {
        ft_putendl_fd(words[i], 1);
        free(words[i++]);
    }
    free(words);
    ft_putnbr_fd(ft_atoi("  -42abc"), 1);
    ft_putchar_fd('\n', 1);
    return (0);
}
```

Compilez-le avec la bibliothèque et lancez-le.

```sh
cc -Wall -Wextra -Werror -I . example.c libft.a -o example
./example
```

Il affiche :

```text
split
this
line
-42
```
