#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // richiesto per usare errno

// Scopo del programma: 
//   mostrare come si possono inzializzare array 
//   e struct al momento della dichiarazione 
//   Si usano costrutti del C99/C11

// Questo tipo di inizializzioni saranno usate nei quiz all'esame


void stampa_byte(const char *etichetta, const char *buf, size_t n)
{
    printf("  %-16s [", etichetta);
    for (size_t i = 0; i < n; i++) {
        if (buf[i] == '\0')
            printf("\\0");
        else
            printf("%c", buf[i]);
    }
    printf("]  (sizeof = %zu, strlen = %zu)\n", n, strlen(buf));
}

/* ------------------------------------------------------------------ */
/* 1. STRINGHE                                                         */
/* ------------------------------------------------------------------ */
void esempi_stringhe(void)
{
  
    printf("=== STRINGHE ===\n");

    /* a) Letterale: la dimensione viene calcolata dal compilatore,
     *    terminatore '\0' incluso -> 5 byte */
    char s1[] = "ciao";
    // equivalente a scrivere:
    // char s1[5]; s1[0]='c'; s1[1]='i'; ... s1[4]='\0'

    /* b) Dimensione esplicita più grande: i byte in più diventano '\0' */
    char s2[8] = "ciao";

    /* c) Carattere per carattere: il '\0' va messo a mano! */
    char s3[] = { 'c', 'i', 'a', 'o', '\0' };

    /* d) Array vuoto azzerato: stringa vuota "" */
    char s4[6] = { 0 };
    
    /* e) Puntatore a letterale: punta a memoria di sola lettura.
     *    NON modificabile: p[0] = 'C' è comportamento indefinito. */
    char *p = "ciao";

    stampa_byte("char s1[]", s1, sizeof s1);
    stampa_byte("char s2[8]", s2, sizeof s2);
    stampa_byte("s3[]={'c',...,0}", s3, sizeof s3); // lo zero finale ci vuole!
    stampa_byte("char s4[6]={0}", s4, sizeof s4);
    printf("  %-14s \"%s\"  (sizeof del puntatore = %zu, strlen = %zu)\n",
           "const char *p", p, sizeof p, strlen(p));
 
 
    // per gli array statici è ammesso modificare le singole posizioni
    s1[0] = 'X';
    printf("  Dopo s1[0] = 'X': s1 = \"%s\"\n", s1);
    // ma non l'array stesso:
    // tutte queste espressioni danno errore in compilazione
    //    s1 = &s3[2]; s1 = s2; s1 = "ciao"
    // mentre sono ammesse se si usa p al posto di s1
}

/* ------------------------------------------------------------------ */
/* 2. ARRAY                                                            */
/* ------------------------------------------------------------------ */
void stampa_int(const char *nome, const int a[], size_t n)
{
    printf("  %-22s {", nome);
    for (size_t i = 0; i < n; i++)
        printf("%d%s", a[i], i + 1 < n ? ", " : "");
    printf("}\n");
}

void esempi_array(void)
{
    printf("=== ARRAY ===\n");

    // questo non è ammesso
    // int a0[];

    /* a) Inizializzazione completa */
    int a1[5] = { 1, 2, 3, 4, 5 };

    /* b) Parziale: gli elementi mancanti valgono 0 */
    int a2[5] = { 1, 2 };

    /* c) Tutto a zero */
    int a3[5] = { 0 };

    /* d) Dimensione dedotta dagli inizializzatori */
    int a4[] = { 10, 20, 30 };
    size_t n4 = sizeof a4 / sizeof a4[0];   /* numero di elementi */

    /* e) Designated initializers (C99): si indicano gli indici */
    int a5[6] = { [1] = 7, [4] = 9 };

    /* f) Array multidimensionale */
    int m[2][3] = {
        { 1, 2, 3 },
        { 4, 5, 6 }
    };
    
    // stampa contenuto
    stampa_int("{1,2,3,4,5}", a1, 5);
    stampa_int("{1,2} (parziale)", a2, 5);
    stampa_int("{0}", a3, 5);
    printf("  %-22s %zu elementi\n", "a4[] = {10,20,30}", n4);
    stampa_int("{[1]=7, [4]=9}", a5, 6);
    printf("  %-22s ", "m[2][3]");
    for (int r = 0; r < 2; r++)
        printf("{%d, %d, %d} ", m[r][0], m[r][1], m[r][2]);
    printf("\n");    
    
    
}


/* ------------------------------------------------------------------ */
/* 3. STRUCT                                                           */
/* ------------------------------------------------------------------ */


// Definizione delle struct

struct Punto {
    int x;
    int y;
};

struct Persona {
    char nome[20];
    int  eta;
    double altezza;
    struct Punto posizione;   /* struct annidata */
    int voti[3];              /* array dentro una struct */
};




void stampa_persona(const char *etichetta, const struct Persona *p)
{
    printf("  %-18s nome=\"%s\" eta=%d altezza=%.2f pos=(%d,%d) voti={%d,%d,%d}\n",
           etichetta, p->nome, p->eta, p->altezza,
           p->posizione.x, p->posizione.y,
           p->voti[0], p->voti[1], p->voti[2]);
}

void esempi_struct(void)
{
    printf("=== STRUCT ===\n");

    /* a) Posizionale: i valori seguono l'ordine dei campi */
    struct Punto p1 = { 3, 4 };

    /* b) Designated initializers (C99): per nome, in qualsiasi ordine */
    struct Punto p2 = { .y = 10, .x = -1 };

    /* c) Tutto a zero */
    struct Punto p3 = { 0 };


    printf("  p1 = {3, 4}           -> (%d, %d)\n", p1.x, p1.y);
    printf("  p2 = {.y=10, .x=-1}   -> (%d, %d)\n", p2.x, p2.y);
    printf("  p3 = {0}              -> (%d, %d)\n", p3.x, p3.y);

    /* d) Struct complessa: stringa, struct annidata e array */
    struct Persona anna = {
        .nome      = "Anna",
        .eta       = 30,
        .altezza   = 1.68,
        .posizione = { .x = 5, .y = 7 },
        .voti      = { 28, 30, 27 }
    };

    /* e) Parziale: i campi non nominati diventano 0 / "" */
    struct Persona marco = { .nome = "Marco", .voti = { [2] = 18 } };

    stampa_persona("anna", &anna);
    stampa_persona("marco (parziale)", &marco);


    /* g) Array di struct */
    struct Punto triangolo[] = {
        { 0, 0 },
        { .x = 4 },              /* y = 0 */
        [2] = { .x = 0, .y = 3 }
    };
    size_t n = sizeof triangolo / sizeof triangolo[0];
    printf("  triangolo (%zu punti):", n);
    for (size_t i = 0; i < n; i++)
        printf(" (%d,%d)", triangolo[i].x, triangolo[i].y);
    printf("\n");
}

int main(void)
{

    esempi_stringhe();
    esempi_array();
    esempi_struct();
    return 0;
}
