# Tables de hachage

## Question 1

### Fonction h_to_ind

La fonction `h_to_ind(int h, int n) -> int` renvoie le reste de h divisé par n.

La fonction utilisée est : `h_to_ind(h, n) = h modulo n`

Cette fonction permet de transformer l'entier obtenu par la fonction de hachage en un indice valide de la table de hachage.

### Fonction de hachage

La fonction de hachage transforme une chaîne de caractères en un entier. Elle traite des blocs de 4 caractères et interprète chacun de ces blocs comme un int grâce à l'utilisation d'une union.

De chacuns des ints on ressort un nombre : `tmp = 5*int + 1`.
Les constantes _5_ et _1_ sont un choix d'implementation.

Le code resultant de la fonction de hachage est le XOR cumulé de chacuns de ces nombres :

```
nb 1 ⊕ nb 2 ⊕ ... ⊕ nb n//4
```

Si la longueur de la chaîne n'est pas un multiple de 4, celle si termine la lecture des derniers chars (Il en reste alors 1,2 ou 3). Puis fait un dernier XOR.

## Question 2

### Quelle est la taille n de la table de hachage dans ce test ? Combien de collisitions a-t-on ?

La taille de la table est n = 5 et il y a une collision parce que les indices de Paris et d'Aix sont tous les deux égaux à 1. Ça veut dire que les entiers obtenus par la fonction de hachage donnent le même résultat lorsqu'on leur applique un modulo 5.

![Test avec n = 5](images/Collisitions.png)

### Que se passe-t-il si n passe à 10 ?

Quand n passe à 10, on n'a plus de collision parce que les indices de Paris et d'Aix ne sont plus les mêmes. Paris garde son indice 1 alors que l'indice d'Aix passe à 6. Les entiers obtenus par la fonction de hachage restent les mêmes, mais cette fois-ci on leur applique un modulo 10 au lieu d'un modulo 5.

![Test avec n = 10](images/modulo10.png)

### Quelle est la complexité de set (minimale, maximale, de quoi cela dépend-il) ? Celle de get?

Imaginons qu'on ait n éléments stockés dans notre table de hachage. Comme on a un tableau de listes chaînées, plusieurs éléments peuvent avoir le même indice.

Dans le pire des cas, si les n éléments ont tous le même indice, on doit parcourir toute une liste chaînée de taille n, donc la complexité maximale est O(n).

Par contre, si l'élément qu'on cherche se trouve en tête de liste, on peut y accéder directement, un peu comme dans un tableau. Dans ce cas, la complexité minimale est O(1).

Ces complexités sont les mêmes pour `get` et `set` parce que les deux fonctions utilisent `raw_access` pour rechercher un élément et que les opérations effectuées après la recherche se font en O(1).

En supposant que la longueur des clés est bornée, la complexité dépend donc du nombre de collisions et de la répartition des éléments dans le tableau.

### Si vous devez parcourir toutes les clés présentes dans la table de hachage, comment faire et pour quelle complexité ?

On va faire comme pour parcourir une liste chaînée, c'est-à-dire que tant qu'il y a des éléments dans la liste, on continue à la parcourir. Comme on veut parcourir tout le tableau, on va avoir deux boucles : une boucle `for` pour parcourir le tableau case par case et une boucle `while` pour parcourir la liste chaînée correspondant à chaque case si elle n'est pas vide.

Pour faire ça, on a implémenté la fonction `print_tab_keys` en s'appuyant sur la fonction `print_list` déjà implémentée.

Si on a un tableau de taille m contenant n éléments, on a donc une complexité de O(m + n) parce qu'on parcourt chaque case du tableau et chaque élément des listes une seule fois.
![Test print_tab_keys](images/Print_keys.png)

## Bonus

### Implémentation des ensembles non ordonnés

Pour représenter un ensemble non ordonné, on peut simplement réutiliser les fonctions déjà implémentées, notamment `raw_access` et `set`, en considérant les clés comme les éléments de notre ensemble.

La fonction `raw_access` nous permet de vérifier si un élément appartient déjà à notre ensemble. Si elle renvoie `NULL`, ça veut dire que l'élément n'est pas présent. Sinon, elle renvoie un pointeur vers le maillon contenant cet élément.

Dans notre fonction `set`, on fait déjà appel à `raw_access` avant d'ajouter un élément. Si l'élément n'est pas présent, on l'ajoute à la liste chaînée correspondant à son indice. S'il est déjà présent, on ne crée pas de nouveau maillon. On évite donc d'avoir des doublons.

L'utilisation d'une table de hachage pour implémenter un ensemble non ordonné est plus efficace qu'une simple liste chaînée parce qu'on n'a pas besoin de parcourir tous les éléments. On calcule directement l'indice grâce à la fonction de hachage et au modulo, puis on parcourt uniquement la liste chaînée correspondant à cet indice.

On peut donc avoir une complexité moyenne de O(1) si les éléments sont bien répartis et si le taux de remplissage reste maîtrisé. Par contre, dans le pire des cas, si les n éléments ont tous le même indice, on doit parcourir toute la liste chaînée et on retrouve une complexité de O(n).
