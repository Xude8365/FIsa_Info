//
//  hash_table.c
//
//
//  Created by Bac Alexandra on 30/10/2022.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"


// Private functions

int fonction_hachage(char *s)
{
	int n = strlen(s);
	int i, j, code = 0, tmp = 1;
	union zhachage d;
	for (i = 0; i < n / 4; i++)
	{
		for (j = 0; j < 4; j++)
			d.t_char[j] = s[4 * i + j];
		tmp = 5 * d.t_int + 1;
		code = code ^ tmp;
	}
	if (n % 4 != 0)
		d.t_int = 0;
	for (j = 0; j < n % 4; j++)
		d.t_char[j] = s[4 * i + j];
	tmp = 5 * d.t_int + 1;
	code = code ^ tmp;
	return code;
}

int h_to_ind(int h, int n)
{
	return h % n;
}

List raw_access(Hashtab t, char *key)
{
	int h = fonction_hachage(key);
	int ind = h_to_ind(h, t.size);
	List tmp = t.tab[ind];
	while ((tmp != NULL) && (strcmp(head(tmp).key, key) != 0))
	{
		tmp = tail(tmp);
	}
	return tmp;
}

// Public functions

Hashtab create_empty_hashtab(int n)
{
	int i;
	Hashtab t;
	t.size = n;
	t.tab = (List *)malloc(n * sizeof(List));
	for (i = 0; i < n; i++)
		t.tab[i] = create_empty_list();
	return t;
}

bool get(char *s, Hashtab t, Gps **res)
{
	List tmp = raw_access(t, s); // renvoie un pointeur vers le couple contenant la clé s, ou NULL si la clé n'est pas présente dans la table de hachage
	if (tmp == NULL)
		return 0;
	*res = head(tmp).coord;
	return 1;
}

void set(char *s, Hashtab t, Gps *e)
{

	List tmp = raw_access(t, s);
	if (tmp == NULL)
	{
		int h = fonction_hachage(s);
		int ind = h_to_ind(h, t.size);
		Couple c;
		c.key = s;
		c.coord = e;
		t.tab[ind] = add(c, t.tab[ind]);
	}
	else
	{
		(tmp->elt).coord = e;
	}
}

void print_tab(Hashtab t)
{
	int n = t.size, i;

	for (i = 0; i < n; i++)
	{
		printf("%d ==> ", i);
		print_list(t.tab[i]);
		printf("\n");
	}
}
// print_tab_keys : parcourt la table de hachage et affiche toutes les clés
void print_tab_keys(Hashtab t)
{
    int i;
    List l;
    Data tmp;
    for (i = 0; i < t.size; i++)
    {
        l = t.tab[i];
        while (!is_empty_list(l))
        {
            tmp = head(l);
            printf("%s\n", tmp.key);
            l = tail(l);
        }
    }
}