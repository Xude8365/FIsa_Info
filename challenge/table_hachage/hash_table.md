# Tables de hachage


## Question 1 

### Fonction h_to_ind
La fonction `h_to_ind(int h, int n) -> int` renvoie le reste de h divisé par n.

La fonction utilisée est : `h_to_ind(h, n) = h modulo m`


### Fonction de hachage

La fonction de hachage traite des blocs de 4 caractères.
Elle interprete chacuns des blocs comme un int.

De chacuns des ints on ressort un nombre : `tmp = 5*int + 1`.
Les constantes *5* et *1* sont un choix d'implementation.

Le code resultant de la fonction de hachage est le XOR cumulé de chacuns de ces nombres :
```
nb 1 ⊕ nb 2 ⊕ ... ⊕ nb n//4
```

Si la fonction n'est pas un multiple de 4, celle si termine la lecture des derniers chars (Il en reste alors 1 ou 2). Puis fait un dernier XOR.