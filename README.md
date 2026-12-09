# libft V2

Bibliothèque C modulaire conforme à la **Norme 42 (`norminette`)**, réécrite en V2 avec correction complète des bugs V1, déduplication de `ft_printf`, nouvelles structures de données (`t_list`, `t_queue` en ring buffer $O(1)$), `get_next_line` multi-fd et suite complète de tests unitaires.

## Améliorations majeures V2 par rapport à la V1

- **Conformité stricte Norme 42** : tous les fichiers dans `includes/` et `srcs/` passent `norminette` sans erreur (en-têtes 42, max 25 lignes/fonction, max 5 fonctions/fichier, max 80 colonnes, fins de ligne LF).
- **Architecture modulaire** : séparation claire par domaine dans `includes/` (`libft.h` + en-têtes par module) et `srcs/<module>/`, avec compilation incrémentale et gestion des dépendances (`-MMD -MP`) dans `objs/<module>/`.
- **Correction des bugs V1** :
  - `ft_isblank` distingue désormais l'espace/tabulation de `ft_isspace`.
  - `ft_memccpy` n'effectue plus d'arithmétique sur `void *`.
  - `ft_memmove` évite l'aliasing UB et gère correctement tous les chevauchements.
  - `ft_calloc` protège contre l'overflow de multiplication (`count * size`).
  - `ft_realloc` gère `ptr == NULL`, `new_size == 0`, la réduction de taille et préserve `ptr` en cas d'échec d'allocation.
  - `ft_strndup` n'alloue et ne lit que `ft_strnlen(s, n) + 1` octets.
  - `ft_strlcat` utilise `ft_strnlen(dst, dstsize)` pour éviter la lecture hors bornes si `dst` n'est pas terminé dans `dstsize`.
  - `ft_strrchr` parcourt en une passe sans risque d'underflow sur l'index `0`.
  - `ft_strnequ` retourne `0` quand un seul des deux pointeurs est `NULL`.
  - `ft_substr` vérifie `start >= ft_strlen(s)` et borne `len`.
  - `ft_split` libère proprement toutes les allocations partielles si un `malloc` échoue.
  - `ft_itoa` et `ft_putnbr_fd` traitent `INT_MIN` sans constante magique ni comportement indéfini.
  - `ft_lentabchar(NULL)` retourne `0` sans déréférencer `NULL`.
  - `ft_atoi_safe` détecte tout dépassement (`INT_MIN`..`INT_MAX`) sans overflow signé ni écriture indéterminée sur `out`.
- **`ft_printf` V2 sans allocations ni doublons** :
  - Suppression de tous les fichiers `pf_*` dupliquant `libft` (`pf_strlen`, `pf_memcpy`, etc.).
  - Buffer interne sur la pile de 1024 octets (`t_pf_buf`), gestion complète des écritures partielles et ajout de `ft_dprintf` et `ft_vdprintf`.
  - Support complet de `%c`, `%lc`, `%s`, `%ls`, `%p` (`(nil)` sur `NULL`), `%d`, `%i`, `%u`, `%o`, `%x`, `%X`, `%%`, `*` largeur/précision, drapeaux `-0#+ ` et modificateurs `hh`, `h`, `l`, `ll`, `j`, `z` (+ `%C`/`%S`/`%D`/`%O`/`%U`).
- **`get_next_line` V2 multi-descripteurs** :
  - Signature moderne `char *get_next_line(int fd)` avec gestion indépendante jusqu'à `GNL_MAX_FD` (1024) descripteurs et fonction de nettoyage `gnl_clear(int fd)`.
- **Structures de données** :
  - Liste chaînée `t_list` complète (`ft_lstnew` à `ft_lstmap`).
  - File circulaire redimensionnable `t_queue` (`ft_queue_*`) avec `push`/`pop`/`peek` en $O(1)$ amorti et sans valeur sentinelle ambiguë (`INT_MIN`).

## Modules et API

| Module | En-tête | Fonctions principales |
| --- | --- | --- |
| `ctype` | `ft_ctype.h` | `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`, `ft_isblank`, `ft_isspace`, `ft_toupper`, `ft_tolower` |
| `memory` | `ft_memory.h` | `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memccpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`, `ft_calloc`, `ft_memalloc`, `ft_memdel`, `ft_realloc` |
| `string` | `ft_string.h` | `ft_strlen`, `ft_strnlen`, `ft_strdup`, `ft_strndup`, `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strnstr`, `ft_strcmp`, `ft_strncmp`, `ft_strequ`, `ft_strnequ`, `ft_strnew`, `ft_strdel`, `ft_strclr`, `ft_striter`, `ft_striteri`, `ft_strmap`, `ft_strmapi`, `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_itoa`, `ft_atoi`, `ft_atoi_safe`, `ft_free_tabchar`, `ft_lentabchar` |
| `io` | `ft_io.h` | `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd`, `ft_putchar`, `ft_putstr`, `ft_putendl`, `ft_putnbr`, `ft_free_print_exit` |
| `list` | `ft_list.h` | `ft_lstnew`, `ft_lstadd_front`, `ft_lstsize`, `ft_lstlast`, `ft_lstadd_back`, `ft_lstdelone`, `ft_lstclear`, `ft_lstiter`, `ft_lstmap` |
| `queue` | `ft_queue.h` | `ft_queue_init`, `ft_queue_destroy`, `ft_queue_push`, `ft_queue_pop`, `ft_queue_peek`, `ft_queue_is_empty`, `ft_queue_contains` |
| `gnl` | `ft_gnl.h` | `get_next_line`, `gnl_clear` |
| `printf` | `ft_printf.h` | `ft_printf`, `ft_dprintf`, `ft_vdprintf` |

## Breaking changes V1 -> V2

- Suppression des fonctions obsolètes non sécurisées (`ft_strcpy`, `ft_strncpy`, `ft_strcat`, `ft_strncat`, `ft_strstr`) au profit de `ft_strlcpy`, `ft_strlcat` et `ft_strnstr`.
- Modernisation des noms et signatures : `ft_strsub` -> `ft_substr`, `ft_strtrim(s)` -> `ft_strtrim(s1, set)`, `ft_strsplit` -> `ft_split`, `ft_atoi_only` -> `ft_atoi_safe`, `ft_realloc(void *, int, int)` -> `ft_realloc(void *, size_t, size_t)`, `ft_lentabchar` retourne `size_t`.
- `t_queu` / `ft_queu_*` remplacés par `t_queue` / `ft_queue_*` avec codes de retour booléens (`1` succès, `0` échec/vide).
- `int get_next_line(int fd, char **line)` remplacé par `char *get_next_line(int fd)` + `void gnl_clear(int fd)`.

## Compilation et tests

```sh
make          # Compile libft.a
make test     # Compile et exécute la suite de tests unitaires
make asan     # Exécute les tests avec AddressSanitizer + UBSan
make norm     # Vérifie la Norme 42 avec norminette
make fclean   # Nettoie objets, binaire de test et libft.a
```
